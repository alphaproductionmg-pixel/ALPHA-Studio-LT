# Enregistrement avancé, Mixage, Expression Maps, Gestion de projet, Partition, Macros, Atmos, Instruments — ALPHA-Studio-LT (sans vidéo)

Complète `12-AUTOMATION-CONNEXIONS.md` + `13-TEMPO-EXPORT.md` + `14-ADVANCE-SCORE-PERFORMANCE.md`.

## 59. Enregistrement Avancé : Cycle Record, Punch In/Out, Comping

### 59.1 Modes d'Enregistrement en Boucle (Cycle activé : **Num /**)
| Mode | Fonction |
|------|----------|
| **Keep History** | Chaque passage sur une nouvelle lane, rien d'effacé — idéal **Comping** |
| **Cycle History + Replace** | Nouvelles prises remplacent, historique conservé |
| **Replace** | Nouvelles prises écrasent définitivement |
| Changement de mode | Raccourci **Audio Record Mode** fait défiler les options |

### 59.2 Punch In / Punch Out (barre de transport)
| Option | Raccourci | Fonction |
|--------|-----------|----------|
| Activer Punch In | **I** | Départ enregistrement |
| Activer Punch Out | **O** | Arrêt enregistrement |
| Position Punch In | **Shift+I** | Panneau : saisir position ou verrouiller aux locateurs |
| Position Punch Out | **Shift+O** | Panneau : saisir position ou verrouiller aux locateurs |

### 59.3 Comping
- Assembler la prise finale depuis plusieurs enregistrements (lanes, mode **Keep History**)
- Outil **Comp** (menu contextuel de la piste) : découper et sélectionner les meilleures parties de chaque prise

## 60. VariAudio : compléments (Pro) — voir aussi `11` §25
| Option | Fonction |
|--------|----------|
| Quantize Pitch | Ramener la hauteur d'un segment vers la note la plus proche |
| Straighten Pitch | Aplatir la courbe de hauteur (son plus stable) |
| Smart Controls | Contrôles par défaut ou tous |
| Extraction MIDI | Menu **Functions** → générer MIDI depuis les segments de hauteur |
| Flatten Real-Time Processing | Rend définitifs les traitements temps réel (time-stretch) |
| MIDI Input | Modifier hauteur des segments via clavier MIDI / clavier écran |
| Accès | Section VariAudio de l'Inspector ou Sample Editor |

### 60.2 Direct Offline Processing — voir `13` §38.1 (chaîne VST hors temps réel, non destructif, CPU réduit)

## 61. Mixage Avancé : Side-Chain, Link Groups, Q-Link

### 61.1 Side-Chain
| Fonction | Explication |
|----------|-------------|
| Principe | Sur le plug-in (Compressor, Gate), activer **Side-Chain** + sélectionner la source déclencheuse |
| Utilité | Ducking (baisse basse quand kick), pompage nappe sur kick |
| Options Gate | Type de filtre, fréquence centrale, largeur |

### 61.2 Link Groups et VCA
| Option | Fonction |
|--------|----------|
| Paramètres liés par défaut | **Volume, Sends, Routing, Sélection** |
| Link Group + VCA | Seuls **Sends** et **Routing** activés par défaut |
| Personnalisation | Dialogue **Link Group Settings** (choix précis des paramètres) |

### 61.3 Q-Link (Lien Rapide, MixConsole)
- Bouton **Q-Link** dans la barre d'outils → sélection multi-canaux (Ctrl/Cmd) → un paramètre ajusté s'applique à tous
- Alternative : liaison provisoire en maintenant **Alt/Opt**

## 62. Expression Maps et Note Expression (Pro)

### 62.1 Expression Maps
| Option | Fonction |
|--------|----------|
| Création | Inspector piste > section **Expression** > **Expression Maps** |
| Sound Slots | Slot = articulation ↔ preset de l'instrument |
| Key Switches | Touches de commutation pour déclencher les articulations |
| Remote Control | Articulations pilotables via surface MIDI remote |
| Lane d'articulation | Lane dédiée dans le Key Editor (dessiner les changements par note) |

### 62.2 Note Expression
| Fonction | Explication |
|----------|-------------|
| Principe | Contrôleurs (pitch, pan...) liés **à la note**, pas à une position temporelle |
| Affichage | **Show Note Expression Data** dans la barre d'outils du Key Editor |
| Utilité | Instruments avec paramètres par note (microtonalité, formants...) |

## 63. Logical Editor : Presets — voir aussi `11` §22 + `14` §43
| Preset | Fonction |
|--------|----------|
| Add A Bass Note To Chords | Ajoute une note de basse aux accords |
| **Double Your Kick** | Duplique les notes de grosse caisse |
| **Beat Accenting** | Accentue des temps via vélocité |
| Transpose to Scale | Transpose vers la gamme la plus proche |
| Set Random Values Between | Valeur aléatoire dans une plage |
| Accès | Champ **Preset** en haut ou menu **Functions > Logical** |
| Project Logical Editor (Pro) | Éléments du projet (pistes/parties/événements) ; presets stockés dans le dossier de l'application, chargés à chaque ouverture |

## 64. Gestion de Projet : Project Browser et Versions

### 64.1 Project Browser (Fenêtre > Project Browser)
- Vue **arborescente** de tous les éléments (pistes, événements, parties)
- Édition des propriétés en interface **type tableur**

### 64.2 Versions de Projet
| Fonction | Raccourci | Explication |
|----------|-----------|-------------|
| Nouvelle version | **Ctrl/Cmd+Alt/Opt+S** | Sauvegarde avec numéro de version incrémenté |
| Revert | — | Revenir à la dernière sauvegarde |
| Backup Project | — | Copie complète (audio inclus) dans un autre dossier |
| Auto | Préférences > Général | Sauvegardes automatiques configurables |

## 65. Partition Avancée : Layouts, Extract Voices, MusicXML

### 65.1 Layouts de Partition
- **Scores > Open Layout** : liste des layouts (conduite, instrument...)
- Menu **Functions** : **export/import** d'un layout

### 65.2 Extract Voices
- Nouvelle piste MIDI depuis une voix spécifique d'une partition polyphonique

### 65.3 MusicXML (v1.1)
- Import : `Fichier > Importer > MusicXML` — Export : `Fichier > Exporter > MusicXML`
- Jusqu'à **2 voix par portée en export**, **4 en import**

## 66. Personnalisation : Macros, Key Commands, Workspaces

### 66.1 Macros
- Séquence de commandes exécutée en une action
- **Key Commands > Show Macros** pour créer/éditer
- Assignable à un raccourci (ex. "Sélectionner toutes les pistes > Geler > Exporter")

### 66.2 Key Commands (Édition > Raccourcis clavier)
- Sélectionner une commande + appuyer la combinaison
- Sauvegarde XML (`Key Commands.xml`), presets exportables/importables

### 66.3 Workspaces — compléments
| Type | Explication |
|------|-------------|
| **Global (G)** | Tous les projets |
| **Projet (P)** | Sauvegardé avec le projet |
| Création | `Workspaces > Add Workspace` ou **Ctrl+Pad 0** |
| Verrouillage | **Alt+Pad 0** verrouille la disposition |
| Accès | Menu Fenêtre > Workspaces |

## 67. Surround et Dolby Atmos (Pro)

### 67.1 VST MultiPanner
| Mode | Fonction |
|------|----------|
| **Bed Mode** | Panoramique 3D pour mixes basés sur les canaux (bed) |
| **Object Mode** | Mixes basés sur les objets (jusqu'à 118 objets) |
| Piste source objet | MultiPanner passe auto en mode objet, signal routé du bed vers le **renderer** |

### 67.2 Structure Dolby Atmos : Bed + Objects
| Élément | Fonction |
|---------|----------|
| **Bed** | Mixage basé sur les canaux (bus groupe surround, souvent **7.1.2**) |
| **Objects** | Jusqu'à **128 objets** (source audio individuelle + métadonnées de position) |
| **ADM Authoring** | Fenêtre dédiée : configurer/éditer structure objets et beds (routage via VST Connections F4) |

## 68. Instruments VST Inclus (références natives)
| Instrument | Type | Fonction |
|------------|------|----------|
| **Groove Agent SE** | Batterie/percussions | Kits, motifs, édition rythmique |
| **HALion Sonic SE** | Lecteur multi-timbral | Pianos, cordes, cuivres, synthés — 16 canaux |
| **Retrologue** | Synthé analogique virtuel | Oscillateurs, filtres multi-modes, modulations |
| **Padshop** | Synthé granulaire | Textures évolutives, paysages sonores |
| Presets | Preset Controls | Enveloppes, filtres, cutoff — sauvegarde/chargement |
