# Spine shaders

The Spine skeleton renderer's shader programs for each shading language. Do not edit these files: the GLSL source is in `spine-libgdx/spine-libgdx/assets/com/esotericsoftware/spine/render` and is copied to `glsl`, where `raster.frag` includes `raster.inc` (expand `#include` before compiling; the translations are expanded). Host shaders call `raster.inc`'s functions to follow the raster contract, and define `shade` for `vector.frag` and the composites with `SHADE`. Shade either every color pass with composites unshaded, or only the main pass with composites shaded; see the `RenderCommands` program docs. HLSL (shader model 5.0), MSL, and WGSL are generated from the `#version 450` + `UBO` form compiled to SPIR-V, with SPIRV-Cross and naga.

Files are named `<program>.<stage>.<language>`, where the program name includes its variant defines, eg `raster-group-clip-preblend` is `raster.vert` and `raster.frag` with `WINDOW`, `GROUP_CLIP`, and `PREBLEND`.
