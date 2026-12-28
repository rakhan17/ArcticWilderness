# Building on macOS

## Requirements

- Unreal Engine 5.6 with macOS support.
- The Procedural Mesh Component plugin enabled in the engine installation.
- Xcode and the matching Apple command-line tools.
- Git LFS for large binary assets when they are introduced.
- Sufficient free disk space for the engine, derived data, shaders, and packaged output.

## Current prototype

The project now creates an initial Arctic Test Valley at runtime through `AArcticGameMode`. The generated greybox includes a 1 km² heightfield mesh, a frozen lake plane, low-poly conifer geometry, a lightweight wind-driven snowfall field (420 camera-facing streaks in one procedural mesh), forest wind shelter, first-person wind response, and a procedural cold-breath prototype. It is a technical layout prototype with a basic polar lighting/atmosphere baseline; no authored snow/ice materials, regional storm transitions, Niagara effects, finished breath material, menu, or packaged game is included yet.

## Local editor build

1. Clone this repository.
2. Run `git lfs install` before pulling large binary assets.
3. Open `ArcticWilderness.uproject` in Unreal Editor.
4. Allow Unreal to generate project files and compile the C++ module.
5. Generate Xcode project files if requested, then build the `ArcticWildernessEditor` target.

The C++ changes have been committed to the repository but have **not** been compiled against Unreal Engine in this environment. Treat the first local/editor build as a compile verification step.

## GitHub Actions limitation

GitHub-hosted macOS runners do not ship with Unreal Engine. Standard runners also have constrained memory and disk, so downloading and compiling the full engine inside a workflow is not a realistic first build strategy.

The current `build-macos.yml` workflow performs a preflight and only invokes Unreal Automation Tool if an engine installation is available at `UNREAL_ENGINE_ROOT`. A successful package build therefore requires a runner environment with a licensed/authorised Unreal Engine installation and adequate resources. The repository validation workflow does not require Unreal Engine.

## Packaging and distribution roadmap

1. Verify a repeatable macOS Development build.
2. Add a Test/Shipping configuration and package the app.
3. Sign with Developer ID and notarise for smoother Gatekeeper installation.
4. Publish a DMG for first-time installation and a Sparkle-compatible update archive.
5. Generate separate Stable and Beta appcast feeds backed by GitHub Releases.

Signing certificates, notarisation credentials, and Sparkle private signing keys must be stored in GitHub Actions Secrets—not committed to this repository.
