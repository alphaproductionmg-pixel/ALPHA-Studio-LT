# Fenêtre Projet — Le Cœur (type Cubase 12/13/14, sans vidéo)

La fenêtre Projet est l'espace de travail principal. Zones affichables/masquables. Raccourcis : `docs/08-RACCOURCIS.md`. Options détaillées : `docs/09-OPTIONS-DETAILLEES.md`.

## 1. Barre d'outils (Toolbar) — en haut
- **Commandes de projet** : Activer/Désactiver le projet, Historique (Annuler/Rétablir)
- **Outils** : flèche, crayon, gomme, ciseaux, plage, zoom, muet (voir § Outils)
- **Contrôles de piste** : Solo, Mute, Record
- **Défilement automatique (Auto-Scroll)** : **F** — suivre le curseur pendant la lecture
- **Commandes de transport** : Lecture, Stop, position curseur

## 2. Zone de Projet (Project Zone) — centrale, non masquable
- **Liste des Pistes (Track List)** : colonne gauche (audio, MIDI, instrument, etc.)
- **Affichage des Événements (Event Display)** : grille chronologique (clips audio/MIDI)
- **Règle (Ruler)** : temps, mesures, secondes

## 3. Zone Gauche (Left Zone) — Inspecteur
- **Onglet Piste** : volume, pan, inserts, envois (sends)
- **Onglet Éditeur** : réglages de l'éditeur ouvert en zone inférieure
- **Onglet Visibilité** : quelles pistes sont affichées dans la zone de projet

## 4. Zone Inférieure (Lower Zone) — édition/mixage rapide
- **Chord Pads** : **Ctrl/Cmd + Shift + C** — déclencher des accords
- **Éditeur (Editor)** : édition détaillée (MIDI, audio) — Key Editor / piano-roll
- **Sampler Control** : contrôler les instruments échantillonneurs
- **MixConsole** : **Alt + F3** — version réduite
- **MIDI Remote** : contrôleurs MIDI externes

## 5. Zone Droite (Right Zone) — racks
- **Rack VSTi** : **F11** — charger/gérer les instruments virtuels
- **Rack de Média (Media Rack)** : parcourir/importer fichiers (audio, MIDI, presets)
- **Rack Control Room** : mixages de retour séparés (audio uniquement)
- **Rack de Mesure (Meter)** : surveiller les niveaux

## 6. Barre de Transport (Transport Bar) — en bas
- Play/Stop : **Espace** — Record : **Num \*** — Métronome : **C**
- Punch In/Out : **I** / **O** — Boucle : **Num /** — Début : **Num ,** — Locateurs : **Num 1** / **Num 2**
- Tempo (BPM), position curseur, boucle, localisateurs

## Outils d'édition (Tools)
| Outil | Raccourci | Usage |
|-------|-----------|-------|
| Sélection (flèche) | **1** | Sélectionner / déplacer |
| Plage (Range) | **2** | Sélectionner une portion de temps |
| Diviser (Split, ciseaux) | **3** | Couper au clic |
| Colle (Glue) | **4** | Coller événements adjacents |
| Gomme (Erase) | **5** | Supprimer au clic |
| Zoom | **6** | Zoomer avant/arrière |
| Muet (Mute) | **7** | Rendre muet au clic |
| Dessin (Draw, crayon) | **8** | Créer événements (notes MIDI) |
| Lecture (Play) | **9** | Outil lecture |
| Baguette batterie | **0** | Édition batterie |
| Suivant / Précédent | **F10** / **F9** | Cycle entre outils |

## Fonctionnalités clés
- **Key Editor** (piano-roll) : double-clic ou **Ctrl/Cmd + E** / **Entrée** — hauteur, vélocité, longueur, pitch bend
- **MixConsole** : **F3** (principale) / **Alt + F3** (zone inférieure) — niveau, pan, sends, inserts, EQ
- **Historique des éditions** : **Édition > Historique** — retour à n'importe quel état (session uniquement)
- **Pool** : **Ctrl/Cmd + P** — gestionnaire médias audio (dossiers Audio/Corbeille, Show Info, Audition, Import, Search, Musical Mode, Minimize)

## Mapping code (Source/UI/)
- `Toolbar.h` → Toolbar
- `ProjectZone.h` → Track List + Event Display + Ruler
- `Inspector.h` → Left Zone (Piste / Éditeur / Visibilité)
- `LowerZone.h` → Chord Pads / Editor / Sampler / MixConsole / MIDI Remote
- `RightZone.h` → VSTi (F11) / Media / Control Room / Meter
- `TransportBar.h` → Transport Bar (Espace, Num*, C, I/O, Num/)
- `Tools.h` → 10 outils (1,2,3,4,5,6,7,8,9,0, F9/F10)
