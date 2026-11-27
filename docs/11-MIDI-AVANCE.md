# MIDI avancé, Score, Channel Strip, VariAudio, Nouveautés 14/15 — ALPHA-Studio-LT (sans vidéo)

Complète `02-MENUS.md` + `09-OPTIONS-DETAILLEES.md` + `10-EDITEURS-TRANSPORT.md`.

## 20. Menu MIDI — options avancées
| Option | Fonction |
|--------|----------|
| Ouvrir Key Editor | Piano-roll sélection |
| Ouvrir Drum Editor | Si Drum Map assignée |
| Ouvrir List Editor | Liste numérique MIDI |
| Ouvrir Score Editor | Notation musicale |
| Fonctions MIDI (MIDI Functions) | Voir §20.1 |
| Logical Editor | Recherche/remplacement MIDI (voir §22) |
| MIDI Modifiers | Traitement temps réel Inspecteur (voir §21) |
| Reset | Note-off + reset contrôleurs (anti-notes bloquées) |
| Entrée / Sortie MIDI | Périphériques |

### 20.1 Fonctions MIDI (MIDI Functions)
| Fonction | Explication |
|----------|-------------|
| Transpose | Transposer en demi-tons (dialogue) |
| Quantize | Aligner sur grille (valeur, force) — **Ctrl+Q** |
| Legato | Connecter longueurs notes |
| Split by Pitch | Séparer par hauteur sur pistes différentes |
| Delete Doubles | Supprimer notes superposées en double |
| Restrict Polyphony | Limiter notes simultanées |
| Pedals | Insérer/éditer pédales (sustain, etc.) |
| Reverse | Inverser ordre notes dans temps |

## 21. MIDI Modifiers (Inspecteur piste MIDI, temps réel, sans modifier original)
| Option | Fonction |
|--------|----------|
| Transpose | Toutes notes en demi-tons |
| Vel. Shift | Ajouter valeur fixe vélocité (+ augmente, - diminue) |
| Length Compression | Multiplier longueurs (raccourcir/allonger) |
| Vel. Compression | Multiplier vélocités + écarts dynamiques |
| Random 1 / Random 2 | Variations aléatoires (hauteur, position, etc.) |
| Range 1 / Range 2 | Plage hauteurs/vélocités (exclure ou contraindre) |
| Bypass | Contourner temporairement (comparer original) |

## 22. Logical Editor (MIDI > Logical Editor > Setup) — recherche/remplacement
| Section | Fonction |
|---------|----------|
| Preset | Préréglages opérations courantes |
| Event Target Filters | Conditions (type, attribut, valeur, position) combinées ET/OU |
| Event Transform Actions | Actions sur éléments trouvés |
| Fonctions de base | **Transformer** / **Supprimer** / **Sélectionner** / **Insérer** |
| Actions exemples | Set Random Values Between, Set to Fixed Value, Transpose to Scale, Mirror |

## 23. Score Editor (Partition)
| Option | Fonction |
|--------|----------|
| Modes | **Page** (impression) / **Édition** (saisie) |
| Score Settings | Portées, clés, armures, symboles (onglets) |
| Voix polyphoniques | Jusqu'à **8 voix** |
| Formatage notes/silences | Direction/longueur hampes, têtes notes, altérations |
| Beaming | Barres liaison auto + personnalisation |
| Symbols | Nuances, articulations |
| Lyrics & Text | Paroles + texte |
| Import/Export MusicXML | Échange autres logiciels notation |

## 24. Channel Strip (chaque canal MixConsole, sans inserts)
Chemin signal : **Inserts → Channel Strip → Sends** (ordre modules modifiable drag-drop).
| Module | Fonction |
|--------|----------|
| Gate | Coupe sous seuil (bruit fond) |
| Compressor | Standard / Tube / Vintage |
| Tools | De-esser / Envelope Shaper (attaque/queue) |
| Saturation | Magneto II / Tape / Tube |
| Limit | Brickwall / Maximizer / Standard |
| EQ | Paramétrique 4 bandes (paramétrique, shelving) |

## 25. VariAudio (Pro, audio monophonique voix — Sample Editor)
| Option | Fonction |
|--------|----------|
| Bypass VariAudio | Contourner modifs (comparer original) |
| Edit VariAudio | Analyse + segments éditables |
| Smart Controls | Contrôles par défaut / tous |
| Pitch Snap Mode | Aimantation hauteurs (souris/flèches) |
| Correct Pitch | Ramener vers note proche |
| Straighten Curve | Aplatir courbe (stable) |
| Shift Formant | Timbre sans hauteur/timing |
| Volume | Volume segment individuel |
| Scale Assistant | Gamme (basée analyse audio) |

## 26. Nouveautés Cubase 14/15 (aperçu)
| Fonctionnalité | Fonction |
|----------------|----------|
| Modulators | LFO, Random Generator, Sample & Hold → paramètres (variations évolutives) |
| Stem Separation | IA : séparer mix en stems (voix, batterie, basse...) |
| Pitch Shifter | Transposition temps réel ±24 demi-tons, formant, saturation, stéréo |
| Melodic Pattern Sequencer | Pattern Editor mélodique mono/poly, step input, gammes, random |
| UltraShaper | Compression + EQ + limitation + transitoires |
| Expression Maps améliorés | Articulations VST, intégration Key/Score Editors |
