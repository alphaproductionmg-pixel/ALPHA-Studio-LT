# Éditeurs MIDI avancés, Sync/Timecode, Projets auto-contenus, ARA, Loudness — ALPHA-Studio-LT (sans vidéo)

Complète `10-EDITEURS-TRANSPORT.md` + `14-ADVANCE-SCORE-PERFORMANCE.md` + `16-ENREGISTREMENT-MIXAGE.md`.

## 69. Éditeurs MIDI Avancés : Key, Drum, List, Score

### 69.1 Key Editor (Piano Roll)
| Option | Fonction |
|--------|----------|
| Velocity | Barres verticales dans couloir dédié — dessiner/modifier/sélectionner individuellement ou par groupes |
| **Insert Velocity** | Champ toolbar : vélocité par défaut des nouvelles notes — **5 valeurs assignables à des raccourcis** (catégorie MIDI, Insert Velocity 1-5) |
| Quantize | Valeur réglée dans la barre d'outils — **seules les notes sélectionnées** sont quantifiées ; réglages avancés via Quantize Panel (voir `13` §37) |
| Groove Quantize | Clic droit sur partie MIDI → **Advanced Quantize > Part to Groove** (extraire le feeling et l'appliquer ailleurs) |
| Info Line | Éditer vélocités individuellement ou par groupes directement dans la ligne d'info |

### 69.2 Drum Editor
| Option | Fonction |
|--------|----------|
| Drum Map | Sélection de la mapping (correspondance notes MIDI ↔ sons) |
| Affichage losanges | Symboles batterie au lieu de rectangles — bascule possible vers affichage avec longueurs de notes |
| Vélocités prédéfinies | Raccourcis clavier pour créer des événements avec valeurs prédéfinies |

### 69.3 List Editor
| Option | Fonction |
|--------|----------|
| Barre de filtres | Masquer certains types d'événements (focus par catégorie) |
| Édition numérique | Saisie directe des valeurs (position, hauteur, vélocité...) |
| SysEx | Édition des messages SysEx |

### 69.4 Score Editor — environnement de notation professionnel
- Symboles, options d'affichage/édition + **paroles**, **tablatures de guitare**, **lead sheets**
- Layouts/Maquettes, Extract Voices, MusicXML — voir `16` §65

## 70. Expression Maps / Note Expression (Pro) — voir `16` §62
Compléments : sélection dans l'**Inspecteur** des pistes ; Note Expression = note + contrôleurs traités comme **une unité**.

## 71. Logical Editor / Project Logical Editor — voir `11` §22 + `14` §43
### 71.2 Exemples de Presets PLE (Pro)
| Preset | Fonction |
|--------|----------|
| **Toggle Inserts Bypass of Selected Tracks** | Bypass inserts des pistes sélectionnées (catégorie Mixing) |
| **Delete All Automation Data for Selected Audio, Instrument and MIDI Tracks inside Cycle** | Supprime l'automatisation dans le cycle pour les pistes sélectionnées |

### 71.3 Gestion des Presets
- Presets d'usine : dossier application `Presets\Logical Edit Project` — utilisateur : emplacement distinct
- Liste relue à chaque ouverture ; **raccourcis clavier assignables** aux presets personnalisés

## 72. MIDI Remote — voir `14` §46
### 72.1 Mapping Assistant (le plus simple, sans code)
- **Clic droit** sur n'importe quel paramètre → `MIDI Remote: Pick for Mapping` → lier au contrôle physique
- Assignations sur des **pages de mapping** (type **utilisateur** ou **usine**) ; portée **globale** pour l'usine

### 72.2 API JavaScript
- **Incompatibilité** : Mapping Assistant et API **ne sont pas compatibles** — un projet commencé avec l'un ne peut pas être poursuivi avec l'autre

## 73. Synchronisation (Sync) et Timecode
### 73.1 Sources de Timecode
| Source | Configuration |
|--------|---------------|
| **MTC** | Recevoir MTC externe : `Transport > Activate External Sync` + `Transport > Project Synchronization Setup` (page **Sources**) |
| **SMPTE LTC** | Envoyé dans une **entrée audio** de l'interface ; pilote ASIO configuré pour synchroniser son horloge sur le LTC entrant |

### 73.2 Génération de SMPTE
- **SMPTE Generator** comme effet d'insert sur une piste audio + bouton **Link to Transport** (timecode suit la position du transport)

### 73.3 Formats
- **30 fps non-drop SMPTE (N)** = standard NTSC — tourne en réalité à **29,97 fps**

## 74. Key Commands, Macros, Workspaces — voir `16` §66
Compléments :
- Presets raccourcis : `\Presets\KeyCommands\<Preset-Name>.xml`
- Macro : **Create Macro** → nommer → ajouter les commandes dans l'ordre (ex. hitpoints → découpage audio → quantification en un raccourci)
- Workspace : **commande clavier assignée** par workspace (déplacer/supprimer un Workspace modifie les assignations)

## 75. Gestion de Projet — voir `16` §64
### 75.3 Projets Auto-Contenus (Self-Contained Projects) — partage/transfert
| Fonction | Explication |
|----------|-------------|
| **Prepare Archive** | `Media > Prepare Archive` : vérifie que chaque clip est disponible et inclusible |
| **Minimize Audio Files** | Réduit la taille des fichiers audio (supprime les portions non utilisées) |
| Dossier de projet | Nouveau dossier avec fichier projet + toutes les données nécessaires |

### 75.4 Auto Save
- `Fichier > Préférences > Général` : copies de secours automatiques de tous les projets ouverts

## 76. Extensions et ARA (Audio Random Access)
Plug-ins **ARA** (Melodyne, SpectraLayers, Auto-Tune...) accèdent à l'**ensemble des données audio** d'un événement (au-delà du temps réel) pour une édition approfondie.
| Fonction | Explication |
|----------|-------------|
| Activation 1 événement | `Audio > Extensions > [Nom]` ou bouton **Extension** dans la ligne d'info de la fenêtre Projet |
| Activation multi-événements | Dans l'éditeur de l'extension : **Add Event** activé → sélectionner les événements → **désactiver Add Event** ensuite (éviter activations accidentelles) |
| Compatibilité | Cubase 12 ↔ Auto-Tune Pro X et ultérieurs ; Cubase 13/14 ↔ Auto-Tune Pro 11 et ultérieurs |

## 77. Mesure et Analyse : Loudness et SuperVision

### 77.1 Loudness Meter — LU / LUFS, recommandation **EBU R 128**
| Mesure | Explication |
|--------|-------------|
| **Momentary (M)** | Fenêtre courte (~400 ms) |
| **Short-Term (S)** | Fenêtre **3 secondes** |
| **Integrated (I)** | Moyenne sur tout le titre (Pro) |
| **LRA** | Loudness Range (variation dynamique globale) |

### 77.2 SuperVision (Pro)
- Plug-in d'analyse **multi-modules** : Loudness Curve, Spectrum Analyzer, vumètres avancés, peak, **goniomètre**, corrélateur
- Afficher/masquer/organiser les modules + sauvegarder comme **preset de layout**

## 78. Export/Import avancés — voir `13` §39 + `14` §45
Batch Export (Single/Multiple/Expand All, Job Queue, stems Groupes+sends) et formats d'échange (OMF Pro, AAF, MusicXML Pro, SMF) — déjà couverts.
