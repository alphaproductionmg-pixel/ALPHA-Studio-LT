#pragma once
#include <juce_audio_processors/juce_audio_processors.h>

// ============================================================
// ALPHA-Studio-LT — 14 effets secondaires (Phase 3)
// Phase 1 : stubs compilables. DSP complet en Phase 3.
// ============================================================

namespace AlphaFX
{
    // Fabrique générique : chaque effet = AudioProcessor avec 1 in / 1 out stéréo
    class StubEffect : public juce::AudioProcessor
    {
    public:
        StubEffect(const juce::String& name) : AudioProcessor(juce::AudioProcessor::BusesProperties()
            .addBus("Input", juce::AudioProcessor::channelLayoutSet::stereo(), juce::AudioProcessor::channelLayoutSet::stereo())
            .addBus("Output", juce::AudioProcessor::channelLayoutSet::stereo(), juce::AudioProcessor::channelLayoutSet::stereo()))
        { setProcessorType(name); }
        const juce::String getName() const override { return getProcessorType(); }
        bool acceptsMidi() const override { return false; }
        bool producesMidi() const override { return false; }
        bool isMidiEffect() const override { return false; }
        double getTailLengthSeconds() const override { return 0.0; }
        int getNumPrograms() override { return 1; }
        int getCurrentProgram() override { return 0; }
        void setCurrentProgram(int) override {}
        const juce::String getProgramName(int) override { return {}; }
        void changeProgramName(int, const juce::String&) override {}
        void getStateInformation(juce::MemoryBlock&) override {}
        void setStateInformation(const void*, int) override {}
        void prepareToPlay(double, int) override {}
        void releaseResources() override {}
        bool isBusesLayoutSupported(const BusesLayout& layouts) const override
        { return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo(); }
        void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override {}
        juce::AudioProcessorEditor* createEditor() override { return nullptr; }
        bool hasEditor() const override { return false; }
    private:
        void setProcessorType(const juce::String& n) { typeName = n; }
        juce::String typeName;
    };

    inline std::unique_ptr<StubEffect> makeUnlimitedEQ()      { return std::make_unique<StubEffect>("EQ multifrequence illimite"); }
    inline std::unique_ptr<StubEffect> makeLargeReverb()      { return std::make_unique<StubEffect>("Reverbe large"); }
    inline std::unique_ptr<StubEffect> makeDeEsser()          { return std::make_unique<StubEffect>("De-esser"); }
    inline std::unique_ptr<StubEffect> makeDeNoise()          { return std::make_unique<StubEffect>("De-noise"); }
    inline std::unique_ptr<StubEffect> makeAutoTune()         { return std::make_unique<StubEffect>("Autotune"); }
    inline std::unique_ptr<StubEffect> makePunchCompressor()  { return std::make_unique<StubEffect>("Compresseur standard with punch"); }
    inline std::unique_ptr<StubEffect> makeMasterLimiter()    { return std::make_unique<StubEffect>("Limiter boost master"); }
    inline std::unique_ptr<StubEffect> makeMaximizer()        { return std::make_unique<StubEffect>("Maximiser normalise voix beats"); }
    inline std::unique_ptr<StubEffect> makeDualise()          { return std::make_unique<StubEffect>("Dualise mono vers stereo expander"); }
    inline std::unique_ptr<StubEffect> makeChorus()           { return std::make_unique<StubEffect>("Chorus"); }
    inline std::unique_ptr<StubEffect> makeFlanger()          { return std::make_unique<StubEffect>("Flanger"); }
    inline std::unique_ptr<StubEffect> makePunchSaturation()  { return std::make_unique<StubEffect>("Saturation punch"); }
    inline std::unique_ptr<StubEffect> makeFrequencyBoosts()  { return std::make_unique<StubEffect>("Boost frequence bass mid aigu"); }
    inline std::unique_ptr<StubEffect> makeMinimalGate()      { return std::make_unique<StubEffect>("Gate minimaliste"); }
}
