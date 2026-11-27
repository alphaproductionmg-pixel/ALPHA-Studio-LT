# Plan de travail — ALPHA-Studio-LT

**Principe directeur : chaque phase se termine par un app lancable et testable (push → build GitHub vert → artefact Windows).**
On ne passe à la phase suivante que si la précédente est utilisable.

Estimation totale projet complet : **150 000 – 300 000 lignes C++** (Cubase réel = millions).
MVP utilisable : **~30 000 – 50 000 lignes** (Phases 1 → 6).

---

## ÉTAPE 0 — Premier build GitHub — ✅ TERMINÉE (run #46064526546, Windows + Linux verts, artefacts publiés)

| # | Tâche | Critère de réussite |
|---|-------|---------------------|
| 0.1 ✅ | Corriger `CMakeLists.txt` : `juce_add_gui_app` (commande JUCE 7), `target_link_libraries` (juce::juce_*), /utf-8 MSVC | CMake configure sans erreur |
| 0.2 ✅ | `Main.cpp` complet : **10 menus**, fenêtre Cubase (Toolbar 10 outils, Inspector, zones L/R/Lower, Transport, Timeline réelle), audio ASIO>DirectSound, transport à échantillons, métronome, vumètre, raccourcis (Espace, C, Num *, 1..0, F2-F12, Maj+L/R) | Menu conforme à `02-MENUS.md` |
| 0.3 ✅ | Commit + push → build Actions **vert** Windows + Linux | https://github.com/alphaproductionmg-pixel/ALPHA-Studio-LT/actions |
| 0.4 ✅ | Artefacts `ALPHA-Studio-LT-Windows` + `ALPHA-Studio-LT-Linux` téléchargeables (onglet Actions → run → Artifacts) | À tester par l'utilisateur |

---

## PHASE 1 — Fondations : fenêtre + audio + transport réels (~3-5 k lignes)

| # | Tâche | Détail |
|---|-------|--------|
| 1.1 | DeviceManager réel | ASIO prioritaire > DirectSound, 2 in / 2 out, 48 kHz, buffer 256, callback audio |
| 1.2 | Transport réel | Horloge à échantillons (pas un timer UI) : Play/Stop/Rec position en samples + BPM/temps |
| 1.3 | Métronome | Clic généré dans le callback (48 kHz), on/off + volume |
| 1.4 | Fenêtre Projet squelette | Toolbar (10 outils visuels), zones Left/Lower/Right vides mais dessinées, transport bar Cubase-like (F2) |
| 1.5 | Barre d'état + titre | Driver actif, position, tempo affichés |

**Critère phase : l'app lance un clic métronome audible à 120 BPM sur le device ASIO/DirectSound choisi automatiquement.**

---

## PHASE 2 — Enregistrement + arrangement (MVP cœur) (~15-25 k lignes)

| # | Tâche | Détail |
|---|-------|--------|
| 2.1 | Modèle projet | Track/Clip/Project réels, undo/redo (historique), sauvegarde `.alpha` (XML/binaire) |
| 2.2 | Timeline réelle | Règle (mm:ss + mesures), dessin pistes + clips, sélection/déplacement/duplication, drag & drop fichiers audio |
| 2.3 | Outils de base | 1 Sélection, 2 Plage, 3 Split (couper clip), 5 Gomme, 6 Zoom, 8 Dessin |
| 2.4 | Enregistrement audio | 2 entrées → clip WAV sur piste, punch in/out (I/O), cycle record |
| 2.5 | Pool simple | Liste fichiers, chemin absolu, création dossier projet |
| 2.6 | Snap + locators | Grille (1/1 → 1/32), boucle, Shift+L/R |
| 2.7 | Fondus | Fade in/out par clip, crossfade simple |

**Critère phase : enregistrer une voix 2 min, couper un silence, déplacer un clip, jouer le tout — sauvegarder et rouvrir le projet.**

---

## PHASE 3 — Mixage minimal + export (~8-12 k lignes)

| # | Tâche | Détail |
|---|-------|--------|
| 3.1 | MixConsole réelle (F3) | Fader, pan, mute, solo, vumètres temps réel, master stéréo |
| 3.2 | Routing | Piste → Master (2 out), gains corrects, clipping éviter |
| 3.3 | Automation volume/pan | Read/Write mode simple (courbe par piste) |
| 3.4 | Export mixdown | `Fichier > Exporter > Mixdown` : WAV 16/24 bits, MP3 si licence ok, normalize option |

**Critère phase : mixer 4 pistes (voix + beat), automatiser un volume, exporter un WAV final écoutable.**

---

## PHASE 4 — FX prioritaires voix/beats (usage principal) (~5-8 k lignes)

Les 5 premiers des 14 FX, dans l'ordre défini par `04-FX.md` :

| # | FX | Priorité usage |
|---|----|----------------|
| 4.1 | **Gate minimaliste** | Nettoyage voix |
| 4.2 | **EQ multifréquence illimité** (commence illimité : N bandes) | Correction voix/beats |
| 4.3 | **Compresseur punch** (attaque/release/compresseur, style voix/beats) | Dynamique voix |
| 4.4 | **De-esser** | Sibilances voix |
| 4.5 | **Maximizer** (normalise voix/beats) | Niveau final |

**Critère phase : chaîne voix complète Gate → EQ → Comp → De-esser → Maximizer audiblement efficace.**

---

## PHASE 5 — Key Editor MIDI + instruments natifs (~15-20 k lignes)

| # | Tâche | Détail |
|---|-------|--------|
| 5.1 | Key Editor (piano roll) réel | Dessiner/déplacer/redimensionner notes, vélocité couloir, quantize grille, Ctrl+E |
| 5.2 | MIDI in/out | Clavier MIDI → piste instrument, enregistrement MIDI, MIDI thru |
| 5.3 | Synth natif | Oscillateurs + filtre + envelope (style Retrologue simple) |
| 5.4 | Drum machine natif | 16 pads + patterns (style Groove Agent simple) pour les beats |
| 5.5 | Sampler natif | Chromatique (style piste Sampler), import WAV |

**Critère phase : faire un beat complet (drums + basse + accords) au clavier MIDI, quantifié, édité au piano roll.**

---

## PHASE 6 — Les 9 FX restants + hôte VST3 (~10-15 k lignes)

| # | FX / Tâche |
|---|-----------|
| 6.1 | Reverb large |
| 6.2 | De-noise |
| 6.3 | Autotune (mono pitch correction — le plus complexe, garder pour la fin comme prévu) |
| 6.4 | Limiter boost master |
| 6.5 | Saturation punch |
| 6.6 | Boosts bass/mid/aigu |
| 6.7 | Chorus |
| 6.8 | Flanger |
| 6.9 | Dualise mono→stéréo |
| 6.10 | Hôte VST3 : charger/bypasser/automatiser plugins tiers |

**Critère phase : les 14 FX complets + un VST3 externe charge dans une piste.**

---

## PHASE 7 — Confort Cubase (usage quotidien fluide) (~15-20 k lignes)

- Inspector réel (sections piste), zones Lower/Right câblées (Chord Pads, MixConsole inférieur, VSTi rack)
- Raccourcis clavier complets `08-RACCOURCIS.md` implémentés + Key Commands personnalisables
- 15 types de pistes (`15-PISTES.md`) : Group, FX, VCA, Folder, Marker, Tempo, Signature
- Marqueurs, piste d'arrangeur, automation avancée (Touch/Latch/Trim)
- MediaBay (F5) réel, presets export, stems batch

**Critère phase : workflow complet Cubase-like quotidien sans frustration bloquante.**

---

## PHASE 8 — Linux + packaging (2-4 k lignes)

- Portage audio Linux : **JACK > PipeWire > ALSA** (règle `03-AUDIO.md`)
- CI Linux vert (workflow existant)
- Installateur Windows (Inno Setup/NSIS) + AppImage/tar Linux

**Critère phase : la même app tourne sur les 2 OS depuis les artefacts GitHub.**

---

## PHASE 9 — Avancé (long terme, optionnel par usage)

VariAudio-like (pitch voix), Score Editor (notation), Logical Editor réel, ARA, Control Room, Dolby Atmos, Modulators/stem separation (nouveautés 14/15) — à prioriser selon l'usage réel.

---

## L'INTERFACE — plan UI détaillé (par phase)

**Approche technique** : 100% JUCE Components (pas de web), un thème sombre Cubase unique :
`Source/UI/LookAndFeel.h` (couleurs, faders, boutons, onglets) partagé par toutes les fenêtres.
Tous les modules `Source/UI/*.h` deviennent des composants réels dans l'ordre des phases.

**Layout cible (fenêtre Projet, conforme `docs/07-PROJECT-WINDOW.md`) :**

```
┌────────────────────────────────────────────────────────────────┐
│ MenuBar (10 menus)                                              │
├────────────────────────────────────────────────────────────────┤
│ Toolbar : outils 1..0, Snap, Solo/Mute, autoscroll, quantize    │
├──────────┬──────────────────────────────────────────┬──────────┤
│ LEFT     │ Règle (mesures/temps)                    │ RIGHT    │
│ Inspector│ ┌───────────┬──────────────────────────┐ │ VSTi (F11)│
│ (sections│ │ TrackList │  Zone Événements         │ │ Media     │
│  piste)  │ │ (noms,    │  clips audio/MIDI,       │ │ Ctrl Room │
│          │ │  M/S/R)   │  drag & drop, outils     │ │           │
│          │ └───────────┴──────────────────────────┘ │           │
├──────────┴──────────────────────────────────────────┴──────────┤
│ LOWER ZONE (onglets) : Éditeur (Key/Drum/Sample) | MixConsole   │
│   (Alt+F3) | Chord Pads (Ctrl+Shift+C) | Sampler | MIDI Remote  │
├────────────────────────────────────────────────────────────────┤
│ Transport Bar (F2) : play/stop/rec, locators, tempo, clic       │
├────────────────────────────────────────────────────────────────┤
│ Barre d'état : driver, position, CPU/disk                       │
└────────────────────────────────────────────────────────────────┘
```

| Phase | Ce qui devient VISIBLE et utilisable |
|-------|--------------------------------------|
| **Étape 0 + 1** | Fenêtre avec **vraie structure Cubase** : menu 10 menus, Toolbar avec les 10 outils sélectionnables (visuels), 4 zones dessinées (Left/Lower/Right avec onglets), Transport Cubase-like, thème sombre. Rien n'est fonctionnel mais **tout est là visuellement** |
| **2** | La zone centrale **s'anime** : règle réelle, pistes ajoutables (clic droit Ajouter piste), clips dessinés avec forme d'onde, drag & drop audio, les outils 1/2/3/5/6/8 fonctionnent, snap, locators, fondus visibles |
| **3** | **MixConsole** (F3 + Lower Zone) : faders/pan/mute/solo réels avec vumètres qui bougent, master ; fenêtre export |
| **4** | Slots d'inserts cliquables dans Inspector/MixConsole + **éditeurs FX** (curbes EQ, seuil gate, etc.) |
| **5** | **Key Editor** dans la Lower Zone (double-clic clip MIDI) : piano roll, notes, couloir vélocité ; Chord Pads ; pads de la drum machine |
| **6** | Rack VSTi (Right Zone F11) avec éditeur de plugin externe embarqué |
| **7** | Polish Cubase complet : Inspector 20 sections, couleurs de pistes, presets visuels, VCA, MediaBay F5, raccourcis 100% câblés |

**Règles UI permanentes** :
1. Un seul LookAndFeel sombre pour tout (cohérence Cubase).
2. Chaque phase laisse l'UI **jamais cassée** : un composant vide vaut mieux qu'un crash.
3. Toute fenêtre (MixConsole, éditeurs) ouvrable **en fenêtre séparée ET en zone** (comme Cubase).
4. Les raccourcis existent dès que le composant existe (F2/F3/F4/F5/F11...).


---

## Règles de travail permanentes

1. **Une phase = plusieurs pushes** — jamais de monolithe non compilable.
2. **Build vert obligatoire** avant de commencer une tâche nouvelle.
3. **Windows d'abord** — Linux seulement en Phase 8 (contrainte utilisateur).
4. **ASIO toujours en priorité** sur DirectSound (contrainte utilisateur).
5. **Pas de vidéo** (contrainte utilisateur).
6. Tests simples dans `Tests/` dès Phase 2 (modèle projet : undo, save/load).
7. Après chaque session : récap de ce qui est fait + prochaine étape.

## Avancement

- [x] Spécification complète (78 sections, docs 01-17)
- [x] Scaffold + CI GitHub
- [x] **Étape 0 : premier build vert Windows + Linux** ✅
- [x] Phase 1 : fenêtre Cubase, audio réel, transport réel, métronome, timeline jouable ✅
- [ ] Phase 2 — Enregistrement + arrangement (prochaine étape) ← ON EST ICI
- [ ] Phase 3 → 8
