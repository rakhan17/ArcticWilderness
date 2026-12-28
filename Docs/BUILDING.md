# Building on macOS

## Requirements

- A compatible Unreal Engine 5 installation with macOS support.
- Xcode and the matching Apple command-line tools.
- Git LFS for large binary assets when they are introduced.
- Sufficient free disk space for the engine, derived data, shaders, and packaged output.

## Local editor build

1. Clone the repository.
2. Run `git lfs install` before pulling large assets.
3. Open `ArcticWilderness.uproject` in Unreal Editor.
4. Generate Xcode project files if requested.
5. Build the `ArcticWildernessEditor` target for the Mac platform.

The project currently contains a code scaffold only. Maps, materials, Niagara systems, audio, and final UI assets are not present yet.

## GitHub Actions limitation

GitHub-hosted macOS runners do not ship with Unreal Engine. Standard runners also have constrained memory and disk, so downloading and compiling the full engine inside a workflow is not a realistic first build strategy.

The current `build-macos.yml` workflow performs a preflight and only invokes Unreal Automation Tool if an engine installation is available at `UNREAL_ENGINE_ROOT`. A successful package build therefore requires a runner environment with a licensed/authorised Unreal Engine installation and adequate resources. The repository validation workflow does not require Unreal Engine.

## Packaging and distribution roadmap

1. Establish a repeatable macOS Development build.
2. Add a Test/Shipping configuration and package the app.
3. Sign with Developer ID and notarise for smoother Gatekeeper installation.
4. Publish a DMG for first-time installation and a Sparkle-compatible update archive.
5. Generate separate Stable and Beta appcast feeds backed by GitHub Releases.

Signing certificates, notarisation credentials, and Sparkle private signing keys must be stored in GitHub Actions Secrets—not committed to this repository.
