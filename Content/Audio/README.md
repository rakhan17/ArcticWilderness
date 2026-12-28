# Arctic Wilderness — Audio Asset Pipeline

This folder is the destination for original, licensed, or properly cleared audio assets. **No audio recordings or Unreal .uasset MetaSound files are bundled yet.** The C++ mixer is ready to consume assets, but channels with empty sound slots remain silent.

## Runtime routing

AArcticAudioEnvironment exposes these sound slots on a Blueprint child:

| Slot | Type | Suggested content | Runtime behaviour |
|---|---|---|---|
| OpenWindSound | Loop | Wide open polar wind bed | Follows local wind speed and gusts; reduced by forest shelter |
| ForestWindSound | Loop | Wind filtered through dense conifers | Follows forest shelter and wind exposure |
| SnowfallAmbienceSound | Loop | Fine snow hiss / distant blowing powder | Follows local snowfall intensity |
| FrozenLakeAmbienceSound | Loop | Low ice resonance / distant lake groans | Fades in near the test lake |
| SnowFootstepSound | One-shot | Compressed powder footstep | Triggered by walking footprint events |
| SnowTrailSound | One-shot | Continuous short powder scrape | Triggered by fast grounded movement intervals |
| IceCrackSound | One-shot | Sharp ice tick with a low resonant tail | Triggered when a procedural crack is generated |
| TreeSnowSheddingSound | One-shot | Snow clump sliding and falling from branches | Triggered during stronger gust shedding |

Loop assets should be seamless and have no baked-in long silence. One-shots should have sensible headroom and avoid clipping.

## Recommended folder layout

Create these folders in Unreal Editor:

- Content/Audio/MetaSounds/
- Content/Audio/Ambience/
- Content/Audio/Footsteps/
- Content/Audio/Events/
- Content/Audio/Wildlife/
- Content/Audio/Menu/

Suggested asset names:

- MS_Arctic_OpenWind
- MS_Arctic_ForestWind
- MS_Arctic_SnowfallBed
- MS_Arctic_FrozenLakeBed
- S_Arctic_Footstep_Snow
- S_Arctic_SnowTrail
- S_Arctic_IceCrack
- S_Arctic_TreeSnowShedding

## Blueprint wiring

The C++ GameMode now exposes AudioEnvironmentClass so the audio actor can actually be configured rather than always spawning the native class with empty slots.

1. In Unreal Editor, create a Blueprint child of AArcticAudioEnvironment named BP_ArcticAudioEnvironment.
2. Open Class Defaults and assign the eight sound slots listed above. Loop slots should reference looping Sound Waves or MetaSound Sources; event slots should reference one-shot Sound Waves or MetaSound Sources.
3. Create a Blueprint child of AArcticGameMode named BP_ArcticGameMode.
4. In its Class Defaults, set Audio Environment Class to BP_ArcticAudioEnvironment.
5. Set the project's Default GameMode to BP_ArcticGameMode in Project Settings → Maps & Modes, or assign it to the test map's World Settings.
6. Confirm audio assets are included in cooked builds and their source licenses permit redistribution.

If the GameMode class is not switched to the Blueprint child, the native fallback mixer will spawn with empty sound slots.

## MetaSound design recipes

These are authoring specifications, not generated Unreal assets.

### Open wind loop
- Use a low, broad filtered-noise layer plus a quieter high-frequency air layer.
- Modulate filter cutoff and gain slowly; avoid obvious periodic looping.
- Expose optional intensity and gust controls if the MetaSound will be reused elsewhere.
- Render a seamless loop; keep transient gust swells subtle because the C++ mixer already responds to gust strength.

### Forest wind loop
- Use a distinct forest recording or source, not merely a louder open-wind loop.
- Reduce high-frequency energy, add irregular foliage movement, and keep branch creaks sparse.
- The C++ mixer attenuates this layer according to the forest-shelter estimate.

### Snowfall loop
- Use a quiet fine-grain granular/hiss texture with occasional soft near-field flakes.
- Avoid loud isolated crackles; this is a continuous bed, not a blizzard impact effect.

### Frozen lake loop
- Use sparse, low-level tonal resonances and distant ice movement.
- Keep sharp cracks out of the loop; those are discrete one-shot events.

### Footsteps and interaction one-shots
- Build several variations for each footstep surface and randomise pitch slightly.
- Keep the trail scrape short and low in the mix so it does not sound like a vehicle skid.
- Ice cracks should have a sharp initial tick, a short brittle rattle, and a restrained low-frequency body.
- Tree shedding should sound soft and powdery, not like falling rocks.

## Recording and licensing rules

Prefer original field recordings or assets with explicit commercial redistribution rights. Keep attribution and license files alongside third-party sources. Do not commit ripped game audio, movie audio, or unlicensed sound libraries. Preserve source WAV files outside the cooked game when appropriate and import compressed runtime versions through Unreal's normal audio pipeline.

## Current limitations

- No sound recordings or MetaSound .uasset files are bundled yet.
- The mixer currently uses a shared non-spatial loop mix; true occlusion, reverb zones, HRTF/spatial audio, and per-biome audio emitters are future work.
- Forest shelter is an approximate local cover value, not a full acoustic propagation model.
- Audio has not been auditioned or mixed in Unreal Editor. Tune levels on real speakers/headphones before treating defaults as final.
