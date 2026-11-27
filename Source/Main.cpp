// ============================================================
// ALPHA-Studio-LT — DAW type Cubase (sans vidéo)
// Phase 1 : fenêtre Cubase complète (10 menus, zones, toolbar,
// timeline), audio ASIO > DirectSound, transport à échantillons,
// métronome réel. Voir docs/00-PLAN-DE-TRAVAIL.md
// ============================================================

#include <juce_audio_utils/juce_audio_utils.h>
#include <juce_gui_extra/juce_gui_extra.h>
#include <atomic>
#include <cmath>
#include <vector>

namespace Pal
{
    static const juce::Colour bg        (0xff232326);
    static const juce::Colour panel     (0xff2e2e33);
    static const juce::Colour panelLight(0xff3a3a41);
    static const juce::Colour header    (0xff45454d);
    static const juce::Colour border    (0xff141416);
    static const juce::Colour accent    (0xff8fd13f);
    static const juce::Colour accentBlue(0xff2f9fe0);
    static const juce::Colour playhead  (0xffe04040);
    static const juce::Colour text      (0xffe8e8e8);
    static const juce::Colour dim       (0xff9a9aa2);
    static const juce::Colour rulerBg   (0xff2a2a2f);
    static const juce::Colour gridDark  (0xff3d3d45);
    static const juce::Colour gridLight (0xff34343b);
    static const juce::Colour rec       (0xffe04040);
    static const juce::Colour locator   (0xffe0b040);
}

static juce::String formatBars (int64_t pos, double sr, double bpm)
{
    const double spbF = sr * 60.0 / juce::jlimit (20.0, 300.0, bpm);
    const int64_t spb = (int64_t) juce::jmax (1.0, spbF);
    const int64_t bar  = pos / (spb * 4) + 1;
    const int64_t beat = (pos % (spb * 4)) / spb + 1;
    const int64_t six  = (pos % spb) * 4 / spb + 1;
    return juce::String (bar).paddedLeft ('0', 3) + "."
         + juce::String (beat).paddedLeft ('0', 2) + "."
         + juce::String (six).paddedLeft ('0', 2);
}

static juce::String formatTime (int64_t pos, double sr)
{
    const double secs = (double) pos / juce::jmax (1.0, sr);
    const int m  = (int) (secs / 60.0);
    const int s  = ((int) secs) % 60;
    const int ms = (int) ((secs - std::floor (secs)) * 1000.0);
    return juce::String::formatted ("%02d:%02d.%03d", m, s, ms);
}

// ============================================================
// Moteur audio : transport à échantillons + métronome réel
// ============================================================
class AlphaAudioEngine : public juce::AudioSource
{
public:
    void prepareToPlay (int /*samplesPerBlockExpected*/, double newSampleRate) override
    {
        sampleRate.store (newSampleRate > 0 ? newSampleRate : 48000.0);
    }
    void releaseResources() override {}

    void getNextAudioBlock (const juce::AudioSourceChannelInfo& info) override
    {
        auto* buf = info.buffer;
        const int numCh  = buf->getNumChannels();
        const int n      = info.numFrames;
        const int start  = info.startSample;

        for (int ch = 0; ch < numCh; ++ch)
            juce::FloatVectorOperations::clear (buf->getWritePointer (ch) + start, n);

        if (! playing.load (std::memory_order_relaxed))
            return;

        const double sr  = juce::jmax (1.0, sampleRate.load());
        const double bpm = juce::jlimit (20.0, 300.0, tempo.load());
        const double spbF = sr * 60.0 / bpm;              // échantillons / temps
        const int64_t spb = (int64_t) juce::jmax (1.0, spbF);
        const int64_t pos0 = transportPos.load();
        const bool clic    = metronomeOn.load();
        const float gain   = masterGain.load (std::memory_order_relaxed);
        float levelMax = 0.0f;

        for (int i = 0; i < n; ++i)
        {
            const int64_t s = pos0 + (int64_t) i;

            if (clic && (s % spb) == 0)
            {
                const int64_t beatIdx = s / spb;
                clickFreq  = (beatIdx % 4 == 0) ? 1400.0 : 900.0;  // accent temps 1
                clickPhase = 0.0;
                clickEnv   = 0.9f;
            }

            float v = 0.0f;
            if (clickEnv > 1e-4f)
            {
                v = (float) std::sin (clickPhase) * clickEnv * 0.7f;
                clickPhase += juce::MathConstants<double>::twoPi * clickFreq / sr;
                clickEnv   *= 0.99935f;
            }

            v *= gain;
            for (int ch = 0; ch < numCh; ++ch)
                buf->getWritePointer (ch)[start + i] += v;
            levelMax = juce::jmax (levelMax, std::fabs (v));
        }

        transportPos.store (pos0 + (int64_t) n);
        level.store (levelMax);
    }

    // --- Contrôles (thread UI) ---
    void play()       { playing.store (true); }
    void stop()       { playing.store (false); }
    void togglePlay() { playing.store (! playing.load()); }
    void toggleRecord()    { recording.store (! recording.load()); }
    void toggleMetronome() { metronomeOn.store (! metronomeOn.load()); }

    void setTempo (double b)  { tempo.store (juce::jlimit (20.0, 300.0, b)); }
    double getTempo() const   { return tempo.load(); }
    void setMasterGain (float g) { masterGain.store (juce::jlimit (0.0f, 1.0f, g)); }
    float getMasterGain() const  { return masterGain.load(); }

    int64_t getPosition() const  { return transportPos.load(); }
    void setPosition (int64_t s) { transportPos.store (juce::jmax ((int64_t) 0, s)); }
    void rewind()                { transportPos.store (0); }

    void setLocators (int64_t l, int64_t r)
    {
        locatorL.store (juce::jmin (l, r));
        locatorR.store (juce::jmax (l, r));
    }
    int64_t getLocatorL() const { return locatorL.load(); }
    int64_t getLocatorR() const { return locatorR.load(); }

    double getSampleRate() const { return sampleRate.load(); }
    float getLevel() const       { return level.load(); }

    int64_t projectLengthSamples() const
    {
        const double spbF = juce::jmax (1.0, sampleRate.load() * 60.0 / juce::jmax (20.0, tempo.load()));
        return (int64_t) (spbF * 4.0 * 128.0);   // 128 mesures 4/4
    }
    int64_t samplesPerBeat() const
    {
        return (int64_t) juce::jmax (1.0, sampleRate.load() * 60.0 / juce::jmax (20.0, tempo.load()));
    }

    std::atomic<bool>    playing     { false };
    std::atomic<bool>    recording   { false };
    std::atomic<bool>    metronomeOn { true };
    std::atomic<double>  tempo       { 120.0 };

private:
    std::atomic<int64_t>  transportPos { 0 };
    std::atomic<int64_t>  locatorL     { 0 };
    std::atomic<int64_t>  locatorR     { 0 };
    std::atomic<double>   sampleRate   { 48000.0 };
    std::atomic<float>    masterGain   { 0.8f };
    std::atomic<float>    level        { 0.0f };
    double clickFreq  = 900.0;
    double clickPhase = 0.0;
    float  clickEnv   = 0.0f;
};

// ============================================================
// Périphériques : ASIO toujours en priorité, DirectSound fallback
// ============================================================
class AlphaDeviceController
{
public:
    void start (AlphaAudioEngine& engine)
    {
        player.setSource (&engine);
        deviceManager.addAudioCallback (&player);

        const juce::String err = deviceManager.initialiseWithDefaultDevices (2, 2);
        lastError = err;

        juce::StringArray types;
        for (auto* t : deviceManager.getAvailableDeviceTypes())
            if (t != nullptr) types.add (t->getTypeName());

        preferredType = findType (types, "ASIO");
        if (preferredType.isEmpty()) preferredType = findType (types, "DirectSound");
        if (preferredType.isEmpty() && types.size() > 0) preferredType = types.getFirst();

        if (preferredType.isNotEmpty())
            deviceManager.setCurrentAudioDeviceType (preferredType, true);

        setup.sampleRate = 48000.0;
        setup.bufferSize = 256;
        setup.inputChannels.clear();
        setup.outputChannels.clear();
        setup.inputChannels.setRange (0, 2, true);
        setup.outputChannels.setRange (0, 2, true);
        setup.useDefaultInputChannels  = false;
        setup.useDefaultOutputChannels = false;
        deviceManager.setAudioDeviceSetup (setup, true);

        refreshInfo();
    }

    void refreshInfo()
    {
        auto* d = deviceManager.getCurrentAudioDevice();
        if (d == nullptr)
        {
            infoText = "Aucun périphérique audio disponible";
            return;
        }
        infoText = d->getTypeName() + " : " + d->getName()
                 + " — " + juce::String ((int) d->getCurrentSampleRate()) + " Hz"
                 + " — buffer " + juce::String ((int) d->getCurrentBufferSizeSamples()) + " échantillons";
    }

    double getCpuUsage() const { return deviceManager.getCpuUsage(); }

    juce::AudioDeviceManager deviceManager;
    juce::AudioSourcePlayer  player;
    juce::AudioDeviceManager::AudioDeviceSetup setup;
    juce::String preferredType, infoText, lastError;

private:
    static juce::String findType (const juce::StringArray& list, const juce::String& key)
    {
        for (auto& s : list)
            if (s.containsIgnoreCase (key)) return s;
        return {};
    }
};

// ============================================================
// Modèle projet minimal (Phase 1 : pistes visuelles)
// ============================================================
class ProjectZone;
class AlphaMainContent;
struct AppContext;

struct TrackInfo
{
    juce::String name;
    juce::String type;
    juce::Colour colour;
    bool mute = false, solo = false, rec = false;
};

class ProjectModel
{
public:
    juce::Array<TrackInfo> tracks;
    int selected = -1;

    void addDefaultTracks()
    {
        addTrack ("Audio");
        addTrack ("MIDI");
    }

    void addTrack (const juce::String& type)
    {
        TrackInfo t;
        t.type = type;
        t.colour = colourFor (type);
        t.name = type + " " + juce::String (tracks.size() + 1);
        tracks.add (t);
    }

    static juce::Colour colourFor (const juce::String& type)
    {
        if (type == "Audio")          return juce::Colour (0xff4a90d9);
        if (type == "Instrument")     return juce::Colour (0xffe08a3c);
        if (type == "Échantillonneur")return juce::Colour (0xffd96a9a);
        if (type == "MIDI")           return juce::Colour (0xffa06ad9);
        if (type == "FX")             return juce::Colour (0xffd9c34a);
        if (type == "Groupe")         return juce::Colour (0xff6fbf73);
        if (type == "VCA")            return juce::Colour (0xff4ac0c0);
        if (type == "Dossier")        return juce::Colour (0xff8a8a92);
        if (type == "Repère")         return juce::Colour (0xffc07bd9);
        return juce::Colour (0xff9a9aa2);
    }
};

// ============================================================
// État UI partagé
// ============================================================
struct SharedUIState
{
    int  currentTool = 1;      // 1 Sélection, 2 Plage, 3 Split, 4 Colle, 5 Gomme,
                               // 6 Zoom, 7 Muet, 8 Dessin, 9 Lecture, 0 Batterie
    bool snap = true;
    bool autoScroll = true;
    bool leftZone = true, rightZone = true, lowerZone = true, transportBar = true;
};

struct AppContext;

// ============================================================
// LookAndFeel sombre (thème Cubase-like unique)
// ============================================================
class AlphaLookAndFeel : public juce::LookAndFeel_V4
{
public:
    AlphaLookAndFeel()
    {
        setColour (juce::ResizableWindow::backgroundColourId, Pal::panel);
        setColour (juce::TextButton::buttonColourId,    juce::Colour (0xff46464c));
        setColour (juce::TextButton::buttonOnColourId,  Pal::accent);
        setColour (juce::TextButton::textColourOffId,   Pal::text);
        setColour (juce::TextButton::textColourOnId,    juce::Colours::black);
        setColour (juce::Label::textColourId,           Pal::text);
        setColour (juce::Label::backgroundColourId,     juce::Colours::transparentBlack);
        setColour (juce::ComboBox::backgroundColourId,  juce::Colour (0xff46464c));
        setColour (juce::ComboBox::textColourId,        Pal::text);
        setColour (juce::ComboBox::arrowColourId,       Pal::dim);
        setColour (juce::ComboBox::outlineColourId,     Pal::border);
        setColour (juce::PopupMenu::backgroundColourId,             juce::Colour (0xff2b2b2f));
        setColour (juce::PopupMenu::textColourId,                   Pal::text);
        setColour (juce::PopupMenu::highlightedBackgroundColourId,  juce::Colour (0xff5a5a64));
        setColour (juce::PopupMenu::highlightedTextColourId,        Pal::text);
        setColour (juce::PopupMenu::headerTextColourId,             Pal::text);
        setColour (juce::Slider::backgroundColourId, juce::Colour (0xff46464c));
        setColour (juce::Slider::trackColourId,      Pal::accent);
        setColour (juce::Slider::thumbColourId,      Pal::text);
        setColour (juce::Slider::textBoxTextColourId, Pal::text);
        setColour (juce::Slider::textBoxBackgroundColourId, juce::Colour (0xff1e1e20));
        setColour (juce::TabbedButtonBar::tabTextColourId,  Pal::text);
        setColour (juce::TabbedButtonBar::frontOutlineColourId, Pal::accent);
        setColour (juce::TabbedButtonBar::tabOutlineColourId,   Pal::border);
        setColour (juce::TabbedComponent::outlineColourId, Pal::border);
        setColour (juce::TextEditor::backgroundColourId, juce::Colour (0xff1e1e20));
        setColour (juce::TextEditor::textColourId,       Pal::text);
        setColour (juce::TextEditor::outlineColourId,    Pal::border);
        setColour (juce::TextEditor::focusedOutlineColourId, Pal::accentBlue);
        setColour (juce::TextEditor::highlightColourId,  juce::Colour (0xff4a6a8f));
        setColour (juce::ScrollBar::thumbColourId,   juce::Colour (0xff5a5a64));
        setColour (juce::ScrollBar::trackColourId,   juce::Colour (0xff2a2a2f));
        setColour (juce::AlertWindow::backgroundColourId, Pal::panel);
        setColour (juce::AlertWindow::textColourId, Pal::text);
        setColour (juce::AlertWindow::outlineColourId, Pal::border);
        setColour (juce::TooltipWindow::backgroundColourId, juce::Colour (0xff1a1a1c));
        setColour (juce::TooltipWindow::textColourId, Pal::text);
    }
};

// ============================================================
// Vumètre (lecture du niveau du moteur)
// ============================================================
class LevelMeter : public juce::Component, private juce::Timer
{
public:
    explicit LevelMeter (AlphaAudioEngine& e) : engine (e)
    {
        startTimerHz (30);
        setTooltip ("Niveau master");
    }

    void paint (juce::Graphics& g) override
    {
        auto r = getLocalBounds();
        g.setColour (juce::Colour (0xff1a1a1c));
        g.fillRoundedRectangle (r.toFloat(), 3.0f);
        const float lvl = juce::jlimit (0.0f, 1.0f, engine.getLevel() * 1.4f);
        shown = juce::jmax (lvl, shown * 0.86f);
        auto bar = r.reduced (2);
        if (shown > 0.001f)
        {
            g.setColour (shown > 0.95f ? Pal::rec : Pal::accent);
            g.fillRoundedRectangle (bar.removeFromLeft (bar.getWidth() * shown).toFloat(), 2.0f);
        }
        g.setColour (Pal::border);
        g.drawRect (r.toFloat(), 1.0f);
    }

private:
    void timerCallback() override { repaint(); }
    AlphaAudioEngine& engine;
    float shown = 0.0f;
};

// ============================================================
// Barre de transport (Cubase-like, F2)
// ============================================================
class TransportBar : public juce::Component, private juce::Timer
{
public:
    TransportBar (AlphaAudioEngine& e, AlphaDeviceController& d) : engine (e), devices (d)
    {
        playBtn.setClickingTogglesState (true);
        stopBtn.setClickingTogglesState (true);
        recBtn.setClickingTogglesState (true);
        clicBtn.setClickingTogglesState (true);
        playBtn.setTooltip ("Lecture / Pause (Espace)");
        stopBtn.setTooltip ("Stop");
        recBtn.setTooltip ("Enregistrement (Num *)");
        clicBtn.setTooltip ("Métronome / Clic (C)");
        setLBtn.setTooltip ("Placer le localisateur gauche sur le curseur (Maj+L)");
        setRBtn.setTooltip ("Placer le localisateur droit sur le curseur (Maj+R)");

        addAndMakeVisible (playBtn); addAndMakeVisible (stopBtn); addAndMakeVisible (recBtn);
        addAndMakeVisible (clicBtn);
        addAndMakeVisible (clockBar); addAndMakeVisible (clockTime);
        addAndMakeVisible (bpmEditor); addAndMakeVisible (tsLabel);
        addAndMakeVisible (locLLabel); addAndMakeVisible (locRLabel);
        addAndMakeVisible (setLBtn); addAndMakeVisible (setRBtn);
        addAndMakeVisible (masterSlider); addAndMakeVisible (meter);

        playBtn.onClick = [this] { engine.togglePlay(); };
        stopBtn.onClick = [this] { engine.stop(); };
        recBtn.onClick  = [this] { engine.toggleRecord(); };
        clicBtn.onClick = [this] { engine.toggleMetronome(); };
        setLBtn.onClick = [this] { engine.setLocators (engine.getPosition(), engine.getLocatorR()); };
        setRBtn.onClick = [this] { engine.setLocators (engine.getLocatorL(), engine.getPosition()); };

        bpmEditor.setText ("120", false);
        bpmEditor.setInputFilter (new juce::TextEditor::LengthAndCharacterRestriction (3, "0123456789"), true);
        bpmEditor.onTextChange = [this]
        {
            const double b = bpmEditor.getText().getDoubleValue();
            if (b >= 20.0) engine.setTempo (b);
        };

        clockBar.setFont (juce::Font (juce::Font::getDefaultMonospacedFontName(), 17.0f, juce::Font::plain), juce::dontSendNotification);
        clockTime.setFont (juce::Font (juce::Font::getDefaultMonospacedFontName(), 12.0f, juce::Font::plain), juce::dontSendNotification);
        clockBar.setJustificationType (juce::Justification::centredLeft);
        clockTime.setJustificationType (juce::Justification::centredLeft);

        locLLabel.setJustificationType (juce::Justification::centredLeft);
        locRLabel.setJustificationType (juce::Justification::centredLeft);

        tsLabel.setText ("4/4", juce::dontSendNotification);
        tsLabel.setJustificationType (juce::Justification::centred);

        masterSlider.setSliderStyle (juce::Slider::LinearHorizontal);
        masterSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        masterSlider.setRange (0.0, 1.0, 0.01);
        masterSlider.setValue (engine.getMasterGain(), juce::dontSendNotification);
        masterSlider.setTooltip ("Volume master");
        masterSlider.onValueChange = [this] { engine.setMasterGain ((float) masterSlider.getValue()); };

        startTimerHz (30);
    }

    void timerCallback() override
    {
        const double sr  = juce::jmax (1.0, engine.getSampleRate());
        const double bpm = engine.getTempo();
        const int64_t pos = engine.getPosition();

        clockBar.setText (formatBars (pos, sr, bpm), juce::dontSendNotification);
        clockTime.setText (formatTime (pos, sr), juce::dontSendNotification);
        locLLabel.setText ("L " + formatBars (engine.getLocatorL(), sr, bpm), juce::dontSendNotification);
        locRLabel.setText ("R " + formatBars (engine.getLocatorR(), sr, bpm), juce::dontSendNotification);
        playBtn.setToggleState (engine.playing.load(), juce::dontSendNotification);
        stopBtn.setToggleState (! engine.playing.load(), juce::dontSendNotification);
        recBtn.setToggleState (engine.recording.load(), juce::dontSendNotification);
        clicBtn.setToggleState (engine.metronomeOn.load(), juce::dontSendNotification);
        if (engine.recording.load()) playBtn.setToggleState (true, juce::dontSendNotification);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::panelLight);
        g.fillAll();
        g.setColour (Pal::border);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (6, 5);
        auto place = [&] (juce::Component& c, int w) { c.setBounds (r.removeFromLeft (w)); r.removeFromLeft (6); };

        place (playBtn, 52);
        place (stopBtn, 52);
        place (recBtn, 52);
        place (clicBtn, 52);

        clockBar.setBounds  (r.removeFromLeft (110));
        clockTime.setBounds (r.removeFromLeft (110));
        r.removeFromLeft (6);
        place (setLBtn, 26);
        locLLabel.setBounds (r.removeFromLeft (86));
        place (setRBtn, 26);
        locRLabel.setBounds (r.removeFromLeft (86));
        r.removeFromLeft (6);
        bpmEditor.setBounds (r.removeFromLeft (54));
        r.removeFromLeft (4);
        tsLabel.setBounds (r.removeFromLeft (38));
        r.removeFromLeft (10);
        meter.setBounds (r.removeFromLeft (110));
        r.removeFromLeft (6);
        masterSlider.setBounds (r.removeFromLeft (120));
    }

private:
    AlphaAudioEngine& engine;
    AlphaDeviceController& devices;
    juce::TextButton playBtn { "▶ Play" }, stopBtn { "■ Stop" }, recBtn { "● Rec" }, clicBtn { "Clic" };
    juce::TextButton setLBtn { "L" }, setRBtn { "R" };
    juce::Label clockBar { "bars", "001.01.01" }, clockTime { "time", "00:00.000" };
    juce::Label locLLabel { "lL", "L 001.01.01" }, locRLabel { "lR", "R 009.01.01" };
    juce::Label tsLabel { "ts", "4/4" };
    juce::TextEditor bpmEditor { "bpm" };
    juce::Slider masterSlider;
    LevelMeter meter { engine };
};

// ============================================================
// Toolbar (outils 1..0, Snap, Quantize, Défilement)
// ============================================================
class MainToolbar : public juce::Component
{
public:
    MainToolbar (AlphaAudioEngine& e, SharedUIState& s) : engine (e), ui (s)
    {
        addAndMakeVisible (toolLabel);
        const char* names[10] = { "1 Sel", "2 Plage", "3 Split", "4 Colle", "5 Gomme",
                                  "6 Zoom", "7 Muet", "8 Dessin", "9 Lecture", "0 Batterie" };
        for (int i = 0; i < 10; ++i)
        {
            toolButtons[i] = std::make_unique<juce::TextButton> (juce::String ("tool") + juce::String (i));
            toolButtons[i]->setButtonText (names[i]);
            toolButtons[i]->setClickingTogglesState (true);
            toolButtons[i]->setRadioGroupId (777, juce::dontSendNotification);
            toolButtons[i]->setTooltip (toolTooltip (i + 1));
            toolButtons[i]->onClick = [this, i] { setTool (i + 1); };
            addAndMakeVisible (toolButtons[i].get());
        }
        setTool (1);

        snapBtn.setButtonText ("Snap");
        snapBtn.setClickingTogglesState (true);
        snapBtn.setTooltip ("Aimantation à la grille");
        snapBtn.onClick = [this] { ui.snap = snapBtn.getToggleState(); };
        snapBtn.setToggleState (ui.snap, juce::dontSendNotification);
        addAndMakeVisible (snapBtn);

        quantizeCombo.setTextWhenNothingSelected ("Quantize");
        quantizeCombo.addItem ("1/4", 1);
        quantizeCombo.addItem ("1/8", 2);
        quantizeCombo.addItem ("1/16", 3);
        quantizeCombo.addItem ("1/32", 4);
        quantizeCombo.setSelectedItemIndex (2, juce::dontSendNotification);
        quantizeCombo.setTooltip ("Valeur de quantification");
        addAndMakeVisible (quantizeCombo);

        scrollBtn.setButtonText ("Défilement");
        scrollBtn.setClickingTogglesState (true);
        scrollBtn.setTooltip ("Défilement automatique pendant la lecture");
        scrollBtn.onClick = [this] { ui.autoScroll = scrollBtn.getToggleState(); };
        scrollBtn.setToggleState (ui.autoScroll, juce::dontSendNotification);
        addAndMakeVisible (scrollBtn);
    }

    static juce::String toolTooltip (int n)
    {
        switch (n)
        {
            case 1:  return "Outil Sélection (1)";
            case 2:  return "Outil Plage (2)";
            case 3:  return "Outil Split (3)";
            case 4:  return "Outil Colle (4)";
            case 5:  return "Outil Gomme (5)";
            case 6:  return "Outil Zoom (6)";
            case 7:  return "Outil Muet (7)";
            case 8:  return "Outil Dessin (8)";
            case 9:  return "Outil Lecture (9)";
            case 10: return "Outil Batterie (0)";
        }
        return {};
    }

    void setTool (int t)
    {
        ui.currentTool = juce::jlimit (1, 10, t);
        toolLabel.setText ("Outil : " + juce::String (ui.currentTool), juce::dontSendNotification);
        for (int i = 0; i < 10; ++i)
            toolButtons[i]->setToggleState (ui.currentTool == i + 1, juce::dontSendNotification);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::header);
        g.fillAll();
        g.setColour (Pal::border);
        g.fillRect (0, getHeight() - 1, getWidth(), 1);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (6, 3);
        for (int i = 0; i < 10; ++i)
        {
            toolButtons[i]->setBounds (r.removeFromLeft (76));
            r.removeFromLeft (4);
        }
        r.removeFromLeft (10);
        snapBtn.setBounds (r.removeFromLeft (56));
        r.removeFromLeft (4);
        quantizeCombo.setBounds (r.removeFromLeft (80));
        r.removeFromLeft (10);
        scrollBtn.setBounds (r.removeFromLeft (92));
        r.removeFromLeft (10);
        toolLabel.setBounds (r);
    }

private:
    AlphaAudioEngine& engine;
    SharedUIState& ui;
    std::unique_ptr<juce::TextButton> toolButtons[10];
    juce::TextButton snapBtn, scrollBtn;
    juce::ComboBox quantizeCombo;
    juce::Label toolLabel { "tl", "Outil : 1" };
};

// ============================================================
// Inspector (zone gauche — Phase 1 : sélection + réglages master)
// ============================================================
class InspectorPanel : public juce::Component
{
public:
    InspectorPanel (ProjectModel& m, AlphaAudioEngine& e) : model (m), engine (e)
    {
        addAndMakeVisible (title);
        addAndMakeVisible (hint);
        addAndMakeVisible (masterLabel);
        addAndMakeVisible (masterSlider);
        masterSlider.setSliderStyle (juce::Slider::LinearHorizontal);
        masterSlider.setTextBoxStyle (juce::Slider::NoTextBox, false, 0, 0);
        masterSlider.setRange (0.0, 1.0, 0.01);
        masterSlider.setValue (e.getMasterGain(), juce::dontSendNotification);
        masterSlider.onValueChange = [this] { engine.setMasterGain ((float) masterSlider.getValue()); };
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::panel);
        g.fillAll();
        g.setColour (Pal::border);
        g.fillRect (getWidth() - 1, 0, 1, getHeight());
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (8, 6);
        title.setBounds (r.removeFromTop (20));
        hint.setBounds (r.removeFromTop (40));
        r.removeFromTop (12);
        masterLabel.setBounds (r.removeFromTop (18));
        masterSlider.setBounds (r.removeFromTop (22));
    }

    void refresh()
    {
        if (model.selected >= 0 && model.selected < model.tracks.size())
        {
            const auto& t = model.tracks.getReference (model.selected);
            title.setText ("Inspector — " + t.name, juce::dontSendNotification);
            hint.setText ("Sections Cubase (volume, sends, inserts, instruments, MIDI modifiers...) — Phase 2", juce::dontSendNotification);
        }
        else
        {
            title.setText ("Inspector", juce::dontSendNotification);
            hint.setText ("Sélectionne une piste dans la zone Projet", juce::dontSendNotification);
        }
    }

private:
    ProjectModel& model;
    AlphaAudioEngine& engine;
    juce::Label title { "t", "Inspector" }, hint { "h", "" };
    juce::Label masterLabel { "ml", "Volume master" };
    juce::Slider masterSlider;
};

// ============================================================
// Zone Projet : timeline réelle (règle + pistes + playhead)
// ============================================================
class PlayheadOverlay : public juce::Component, private juce::Timer
{
public:
    std::function<int()> playheadX;
    std::function<int()> locatorLX;
    std::function<int()> locatorRX;

    PlayheadOverlay()
    {
        setInterceptsMouseClicks (false, false);
        startTimerHz (30);
    }

    void paint (juce::Graphics& g) override
    {
        if (playheadX)
        {
            const int x = playheadX();
            g.setColour (Pal::playhead);
            g.fillRect (x, 0, 2, getHeight());
        }
        if (locatorLX && locatorRX)
        {
            const int xl = locatorLX(), xr = locatorRX();
            g.setColour (Pal::locator.withAlpha (0.25f));
            g.fillRect (xl, 0, juce::jmax (1, xr - xl), getHeight());
            g.setColour (Pal::locator);
            g.fillRect (xl, 0, 2, 14);
            g.fillRect (juce::jmax (0, xr - 2), 0, 2, 14);
        }
    }

private:
    void timerCallback() override { repaint(); }
};

class TrackRow : public juce::Component
{
public:
    TrackRow (ProjectModel& m, int index, int headerWidth)
        : model (m), row (index), headerW (headerWidth)
    {
        addAndMakeVisible (nameLabel);
        addAndMakeVisible (muteBtn); addAndMakeVisible (soloBtn); addAndMakeVisible (recBtn);
        muteBtn.setClickingTogglesState (true);
        soloBtn.setClickingTogglesState (true);
        recBtn.setClickingTogglesState (true);
        muteBtn.setTooltip ("Mute");
        soloBtn.setTooltip ("Solo");
        recBtn.setTooltip ("Armé pour enregistrement (Phase 2)");
        muteBtn.onClick = [this]
        {
            if (row < model.tracks.size())
                model.tracks.getReference (row).mute = muteBtn.getToggleState();
        };
        soloBtn.onClick = [this]
        {
            if (row < model.tracks.size())
                model.tracks.getReference (row).solo = soloBtn.getToggleState();
        };
        recBtn.onClick = [this]
        {
            if (row < model.tracks.size())
                model.tracks.getReference (row).rec = recBtn.getToggleState();
        };
        refresh();
    }

    void refresh()
    {
        if (row < model.tracks.size())
        {
            const auto& t = model.tracks.getReference (row);
            nameLabel.setText (t.name, juce::dontSendNotification);
            muteBtn.setToggleState (t.mute, juce::dontSendNotification);
            soloBtn.setToggleState (t.solo, juce::dontSendNotification);
            recBtn.setToggleState (t.rec, juce::dontSendNotification);
        }
    }

    void paint (juce::Graphics& g) override
    {
        auto header = getLocalBounds().removeFromLeft (headerW);
        g.setColour ((row % 2 == 0) ? Pal::panelLight : Pal::panel);
        g.fillRect (header);
        if (row < model.tracks.size())
        {
            g.setColour (model.tracks.getReference (row).colour);
            g.fillRect (header.removeFromLeft (4));
        }
        g.setColour (model.selected == row ? Pal::accent : Pal::border);
        g.fillRect (header.getX(), 0, header.getWidth(), 1);
        g.fillRect (header.getX(), getHeight() - 1, header.getWidth(), 1);
        if (model.selected == row)
        {
            g.setColour (Pal::accent.withAlpha (0.12f));
            g.fillRect (getLocalBounds());
        }
        g.setColour (Pal::border);
        g.fillRect (headerW, 0, 1, getHeight());
    }

    void resized() override
    {
        auto r = getLocalBounds().removeFromLeft (headerW).reduced (8, 4);
        recBtn.setBounds (r.removeFromRight (18));
        r.removeFromRight (3);
        soloBtn.setBounds (r.removeFromRight (18));
        r.removeFromRight (3);
        muteBtn.setBounds (r.removeFromRight (18));
        r.removeFromRight (4);
        nameLabel.setBounds (r);
    }

    void mouseDown (const juce::MouseEvent&) override;   // défini après ProjectCanvas

    ProjectModel& model;
    int row, headerW;
    juce::Label nameLabel { "n", "" };
    juce::TextButton muteBtn { "M" }, soloBtn { "S" }, recBtn { "R" };
};

class ProjectCanvas : public juce::Component
{
public:
    ProjectCanvas (ProjectModel& m, AlphaAudioEngine& e, SharedUIState& s)
        : model (m), engine (e), ui (s)
    {
        overlay = std::make_unique<PlayheadOverlay>();
        overlay->playheadX = [this] { return sampleToX (engine.getPosition()); };
        overlay->locatorLX = [this] { return sampleToX (engine.getLocatorL()); };
        overlay->locatorRX = [this] { return sampleToX (engine.getLocatorR()); };
        addAndMakeVisible (overlay.get());
        rebuild();
    }

    static constexpr int headerW = 170;
    static constexpr int rulerH  = 26;
    static constexpr int rowH    = 44;
    static constexpr int barsTotal = 128;
    static constexpr double pxPerBeat = 14.0;

    void rebuild()
    {
        removeAllChildren();
        rows.clear();
        for (int i = 0; i < model.tracks.size(); ++i)
        {
            auto r = std::make_unique<TrackRow> (model, i, headerW);
            addAndMakeVisible (r.get());
            rows.push_back (std::move (r));
        }
        addAndMakeVisible (overlay.get());
        const int height = rulerH + juce::jmax ((int) rows.size(), 8) * rowH;
        const int width  = headerW + (int) (barsTotal * 4 * pxPerBeat);
        setSize (width, height);
        resized();
        repaint();
    }

    void selectionChanged();   // défini après ProjectZone

    double samplesToPx() const
    {
        const double sr  = juce::jmax (1.0, engine.getSampleRate());
        const double bpm = engine.getTempo();
        return pxPerBeat / (sr * 60.0 / juce::jlimit (20.0, 300.0, bpm));
    }

    int sampleToX (int64_t s) const
    {
        return headerW + (int) ((double) s * samplesToPx());
    }

    int64_t xToSample (int x) const
    {
        return (int64_t) juce::jmax (0.0, (double) (x - headerW) / samplesToPx());
    }

    void mouseDown (const juce::MouseEvent& ev) override
    {
        if (ev.position.getY() < (float) rulerH)
            engine.setPosition (xToSample ((int) ev.position.getX()));
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::bg);
        g.fillAll();

        // Grille temps (lignes de mesures et de temps)
        const int height = getHeight();
        const int beatPx = (int) pxPerBeat;
        const int barPx  = beatPx * 4;
        const int beats  = barsTotal * 4;
        for (int b = 0; b <= beats; ++b)
        {
            const int x = headerW + b * beatPx;
            if (x > getWidth()) break;
            g.setColour ((b % 4 == 0) ? Pal::gridDark : Pal::gridLight);
            g.fillRect (x, rulerH, 1, height - rulerH);
        }

        // Séparations de pistes
        for (int i = 0; i <= (int) rows.size(); ++i)
        {
            g.setColour (Pal::border);
            g.fillRect (headerW, rulerH + i * rowH, getWidth() - headerW, 1);
        }

        // Règle
        auto ruler = getLocalBounds().removeFromTop (rulerH);
        g.setColour (Pal::rulerBg);
        g.fillRect (ruler);
        g.setFont (11.0f);
        for (int bar = 0; bar < barsTotal; ++bar)
        {
            const int x = headerW + bar * barPx;
            if (x > getWidth()) break;
            g.setColour (Pal::dim);
            g.drawText (juce::String (bar + 1), x + 3, 0, barPx - 6, rulerH, juce::Justification::centredLeft);
            g.setColour (Pal::gridDark);
            g.fillRect (x, 0, 1, rulerH);
        }
        g.setColour (Pal::border);
        g.fillRect (0, rulerH - 1, getWidth(), 1);
    }

    void resized() override
    {
        for (int i = 0; i < (int) rows.size(); ++i)
            rows[i]->setBounds (0, rulerH + i * rowH, getWidth(), rowH);
        overlay->setBounds (getLocalBounds());
    }

    ProjectModel& model;
    AlphaAudioEngine& engine;
    SharedUIState& ui;
    std::vector<std::unique_ptr<TrackRow>> rows;
    std::unique_ptr<PlayheadOverlay> overlay;
};

void TrackRow::mouseDown (const juce::MouseEvent&)
{
    model.selected = row;
    if (auto* cv = findParentComponentOfClass<ProjectCanvas>())
        cv->selectionChanged();
    repaint();
}

class ProjectZone : public juce::Component, private juce::Timer
{
public:
    ProjectZone (ProjectModel& m, AlphaAudioEngine& e, SharedUIState& s) : engine (e), uiState (s)
    {
        canvas = std::make_unique<ProjectCanvas> (m, e, s);
        viewport.setViewedComponent (canvas.get(), false);
        viewport.setScrollBarsShown (true, true);
        addAndMakeVisible (viewport);
        startTimerHz (30);
    }

    void timerCallback() override
    {
        if (engine.playing.load() && uiState.autoScroll)
        {
            const int px = canvas->sampleToX (engine.getPosition());
            const auto view = viewport.getViewArea();
            if (px < view.getX() + ProjectCanvas::headerW + 10
                || px > view.getRight() - 40)
            {
                const int targetX = juce::jmax (0, px - (int) (view.getWidth() * 0.3));
                viewport.setViewPosition (targetX, view.getY());
            }
        }
    }

    void rebuild() { canvas->rebuild(); }
    void inspectorRefresh();   // défini après AlphaMainContent

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::bg);
        g.fillAll();
    }

    void resized() override { viewport.setBounds (getLocalBounds()); }

    AlphaAudioEngine& engine;
    SharedUIState& uiState;
    juce::Viewport viewport;
    std::unique_ptr<ProjectCanvas> canvas;
};

void ProjectCanvas::selectionChanged()
{
    for (auto& r : rows) r->repaint();
    if (auto* zn = findParentComponentOfClass<ProjectZone>())
        zn->inspectorRefresh();
}

// Déclarations anticipées pour le contenu principal
class AlphaMainContent;

// ============================================================
// Zones inférieure (onglets) et droite (racks)
// ============================================================
class PlaceholderPage : public juce::Component
{
public:
    explicit PlaceholderPage (const juce::String& text)
    {
        addAndMakeVisible (label);
        label.setText (text, juce::dontSendNotification);
        label.setJustificationType (juce::Justification::centred);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::panel);
        g.fillAll();
    }

    void resized() override { label.setBounds (getLocalBounds().reduced (14)); }

private:
    juce::Label label { "lbl", "" };
};

class LowerZoneTabs : public juce::TabbedComponent
{
public:
    explicit LowerZoneTabs (AlphaAudioEngine& e)
        : TabbedComponent (juce::TabbedButtonBar::TabsAtTop), engine (e)
    {
        setTabBarDepth (26);
        addTab ("MixConsole (F3)", Pal::panel,
                new PlaceholderPage ("MixConsole — faders/vumètres réels Phase 3 (docs/00-PLAN-DE-TRAVAIL.md)"), true);
        addTab ("Éditeur", Pal::panel,
                new PlaceholderPage ("Key Editor / Sample Editor / Drum Editor — Phase 5 (double-clic sur une partie MIDI)"), true);
        addTab ("Chord Pads", Pal::panel,
                new PlaceholderPage ("Chord Pads (Ctrl+Shift+C) — Phase 5 : jouer des accords au clavier"), true);
        addTab ("Sampler", Pal::panel,
                new PlaceholderPage ("Piste d'échantillonneur — Phase 5 : import WAV, lecture chromatique"), true);
        addTab ("MIDI Remote", Pal::panel,
                new PlaceholderPage ("MIDI Remote — Phase 7 : Mapping Assistant, surfaces de contrôle"), true);
    }

private:
    AlphaAudioEngine& engine;
};

class RightZoneTabs : public juce::TabbedComponent
{
public:
    RightZoneTabs()
        : TabbedComponent (juce::TabbedButtonBar::TabsAtTop)
    {
        setTabBarDepth (24);
        addTab ("VSTi", Pal::panel,
                new PlaceholderPage ("Rack VSTi (F11) — Phase 5/6"), true);
        addTab ("Media", Pal::panel,
                new PlaceholderPage ("Media Rack — Phase 7 (MediaBay F5)"), true);
        addTab ("Ctrl Room", Pal::panel,
                new PlaceholderPage ("Control Room — Phase 7 (Pro)"), true);
    }
};

// ============================================================
// Barre d'état
// ============================================================
class StatusBar : public juce::Component, private juce::Timer
{
public:
    StatusBar (AlphaDeviceController& d) : devices (d)
    {
        addAndMakeVisible (info);
        addAndMakeVisible (cpu);
        info.setJustificationType (juce::Justification::centredLeft);
        cpu.setJustificationType (juce::Justification::centredRight);
        info.setFont (12.0f, juce::dontSendNotification);
        cpu.setFont (12.0f, juce::dontSendNotification);
        info.setText ("ALPHA-Studio-LT v0.1.0", juce::dontSendNotification);
        startTimer (500);
    }

    void timerCallback() override
    {
        cpu.setText (juce::String::formatted ("CPU audio : %.0f%%", devices.getCpuUsage() * 100.0),
                     juce::dontSendNotification);
    }

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::header);
        g.fillAll();
        g.setColour (Pal::border);
        g.fillRect (0, 0, getWidth(), 1);
    }

    void resized() override
    {
        auto r = getLocalBounds().reduced (8, 3);
        cpu.setBounds (r.removeFromRight (170));
        info.setBounds (r);
    }

    AlphaDeviceController& devices;
    juce::Label info { "i", "" };
    juce::Label cpu { "c", "" };
};

// ============================================================
// Contenu principal : layout Cubase complet + raccourcis clavier
// ============================================================
class AlphaMainContent : public juce::Component
{
public:
    explicit AlphaMainContent (AppContext& c);

    void paint (juce::Graphics& g) override
    {
        g.setColour (Pal::panel);
        g.fillAll();
    }

    // Corps définis après AppContext (type complet requis pour ctx.*)
    void resized() override;
    void refreshZones();
    void toggleTransport();
    void showLowerTab (int index);
    void showRightTab (int index);
    void inspectorRefresh();
    void addTrack (const juce::String& type);
    bool keyPressed (const juce::KeyPress& k) override;

    void openAudioSettings();
    void openMediaBay();
    void openPerformance();

    AppContext& ctx;
    juce::TooltipWindow tooltipWindow;
    MainToolbar toolbar;
    InspectorPanel inspector;
    RightZoneTabs right;
    ProjectZone projectZone;
    LowerZoneTabs lower;
    TransportBar transport;
    StatusBar status;
};

void ProjectZone::inspectorRefresh()
{
    if (auto* zn = findParentComponentOfClass<AlphaMainContent>())
        zn->inspectorRefresh();
}

// ============================================================
// Contexte global d'application
// ============================================================
struct AppContext
{
    AlphaAudioEngine engine;
    AlphaDeviceController devices;
    ProjectModel model;
    SharedUIState ui;
    juce::Label* statusLabel = nullptr;

    void setStatus (const juce::String& s)
    {
        if (statusLabel != nullptr)
            statusLabel->setText (s, juce::dontSendNotification);
    }
};

// ============================================================
// Contenu principal — implémentations (AppContext complet)
// ============================================================
void AlphaMainContent::resized()
{
    auto r = getLocalBounds();
    toolbar.setBounds (r.removeFromTop (30));

    if (ctx.ui.transportBar)
    {
        transport.setVisible (true);
        transport.setBounds (r.removeFromBottom (58));
    }
    else transport.setVisible (false);
    status.setBounds (r.removeFromBottom (22));

    if (ctx.ui.lowerZone)
    {
        lower.setVisible (true);
        lower.setBounds (r.removeFromBottom (220));
    }
    else lower.setVisible (false);

    if (ctx.ui.leftZone)
    {
        inspector.setVisible (true);
        inspector.setBounds (r.removeFromLeft (230));
    }
    else inspector.setVisible (false);

    if (ctx.ui.rightZone)
    {
        right.setVisible (true);
        right.setBounds (r.removeFromRight (250));
    }
    else right.setVisible (false);

    projectZone.setVisible (true);
    projectZone.setBounds (r);
}

void AlphaMainContent::refreshZones() { resized(); }
void AlphaMainContent::toggleTransport() { ctx.ui.transportBar = ! ctx.ui.transportBar; resized(); }

void AlphaMainContent::showLowerTab (int index)
{
    ctx.ui.lowerZone = true;
    lower.setCurrentTabIndex (index, true);
    resized();
}

void AlphaMainContent::showRightTab (int index)
{
    ctx.ui.rightZone = true;
    right.setCurrentTabIndex (index, true);
    resized();
}

void AlphaMainContent::inspectorRefresh() { inspector.refresh(); }

void AlphaMainContent::addTrack (const juce::String& type)
{
    ctx.model.addTrack (type);
    projectZone.rebuild();
    inspectorRefresh();
}

// --- Raccourcis clavier (docs/08-RACCOURCIS.md, Phase 1) ---
bool AlphaMainContent::keyPressed (const juce::KeyPress& k)
{
    const auto& mods = k.getModifiers();
    const juce::String chr = juce::String::charToString (k.getTextCharacter()).toLowerCase();

    if (k.isKeyCode (juce::KeyPress::spaceKey) && ! mods.isAnyModifierKeyDown())
    { ctx.engine.togglePlay(); return true; }

    if (k.getTextCharacter() == '*') { ctx.engine.toggleRecord(); return true; }

    if (chr == "c" && ! mods.isAnyModifierKeyDown())
    { ctx.engine.toggleMetronome(); return true; }

    if (! mods.isAnyModifierKeyDown() && chr.length() == 1)
    {
        const int c = chr[0];
        if (c >= '1' && c <= '9') { toolbar.setTool (c - '0'); return true; }
        if (c == '0')             { toolbar.setTool (10);      return true; }
    }

    if (mods.isShiftDown() && chr == "l")
    { ctx.engine.setLocators (ctx.engine.getPosition(), ctx.engine.getLocatorR()); return true; }
    if (mods.isShiftDown() && chr == "r")
    { ctx.engine.setLocators (ctx.engine.getLocatorL(), ctx.engine.getPosition()); return true; }

    if ((mods.isCtrlDown() || mods.isCommandDown()) && chr == "s")
    { ctx.setStatus ("Enregistrer (Ctrl+S) — Phase 2 : sauvegarde du projet .alpha"); return true; }

    if (k.isKeyCode (juce::KeyPress::F2Key)) { toggleTransport(); return true; }
    if (k.isKeyCode (juce::KeyPress::F3Key)) { showLowerTab (0); return true; }
    if (k.isKeyCode (juce::KeyPress::F4Key)) { openAudioSettings(); return true; }
    if (k.isKeyCode (juce::KeyPress::F5Key)) { openMediaBay(); return true; }
    if (k.isKeyCode (juce::KeyPress::F9Key)) { toolbar.setTool (ctx.ui.currentTool < 10 ? ctx.ui.currentTool + 1 : 1); return true; }
    if (k.isKeyCode (juce::KeyPress::F10Key)) { toolbar.setTool (ctx.ui.currentTool > 1 ? ctx.ui.currentTool - 1 : 10); return true; }
    if (k.isKeyCode (juce::KeyPress::F11Key)) { ctx.ui.rightZone = true; showRightTab (0); return true; }
    if (k.isKeyCode (juce::KeyPress::F12Key)) { openPerformance(); return true; }

    return false;
}

// --- Implémentation des dialogues (nécessite AppContext complet) ---
void AlphaMainContent::openAudioSettings()
{
    juce::DialogWindow::LaunchOptions o;
    o.dialogTitle = "Configuration des périphériques (ASIO > DirectSound)";
    o.dialogBackgroundColour = Pal::panel;
    o.content.setOwned (new juce::AudioDeviceSelectorComponent (
        ctx.devices.deviceManager, 0, 2, 0, 2, false, true, false, false));
    o.content->setSize (620, 520);
    o.componentToCentreAround = getTopLevelComponent();
    o.useNativeTitleBar = true;
    o.launchAsync();
    ctx.devices.refreshInfo();
}

void AlphaMainContent::openMediaBay()
{
    juce::DialogWindow::LaunchOptions o;
    o.dialogTitle = "MediaBay (F5) — Phase 7";
    o.dialogBackgroundColour = Pal::panel;
    o.content.setOwned (new PlaceholderPage (
        "MediaBay : navigation de médias, filtres, preview.\nPhase 7 du plan (docs/00-PLAN-DE-TRAVAIL.md)."));
    o.content->setSize (480, 220);
    o.componentToCentreAround = getTopLevelComponent();
    o.launchAsync();
}

void AlphaMainContent::openPerformance()
{
    juce::DialogWindow::LaunchOptions o;
    o.dialogTitle = "Performances VST (F12)";
    o.dialogBackgroundColour = Pal::panel;
    o.content.setOwned (new PlaceholderPage (
        "Jauges temps réel dans la barre d'état (CPU audio).\n"
        "Audio Performance Monitor complet (Real Time, ASIO-Guard, Peak, Disk) — Phase 7."));
    o.content->setSize (460, 160);
    o.componentToCentreAround = getTopLevelComponent();
    o.launchAsync();
}

AlphaMainContent::AlphaMainContent (AppContext& c)
    : ctx (c),
      toolbar (ctx.engine, ctx.ui),
      inspector (ctx.model, ctx.engine),
      projectZone (ctx.model, ctx.engine, ctx.ui),
      lower (ctx.engine),
      transport (ctx.engine, ctx.devices),
      status (ctx.devices)
{
    addAndMakeVisible (toolbar);
    addAndMakeVisible (inspector);
    addAndMakeVisible (right);
    addAndMakeVisible (projectZone);
    addAndMakeVisible (lower);
    addAndMakeVisible (transport);
    addAndMakeVisible (status);
    ctx.model.addDefaultTracks();
    projectZone.rebuild();
    inspectorRefresh();
    ctx.ui.currentTool = 1;
    ctx.statusLabel = &status.info;
    setWantsKeyboardFocus (true);
}

// ============================================================
// Fenêtre principale + 10 menus (docs/02-MENUS.md)
// ============================================================
class MainWindow : public juce::DocumentWindow, public juce::MenuBarModel
{
public:
    MainWindow (AppContext& c)
        : DocumentWindow ("ALPHA-Studio-LT", Pal::panel, DocumentWindow::allButtons),
          ctx (c)
    {
        setUsingNativeTitleBar (true);
        setMenuBar (this, 24);
        setResizeLimits (900, 620, 3840, 2160);
        content = std::make_unique<AlphaMainContent> (ctx);
        setContentOwned (content.get(), false);
        setResizable (true, false);
        centreWithSize (1400, 860);
        setVisible (true);

        juce::MessageManager::callAsync ([this] { if (content != nullptr) content->grabKeyboardFocus(); });
        ctx.setStatus ("Phase 1 : ASIO > DirectSound, transport réel, métronome, timeline — plan : docs/00-PLAN-DE-TRAVAIL.md");
    }

    void closeButtonPressed() override
    {
        juce::JUCEApplication::getInstance()->systemRequestedQuit();
    }

    // --- MenuBarModel ---
    juce::StringArray getMenuBarNames() override
    {
        return { "Fichier", "Édition", "Projet", "Audio", "MIDI", "Partition",
                 "Transport", "Périphériques", "Fenêtre", "Aide" };
    }

    juce::PopupMenu getMenuForIndex (int /*topLevelIndex*/, const juce::String& menuName) override
    {
        juce::PopupMenu m;

        if (menuName == "Fichier")
        {
            m.addItem (100, "Nouveau projet...");
            m.addItem (101, "Ouvrir...");
            m.addItem (102, "Projets récents");
            m.addSeparator();
            m.addItem (103, "Fermer");
            m.addItem (104, "Enregistrer (Ctrl+S)");
            m.addItem (105, "Enregistrer sous...");
            m.addItem (106, "Enregistrer une nouvelle version (Ctrl+Alt+S)");
            m.addItem (107, "Enregistrer le projet dans un dossier...");
            m.addItem (108, "Enregistrer comme modèle...");
            m.addItem (109, "Revenir à la version enregistrée");
            m.addSeparator();
            juce::PopupMenu imp;
            imp.addItem (110, "Fichiers audio...");
            imp.addItem (111, "Pistes d'un projet...");
            imp.addItem (112, "Fichier de piste de tempo...");
            imp.addItem (113, "Piste de repères...");
            m.addSubMenu ("Importer", imp);
            juce::PopupMenu exp;
            exp.addItem (114, "Mixdown audio...");
            exp.addItem (115, "Pistes sélectionnées...");
            exp.addItem (116, "Fichier MIDI...");
            m.addSubMenu ("Exporter", exp);
            m.addSeparator();
            m.addItem (117, "Configuration de la page...");
            m.addItem (118, "Imprimer...");
            m.addItem (119, "Quitter");
        }
        else if (menuName == "Édition")
        {
            m.addItem (200, "Annuler (Ctrl+Z)");
            m.addItem (201, "Rétablir");
            m.addItem (202, "Historique des annulations...");
            m.addSeparator();
            m.addItem (203, "Couper");
            m.addItem (204, "Copier");
            m.addItem (205, "Coller");
            m.addItem (206, "Coller à l'emplacement d'origine");
            m.addItem (207, "Supprimer");
            m.addSeparator();
            m.addItem (208, "Tout sélectionner");
            m.addItem (209, "Tout désélectionner");
            m.addItem (210, "Inverser la sélection");
            m.addItem (211, "Sélectionner en boucle");
            m.addSeparator();
            m.addItem (212, "Scinder au niveau du curseur");
            m.addItem (213, "Scinder la boucle");
            m.addItem (214, "Répéter...");
            m.addItem (215, "Dupliquer");
            m.addItem (216, "Remplir la boucle");
            m.addItem (217, "Effacer le temps");
            m.addItem (218, "Insérer du silence");
            m.addSeparator();
            m.addItem (219, "Muter");
            m.addItem (220, "Démuter");
            m.addSeparator();
            m.addItem (221, "Grouper");
            m.addItem (222, "Dissocier");
            m.addSeparator();
            juce::PopupMenu autoMenu;
            autoMenu.addItem (224, "Ouvrir le panneau");
            autoMenu.addItem (225, "Masquer toute");
            autoMenu.addItem (226, "Afficher l'utilisée");
            m.addSubMenu ("Automation", autoMenu);
            m.addItem (227, "Préférences...");
        }
        else if (menuName == "Projet")
        {
            juce::PopupMenu add;
            add.addItem (300, "Audio");
            add.addItem (301, "Piste d'instrument");
            add.addItem (302, "Piste d'échantillonneur");
            add.addItem (303, "MIDI");
            add.addItem (304, "Effet (FX)");
            add.addItem (305, "Groupe");
            add.addItem (306, "VCA");
            add.addItem (307, "Dossier");
            add.addItem (308, "Repère (Marker)");
            add.addItem (309, "Arrangeur");
            add.addItem (310, "Accords (Chord)");
            add.addItem (311, "Tempo");
            add.addItem (312, "Signature");
            add.addItem (313, "Règle");
            m.addSubMenu ("Ajouter une piste", add);
            m.addSeparator();
            m.addItem (314, "Supprimer les pistes sélectionnées");
            m.addItem (315, "Dupliquer les pistes sélectionnées");
            m.addSeparator();
            m.addItem (316, "Configuration du projet...");
            m.addItem (317, "Éditeur de tempo...");
            m.addItem (318, "Calculateur de tempo...");
            m.addItem (319, "Pool (Ctrl+P)");
            m.addItem (320, "Fenêtre Repère (Ctrl+M)");
            m.addItem (321, "Project Browser");
            m.addItem (322, "Sélectionner le modèle de projet...");
        }
        else if (menuName == "Audio")
        {
            m.addItem (400, "Gain...");
            m.addItem (401, "Fondu en entrée (Fade In)");
            m.addItem (402, "Fondu en sortie (Fade Out)");
            m.addItem (403, "Fondu croisé (Crossfade)");
            m.addItem (404, "Normaliser...");
            m.addItem (405, "Inverser la phase...");
            m.addItem (406, "Inverser le sens (Reverse)...");
            m.addItem (407, "Pitch Shift...");
            m.addItem (408, "Time Stretch...");
            m.addItem (409, "Silence...");
            m.addSeparator();
            m.addItem (410, "Direct Offline Processing...");
            m.addItem (411, "VariAudio...");
            m.addItem (412, "Éditeur d'échantillons...");
            m.addSeparator();
            m.addItem (413, "Calculer les Hitpoints");
            m.addItem (414, "Créer des tranches (Slices)");
            m.addItem (415, "Créer un groove quantize");
            m.addSeparator();
            juce::PopupMenu ara;
            ara.addItem (417, "Melodyne (ARA)...");
            ara.addItem (418, "SpectraLayers (ARA)...");
            m.addSubMenu ("Extensions (ARA)", ara);
            m.addItem (419, "Bounce audio...");
        }
        else if (menuName == "MIDI")
        {
            m.addItem (500, "Ouvrir Key Editor (Ctrl+E)");
            m.addItem (501, "Ouvrir Drum Editor");
            m.addItem (502, "Ouvrir List Editor");
            m.addItem (503, "Ouvrir Score Editor");
            m.addSeparator();
            juce::PopupMenu fonctions;
            fonctions.addItem (504, "Transposer...");
            fonctions.addItem (505, "Quantifier (Ctrl+Q)");
            fonctions.addItem (506, "Legato");
            fonctions.addItem (507, "Split by Pitch");
            fonctions.addItem (508, "Delete Doubles");
            fonctions.addItem (509, "Restrict Polyphony");
            fonctions.addItem (510, "Pedals...");
            fonctions.addItem (511, "Reverse");
            m.addSubMenu ("Fonctions MIDI", fonctions);
            m.addSeparator();
            m.addItem (512, "Logical Editor...");
            m.addItem (513, "MIDI Modifiers...");
            m.addItem (514, "Insert Effects...");
            m.addSeparator();
            m.addItem (515, "Reset");
            m.addItem (516, "Entrée MIDI");
            m.addItem (517, "Sortie MIDI");
        }
        else if (menuName == "Partition")
        {
            m.addItem (600, "Ouvrir Score Editor");
            m.addItem (601, "Ouvrir la Sélection");
            m.addSeparator();
            m.addItem (602, "Mode Page");
            m.addItem (603, "Mode Édition");
            m.addSeparator();
            m.addItem (604, "Paramètres de partition...");
            m.addItem (605, "Ouvrir Layout...");
            m.addItem (606, "Extraire les voix");
            m.addItem (607, "Importer MusicXML...");
            m.addItem (608, "Exporter MusicXML...");
            m.addItem (609, "Symboles...");
        }
        else if (menuName == "Transport")
        {
            m.addItem (700, "Panneau de transport (F2)");
            m.addSeparator();
            m.addItem (701, "Lecture (Espace)");
            m.addItem (702, "Enregistrement (Num *)");
            m.addItem (703, "Stop");
            m.addSeparator();
            m.addItem (705, "Aller au début");
            m.addItem (706, "Aller à la fin");
            m.addItem (707, "Placer le localisateur gauche sur le curseur (Maj+L)");
            m.addItem (708, "Placer le localisateur droit sur le curseur (Maj+R)");
            m.addSeparator();
            m.addItem (710, "Metronome / Clic (C)");
            m.addItem (711, "Configuration du métronome...");
            m.addItem (712, "Mode de défilement (auto-scroll)");
            m.addSeparator();
            m.addItem (713, "Activer la synchro externe");
            m.addItem (714, "Configuration de synchronisation du projet...");
        }
        else if (menuName == "Périphériques")
        {
            m.addItem (800, "MixConsole (F3)");
            m.addItem (801, "Connexions VST (F4)");
            m.addItem (802, "Control Room");
            m.addItem (803, "Panneau d'automation");
            m.addSeparator();
            m.addItem (804, "Configuration des périphériques...");
            m.addItem (805, "Performances VST (F12)");
            m.addItem (806, "Informations sur les plug-ins VST");
            m.addItem (807, "Rack d'effets VST");
            m.addSeparator();
            m.addItem (808, "MIDI Remote Manager...");
        }
        else if (menuName == "Fenêtre")
        {
            m.addItem (900, "Fenêtre Projet");
            m.addItem (901, "MixConsole (F3)");
            m.addItem (902, "Key Editor (Ctrl+E)");
            m.addItem (903, "Drum Editor");
            m.addItem (904, "List Editor");
            m.addItem (905, "Score Editor");
            m.addItem (906, "Sample Editor");
            m.addSeparator();
            m.addItem (907, "Pool (Ctrl+P)");
            m.addItem (908, "MediaBay (F5)");
            m.addItem (909, "Marqueurs (Ctrl+M)");
            m.addItem (910, "Historique");
            m.addItem (911, "VST Performance (F12)");
            m.addSeparator();
            m.addItem (912, "Ajouter un Workspace...");
            m.addSeparator();
            juce::PopupMenu zones;
            zones.addItem (914, "Zone gauche (on/off)");
            zones.addItem (915, "Zone inférieure (on/off)");
            zones.addItem (916, "Zone droite (on/off)");
            m.addSubMenu ("Zones", zones);
            m.addSeparator();
            m.addItem (917, "Nouvelle fenêtre Projet");
        }
        else if (menuName == "Aide")
        {
            m.addItem (1000, "Documentation");
            m.addItem (1001, "Raccourcis clavier");
            m.addSeparator();
            m.addItem (1002, "À propos d'ALPHA-Studio-LT");
            m.addItem (1003, "Vérifier les mises à jour");
        }

        return m;
    }

    void menuItemSelected (int id, int /*topLevelMenuIndex*/) override
    {
        auto& e = ctx.engine;

        switch (id)
        {
            case 119: juce::JUCEApplication::getInstance()->systemRequestedQuit(); return;
            case 700: content->toggleTransport(); return;
            case 701: e.togglePlay(); return;
            case 702: e.toggleRecord(); return;
            case 703: e.stop(); return;
            case 705: e.setPosition (0); return;
            case 706: e.setPosition (e.projectLengthSamples()); return;
            case 707: e.setLocators (e.getPosition(), e.getLocatorR()); return;
            case 708: e.setLocators (e.getLocatorL(), e.getPosition()); return;
            case 710: e.toggleMetronome(); return;
            case 712: ctx.ui.autoScroll = ! ctx.ui.autoScroll; ctx.setStatus ("Défilement auto : " + juce::String (ctx.ui.autoScroll ? "ON" : "OFF")); return;
            case 800: case 901: content->showLowerTab (0); return;
            case 902: content->showLowerTab (1); return;
            case 904: case 502: content->showLowerTab (1); return;
            case 908: content->openMediaBay(); return;
            case 804: content->openAudioSettings(); return;
            case 805: case 911: content->openPerformance(); return;
            case 914: ctx.ui.leftZone  = ! ctx.ui.leftZone;  content->refreshZones(); return;
            case 915: ctx.ui.lowerZone = ! ctx.ui.lowerZone; content->refreshZones(); return;
            case 916: ctx.ui.rightZone = ! ctx.ui.rightZone; content->refreshZones(); return;
            case 1000: ctx.setStatus ("Documentation : dossier docs/ (00-PLAN-DE-TRAVAIL.md, 02-MENUS.md, 08-RACCOURCIS.md...)"); return;
            case 1001: ctx.setStatus ("Raccourcis : Espace, C, Num *, 1..0, F2, F3, F4, F5, F9, F10, F11, F12, Maj+L/R (voir docs/08-RACCOURCIS.md)"); return;
            case 1002:
                juce::AlertWindow::showMessageBoxAsync (juce::MessageBoxIconType::NoIcon,
                    "À propos d'ALPHA-Studio-LT",
                    "ALPHA-Studio-LT v0.1.0 — DAW type Cubase (sans vidéo)\n"
                    "C++17 + JUCE 7 + CMake — Compilation sur GitHub Actions\n"
                    "Audio : ASIO prioritaire > DirectSound — 48 kHz, buffer 256, 2 in / 2 out\n"
                    "Phase 1 : fenêtre Cubase, 10 menus, transport réel, métronome, timeline",
                    "Fermer", this);
                return;
            case 1003: ctx.setStatus ("Vérification de mises à jour : à venir"); return;
            default: break;
        }

        if (id >= 300 && id <= 313)
        {
            static const char* trackTypes[] = { "Audio", "Instrument", "Échantillonneur", "MIDI",
                "FX", "Groupe", "VCA", "Dossier", "Repère", "Arrangeur", "Accords", "Tempo",
                "Signature", "Règle" };
            const juce::String type = trackTypes[id - 300];
            content->addTrack (type);
            ctx.setStatus ("Piste ajoutée : " + type);
            return;
        }

        ctx.setStatus ("Option à venir — voir docs/00-PLAN-DE-TRAVAIL.md (phases 2 et suivantes)");
    }

private:
    AppContext& ctx;
    std::unique_ptr<AlphaMainContent> content;
};

// ============================================================
// Application
// ============================================================
class AlphaApplication : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override    { return "ALPHA-Studio-LT"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }
    bool moreThanOneInstanceAllowed() override          { return false; }

    void initialise (const juce::String& commandLine) override
    {
        ignoreUnused (commandLine);
        lnf = std::make_unique<AlphaLookAndFeel>();
        juce::LookAndFeel::setDefaultLookAndFeel (lnf.get());

        ctx.devices.start (ctx.engine);
        if (ctx.devices.lastError.isNotEmpty())
            DBG ("Audio init: " + ctx.devices.lastError);

        mainWindow = std::make_unique<MainWindow> (ctx);
    }

    void shutdown() override
    {
        mainWindow.reset();
        juce::LookAndFeel::setDefaultLookAndFeel (nullptr);
        lnf.reset();
    }

    void systemRequestedQuit() override { quit(); }
    void anotherInstanceStarted (const juce::String&) override {}

private:
    std::unique_ptr<AlphaLookAndFeel> lnf;
    AppContext ctx;
    std::unique_ptr<MainWindow> mainWindow;
};

JUCE_IMPLEMENT_APPLICATION (AlphaApplication)
