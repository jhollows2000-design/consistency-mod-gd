# Spam Stabilizer (Geode 6 / Windows / GD 2.2091)

This is the updated project scaffold for the requested hybrid spam assistant, targeting GD 2.2091 and Geode 6.0.0.

## Current prototype status

- Geode project metadata and CMake setup are included.
- Captures real jump-button press intervals while the mod setting is enabled.
- Maintains a smoothed learned interval and rolling timing deviation internally.
- **Does not yet delay, replace, or synthesize inputs.** Automatic takeover is intentionally not enabled until the exact 2.2091 hook behavior and press/release handling are tested in-game. A timing mod that gets release semantics wrong can leave the player input stuck or change gameplay unpredictably.

## Build (Windows)

1. Install the Geode 6.0.0 SDK for Geometry Dash 2.2091. Geode 5.x targets GD 2.2081 and is not suitable for this project.
2. Install CMake 3.21+ and a supported C++ toolchain (the current Geode docs recommend Clang, Ninja, and Visual Studio Build Tools on Windows).
3. Set `GEODE_SDK` to your SDK folder.
4. From this folder run:

   ```powershell
   cmake -B build -G Ninja
   cmake --build build --config RelWithDebInfo
   ```

5. The Geode packaging target should create the `.geode` package in the build directory and install it if your CLI setup permits. Use the Geode 6.0.0 SDK/CLI line; Geode 5.x targets GD 2.2081 and is not the correct SDK for this build.

## Next implementation step

Validate the hook signatures against the installed SDK's bindings, add a live timing HUD, then implement opt-in interval correction with a hard release failsafe and manual takeover. The learned interval should be user-adjustable and the mod should never keep generating presses after the physical key/button is released.
