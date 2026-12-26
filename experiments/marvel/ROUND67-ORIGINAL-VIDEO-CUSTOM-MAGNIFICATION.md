# R67 — bounded retained native Video custom-output magnification

Parent-approved separate source-only opt-in after R66. Not live V17
mutation. No new conversion, media generation, physical sample substitution,
or synthetic music/frames. No source Video guest execution reached in
this round; no normal title/consent/gameplay claim.

## Exact source and backend boundary

Original ParisEngine VideoContext.Reset #19858 and RegainFocus #19859 set
actual Renderer.ForcedSamplerState=AnisotropicClamp; independently
recovered source R48 re-applies same actual owner. Uninit/LoseFocus clear
the original state. VideoContext.Render #19861 draws actual
MediaPlayer.GetTexture at source aspect fit/center, 480x270 logical
Renderer.ScreenSize (GameResolution #18416). Custom pass skips source
ContextManager display target (R66). Actual original video 1920x1080;
approved existing native artifact uses retained source-qualified 480x270
one-level ETC1 representation. No change to bytes.

Actual Xbox video backend here is CPU C2D/C3D compatibility raster, not a
native NV2A texture shader. Actual textures.c: C3D_TexInitWithParams
accepts maxLevel==0 only, C3D_TexSetFilter stores GPU_LINEAR or GPU_NEAREST,
render.c uses existing bilinear/nearest samplers. Exact original
full-resolution anisotropic minification/mips cannot be asserted.
Dedicated adapter limited to uniform output magnification of actual
existing native video level, with native bilinear/clamp. Original source
ForcedSamplerState identity/lifecycle unchanged. No false full-resolution
original anisotropic filter parity.

## Narrow actual operation

original-video-custom-output-magnification.opt-in.patch after R66.
Actual source marvel_stage01_native_opening_video_draw() independently
authenticates current source Video render and retained proof, frame,
texture, source aspect-fit operands. Only in reached custom output,
source logical480x270, actual native visible480x270, scale1, invokes
dedicated native full image draw. Native backend further requires current
actual forced source sampler context id, live custom target/scale>=1,
exact ETC1 texture and full visible subtexture (not padding), native
GPU_LINEAR filter and exactly one draw per custom output frame. Actual
queue synchronously flushes before/after special draw. No arbitrary
generic forced-sampler state toggle. Actual draw geometry, state,
no flips/rotation, full target, source dimensions and matching texture
independently checked at raster visit. Existing alignedPaint bilinear
samples actual decoded native texels, clamps actual visible 480x270
extent (not power-of-two padding), matching Clamp for this retained level.
Other transformed forced-sampler draws remain sticky faults, no unsupported
minification, rotation, mips, unrelated textures or source UI relaxation.
Ordinary unit-equivalent source scope retains previous path.

Original source shader operations, source media clock/audio queue, source
frame hash and natural EOF/Stop unchanged. R63 render hunk is selected
predecessor. R64 retirement can be applied independently with exact patch
order. No independent scoped boot or source rendering proof.

## Verification

* Four-path patch --fuzz=0 private recovery projection byte equality PASS
  after R66. Actual two changed C modules (render.c,
  marvel_stage01_native_opening_video.c) fresh native i386 COFF PASS.
* verify_original_native_custom_video_projection.c source-only HOST
  fixture: actual recovered Xbox render.c, textures.c, lz11.c and native
  aligned sampler with UBSan; synthetic ETC1 test blocks and fixture
  hardware stubs (clock/presenter/data/audio service). No proprietary
  game asset, source frame, Xemu or synthetic screenshot. Actual fixture
  640x360 all 230,400 pixels exact expected visible clamp color including
  right/bottom padding sentinel; wrong owner, malformed source subrect,
  duplicate draw and minification rejected. Ordinary 480x270 target and
  identity presenter unchanged; generic transformed forced sampler still
  sticky fault. UBSan PASS.
* Host compile: cc -std=gnu11 -O1 -g -ffp-contract=off
  -fsanitize=undefined -fno-sanitize-recover=all -ffunction-sections
  -fdata-sections -DTMNX_MARVEL_ORIGINAL_FORCED_SAMPLER, include private
  patched T/xbox/render, actual X/render and X/include, actual S/include
  and S/source and NXDK_DIR/lib; compile fixture + patched T/render.c
  (T/xbox/render/render.c) + actual X/render/textures.c and S/source/lz11.c,
  -Wl,--gc-sections -lm. X = recovered Xbox native source, S = recovered
  native stage. Pinned NXDK include only for public-domain debug glyph
  header. No proprietary media in fixture.

Actual normal V17 solely Xbox builder's responsibility, not mutated or
delayed by this future candidate.
