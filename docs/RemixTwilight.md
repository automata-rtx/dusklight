# Twilight inputs for Remix

Use the [coordinated guide](https://github.com/automata-rtx/Dusklight-RTX/blob/main/docs/rendering/Twilight.md) for comparison settings, artist data and cross-repository tests.

* Bracket both sky lists using the resolved dark-world state, even in rooms with empty lists. In `drawVrkumo`, only the Remix colour pass needs all cloud directions. Group the colour pass by its three existing texture slots when Aurora reports a sky probe. Preserve the per-cloud alpha, vertex order, reflected copies and original sun depth pass.

* Use active world state from `dKy_darkworld_check()`. Let `d_stage.cpp` resolve the environment through EVLY. A stage name, a forced layer or suppressed sun alone cannot identify active Twilight.
* [dKy_setLight](../src/d/d_kankyo.cpp) submits the current room's first six light records in slot order, matching the GX cap. Skip black and switched-off entries without compacting the palette. Read the resolved palette, background influence, room vectors and switches every frame. Keep the actor fixtures independent. Wolf Senses clears the room palette. Sun and moon stay suppressed.
* [Light policy](../src/dusk/twilight_lighting.hpp) uses world position, cone, attenuation and mean player spawn. Valid spotlights use shaped spheres. Local sources use per-receiver falloff. Remote sources retain the outdoor upper/lower or indoor treatment. Keep these decisions independent of stage names. The 0.99999 reference brightness means the raw GX radius can be much smaller than the half-intensity distance.
* [Actor lights](../src/dusk/actor_lights.hpp) follow the active alpha-254 camera source. Preserve the game's exceptions and leave alpha 253 alone. Only the sphere approximation adjusts its indoor distance and compensates for distance to the player.
* [Room creation](../src/d/actor/d_a_bg.cpp) marks rigid instances on shape packets. [Submission](../libs/JSystem/src/J3DGraphBase/J3DPacket.cpp) samples the realm again and brackets eligible shapes for Aurora. Keep the marker independent of the architectural normal option. Water and terrain overlays retain their own paths.

Leave authored ambient deferred. Check Zora's Domain for a near-vertical spotlight, the Palace entrance for environment 0 without camera fill, and Kakariko inn for five room lights alongside actor fixtures. When checking an area, record stage, room, actual world state, layer, environment layer, spawn, camera and weather. Compare the same scene with the original backend. A blank profile can select the wrong story phase or leave Link human.
