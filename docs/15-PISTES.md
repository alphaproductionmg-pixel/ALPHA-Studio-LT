# Types de pistes : VCA, Folder, Instrument Externe, Marqueur, Règle + Récapitulatif — ALPHA-Studio-LT (sans vidéo)

Complète `13-TEMPO-EXPORT.md` (§33-35 : Tempo, Signature, Accords) — couvre tous les types de pistes Cubase.

## 53. Piste VCA (VCA Fader Track) — Pro
Télécommande d'un **Link Group** — aucun signal audio, ne route rien.
| Option | Fonction |
|--------|----------|
| Contrôle Link Group | **Volume, mute, solo, listen, monitor, record enable** des canaux assignés |
| Aucun signal audio | Fader de contrôle à distance uniquement |
| vs Group Track | Group reçoit et somme l'audio ; VCA agit en amont (gain), ne reçoit rien |
| Automation | Courbes VCA propres, influencent les automatisations existantes du groupe |
| Vumètre | Niveau **somme** de tous les canaux du Link Group |
| Menu local fader | Modifier réglages du Link Group (assignation canaux) |

## 54. Piste de Dossier (Folder Track)
Conteneur organisationnel — ne traite pas l'audio.
| Option | Fonction |
|--------|----------|
| Organisation | Masquer/afficher un ensemble de pistes (structure simplifiée) |
| Contrôles globaux | Mute/Solo/Record/Monitor/Lock affectent **toutes les pistes contenues** |
| Group Edit Mode | Toute modification d'une piste du dossier **dupliquée sur toutes les autres** |
| Folder + Group Channel | Option : dossier qui route auto les pistes déposées vers un canal de groupe (sous-mixage simplifié) |
| vs Group Track | Dossier = organisation sans bus de sommation ; les deux fonctions sont séparées |

## 55. Piste d'Instrument Externe (External Instrument) — Pro
Intègre un instrument matériel (synthé, expandeur) comme un VSTi.
| Option | Fonction |
|--------|----------|
| Principe | Bus d'instrument externe dans VST Connections (F4) = bus de retour audio + envoi MIDI |
| Piste d'instrument | Chargé sur Instrument Track, joué au MIDI comme un VSTi |
| Traitement audio | Inserts + sends applicables au retour comme source interne |
| Limitation | Entrées/sorties physiques du bus **exclusives** au bus (non partageables) |
| Rendu | **En temps réel** uniquement (le signal passe par le matériel) |

## 56. Piste de Marqueur (Marker Track) : détails avancés
| Option | Fonction |
|--------|----------|
| Nombre | Jusqu'à **10 pistes de marqueur** par projet (une seule active pour l'édition) |
| Types | Marqueur de **position** (repère simple) / marqueur de **cycle** (section boucle) |
| Lignes de marqueur | Lignes verticales sur toutes les pistes (on/off) |
| Menu fonctions | Déplacer marqueurs sur timeline, **réassigner les ID** (position ou cycle) |
| Zoom cycle | **Alt/Opt + double-clic** sur un cycle marker = zoom sur sa section |

## 57. Piste de Règle (Ruler Track)
- Règles supplémentaires multiples avec **formats indépendants** : mesures, temps, secondes, échantillons
- Chaque piste de règle **complètement indépendante** de la règle principale et des autres affichages de position

## 58. Récapitulatif des 15 types de pistes
| Type | Rôle principal |
|------|----------------|
| **Audio** | Enregistrement/lecture d'événements et parties audio |
| **Instrument** | Héberge un VSTi dédié (source MIDI + retour audio) |
| **Sampler** | Lecture d'échantillons via MIDI (chromatique) |
| **MIDI** | Parties MIDI, pas d'audio en propre |
| **Group** | Sous-mixage multi-canaux + effets communs |
| **FX** | Reçoit via sends, jusqu'à 8 processeurs d'effets parallèles |
| **VCA** (Pro) | Contrôle à distance (volume/mute/solo...) d'un Link Group, sans audio |
| **Folder** | Conteneur organisationnel + édition de groupe |
| **Marker** | Repères de position + sections de cycle (navigation) |
| **Arrangeur** | Sections de morceau + réorganisation ordre de lecture |
| **Chord** | Événements d'accord/gamme transposant d'autres événements |
| **Tempo** | Changements de tempo du projet |
| **Signature** | Changements de métrique |
| **Règle** | Règles supplémentaires indépendantes |
| **Instrument Externe** (Pro) | Instrument matériel intégré à l'environnement VST |
