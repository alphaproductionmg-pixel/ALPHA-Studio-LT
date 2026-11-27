# Moyens de build — compilation 100% sur GitHub

## Règle du projet
**On compile directement sur GitHub (GitHub Actions), pas en local.**
- Push sur `main` ou `arena/*` → build automatique Windows + Linux
- Artefacts téléchargeables dans l'onglet **Actions** de GitHub
- Build local possible pour debug, mais la référence est le CI GitHub

## Workflow : `.github/workflows/build.yml`
- **Windows** (`windows-latest`, VS2022) : CMake + Release → artefact `ALPHA-Studio-LT-Windows`
- **Linux** (`ubuntu-latest`, Phase 4) : Ninja + deps ALSA/JACK → artefact `ALPHA-Studio-LT-Linux`
- Cache JUCE 7.0.12 pour accélérer les builds
- Déclencheurs : `push`, `pull_request`, `workflow_dispatch` (manuel)

## ASIO en CI : DirectSound uniquement
- Le **ASIO SDK Steinberg** nécessite une licence et ne peut pas être téléchargé automatiquement en CI.
- En CI : build **DirectSound** (sans `-DASIO_SDK_PATH`) → le code ASIO est présent mais désactivé.
- En local (optionnel) : `cmake -DASIO_SDK_PATH=C:/ASIO_SDK` pour activer ASIO.
- Règle conservée : **si ASIO dispo → ASIO utilisé, sinon DirectSound** (`docs/03-AUDIO.md`).

## Vérification (sandbox, 2026-11-27)
- ✅ GitHub accessible → JUCE 7 récupérable via FetchContent
- ✅ Workflow YAML valide (checkout, cache, cmake, upload-artifact)
- ⚠️ cmake absent dans le sandbox → build vérifié uniquement via GitHub Actions

## Comment lancer un build
1. `git push` sur la branche → GitHub Actions démarre tout seul
2. Onglet **Actions** → build en cours → artefact téléchargeable à la fin
3. Manuel : **Actions > Build ALPHA-Studio-LT > Run workflow**

## Build local (debug uniquement, optionnel)
### Windows
```powershell
cmake -B build -G "Visual Studio 17 2022" -A x64 -DASIO_SDK_PATH=C:/ASIO_SDK
cmake --build build --config Release
```
### Linux (Phase 4)
```bash
sudo apt install cmake ninja-build pkg-config libasound2-dev libjack-dev libx11-dev libxext-dev libxinerama-dev libxrandr-dev libxcursor-dev libgtk-3-dev
cmake -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

## Si le build GitHub échoue
1. Onglet **Actions** → job en rouge → logs détaillés
2. Vérifier `CMakeLists.txt` (JUCE 7.0.12) et `Source/Main.cpp`
3. Pour ASIO : ne pas ajouter `-DASIO_SDK_PATH` en CI (DirectSound par défaut)
