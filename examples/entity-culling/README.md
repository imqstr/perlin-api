# Entity Culling

Leaves out actors and block entities (chests, signs, heads) that stand behind walls, so the game does not draw what you cannot see anyway.

Every frame the mod does three things:

1. `cull_actors_get` and `cull_block_entities_get` give every box that could be drawn.
2. `cull_boxes_test` with `occlusion` on tells which boxes are hidden behind full opaque blocks. All boxes go into one call.
3. `cull_actors_set` and `cull_block_entities_set` leave the hidden ones out.

Something has to be out of sight for five frames before it is left out, and it comes back in the first frame it is visible again. The lists have a lease of ten ticks (half a second), so everything is drawn again when the mod stops.

Hidden actors still move, make sounds and can be hit. Their name tags stay.

Build it like any other plugin: `cmake -B build` with the wasi-sdk toolchain file, then `cmake --build build`, and put the `.perlinmod` file into the `mods` folder.
