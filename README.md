# Main Engine — Windows launcher starter

Main Engine is structured as a small launcher plus separate Windows tools:

- `MainEngine.exe` — opens the tool launcher
- `MainHammer.exe` — future level editor
- `MainCode.exe` — future code editor
- `MainEvents.exe` — future visual event editor
- `MainMaterialEditor.exe` — future material editor
- `MainGame.exe` — future game runtime/test tool

## Build without installing CMake or Visual Studio on your PC

This repository includes `.github/workflows/build-windows.yml`. GitHub Actions builds the C++ project on a hosted Windows runner.

1. Upload/push the contents of this folder to a GitHub repository on the `main` branch.
2. Open the repository's **Actions** tab.
3. Select **Build Main Engine for Windows** and open the latest successful run.
4. Download the `MainEngine-Windows-x64` artifact.
5. Extract the ZIP and run `MainEngine.exe`. Keep all EXE files together.

A push to `main` also starts a build automatically. The artifact is available for 30 days.

## Build locally (optional)

If CMake and Visual Studio C++ tools are already installed:

```powershell
cmake -S . -B build
cmake --build build --config Release
```

## Current scope

This is an early launcher architecture prototype. The launcher opens separate placeholder tool windows. The actual 3D editor, event execution engine, code editor, material system, and game runtime have not been implemented yet. GitHub Actions only compiles and packages the current source; it does not turn placeholders into finished tools.
