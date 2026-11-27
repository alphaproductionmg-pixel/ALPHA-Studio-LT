# ALPHA-Studio-LT

DAW desktop type Cubase 12/13/14/15 (sans vidéo) — **Windows en premier, Linux ensuite**.

**👉 Plan de travail : `docs/00-PLAN-DE-TRAVAIL.md`** — Étape 0 (premier build) en cours.

- Stack : **C++17 + JUCE 7** + CMake
- **Compilation 100% sur GitHub Actions** (pas en local) — voir `.github/workflows/build.yml`
- Audio Windows : **ASIO en priorité absolue**, fallback **DirectSound** (CI = DirectSound, ASIO en local avec SDK)
- Audio Linux (Phase 4) : JACK > PipeWire > ALSA
- Docs : `07` Fenêtre Projet, `08` Raccourcis, `09` Options, `10` Éditeurs/Transport, `11` MIDI avancé, `12` Automatisation/Connexions, `13` Tempo/Export, `14` Partition/Performance avancées, `15` Types de pistes, `16` Enregistrement/Mixage avancés, `17` Éditeurs/Sync/ARA/Loudness
- Menus : `docs/02-MENUS.md` (10 menus) — Effets : `docs/04-FX.md`
- Structure : `docs/05-STRUCTURE.md` — Build : `docs/06-BUILD.md`

## Structure (esprit Cubase)

```
.github/workflows/build.yml  # Build GitHub : Windows + Linux
Source/
  Main.cpp          # Entrée JUCE (Phase 1)
  App/  Audio/  Core/  Project/  Transport/
  UI/               # 50 modules Cubase (Toolbar, Inspector, Zones, Éditeurs, MIDI avancé, Automation, Tempo/Chord Tracks, Quantize, Offline, Export, VCA/Folder/Ruler, Comping, Side-Chain, Expression Maps, Project Browser, Key Commands, MultiPanner/Atmos, Sync/Timecode, ARA, Loudness...)
  Effects/          # 14 effets secondaires (VST3)
  Instruments/      # Synth, Sampler, DrumMachine + FactoryInstruments
  Plugins/          # Hébergement VST3
docs/  Tests/  Tools/
```

## Build : GitHub uniquement

**Push → build automatique.** Onglet **Actions** sur GitHub → artefacts `ALPHA-Studio-LT-Windows` / `ALPHA-Studio-LT-Linux` téléchargeables.

Voir `docs/06-BUILD.md` pour le détail.

## Roadmap

Voir `docs/01-ROADMAP.md` — 13 étapes, Windows d'abord.
