# R38 — explicit native RCF1 repeat-frame caller

Apply the R36 actual source-camera/Fader patch to the coherent V8
`egr-stage` native source. Apply
`original-repeat-composed-frame-builder.opt-in.patch` to its separate
recovered private builder root (which contains build.py and
experiments/marvel/owned-load-local/marvel_data_load.c).
Both patches dry-run exactly without fuzz. Patched builder Python syntax
and patched actual native caller NXDK i386 syntax PASS.

Use the same prior actual V8 repeat source arguments plus the explicit
`--full-repeat-frame` option (not --full-room-draw or any Hero flags).
All actual full-room-draw source modules already exist in the coherent
V8 staged tree. Recompile every native object whose source/headers or
macro build mode changed; do not reuse stale ABI/renderer objects.

The existing RCF1 current camera Fader proof requires original 480x270
viewport, authentic second source FadeFX.Reset clear, actual unchanged
camera, static/live pixel difference and actual completed-frame present
without a raw bypass. Only the final genuine composed target is presented.
It is scoped world+Fader, not normal source HUD, selected roster/Story
or gameplay.

Native record extends prior CBF_BASE+224 words to CBF_BASE+248.
The original V8 lifecycle receipt stays intact.
- +224: RCF1 magic (0x52434631)
- +225..229: actual camera / second source camera / raw changed /
  clear Fader composed / final actual target presented
- +230..232: native static / live / final checksums
- +233..234: actual native nonbackground/nonblack pixel counts
- +235..239: actual camera x/y/width/height/zoom float words
- +240..241: actual source character and camera/control draw visits
- +242..245: source FadeState / intensity / unchanged / raw presented
- +246: live exact extra draw stage
- +247: actual black Fader compositor gate

No normal composed-frame guest proof until this distinct native candidate
returns actual LOAD, these exact receipts, and real guest screenshot.
No private art, converted assets, binaries or original audio in this source.
