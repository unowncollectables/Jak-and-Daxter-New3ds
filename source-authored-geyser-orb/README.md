# Original Geyser Rock Precursor Orb assets

The original North American `money-lod0` export contains 134 vertices,
224 triangles, three joints, and the original single-key `money-idle` pose.
This recipe preserves the original diffuse image, its environment-reflection
strength map, and the original environment image. The generated J3DM/J3DA
and those images are private owner-supplied derived assets and are not here.

Use the same verified OpenGOAL v0.3.6 extraction as the Training assets and
point this script at `levels/common/money-lod0.glb`. It needs the existing
original cast packer and its helper libraries on PYTHONPATH. The digest check
stops if an export with different mesh or materials is passed in.

The J3DA contains the original decoded TRS key, not the PS2 raw matrix
streams. The consumer must leave `apply_mtx` off for this standalone pose.
The module is an asset-prep step. Native Orb rendering, its reflective
material, and native collection require separate checks. No new game asset,
binary, scene or screenshot is embedded in this recipe.
