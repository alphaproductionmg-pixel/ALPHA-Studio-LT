# ALPHA-Studio-LT — Roadmap (Windows d'abord, Linux ensuite)

DAW type Cubase **sans vidéo**. 13 étapes.

## Phase 1 — Moteur Windows
1. **Scaffold JUCE + CMake** ✅ (ce commit) — fenêtre, menus, transport placeholder
2. **Audio Windows : ASIO > DirectSound** — `AudioDeviceManager`, sélection ASIO en priorité, fallback DirectSound. Voir `03-AUDIO.md`
3. **Transport réel** — Play/Stop/Record, BPM, métronome/clic, boucle, localisateurs, auto-scroll

## Phase 2 — Pistes Audio + MIDI
4. **Pistes Audio** — import WAV, enregistrement entrée, waveform, fades, mute/solo, comping basique
5. **Pistes MIDI / Instrument** — piano-roll, quantize, vélocité, automation
6. **Mixer** — volume, pan, bus, master, metering, console F3

## Phase 3 — Cubase-like
7. **Effets natifs** — les 14 effets secondaires (`04-FX.md`) : EQ illimité, reverb large, de-esser, de-noise, autotune, compresseur punch, limiter boost master, maximizer voix/beats, dualise mono→stéréo, chorus, flanger, saturation punch, boosts bass/mid/aigu, gate minimaliste
8. **Hébergement VST3** — charger/automatiser/bypasser, VST Connections (F4), performances (F12)
9. **Instruments natifs** — synthé simple, sampler, drum machine
10. **Arrangement** — timeline, drag & drop, markers, freeze, bounce/mixdown

## Phase 4 — Portage Linux
11. **Audio Linux** — ALSA / JACK / PipeWire, même moteur, chemins Linux
12. **VST3 Linux + packaging** — .deb / AppImage, installateur Windows .exe
13. **Optimisation** — latence, stabilité, tests

## Critères d'acceptation Phase 1
- [ ] L'app démarre sur Windows, menus complets visibles (`02-MENUS.md`)
- [ ] Si ASIO dispo → ASIO utilisé. Sinon → DirectSound. Jamais l'inverse.
- [ ] Transport Play/Stop fonctionnel avec métronome
- [ ] Build CMake propre en Release
