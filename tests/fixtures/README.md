# Test fixtures

`export-copy/` contains the Spine Editor's 5.0 feature test exports, copied from `spine-tools/test/export-copy` at
`402b03aadd`. They cover 5.0 features the example projects don't use: groups (clip sources, inverse, luminance, threshold
and softness), shapes with styles, paints (gradients, textures) and strokes (dashes, trims, tapers), scissor attachments,
linked meshes, vertex sources, draw orders, and hold.

`review/` contains:
- `clips.json`: inverse, concave, convex-flagged and inverse-concave clipping attachments, and a slot outside the clip.
- `vertex-sources-range.json`: transform and slider constraints with vertex sources (weighted and unweighted vertices), all
  range constraint kinds with their timelines, and deform.

`paint-offsets/` is a JSON and binary pair: a fill's radial repeat gradient and texture with nonzero setup offsets, all
three offset timelines, and a stroke after the paints with keyed width and color, so misreading the paints' block groups
in binary is detected.

`blend/` contains hand-made fixtures for features no example uses:
- `blend-modes.json`: a slot for every blend mode (multiply2, the special modes with fallbacks and spill, hidden), blend
  amounts, groups with blend modes (combined, hidden, keyed), attachments with their own groups (hidden through a group or not),
  a hidden slot's clipping attachment, and slot and group blend timelines: amount curves (linear, stepped, Bezier), mode
  changes within a curve (the amount is held), fallback and spill changes, keys after the start, and mixing.
  `blend-modes.skel` is the same skeleton in the binary format (with nonessential data), written by hand from the JSON: the
  pair's `SkeletonData` is identical except for color quantization.
- `fill-trim.json`: fill trims (sequential, an offset that wraps the window start to 1, the "trim leaving a dot" case, empty),
  world space (`local: false`) fills and strokes with feathers on a scaled and sheared bone, which change the shape world
  bounds, gradient and texture offsets, and their timelines.

`malformed/` contains invalid JSON that must fail to load with an error, never crash: `\u` without hex digits, and a
backslash at the end of the input. compare-all loads them under the sanitizers in C++ and through spine-c, without
comparing.

All fixtures are 5.0.00 exports without atlases. `tests/java-load-all.sh` and `tests/compare-all.sh` load all fixtures
except `malformed/`, plus the example exports, with the regionless `-` attachment loader.

`render/group-clips.json` is `blend/blend-modes.json` with group clips on its combined groups (`combined`, `keyed`, and an inverse
clip on `inner`), for the renderer benchmark and the Java/TS render command comparison (see `tests/README.md`).
