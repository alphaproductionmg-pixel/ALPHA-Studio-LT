# Tempo/Signature/Accords, Quantize, Offline, Performance, Export, Collaboration — ALPHA-Studio-LT (sans vidéo)

Complète `12-AUTOMATION-CONNEXIONS.md` — achève la couverture Cubase hors vidéo.

## 33. Piste de Tempo (Projet > Ajouter une piste > Tempo)
| Option | Fonction |
|--------|----------|
| Mode Fixe vs Track | Bouton **Tempo** barre transport bascule fixe/piste. En Track, tempo non modifiable depuis transport |
| Événements de Tempo | Points sur piste (ajouter/éditer/supprimer) + Éditeur de Piste Tempo (Projet > Éditeur de piste Tempo) |
| Courbe de Tempo | Transitions progressives (accélérations/ralentissements) |
| Smart Controls | Tilt Left/Right, Scale Vertically, Move Vertically (forme courbe) |
| Tempo Detection (Pro) | Analyse audio libre → piste de tempo générée (projet suit groove) |
| Time Warp Tool | Ajuste piste tempo sur matériel temporel (repères, narration) |

## 34. Piste de Signature (Projet > Ajouter une piste > Signature)
| Option | Fonction |
|--------|----------|
| Événements de Signature | Mesures 4/4, 3/4, 6/8 à positions précises |
| Lien Score Editor | Signatures toujours affichées dans partition (et inversement), quel que soit bouton Tempo |
| Limitation | Pas de signatures composites (3/4+2/4) depuis piste/éditeur tempo |
| Affichage | Mesures toujours en arrière-plan (repérage visuel) |

## 35. Piste d'Accords (Chord Track)
| Option | Fonction |
|--------|----------|
| Événements d'Accord | Saisie manuelle ou détection auto depuis MIDI |
| Chord Assistant | Suggère accords selon contexte (précédent, tonalité) |
| Follow Chord Track | MIDI/audio adapté auto aux accords |
| Live Transform | Transposition temps réel notes MIDI jouées sur progression |
| Voicings | Bibliothèques piano/guitare (disposition notes) |
| Complexity Slider | Accords plus/moins ésotériques ou étendus |
| Shift Chords | Décalage pour notes déclenchées en avance/retard |

## 36. Éditeur de Contexte (Context Editor)
| Fonction | Explication |
|----------|-------------|
| Édition groupée | Plusieurs pistes MIDI/audio simultanément (arrangement orchestral, comparaison prises) |
| Affichage superposé | Événements toutes pistes ensemble, couleur par piste |
| Filtrage | Masquer/afficher types d'événements ou pistes |

## 37. Quantification Avancée

### 37.1 Quantize Panel (Édition > Panneau de quantification)
| Option | Fonction |
|--------|----------|
| Presets | Charger/sauvegarder/renommer/supprimer configs |
| Grid | Résolution (noire, croche...) |
| Strength | 100% = alignement parfait, moins = timing original conservé |
| Zone non-quantification | Distance en ticks sans quantification (variations naturelles) |
| Audio | Sections Slice + Crossfades (chevauchements) |

### 37.2 Groove Quantize
| Étape | Explication |
|-------|-------------|
| Créer preset | Sélection MIDI (ou audio hitpoints) → Édition > Quantification avancée > Créer groove quantize |
| Extraction audio | Sample Editor > onglet Hitpoints > **Créer un groove** (transitoires) |
| Application | Groove dans presets du Panel, Strength règle l'intensité |

## 38. Traitement Audio : Offline, AudioWarp, Hitpoints

### 38.1 Direct Offline Processing
| Fonction | Explication |
|----------|-------------|
| Principe | Chaîne VST appliquée hors temps réel (clic droit ou menu Audio), non destructif |
| Chaîne | Plusieurs effets comme rack inserts |
| Avantages | CPU réduit (lourd : dé-noise, restauration, multi-événements) |

### 38.2 AudioWarp + Hitpoints
| Option | Fonction |
|--------|----------|
| Warp Markers | Points sur onde (manuels ou depuis hitpoints) |
| Modes Warp | Free Warp, Musical Mode (cale sur tempo projet) |
| Algorithmes | élastique Pro / Standard / Tape (formants, qualité) — voir `12` §32 |
| Slices | Découpe aux hitpoints (quantify/réarrangement rythmique) |
| MIDI depuis Hitpoints | Piste MIDI 1 note/hitpoint (vélocité dynamique/fixe, hauteur) |

## 39. Performance, Plug-ins, Export

### 39.1 VST Performance
| Jauge | Fonction |
|-------|----------|
| CPU (temps ASIO) | Charge temps réel — élevée = craquements |
| Disque | Lecture/écriture |
| Mémoire | RAM Cubase |

### 39.2 Plugin Manager (VST > Gestionnaire de plug-ins)
| Fonction | Explication |
|----------|-------------|
| Collections | Organiser (mastering, instruments basse...) |
| Masquer | Alléger les menus |
| Blocklist | Plug-ins plantés bloqués, réactivation possible |
| Chemins VST | Dossiers de recherche |

### 39.3 Export avancé
| Option | Explication |
|--------|----------|
| Batch Export | Fichier > Exporter > Mixage audio > **Exporter plusieurs canaux** (pistes/groupes/FX) |
| Stems | Sous-mixages séparés (Batterie, Basses...) mastering/remix/archivage |
| Nommage | Auto selon noms de pistes |
| MIDI multipiste | Fichier > Exporter > Fichier MIDI (toutes pistes, un .mid) |

## 40. MIDI Remote, Surfaces, Collaboration

### 40.1 MIDI Remote
| Outil | Explication |
|-------|-------------|
| Mapping Assistant | Assigner contrôles physiques → paramètres Cubase |
| Surface Editor | Représentation visuelle du contrôleur (mapping) |
| MIDI Remote API | Scripts JavaScript intégration profonde |
| MIDI Remote Manager | Gestion surfaces configurées |

### 40.2 Collaboration / Échange
| Format | Explication |
|--------|-------------|
| OMF / AAF | Projet complet ↔ Pro Tools, Logic (pistes, événements, fondus, automation de base) |
| MusicXML | Partitions ↔ Sibelius, Finale |
| SMF (.mid) | MIDI multipiste standard universel |
