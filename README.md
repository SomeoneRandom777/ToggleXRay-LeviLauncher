# Toggle X-Ray — LeviLauncher Android mod scaffold

Starter project for a native LeviLauncher mod using the Preloader Android SDK. Target architecture: `arm64-v8a`.

## Current state

This is an early native-mod implementation. It registers a Toggle X-Ray module in the LeviLauncher Mod Menu, exposes per-ore switches, and persists the settings. **The actual block-rendering hook is not implemented yet**, so this build does not make blocks transparent and must not be described as a working X-Ray effect. No compiled `.so` or `.levipack` is included.

## Target versions

- LeviLauncher: 1.7.8 (must be tested on the actual device)
- Minecraft: user-provided version `26.71.1` (exact manifest version string still needs confirmation)
- ABI: `arm64-v8a`
- Preloader Android SDK: 0.2.2, pinned by the template

`MOD_MINECRAFT_VERSIONS` currently uses `[]` (unrestricted) because the exact version-string convention for `26.71.1` has not yet been verified. Do not treat this as a compatibility guarantee.

## Build from Android only (GitHub Actions)

The repository includes `.github/workflows/build-android.yml`. From an Android browser:

1. Create a GitHub repository and upload the contents of this folder (keep the `.github` folder).
2. Open the repository's **Actions** tab.
3. Select **Build ToggleXRay for LeviLauncher**, then **Run workflow**. A push to `main` also starts a build.
4. When the run finishes, open it and download the artifact named `ToggleXRay-levipack-arm64`.
5. Extract the artifact ZIP to get the `.levipack` file, then import it into LeviLauncher.

The workflow installs the Android SDK/NDK, CMake, Ninja, and PowerShell on GitHub's runner. No compiler toolchain is needed on the phone. The workflow is a build convenience, not proof that the mod is compatible with Minecraft 26.71.1; that still requires on-device testing.

For a local build on a computer, the script uses Android SDK, NDK 28.2.13676358, CMake 3.22+, Ninja, and PowerShell 7+.

## Project layout

```text
ToggleXRay/
├── .github/workflows/build-android.yml
├── CMakeLists.txt
├── manifest.json.in
├── README.md
├── scripts/
│   └── package.ps1
└── src/
    ├── config_generator.cpp
    ├── main.cpp
    └── mod/
        ├── Config.h
        ├── Config.cpp
        ├── ToggleXRay.h
        └── ToggleXRay.cpp
```

## Current implementation status

- Native mod lifecycle registration: implemented in source.
- Mod Menu master toggle: implemented in source.
- Per-ore configuration toggles: implemented in source.
- Config persistence: implemented in source.
- Actual block-rendering/X-Ray hook: not implemented. This requires a verified renderer hook/signature for the exact Minecraft binary.
- Compilation and on-device verification: not performed in this environment.

## Next development step

Identify and validate a version-specific block-rendering hook for the exact Bedrock build. Do not install an unverified hook or hard-coded offset; a wrong target can crash the game. Test in a disposable world before packaging a release.
