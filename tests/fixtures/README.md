# Test fixtures

`export-copy/` contains the Spine Editor's 5.0 feature test exports, copied from the editor repository's
`spine-tools/test/export-copy` at `402b03aadd`, where they are used by `ExportCopyTest`. They are exported as
`"spine": "5.0.00"` JSON only (no `.skel` yet) and have no atlas.

They are small, atlas-less fixtures for 5.0 features the example projects don't use: groups (clip sources, inverse,
luminance, threshold and softness), shapes with styles, paints (gradients, textures) and strokes (dashes, trims, tapers),
scissor attachments, linked meshes, vertex sources, draw orders, and hold.

`review/` contains two fixtures hand-made by the reviewer of the spine-cpp 5.0 port (5.0.00 JSON, no atlas):
`clips.json` covers inverse, concave (decomposed), convex-flagged and inverse-concave clipping attachments and a slot outside
the clip; `vertex-sources-range.json` covers transform and slider constraints with vertex sources (mixed weighted and
unweighted vertices), range constraints of all kinds with their timelines, and deform.

`malformed/` contains invalid files that must fail to load with an error, never crash: compare-all loads them under the
sanitizers in C++ and through spine-c, and doesn't compare them. They reproduce JSON string escape overflows: `\u` without hex
digits, and a backslash at the end of the input.

`tests/java-load-all.sh` and `tests/compare-all.sh` load every other `tests/fixtures/**/*.json` and `*.skel` with the regionless
`-` attachment loader, in addition to the example exports.
