# R66 — actual original ContextManager custom output pass

Source-only optional correction after recovered normal boot source chain.
Do not alter V17 while built/running. No new media or formats. Actual source
method reconciliation, not a new native guest milestone.

## Original managed source evidence

Independently retraced user-provided original Game.exe and ParisEngine.dll
(MethodDef row numbers):

* ContextManager.get_HasCustomRenderPass #20004: gets CurrentContext,
  null -> false, otherwise invokes virtual Context getter (0x06004DF9).
  Context #19961 returns literal false. Game.exe LogoScreen #1829 returns
  actual CurrentLogo.HD field 0x040015A5. VideoContext #19855 literal true.
  LogoScreen..cctor #1835 constructs actual three authored rows:
  Tribute and Dotemu animated and HD=false; fmod-logo static HD=true,
  duration2, original empty SFX, black clear, scale1, position(0,0),
  Copyright=null, CanSkip=false.
* ContextManager.Render #20067: _loadingThread==null retained separately
  from custom/editor flag. For custom/editor at 0x2e and 0x3b select null
  PostShader and DisplayShader; at 0x48 bypass both source context target
  Push calls. At 0xb7 render current Context only if no load worker, actual
  CurrentContext exists, original FadeState != FadedOut(1). Preserve
  HidePlatformSplash counter, Renderer.Offset=0, RenderOverDrapes branch,
  Continue branch, RenderBehindFade, manager ColorFadeFX, RenderUI. At
  0x3b0 skip source ContextManager target Pop for custom; at 0x498 skip
  ordinary DisplayRenderTarget texture copy. Debug/DLC/cheat tail remains
  after source display branch. Ordinary source shader path unchanged.
* CurrentContext #20011 derives actual ContextInfo.Context. LoadContext
  #20079 pushes actual context row, Init, Reset, Load, RegainFocus, then
  Renderer.Stop at 0x227 before network ReadyUp and thread return. Current
  registry object can be genuine newly loaded row before outer native
  manager current-ID join publication. Getter recognizes exact loaded
  pending worker/ticket/target row or old committed current; does not
  grant Context.Render while worker active.
* Renderer.get_ScreenSize #15526 calls EngineSettings.get_GameResolution
  #18416; actual 480x270 source coordinates, not arbitrary HAL size.
* Game.exe LogoScreen.Render #1833 static HD branch explicitly End,
  calculate GameResolution*actual GameScale, temporarily GameScale=1,
  viewport projection, Begin, scale=viewportWidth/1920. Existing source
  native geometry callback computes normalized coordinates from actual
  viewport/device and retained original texture/scale. Then End/Begin and
  restore previous GameScale/viewport. All three Copyright arrays null.
  Patch supplies actual direct output projection, not fake HD=false.
* VideoContext.Render #19861 actual custom pass only enters GetTexture
  when MediaPlayer State==Playing. Source aspect fit min(ScreenSize/
  Texture.Width, /Height), source center and integer half origin, then
  actual ColorFadeFX.Render. R63 natural EOF publication follows actual
  final source texture submission. No source media clock or sampler change.

## Native selection and verification

original-boot-custom-output-source-pass.opt-in.patch modifies 8 paths
(5 changed C and 3 headers), relative to recovered-base egr-stage / Xbox
native source. Whole ABI-consumer rebuild required (explicit render plan
custom flag and retained owner state). Same actual source root/registry,
actual source virtual getter, outer native lock and source geometry
authorize custom. Separate actual native viewport-sized output carrier
lazily allocated only on reached custom branch; both existing source
480x270 ContextManager targets retained/unchanged. Actual HAL geometry
must match retained source Renderer geometry and uniform aspect. CPU
native renderer transforms existing source coordinates only for this
actual frame/target, renders overlays/fade in source order, and directly
presents completed viewport-size carrier by actual native output presenter.
Native physical scanout carrier represents source direct backbuffer;
no source DisplayRenderTarget texture copy or fake target. At 640x360
carrier color+depth payload 1,843,200 bytes (~1.76 MiB), allocated once.

Exact patch --fuzz=0 private recovery projection and byte compare PASS
all 8 paths. Fresh pinned NXDK i386 COFF PASS all 5 changed C units; final
root actual pending-worker check recompiled. Not actual guest-tested.
No original GPU raster precision parity claim.

Video caveat: physical output 640x360 while native retained source video
representation independently source-qualified 480x270. Existing native
AnisotropicClamp unit guard must not be generically weakened. R66 alone
fails closed on reached non-unit forced sampling. R67 separately reviewed
opt-in narrowly supports existing native one-level magnification. No full
original anisotropic parity, no other media file or fake source state.
