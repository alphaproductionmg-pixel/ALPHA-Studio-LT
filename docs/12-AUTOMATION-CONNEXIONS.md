# Automatisation, Connexions VST, Effets MIDI, Préférences, Templates, AudioWarp — ALPHA-Studio-LT (sans vidéo)

Complète `09-OPTIONS-DETAILLEES.md` + `11-MIDI-AVANCE.md`.

## 27. Automatisation (Automation)

### 27.1 Write Modes
| Mode | Fonction |
|------|----------|
| **Read** | Suit données existantes, aucune écriture |
| **Write** | Écrit immédiatement, écrase existant pendant lecture |
| **Touch** | Écrit uniquement pendant manipulation, retour valeur automatisée au relâcher |
| **Auto-Latch** | Écrit dès toucher, continue après relâcher jusqu'arrêt lecture / désactivation Write |
| **Cross-Over** | Touch + Auto-Latch, arrêt auto en ramenant vers courbe existante |
| **Trim** | Modifie courbe existante en offset (décalage), sans remplacer |

### 27.2 Fill Options (au punch-out)
| Option | Fonction |
|--------|----------|
| **To Punch** | Zone punch-in → punch-out, courbe fluide valeur initiale → finale |
| **To Start** | Punch-out → début projet |
| **To End** | Punch-out → fin projet |
| **Loop** | Zone boucle (cycle) |

### 27.3 Fonctions (clic droit piste automation)
| Fonction | Explication |
|----------|-------------|
| Delete Automation in Range | Supprime entre locateurs gauche/droit, toutes pistes |
| Fill Gaps on Selected Tracks | Comble trous avec dernière valeur section précédente |
| Freeze All Trim Automation | Trim → absolu définitif, tout projet |

## 28. VST Connections (F4) — routage audio

### 28.1 Inputs / Outputs
| Option | Fonction |
|--------|----------|
| +/- Tout | Développer/réduire tous bus |
| Ajouter Bus | Nouveau bus (mono/stéréo/surround) |
| Presets | Sauvegarder/charger configs bus |
| Nom de Bus | Sélectionner/renommer |
| HP (Speakers) | Mono / Stéréo / Surround (Pro) |
| Périphérique Audio | Pilote ASIO du bus |
| Port Périphérique | Entrées/sorties physiques assignées |
| Clic (Outputs) | Router métronome vers bus spécifique (hors Control Room) |

### 28.2 Group / FX
| Option | Fonction |
|--------|----------|
| Ajouter Groupe | Sous-mixage multi-pistes |
| Ajouter FX | Voie FX (send reverb/delay) |
| Colonnes | Nom, HP, périphérique, routage sortie |

### 28.3 Avancé
| Option | Fonction |
|--------|----------|
| Child Buses (Pro) | Sous-bus dans bus principal (surround granulaire) |
| External FX / Instruments | Matériel externe comme plug-ins + compensation délai |

## 29. Effets d'Insert MIDI (4 par piste, avant instrument)
| Effet | Fonction |
|-------|----------|
| Arpache 5 / SX | Arpégiateurs (SX avancé : modes, phrases) |
| Auto LFO | CC continus évolutifs (pan, filtre...) |
| Beat Designer | Step sequencer batterie |
| Chorder | Accords depuis 1 note (règles harmonie) |
| Compressor (MIDI) | Compresse vélocité (fortes/faibles) |
| Context Gate | Filtre selon intervalle/vélocité |
| Density | Notes/variations supplémentaires (textures) |
| MIDI Control | Mapper/transformer contrôleurs |
| Note to CC | Hauteur/vélocité → CC (modulation) |
| Quantizer | Quantification temps réel (sans modifier original) |
| Step Designer | Séquenceur pas (notes/contrôleurs) |

## 30. Préférences (Édition > Préférences / Cubase > Préférences) — globales, Defaults.xml
| Catégorie | Options |
|-----------|---------|
| Général | Track Type Default Colors, Use High Quality Scrub Mode, inserts pendant scrubbing |
| Interface | Schémas couleurs, affichage, Cycle en cliquant règle |
| Audio | Pilote ASIO, lecture/écriture, latence, temps réel |
| MIDI | Entrées/sorties, MIDI Thru, filtres globaux, import SMF marqueurs |
| Édition | Outils, quantification défaut, Edit Modifiers |
| VST | Chemins recherche, compatibilité |
| Enregistrement | Compensation latence, punch-in/out |
| Transport | Barre transport, localisation, synchro externe |

## 31. Modèles de Projet (Hub > Nouveau)
| Catégorie | Exemples |
|-----------|----------|
| Recording | Multi Track (16 mono, 8 stéréo, 16 MIDI, 8 groupes+FX), Acoustic Guitar+Vocal, Clean/Distortion E-Guitar+Vocal |
| Scoring | Composition image/orchestral |
| Production | Pop/rock/électro (bus batterie/basse) |
| Mastering | Chaîne bus master + analyse |
| More / Vide | Projet vide défaut |
| Utilisateur | Configurer projet → Fichier > Enregistrer comme modèle → apparaît dans liste |

## 32. AudioWarp / élastique Pro (time-stretch sans changer hauteur)
| Algorithme | Fonction |
|------------|----------|
| élastique Pro | Plus haute qualité, sans formants (électro, mixes complexes) |
| élastique Pro Formant | Préservation formants (voix, acoustique, timbre naturel) |
| élastique Efficient | Moins CPU, qualité légèrement inférieure (multi-traitements) |
| Standard | Défaut, VariAudio + hauteur Solo (Pro) |
| Tape | Bande magnétique : hauteur suit vitesse (ralenti/accélération créatif) |
| Modes | Musical Mode, Free Warp, Swing |
