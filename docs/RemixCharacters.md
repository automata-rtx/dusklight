# Bulblin replacement inputs

[Ordinary E_RD bodies](../src/d/actor/d_a_e_rd.cpp) have two independent pose consumers.

## Live rendering

Check the ordered 26-joint rig, 41 envelopes and body layout in `tagBulblinBody` before marking the instance's shape packets. [Bit 28](../src/dusk/bulblin_skin.hpp) marks a body packet. Its owner ID distinguishes live actors. Keep equipment separate and validate other rigs before extending coverage.

Both draw paths use [drawTaggedShape](../libs/JSystem/src/J3DGraphBase/J3DPacket.cpp). Each covered section supplies all 26 presentation transforms in source order, world joint multiplied by inverse bind. The actor placement is already included. The stable slot order is `eye`, `rd_skin`, `rd_suso`, `rd_bow`, independent of packet order. The equipped bow remains separate.

## Offline recording

Set `DUSKLIGHT_BULBLIN_POSES` to a fresh file for simulation-time recording. Pair it with the matching local `rd.bmd` through the umbrella tools. Leave it unset for normal play and benchmarks because the recorder flushes each submission. Keep recordings, meshes and exported mods local.

[Character replacement guide](https://github.com/automata-rtx/Dusklight-RTX/blob/main/docs/rendering/CharacterReplacement.md)
