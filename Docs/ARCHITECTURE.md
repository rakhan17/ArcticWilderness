# Architecture

## Guiding rule

Environmental systems share one authoritative weather state. Wind direction, speed, and gust intensity must be read from the same source so snow, vegetation, camera response, and audio remain coherent.

## Runtime modules

| System | Responsibility | Planned implementation |
|---|---|---|
| ArcticWorld | World streaming, biome layout, points of interest | World Partition, PCG |
| WeatherSystem | Regional weather, storms, transitions | C++ state + data assets |
| WindField | Direction, speed, gusts, turbulence | Shared subsystem and spatial field |
| SnowSystem | Falling snow, drift, footprints, high-speed trails, accumulation | Niagara GPU particles, materials, render targets, local deformation |
| IceSystem | Frozen lake surfaces, cracks, thickness cues | Material layers, procedural crack masks, audio events |
| VegetationSystem | Tree sway and snow shedding | Wind-driven material/animation parameters |
| AtmosphereSystem | Polar light, fog, aurora, sky | Sky Atmosphere, volumetric fog, Niagara |
| FirstPersonSystem | Movement, camera, goggles, breath | Character + camera components |
| AudioEnvironment | Wind, snow, ice, wildlife ambience | MetaSounds and attenuation |
| UI | Main menu, settings, pause, credits | UMG / Common UI |

## Current implementation

- `AArcticPlayerCharacter`: first-person camera on a zero-length spring arm so controller look rotation stays separate from local wind-driven camera lean/drift; basic movement bindings, a lightweight breath-puff mesh, a goggles overlay with frost/rim snow/condensation, alternating walking footprints, and high-speed grounded snow-trail spawning.
- `AArcticFootprint` and `AArcticSnowTrail`: non-colliding procedural imprints. Footprints form a compressed sole with a raised powder lip; faster movement forms a shallow trough with powder berms on either side. These are local visual meshes, not physical terrain displacement.
- `UArcticWeatherSubsystem` and `AArcticWeatherZone`: shared weather presets plus registered soft-edged spatial zones. Location queries blend a zone preset against the global state using influence and priority. The test valley spawns a blizzard zone around the mountain and a clear-weather pocket in the lowland. Player wind/breath/goggles, camera-following snowfall, fog target, and snow deposits sample local weather; vegetation continues to use the ambient global wind.
- `AArcticGameMode`: selects the first-person pawn, creates the initial test environment, spawns the central audio environment, and provides a player start when the map has none.
- `AArcticAudioEnvironment`: mixes non-spatial weather-aware loops for exposed wind, forest wind, snowfall, and frozen-lake ambience. It also routes spatial one-shots for snow footsteps/trails, ice cracks, and tree snow shedding. Sound slots are exposed on an audio-environment Blueprint child. The GameMode exposes an AudioEnvironmentClass setting so that configured child is spawned at runtime; no audio recordings or MetaSound assets are bundled yet. See the audio asset pipeline guide.
- `AArcticTestValley`: runtime-generated 1 km² terrain mesh, frozen lake plane, branching movement/stress-driven ice-crack meshes, a temperature-derived illustrative ice-thickness value, low-poly conifer geometry, and a low-frequency regional snow-deposit model. Deposit depth responds to snowfall intensity, cold, wind scour, gust redistribution, and approximate nearby tree shelter. The drift mesh updates in place; it is not physical terrain deformation or persistent save data. `OnIceCrackGenerated` remains a Blueprint event hook for additional surface feedback; the C++ audio environment now receives a spatial ice-crack event.
- `UArcticWeatherSubsystem`: shared wind direction, speed, and gust state exposed to Blueprint.\n- `AArcticSnowfall`: a 420-particle camera-facing snowfall field. It reads the shared wind/gust state and updates one combined procedural mesh; flakes have no individual physics or collision.

The test valley is a geometry/layout greybox with a baseline polar sun, Sky Atmosphere, skylight capture, and height fog. It does not yet contain production landscape materials, realistic trees, physical terrain deformation, ice physics, or a finished cinematic lighting pass.

## First playable milestone: Arctic Test Valley

The current generated layout is the first structural step:

- Rolling terrain with mountain forms and a sheltered basin.
- Frozen-lake placeholder surface.
- A compact procedural conifer grouping.
- First-person spawn point.

The first wind-driven snowfall pass, forest shelter estimate, subtle first-person camera wind response, cold-air breath prototype, first-person goggles frost/snow/condensation overlay, stress-driven frozen-lake crack prototype, and shared regional weather transitions are now present. Spatial weather zones now blend local conditions at query locations. Fog still uses a single global height-fog component, and branch-level weather response, local precipitation volumes, and authored snow/ice materials remain future work.

## Simulation tiers

- **Near:** collision, footprints, local snow displacement, object interaction.
- **Mid:** accumulation, vegetation response, drifting snow, local events.
- **Far:** GPU particles, material effects, terrain silhouettes, low-frequency updates.

Do not persist every snow particle. Persist meaningful world changes such as footprint regions, snow deposits, avalanches, fallen trees, and world-time/weather state.

## Experience flow

### Main menu
A live cabin scene: warm window light, chimney smoke, a gently rocking chair, wind moving trees, and snowfall. Three primary actions only: Explore, Settings, Credits.

### Pause
Escape opens a native C++ UMG pause overlay with Continue, Settings, and Out. Continue restores game input and eases the camera boom back to first person. Settings currently exposes working mouse sensitivity, field-of-view, and overall graphics-quality sliders. Sensitivity and FOV are written to the local Game config; graphics quality is applied through `UGameUserSettings`. Audio, key rebinding, resolution selection, accessibility, and update checks remain unimplemented until their assets/runtime integrations are added. Out opens a separate confirmation view before quitting. The pause widget is constructed in code, so no external Widget Blueprint asset is required.

### Settings
Controls, graphics, audio, gameplay/accessibility, system information, and a GitHub-backed Check for Updates entry. Options must reflect actual platform capabilities.

### Credits
A sequence of changing cinematic landscape shots with timed text fades, ending beneath an aurora.

## Performance

Use scalable effects and distance tiers. The first optimisation target is stable frame pacing on supported Apple Silicon Macs, not a promise that every high-end effect runs on every Mac. The M1 8 GB class is a constrained low-settings test target.


## Startup menu

A native C++ UMG startup overlay is created after the player is possessed. It exposes exactly three top-level actions: Explore, Settings, and Credits. Explore dismisses the overlay and restores first-person movement; Settings reuses the supported mouse sensitivity, field-of-view, and overall graphics-quality controls; Credits opens a simple project credits page.

The current menu is layered over the generated Arctic test valley. The cabin remains a primitive-mesh greybox, but now includes a covered porch, support posts, steps, window mullions/crossbars, chimney cap, and simple snow banks. Warm window lights flicker subtly and the placeholder smoke puffs drift as they rise. Authored materials, particle smoke, interior dressing, and recorded ambience are still outstanding. The menu and settings have not yet been compiled or exercised in Unreal Editor.


### Procedural cabin menu backdrop

`AArcticMenuCabin` is spawned near the player's initial view direction while the startup overlay is open. It currently provides a low-poly cabin volume, pitched roof, front door and window framing, warm point lights, a chimney, simple rising and wind-drifting smoke volumes, a detailed porch/rocking-chair assembly, window crossbars, roof trim, snow banks, and a small group of wind-swaying fir silhouettes. Warm window lights have a subtle independent flicker. These are runtime primitive meshes using engine basic-shape assets; this is a functional greybox backdrop, not finished cabin art, authored smoke particles, or a cinematic camera sequence. The live valley snowfall remains active behind the menu.


### Startup camera composition

While the startup menu is open, the player camera eases backward on its spring arm and rises slightly to frame the cabin from a wider angle. The initial controller view is aligned toward the cabin; the first-person mesh is hidden from the owning camera. Selecting Explore eases the camera back to its first-person position; movement and look input remain disabled until the camera reaches its first-person position. This is a spring-arm camera move, not a separate authored cinematic camera or Sequencer shot.
