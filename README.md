# Arctic Wilderness

A first-person Arctic wilderness nature simulator built with **Unreal Engine 5** for native macOS.

The experience is about atmosphere, scale, weather, terrain, and physical interaction with snow and ice—not quests, combat, or survival meters.

> **Project status:** early technical prototype. The repository now includes a runtime-generated Arctic Test Valley greybox (terrain, frozen lake, simple conifer geometry) first-person C++ foundation, a lightweight wind-driven snowfall field, and wind-responsive vegetation. It is not yet a polished or packaged playable game.

## Download

<p align="center">
  <a href="https://github.com/rakhan17/ArcticWilderness/releases/latest"><img src="https://img.shields.io/badge/Download-macOS%20Build-202020?style=for-the-badge&logo=apple&logoColor=white" alt="Download macOS build from Releases"></a>
  <a href="https://github.com/rakhan17/ArcticWilderness/archive/refs/heads/main.zip"><img src="https://img.shields.io/badge/Download-Source%20Code-555555?style=for-the-badge&logo=github&logoColor=white" alt="Download source code ZIP"></a>
</p>

## Browser preview

<https://arcticwilderness.vercel.app>

The browser preview is an experimental, lightweight way to try the early Arctic atmosphere and first-person controls without installing Unreal Engine. It is separate from the native Unreal Engine project and does **not** represent the final graphics, performance, or feature set planned for the macOS game. It requires an internet connection to load Three.js from its CDN.

**Important:** No playable macOS build has been published yet. The macOS Releases link is the official destination for the first test build; it will show an empty release page until a package has been compiled and uploaded. The source ZIP contains project code, not a ready-to-run game, and requires Unreal Engine 5.6 plus Xcode. We will not label source code as a playable download.


## Current prototype

- Runtime-generated 1 km² rolling terrain with two mountain forms and a lowland basin.
- A frozen-lake surface and 145 individually animated procedural conifers.
- Automatic test-world and player-start spawning through the default GameMode.
- First-person movement foundation and shared wind-state subsystem.
- 420 camera-facing snow streaks updated as a single procedural mesh; visibility fades with the regional snowfall intensity and local forest shelter.
- Four Blueprint-selectable regional weather presets: Clear, Light Snow, Snowfall, and Blizzard. Wind direction/speed, gust strength, air temperature, snowfall intensity, and visibility transition smoothly between presets.
- Soft-edged spatial weather zones with priority blending. The test valley spawns a mountain blizzard region and a calmer clear-weather pocket; first-person wind, breath, goggles, camera-following snowfall, and local snow-deposit updates sample weather at their own world positions.
- Storm visibility also drives the active valley fog density and colour; forest shelter locally softens player exposure. Fog is currently one global height-fog component, not a true per-zone volumetric fog field.
- Wind-oriented snow-drift mounds that gradually gain or lose depth as snowfall intensity, air temperature, wind speed, gusts, and nearby tree shelter change. The regional mesh is updated on a low-frequency timer rather than every frame.
- Footprints now use a deeper sole depression, compressed transition, and raised powder lip.
- Fast grounded movement leaves a wider snow trough with raised powder berms along both sides; the trail is generated as one small static procedural patch per interval rather than simulating individual snow particles.
- Individual pine trees sway along the shared wind direction, with per-tree phase, height-based response, and gust modulation.
- Pale snow caps sit on upper bough tiers; sparse snow clumps shake loose during stronger gust pulses and drift with wind while falling.
- A forest-shelter field estimates nearby upwind tree cover and smoothly attenuates player-local wind, gusts, snowfall visibility, and fog while the player is among trees.
- First-person camera wind response adds a subtle, smoothed directional lean and drift that weakens under forest shelter.
- Cold-air breath puffs spawn in front of the camera, expand and fade, and disperse according to the player's effective wind exposure; ambient temperature is configurable through the weather subsystem.
- A first-person goggles overlay adds a dark perimeter frame, a stable frost-crystal pattern along the lens edge, light snow gathering on the upper rim, and subtle lower-corner condensation. Wind clears loose snow and helps dissipate lens moisture.
- The frozen lake now estimates an illustrative ice thickness from ambient temperature and develops branching surface-crack meshes as the player moves across it. Cracks persist for the session, and a Blueprint event is exposed for visual feedback.
- A central environmental-audio mixer follows local weather and player position, blending open wind, sheltered forest wind, snowfall ambience, and frozen-lake ambience. It routes one-shot snow footsteps, fast snow-trail movement, tree snow shedding, and ice-crack events.
- Unreal Procedural Mesh Component plugin enabled for the generated geometry.

The audio mixer exposes editable sound slots for a future Blueprint subclass; the repository does not yet include licensed/recorded loop or one-shot audio assets, so those channels remain silent until assets are assigned. The environment is intentionally a **greybox**. Vertex colours and geometry are structural placeholders; authored snow/ice materials, more advanced spatial fog rendering, collision refinement, and authored environmental audio assets are future milestones. Snow accumulation is currently a lightweight regional greybox model: it adjusts a small set of non-colliding drift patches and does not deform the underlying landscape, conserve snow mass physically, or persist deposits between sessions; footprints and high-speed snow trails remain session-only visual imprints; the trails are movement traces, not a dedicated prone/body-slide mechanic or true terrain deformation. Tree sway is a lightweight rigid-pivot prototype, not branch-level deformation. Tree snow shedding is a low-count visual prototype; it does not yet deplete branch snow or use persistent accumulation. Forest shelter is a distance-and-upwind-density approximation over the current test forest, not a full aerodynamic or audio occlusion simulation. First-person wind sway is a subtle camera-only prototype; it does not yet physically push the character or include audio occlusion. Breath and goggles are lightweight procedural-mesh prototypes using the engine particle material; their appearance, transparency, screen alignment, and lens readability still require Unreal Editor verification and an authored soft translucent material pass. The goggle frame is a screen-edge approximation rather than a modeled wearable asset. Lake cracks and thickness are gameplay/visual prototypes only: thickness is not a real-world safety model, cracks do not fracture or open the lake, and the audio event route is implemented, but no creaking sound asset is assigned by default. A basic polar sun, sky-atmosphere, skylight, and height-fog setup is included as a lighting baseline.

## Experience pillars

- A seamless, expansive polar landscape: mountains, frozen lakes, glaciers, forests, ice caves, rivers, and coastal ice.
- A coherent weather and wind simulation that drives snow, vegetation, visibility, camera response, and environmental audio.
- Persistent, localised environmental changes: footprints, snow displacement, drifts, fallen objects, and avalanche traces.
- An immersive first-person view with breath, goggles, frost, condensation, and natural movement.
- A quiet, cinematic presentation with a live cabin main menu, an aerial pause transition, and a cinematic credits sequence.

## Technology

- Unreal Engine 5.6, C++ first with Blueprint extension points.
- Native macOS rendering through Apple's Metal RHI.
- Procedural Mesh Component for the initial generated terrain and lightweight snowfall mesh.
- Planned: World Partition / PCG, Niagara GPU particles, material and render-target snow deformation.

## Repository layout

```text
.
├── .github/workflows/       # Validation and macOS build preflight
├── Config/                  # Unreal project configuration
├── Content/                 # Unreal assets (added as the project grows)
├── Docs/                    # Architecture, roadmap, build notes
├── Source/ArcticWilderness/ # C++ game module
└── ArcticWilderness.uproject
```

## Getting started

1. Install Unreal Engine 5.6 with macOS support and the Procedural Mesh Component plugin.
2. Clone this repository.
3. Open `ArcticWilderness.uproject` in Unreal Editor and allow it to generate project files.
4. Generate Xcode project files if prompted, then build the `ArcticWildernessEditor` target.
5. See [Docs/BUILDING.md](Docs/BUILDING.md) for current build limitations.

The project is being developed for native macOS first. Apple Silicon is the initial optimisation priority; Intel Mac support has not yet been declared.

## Performance approach

The first generated terrain uses a modest 65 × 65 vertex grid, with individually animated low-poly tree components. This is a layout prototype, not the final world-streaming or vegetation solution. The long-term target uses distance tiers and GPU-driven effects.

A MacBook Air M1 with 8 GB unified memory should be treated as a constrained test device. Low settings may be possible after optimisation; the highest visual preset is not promised on that hardware.

## Build and releases

- `validate.yml` checks project metadata and required source files on GitHub-hosted runners.
- `build-macos.yml` is a manual build preflight. A GitHub-hosted runner does **not** include Unreal Engine. A real package build requires an authorised Unreal Engine installation and a runner with sufficient memory and disk.
- Stable and Beta releases will use separate GitHub Release channels once signed macOS packages and the updater are implemented.

No downloadable game build is available yet.

## Licensing

The source-code license and the rights to game content are intentionally separate. See [LICENSE](LICENSE). Do not add third-party assets unless their license permits use and redistribution.


### Startup menu status

The project now includes a native C++ startup overlay with **EXPLORE**, **SETTINGS**, and **CREDITS**. Explore enters the live procedural test valley; Settings currently exposes mouse sensitivity, field of view, and overall graphics quality. The cinematic cabin menu environment is still planned work, not included in the current source prototype.


### Cabin menu backdrop

A lightweight runtime cabin set is now spawned near the initial camera view. It includes primitive cabin/roof/window geometry, warm window lights, a rocking-chair animation, simple chimney smoke volumes, and gently swaying tree silhouettes. This is still a greybox backdrop; final art, translucent particle smoke, authored materials, and a cinematic camera sequence are not included yet.


The startup camera now eases out to a wider cabin framing while the menu is open and eases back to first-person when Explore is selected. This uses the player's spring arm; it is not yet a separate Sequencer cinematic.


The startup cabin backdrop has additional porch framing, window crossbars, roof trim, chimney detailing, snow-bank silhouettes, subtle warm-window light flicker, and wind-drifted placeholder smoke. Explore now keeps player movement and look disabled until the camera finishes returning to first person. These remain source-level greybox features pending Unreal compilation and visual testing.
