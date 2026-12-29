# Frustum Culling

Works out by itself what the camera can see and leaves out the rest: actors and terrain sections (cubes of 16 blocks). The game does this too, so the number of drawn things in `cull_stats_get` stays the same with this mod and only the hidden ones rise. Use it as a starting point for your own rules, for example a shorter view to the sides.

Every frame the mod does three things:

1. `cull_view_get` gives the camera and its six planes.
2. `canSee` tests a box against the planes. When even the corner farthest along a plane is outside of it, the box is out of view.
3. `cull_actors_set` and `cull_sections_set` leave out what is out of view.

Two details matter:

- The view is the one of the last frame. The mod keeps things that are only a little outside, or fast turns would show holes at the edge of the picture. Make `kMargin` and `kMarginPerBlock` larger if you see holes.
- A hidden section throws no shadow. Sections closer than `kNear` stay, so shadows around you do not disappear.

Build it like any other plugin: `cmake -B build` with the wasi-sdk toolchain file, then `cmake --build build`, and put the `.perlinmod` file into the `mods` folder.
