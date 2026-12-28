# Arctic Wilderness

A first-person Arctic wilderness nature simulator built with **Unreal Engine 5** for native macOS.

The experience is about atmosphere, scale, weather, terrain, and physical interaction with snow and ice—not quests, combat, or survival meters.

> **Project status:** foundation / early prototype. This repository currently contains the Unreal project scaffold and engineering documentation. It does not yet contain a playable packaged game or production environment assets.

## Experience pillars

- A seamless, expansive polar landscape: mountains, frozen lakes, glaciers, forests, ice caves, rivers, and coastal ice.
- A coherent weather and wind simulation that drives snow, vegetation, visibility, camera response, and environmental audio.
- Persistent, localised environmental changes: footprints, snow displacement, drifts, fallen objects, and avalanche traces.
- An immersive first-person view with breath, goggles, frost, condensation, and natural movement.
- A quiet, cinematic presentation with a live cabin main menu, an aerial pause transition, and a cinematic credits sequence.

## Technology

- Unreal Engine 5, C++ first with Blueprint extension points.
- Native macOS rendering through Apple's Metal RHI.
- World Partition and Procedural Content Generation for world expansion.
- Niagara GPU particles for snow and wind-driven atmospheric effects.
- Material/shader and render-target techniques for scalable snow accumulation and deformation.
- GitHub Actions for repository validation and release automation.

## Repository layout

```text
.
├── .github/workflows/       # Validation and macOS build preflight
├── Config/                  # Unreal project configuration
├── Content/                 # Unreal assets (added as the project grows)
├── Docs/                    # Architecture, roadmap, build notes
├── Source/ArcticWilderness/ # C++ game module
├── ArcticWilderness.uproject
├── .gitattributes
├── .gitignore
└── README.md
```

## Getting started

1. Install a compatible Unreal Engine 5 release with macOS support.
2. Clone this repository.
3. Open `ArcticWilderness.uproject` in Unreal Editor and allow it to generate project files.
4. Generate Xcode project files if prompted, then build the `ArcticWildernessEditor` target.
5. See [Docs/BUILDING.md](Docs/BUILDING.md) for the current build limitations and intended workflow.

The project is being developed for native macOS first. Apple Silicon is the initial optimisation priority; Intel Mac support has not yet been declared.

## Performance approach

The visual target is extreme realism, but simulation cost must scale with distance and hardware. Close-range snow interaction receives the highest fidelity; distant snow uses GPU particles, material effects, and lower-frequency updates. The first milestone is a compact test valley, not the entire seamless world.

A MacBook Air M1 with 8 GB unified memory should be treated as a constrained test device. Low settings may be possible after optimisation; the highest visual preset is not promised on that hardware.

## Build and releases

- `validate.yml` checks project metadata and repository structure on GitHub-hosted runners.
- `build-macos.yml` is a manual build preflight. A GitHub-hosted runner does **not** include Unreal Engine. A real package build requires an authorised Unreal Engine installation and a runner with sufficient memory and disk.
- Stable and Beta releases will use separate GitHub Release channels once signed macOS packages and the updater are implemented.

No downloadable game build is available yet.

## Licensing

The source-code license and the rights to game content are intentionally separate. See [LICENSE](LICENSE). Do not add third-party assets unless their license permits use and redistribution.
