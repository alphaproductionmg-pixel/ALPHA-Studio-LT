# Audio Windows — DirectSound + ASIO (ASIO toujours en priorité)

## Règle
1. **ASIO d'abord** : si un périphérique ASIO est disponible, il est sélectionné automatiquement.
2. **DirectSound ensuite** : fallback uniquement si aucun ASIO.
3. Jamais DirectSound si ASIO est dispo. L'utilisateur peut forcer DirectSound dans *Périphériques > Configuration des périphériques...* mais le défaut reste ASIO.

## Implémentation JUCE
- `juce::AudioDeviceManager` + `juce::AudioDeviceTypes`
- Énumération : `AudioDeviceManager::getAvailableDeviceTypes()`
- Sélection : chercher `ASIO` dans les types, sinon `DirectSound`
- `setupAudioDevices()` avec le type choisi, sample rate 48000 par défaut, buffer 256
- Affichage du driver actif dans la barre de statut + menu *Périphériques*

## ASIO SDK (Windows)
JUCE a besoin du SDK ASIO de Steinberg pour compiler avec ASIO :
1. Télécharger le ASIO SDK (steinberg.net)
2. Décompresser, ex. `C:\ASIO_SDK`
3. CMake : `-DASIO_SDK_PATH=C:/ASIO_SDK`
4. Sans SDK : build DirectSound uniquement (ASIO désactivé automatiquement)

## Linux (Phase 4)
- Même règle : **JACK > PipeWire > ALSA**
- JUCE gère déjà ALSA/JACK, rien à changer dans le code métier

## Latence cible
- ASIO : 64–256 samples (3–6 ms à 48 kHz)
- DirectSound : 512–1024 samples (fallback, pas pour l'enregistrement pro)
