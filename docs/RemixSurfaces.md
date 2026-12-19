# Room surface hints

In [J3DPacket.cpp](../libs/JSystem/src/J3DGraphBase/J3DPacket.cpp), `roomSurfaceFamily` matches exact material and bound base texture pairs for rigid DX9 room geometry. Both draw paths scope the hint to the shape. Aurora validates the live GX state before forwarding it. The runtime uses it only for legacy fallback materials.

Keep the list small. Confirm auxiliary layers and both names against a real model before extending it. Terrain blends, emissives and authored vertex colors have separate handling. A shared name or a bright texture alone is insufficient evidence for a material type.

See the [surface survey](https://github.com/automata-rtx/Dusklight-RTX/blob/main/docs/rendering/SurfaceSurvey.md) for coverage, exclusions and comparisons.
