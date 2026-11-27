# Options détaillées par élément structurel — ALPHA-Studio-LT (Cubase 12/13/14, sans vidéo)

Complète `07-PROJECT-WINDOW.md` + `02-MENUS.md` + `08-RACCOURCIS.md`.

## 1. Barre d'outils (Toolbar) — personnalisable (clic droit)
| Option | Fonction |
|--------|----------|
| Activer le projet | Choisir le projet actif (si plusieurs ouverts) |
| Historique de projet | Fenêtre d'historique (annuler/rétablir) |
| Contraindre la compensation du délai | Réduit latence compensation (enregistrement) |
| Diviseur gauche / droit | Sépare outils toujours visibles / masquables |
| Fenêtres Média et MixConsole | MediaBay, Pool, MixConsole, Control Room |
| Boutons d'état (Mute, Solo, Listen, Automation) | État des pistes sélectionnées |
| Défilement automatique | **F** — suivre curseur |
| Boutons Transport | Lecture, stop, enregistrement |
| Statut synchro externe | Sync appareil externe + réglages |
| Commandes Arrangeur | Piste Arrangeur (sections morceau) |
| Boutons des outils | Flèche, crayon, gomme, etc. (1..0, F9/F10) |
| Menu Couleur | Couleurs pistes/événements |
| Coup de pouce (Nudge) | Déplacer/rogner finement |
| Calage (Snap) | Magnétisme + grille (mesure, temps, échantillon) |
| Quantifier | Aligner audio/MIDI sur positions musicales |
| Vumètre performance système | Charge CPU (temps ASIO) + activité disque |
| Commandes de zone | Masquer/afficher zones Gauche, Inférieure, Droite |

## 2. Inspecteur (Zone Gauche) — sections selon piste (clic droit pour choisir)
| Section | Fonction |
|---------|----------|
| Track Versions | Versions alternatives (comparer prises) |
| Accords | Suivi piste d'accords (Chord Track) |
| Inserts | Effets audio/MIDI en série |
| Égaliseurs (EQ) | 4 bandes |
| Mandates (Sends) | Canaux FX (parallèle) |
| Mandates Cue | Cue Mix musiciens (Control Room) |
| Strip (Channel Strip) | Compresseur, saturation, etc. |
| Asseignation directe | Routage direct sortie |
| Surround Pan | Positionnement surround |
| Fader | Duplicata canal MixConsole |
| Bloc-notes | Notes textuelles piste |
| Panneaux périphériques | Contrôles instruments MIDI externes |
| Contrôles rapides (Quick Controls) | Paramètres assignables contrôleurs |
| Expression Map | Articulations instruments (Pro) |
| Note Expression | Paramètres note individuels (Pro) |
| Paramètres MIDI | Transposition, vélocité temps réel |
| Insert MIDI | Effets MIDI (arpégiateur, etc.) |
| Instrument | Contrôles audio piste instrument |
| Mandate MIDI | Effets MIDI en send |
| Fader MIDI | Duplicata canal MIDI |

## 3. Zone Inférieure (Lower Zone)

### 3.1 Chord Pads (Ctrl+Shift+C)
| Option | Fonction |
|--------|----------|
| Chord Pad Output Mode | Envoi à toutes pistes monitor/armées vs routage "Chord Pads" |
| Current Player / Current Mode | Moteur génération accords + mode (simples, voicings) |
| Pads | Symbole accord par pad (clic droit : éditer, voicing) |
| Clavier | Touches MIDI déclenchant pads |
| Pads Remote Range | Touches bleues (déclenchement) |
| Remote Range Voicings/Tensions/Transpose | Touches vertes (renversements, tensions, transposition) |
| Set up Chord Pads | Nombre/disposition pads |
| Functions Menu | Fonctions spécifiques pads |
| Presets | Sauvegarde/chargement pads + joueurs |
| Show/Hide Chord Assistant / Player Setup | Assistant accords + config joueur |

### 3.2 Sampler Control (Sampler Track)
| Option | Fonction |
|--------|----------|
| Annuler/Rétablir | Modifications Sampler Control |
| Lire/Écrire automatisation | Automatisation piste |
| Configurations A/B | Comparer 2 réglages |
| Indicateur réception MIDI | Note-On / contrôleurs reçus |
| Caler passage à zéro | Édition aux points amplitude nulle (anti-clics) |
| Défilement automatique | Curseur visible |
| Préréglages | Charger/enregistrer/gérer presets |
| Importer fichier audio | Nouveau sample |
| Forme d'onde / Enveloppes | Zone lecture, boucles, hauteur/filtre/amplitude |
| Playback | Warp (étirement), Slice (tranches) |
| Pitch / Filter / Amp | Accordage, filtrage, niveau/pan |
| Clavier | Plage touches, root key, pitch bend range |

### 3.3 MIDI Remote
| Option | Fonction |
|--------|----------|
| MIDI Input / Output | Port contrôleur (feedback si dispo) |
| Mapping Assistant | Assigner boutons/faders à paramètres Cubase |
| Assignation clic droit | "MIDI Remote: Pick for Mapping" depuis tout paramètre |
| MIDI Remote API | Scripts avancés développeurs |
| Contrôles tactiles | Boutons/faders sensibles au toucher |

### 3.4 MixConsole (zone inférieure, Alt+F3)
| Option | Fonction |
|--------|----------|
| Section faders | Toujours visible, même ordre que pistes |
| Sélecteur page (Faders/Inserts/Sends) | Basculer volume / inserts / sends |
| Barre d'outils | Outils/raccourcis console |
| Vumètres | Niveaux par canal |
| Scroll to Selected Channel | Défilement auto vers piste sélectionnée |
| Notes de canal | Commentaires textuels |
| Affichage délais (Latency) | Délais inserts + channel strip |

## 4. Zone Droite (Right Zone)

### 4.1 Rack VSTi (F11)
| Option | Fonction |
|--------|----------|
| Onglet Track / Rack | Track Instrument (piste) vs Rack Instrument (multi-timbral) |
| Ajouter VSTi depuis piste | Dialogue "Ajouter piste" |
| Find Instrument | Retrouver instrument chargé |
| Focus précédent/suivant | Quick Controls précédent/suivant |
| Afficher/Masquer Quick Controls | Tous VSTi |
| Configuration | 1 slot seul, canal MIDI suit sélection, focus suit sélection |

### 4.2 Rack de Média (Media Rack / MediaBay)
| Option | Fonction |
|--------|----------|
| Navigation / Filtre attributs | Dossiers + recherche affinée |
| Précédent/Suivant/Monter | Historique dossiers |
| Ajouter aux favoris | Accès rapide |
| Page d'accueil (Home) | VST Instruments, VST Effects, Loops & Samples, Presets, User Presets, Favorites |
| Recherche (Search) | Par nom/attribut |
| Pré-écoute (Preview) | Écouter avant import |
| Développer/Réduire tout | Dossiers résultats |
| Glisser-déposer | Vers Event Display / piste |

### 4.3 Rack Control Room (Pro, audio uniquement)
| Option | Fonction |
|--------|----------|
| Bus monitoring | Plusieurs paires enceintes |
| Cue Buses | Mixages casques musiciens |
| Talkback | Micro vers musiciens |
| Inserts dédiés | Corrections acoustiques, limiteurs (écoute seule, pas export) |
| Volume Control Room | Sortie monitoring générale |
| Talkback auto | Désactivation auto (lecture, etc.) |
| Atténuer (Dim) | Réduction temporaire écoute |
| Phones pré-écoute | Sortie casque comme pré-écoute |
| Désactivation auto Talkback | Selon état lecture |

## 5. Menus — options supplémentaires (voir 02-MENUS.md pour liste complète)
- **Fichier** : Retour version précédente, Options sauvegarde auto, Lancer config à création, Activer Hub, Options export AAF, Préférences
- **Édition** : Dupliquer, Répéter, Remplir boucle (Fill Loop), Zoom complet, Ouvrir éditeur, Historique, Sélection notes hauteur égale
- **Projet** : Configuration projet (durée, sample rate, résolution), Piste d'accords, Décaler (Shift), Marqueurs, Assistant d'accords, Options emplacement
- **Audio** : Process (Gain, Normalize, Pitch Shift, Reverse), Dissoudre partie, Bounce Selection, Pool, Fades (A), Crossfade (X), Convertir fichiers
- **MIDI** : Entrée/Sortie, Transpose, Quantize, Legato, Split par hauteurs, Ouvrir Key Editor / Score Editor, Pitchbend, Reset
- **Partition** : Ouvrir Score Editor / Sélection, Mode Page/Édition, Score Settings, Explode, Split MIDI Controllers

## 6. Key Editor (piano-roll) — zones
| Zone | Fonction |
|------|----------|
| Barre d'outils | Outils + quantification |
| Ligne d'état (Status Line) | Position souris, valeur, accord courant |
| Ligne d'information (Info Line) | Hauteur, vélocité, longueur note sélectionnée |
| Zone Gauche (Inspecteur éditeur) | Accords, renversements, quantification, transposition, gamme, longueur, legato |
| Règle (Ruler) | Mesures, temps |
| Couloirs contrôleurs | Vélocité, pitch bend, modulation (Alt+L) |
| Solo Editor | Solo quand éditeur au premier plan |
| Pitch Visibility | Masquer/afficher hauteurs |
| Auto Select Controllers | Couloir auto selon note sélectionnée |
| Nudge | Déplacement fin temps/hauteur |
| VariAudio (segments) | Édition hauteur audio (Pro) |

## 7. MixConsole principale (F3)
| Zone | Fonction |
|------|----------|
| Section faders | Volume, sends, inserts (toujours visible) |
| Sélecteur page (Faders/Inserts/Sends) | Choix affichage |
| Barre d'outils | Outils/raccourcis, visibilité canaux |
| Visibilité canaux | Audio seuls, groupes, etc. |
| Scroll to Selected Channel | Défilement auto |
| Vumètres / EQ Curves / Channel Notes / Latency | Niveaux, courbes EQ graphiques, commentaires, délais |
| Q-Link | Lier paramètres multi-canaux |
| Configurations A/B | Comparer 2 réglages |
| Master Meter | Vumètre sortie master |

## 8. Pool (Ctrl+P) — sans vidéo
| Option | Fonction |
|--------|----------|
| Dossiers Audio / Corbeille | Clips/régions audio (pas de vidéo) |
| Show Info | Détails fichiers (utilisations, statut) |
| Audition / Volume | Pré-écoute auto + niveau |
| Import / Search | Importer / rechercher Pool + disques |
| Colonnes (Used, Status, Tempo, etc.) | Utilisations, statut, tempo, signature |
| Musical Mode | Caler clip sur tempo projet |
| Minimize Files | Supprimer portions non utilisées |
| Convert Files | Format, sample rate, résolution |
| Remove Unused Media | Supprimer médias non référencés |
| Options (menu local) | Copie vs remplacement à l'import |

## 9. Historique des éditions (Édition > Historique)
| Option | Fonction |
|--------|----------|
| Liste des actions | Linéaire depuis ouverture projet |
| Revenir à état antérieur | Clic sur action → retour état après cette action |
| Annuler/Rétablir | En conjonction avec liste |
| Portée | Session uniquement (non sauvegardé), MixConsole historique indépendant (Alt+Z) |
