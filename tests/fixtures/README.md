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

`malformed/` contains invalid JSON that must fail to load with an error, never crash: `\u` without hex digits, and a
backslash at the end of the input. compare-all loads them under the sanitizers in C++ and through spine-c, without
comparing.

All fixtures are 5.0.00 exports without atlases. `tests/java-load-all.sh` and `tests/compare-all.sh` load all fixtures
except `malformed/`, plus the example exports, with the regionless `-` attachment loader.
