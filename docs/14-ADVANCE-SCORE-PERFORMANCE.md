# Partition avancée, Performance, Logical Editor, Hitpoints, Batch Export, MIDI Remote — ALPHA-Studio-LT (sans vidéo)

Complète `11-MIDI-AVANCE.md` + `13-TEMPO-EXPORT.md`.

## 41. Éditeur de Partition : Options Avancées

### 41.1 Mise en Page et Formatage
| Option | Fonction |
|--------|----------|
| Score Settings — Maquette (Layout) | Pauses multiples (nombre de mesures vides regroupées) |
| Taille de la portée | Score Settings > Portée (Staff) > Options : **25% à 250%** taille normale |
| Transposition d'affichage | Par portée/piste (ex. clarinette Sib notée, hauteur réelle entendue) |

### 41.2 Polyphonie et Voix
| Option | Fonction |
|--------|----------|
| Voix polyphoniques | Jusqu'à **8 voix indépendantes** par portée (mélodie + accompagnement superposés) |
| Portées de piano | Double portée (clé Sol + clé Fa) pour une piste unique |
| Extract Voices | Créer une piste MIDI séparée par voix (édition/orchestration) |

## 42. VST Performance / Audio Performance Monitor (F12, renommé Cubase 14+)
| Jauge / Option | Fonction |
|----------------|----------|
| Real Time | Charge threads audio critiques temps réel — élevée = coupures |
| ASIO-Guard / Prefetch | Pré-traitement en avance (lisse les pics CPU) |
| Peak | Niveau de charge maximal atteint (pics soudains) |
| Disk Cache / Disque | Lecture/écriture disque + cache |
| Surveillance globale | Performance moteur VST : CPU + disque + mémoire |

## 43. Logical Editor : Presets et Avancée

### 43.1 Presets
- Champ **Preset** en haut → navigateur (recherche par nom ou liste)
- Exemples utiles : **"Add A Bass Note To Chords"**, randomisations — en un clic
- Sauvegarde de presets utilisateur réutilisables

### 43.2 Project Logical Editor (Pro)
- Même principe (Filtres + Actions) mais sur **éléments du projet** (pistes, parties, événements) plutôt que notes MIDI
- Utile pour nettoyage/réorganisation à grande échelle

## 44. Hitpoints, Slices et AudioWarp : Modes

### 44.1 Détection de Hitpoints
| Mode | Fonction |
|------|----------|
| **Transient Mode** | Hitpoints par seuil de niveau (**Threshold**) — courant pour matériel rythmique |
| **Grid Mode** | Hitpoints selon résolution de grille (**Grid Resolution**, barre Sampler Control) |

### 44.2 Slicing
- Divise l'audio aux hitpoints ; chaque slice = 1 son ou 1 temps
- **Change tempo/timing sans affecter hauteur ni qualité** (alternative au time-stretching)
- Audio découpé quantifiable en déplaçant les slices sur la grille

### 44.3 Modes de Warp
| Mode | Fonction |
|------|----------|
| **Musical Mode** | Cale auto sur tempo projet — ajustement minimal vitesse **12,5%** |
| **Free Warp** | Déplacement libre de marqueurs warp individuels (timing de positions précises) |

## 45. Batch Export : Stems et File d'Attente (Fichier > Exporter > Mixage audio)

### 45.1 Sélection des Canaux
| Option | Fonction |
|--------|----------|
| **Single** | Un seul canal (ex. bus master) |
| **Multiple** | Plusieurs canaux (pistes, groupes, FX) exportés individuellement |
| **Expand All** | Développe toutes les catégories de la liste |

### 45.2 File d'Attente d'Export (Export Queue)
- Plusieurs tâches avec réglages différents (format, plage temporelle, canaux)
- Ex. stems en WAV + mixdown MP3 en **une seule opération**

### 45.3 Export de Stems
- Stem = sous-mixage (batterie, basse, voix...)
- **Stratégie** : sélectionner **Groupes** + pistes critiques (conserve traitements de groupe : compression, EQ) plutôt que toutes pistes
- **Sends** : option inclure ou non effets de send (réverb/delay) — stem "brut" ou "avec ambiance"

## 46. MIDI Remote : Scripts et Surfaces

### 46.1 API MIDI Remote (JavaScript)
- Script = médiateur entre contrôleur matériel et logiciel :
  - **Visualiser** la surface (boutons, faders, potentiomètres) dans l'interface
  - **Lier** les éléments aux messages MIDI du contrôleur
  - **Assigner** ces éléments à des commandes/paramètres
- Pour utilisateurs maîtrisant JavaScript (intégration profonde et personnalisée)

### 46.2 Éditeur de Surface de Contrôle MIDI (non-programmeurs)
- Interface **graphique** : créer un script visuellement (glisser-déposer éléments + association messages MIDI), sans JavaScript

### 46.3 MIDI Remote Mapping Assistant
- Outil **le plus simple** : assigner contrôles → paramètres en quelques clics, sans scripts
