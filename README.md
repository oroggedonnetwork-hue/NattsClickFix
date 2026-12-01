# NattsClickFix

A customized fork of [GDPredictiveInputModGeode](https://github.com/ZakME/GDPredictiveInputModGeode) for Geometry Dash **2.2091**.

## What it does

When a jump input is received, the mod simulates the current timing. If the input at the earliest possible tick is predicted to kill the player, it checks later timings and queues the input at the first timing that the simulator considers safe.

- Maximum correction window: **48 physics ticks**, equivalent to **12 frames at 60 FPS** (GD physics runs at 240 ticks/second).
- Press **F6** during a level to toggle correction on/off.
- No HUD, overlay, click counter, or on-screen status label.
- Inputs are passed through unchanged if the predictor does not find a later safe timing.
- Wave releases can also be buffered (configurable in Geode settings).

## Compatibility

This project targets the **Windows Geometry Dash 2.2091** build (`gd.win`). This is the correct target for the Windows game running through Steam Proton/Wine on Fedora. It is not a native-Linux build.

## Build it without compiling on Fedora

The included GitHub Actions workflow builds the Windows `.geode` package on a Windows runner using the Geode SDK version specified in `mod.json` (v6.0.0).

1. Create a GitHub repository and upload the contents of this folder (including `.github/workflows/build.yml`).
2. Open the repository's **Actions** tab.
3. Open **Build NattsClickFix** and run it with **Run workflow**, or push a commit to `main` / `master`.
4. When the run finishes successfully, open it and download the **NattsClickFix-Windows** artifact.
5. Extract the artifact and copy the `.geode` file into the Geometry Dash Geode mods folder used by your Proton installation.

The workflow uses the official [`geode-sdk/build-geode-mod`](https://github.com/geode-sdk/build-geode-mod) action and builds the `Win64` target.

## Local build

You need the Geode SDK **v6.0.0** for Geometry Dash 2.2091, CMake, Ninja, and a compatible C++23 toolchain. The Geode CLI (`geode --version`) is separate from the SDK; installing the CLI alone does not install the SDK.

```bash
geode sdk install
geode sdk update 6.0.0
geode sdk install-binaries --platform win --version 6.0.0
```

A local Fedora build must also use a Windows cross-compilation toolchain to produce the Windows mod. The GitHub Actions workflow above avoids that setup.

## Limitations

This is predictive input assistance, not a guarantee that every early click can be rescued. It only delays an input when the simulator predicts a death at the original timing and finds a later timing it predicts as safe. Moving level mechanics and unsupported interactions can make predictions uncertain. Input-assist runs should not be submitted to leaderboards or level lists.

## Attribution and license

Based on GDPredictiveInputModGeode by ZakME. The upstream project is licensed under GPL-3.0; this fork retains that license. See `LICENSE`.
