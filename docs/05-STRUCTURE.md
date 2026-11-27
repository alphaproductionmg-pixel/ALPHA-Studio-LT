# Structure organisée — ALPHA-Studio-LT (esprit Cubase)

```
ALPHA-Studio-LT/
├── CMakeLists.txt              # Build Windows (VS2022) + Linux
├── README.md
├── .gitignore
├── .github/workflows/build.yml # Compilation GitHub Actions (Windows + Linux)
├── docs/
│   ├── 00-PLAN-DE-TRAVAIL.md   # Plan de travail par phases avec critères de réussite
│   ├── 01-ROADMAP.md           # 13 étapes, Windows d'abord
│   ├── 02-MENUS.md             # Menus : Fichier, Édition, Projet, Audio, MIDI, Partition, Transport, Périphériques
│   ├── 03-AUDIO.md             # ASIO > DirectSound (Windows), JACK > ALSA (Linux)
│   ├── 04-FX.md                # 14 effets secondaires
│   ├── 05-STRUCTURE.md         # Ce fichier
│   ├── 06-BUILD.md             # Compilation GitHub Actions (Windows + Linux)
│   ├── 07-PROJECT-WINDOW.md    # Fenêtre Projet : Toolbar, Zones, Transport, Outils
│   ├── 08-RACCOURCIS.md        # Raccourcis clavier Cubase (sans vidéo)
│   ├── 09-OPTIONS-DETAILLEES.md # Options détaillées (Toolbar, Inspecteur, Zones, Racks, Menus, Key Editor, MixConsole, Pool, Historique)
│   ├── 10-EDITEURS-TRANSPORT.md # Transport, Fenêtre, Aide + Sample/Drum/List Editors, MediaBay, Markers, Arrangeur
│   ├── 11-MIDI-AVANCE.md        # MIDI avancé, Modifiers, Logical Editor, Score, Channel Strip, VariAudio, Nouveautés 14/15
│   ├── 12-AUTOMATION-CONNEXIONS.md # Automatisation, Connexions VST (F4), Effets MIDI, Préférences, Templates, AudioWarp
│   ├── 13-TEMPO-EXPORT.md       # Tempo/Signature/Chord Tracks, Context Editor, Quantize, Offline, Performance, Export, MIDI Remote
│   ├── 14-ADVANCE-SCORE-PERFORMANCE.md # Partition avancée, Audio Performance Monitor, Logical Editor presets, Hitpoints modes, Batch Export/Stems, MIDI Remote API
│   ├── 15-PISTES.md             # Types de pistes : VCA, Folder, Instrument Externe, Marqueur, Règle + récapitulatif des 15 types
│   ├── 16-ENREGISTREMENT-MIXAGE.md # Cycle Record/Comping, VariAudio compléments, Side-Chain/Link Groups/Q-Link, Expression Maps, Project Browser/Versions, Layouts, Macros, Atmos, Instruments inclus
│   └── 17-EDITEURS-SYNC-ARA.md  # Éditeurs MIDI détaillés (Insert Velocity, Part to Groove), Sync/Timecode MTC-SMPTE, Projets auto-contenus, ARA, Loudness EBU R128/SuperVision
├── Source/
│   ├── Main.cpp                # Point d'entrée JUCE (Phase 1)
│   ├── App/                    # Application (cycle de vie)
│   │   ├── AlphaApplication.h
│   │   └── AlphaApplication.cpp
│   ├── Audio/                  # Moteur audio temps-réel
│   │   ├── AudioEngine.h       # Graph audio, processBlock
│   │   ├── AudioEngine.cpp
│   │   ├── DeviceManager.h     # ASIO > DirectSound, sélection driver
│   │   └── DeviceManager.cpp
│   ├── Core/                   # Types et utilitaires communs
│   │   ├── Types.h             # TrackId, ClipId, BPM, etc.
│   │   └── Utils.h
│   ├── Project/                # Modèle de données (projet, pistes, clips)
│   │   ├── Project.h           # Sauvegarde / chargement .alpha
│   │   ├── Track.h             # Audio / MIDI / FX / Groupe / Tempo / Marker
│   │   └── Clip.h              # Clip audio / MIDI, fades, mute
│   ├── Transport/              # Lecture / enregistrement
│   │   └── Transport.h         # Play/Stop/Rec, boucle, métronome, localisateurs
│   ├── UI/                     # Interface — Fenêtre Projet Cubase (voir 07-PROJECT-WINDOW.md)
│   │   ├── MainWindow.h        # Fenêtre principale + MenuBar
│   │   ├── MenuBar.h           # 10 menus : Fichier, Édition, Projet, Audio, MIDI, Partition, Transport, Périphériques, Fenêtre, Aide
│   │   ├── Toolbar.h           # Toolbar : projet, outils, Solo/Mute/Rec, auto-scroll, transport
│   │   ├── Tools.h             # 10 outils (1..0, F9/F10) : Sélection, Plage, Diviser, Colle, Gomme, Zoom, Muet, Dessin, Lecture, Batterie
│   │   ├── ProjectZone.h       # Zone centrale : Track List + Event Display + Ruler
│   │   ├── Inspector.h         # Left Zone : réglages piste sélectionnée + Visibilité
│   │   ├── LowerZone.h         # Chord Pads / Editor / Sampler / MixConsole / MIDI Remote
│   │   ├── RightZone.h         # VSTi / Media Rack / Control Room / Meter
│   │   ├── TransportBar.h      # Barre de transport (bas)
│   │   ├── Timeline.h          # Arrangement, drag & drop, markers
│   │   ├── Mixer.h             # Console F3 : volume, pan, bus, master
│   │   ├── PianoRoll.h         # Key Editor (édition MIDI)
│   │   ├── ScoreEditor.h       # Éditeur de partition (Partition)
│   │   ├── SampleEditor.h      # Sample Editor + Audio Part Editor
│   │   ├── DrumEditor.h        # Drum Editor (batterie)
│   │   ├── ListEditor.h        # List Editor (liste MIDI + SysEx)
│   │   ├── MediaBay.h          # MediaBay (F5)
│   │   ├── Markers.h           # Marqueurs + Piste d'Arrangeur
│   │   ├── LogicalEditor.h     # Logical Editor (recherche/remplacement MIDI)
│   │   ├── MIDIModifiers.h     # MIDI Modifiers (temps réel)
│   │   ├── ChannelStrip.h      # Channel Strip (Gate/Comp/Saturation/Limit/EQ)
│   │   ├── VariAudio.h         # VariAudio (Pro)
│   │   ├── Modulators.h        # Nouveautés 14/15 (Modulators, Stem Separation, Pitch Shifter, UltraShaper)
│   │   ├── Automation.h        # Automatisation (Write Modes, Fill, Fonctions)
│   │   ├── VSTConnections.h    # VST Connections (F4)
│   │   ├── MIDIInsertEffects.h # Effets MIDI insert (11 effets)
│   │   ├── Preferences.h       # Préférences (8 catégories)
│   │   ├── Templates.h         # Modèles de projet (Hub)
│   │   ├── AudioWarp.h         # AudioWarp / élastique Pro
│   │   ├── TempoTrack.h        # Piste de Tempo + Time Warp
│   │   ├── SignatureTrack.h    # Piste de Signature
│   │   ├── ChordTrack.h        # Piste d'Accords (Chord Assistant, Live Transform)
│   │   ├── ContextEditor.h     # Éditeur de Contexte (multi-pistes)
│   │   ├── QuantizePanel.h     # Quantize Panel + Groove Quantize
│   │   ├── OfflineProcessing.h # Direct Offline Processing + Hitpoints
│   │   ├── VSTPerformance.h    # Performance + Plugin Manager + Export/Stems
│   │   ├── MIDIRemote.h        # MIDI Remote + OMF/AAF/MusicXML/SMF
│   │   ├── VcaTracks.h         # Piste VCA (Pro, Link Group)
│   │   ├── FolderTracks.h      # Piste de Dossier (organisation + Group Edit)
│   │   ├── RulerTracks.h       # Pistes de Règle indépendantes
│   │   ├── Comping.h           # Cycle Record modes + Punch In/Out + outil Comp
│   │   ├── SideChain.h         # Side-Chain + Link Groups + Q-Link
│   │   ├── ExpressionMaps.h    # Expression Maps (Pro)
│   │   ├── NoteExpression.h    # Note Expression (Pro)
│   │   ├── ProjectBrowser.h    # Project Browser + Versions
│   │   ├── KeyCommands.h       # Macros + Key Commands + Workspaces
│   │   ├── MultiPanner.h       # VST MultiPanner (Bed/Object, Atmos, ADM)
│   │   ├── SyncTimecode.h      # Sync MTC/SMPTE LTC + SMPTE Generator
│   │   ├── ARAExtensions.h     # Extensions ARA (Melodyne, SpectraLayers, Auto-Tune)
│   │   └── LoudnessMeter.h     # Loudness EBU R128 (M/S/I/LRA) + SuperVision
│   ├── Effects/                # 14 effets secondaires (VST3)
│   │   ├── Effects.h           # EQ illimité, reverb large, de-esser, de-noise, autotune, compresseur punch, limiter, maximizer, dualise, chorus, flanger, saturation, boosts, gate
│   │   └── Effects.cpp
│   ├── Instruments/            # Instruments natifs
│   │   ├── Synth.h             # Synthétiseur simple
│   │   ├── Sampler.h           # Sampler
│   │   ├── DrumMachine.h       # Drum machine / pads
│   │   └── FactoryInstruments.h # Références Cubase : Groove Agent SE, HALion Sonic SE, Retrologue, Padshop
│   └── Plugins/                # Hébergement VST3
│       └── VST3Host.h          # Charger / automatiser / bypasser plugins externes
├── Tests/
│   └── README.md               # Tests unitaires (Phase 5)
└── Tools/
    └── README.md               # Scripts utilitaires
```

## Règles d'organisation
- **App** ne connaît pas les détails audio ; **Audio** ne connaît pas l'UI.
- **Project** est le modèle : il ne dépend ni de l'UI ni de JUCE audio (sauf types de base).
- **UI** lit le modèle, **Audio** le joue. Jamais l'inverse.
- **Effects / Instruments** sont des `AudioProcessor` indépendants (VST3).
- **Plugins** = hôte VST3 (charger les plugins de l'utilisateur).

## Ordre de remplissage (Windows d'abord)
1. `Audio/DeviceManager` + `Transport` + `UI/Toolbar/TransportBar` (Phase 1)
2. `Project/Track/Clip` + `UI/ProjectZone/Timeline` (Phase 2)
3. `UI/Inspector/LowerZone/RightZone` + `UI/Mixer/PianoRoll` (Phase 2)
4. `Effects` + `Plugins/VST3Host` + `UI/ScoreEditor` (Phase 3)
5. `Instruments` (Phase 3)
6. Portage Linux : `Audio` uniquement (Phase 4)
