# R69 optional exact original Main cursor/notification noarg Animator draw
Separate source-only successor to R67 original full Main selection draw.
No V32 source/live guest alteration, source UI action, user input, consent,
save write, selected HeroInfo, or extra guest. All active Main-only
regression source stays unchanged.

Original ParisEngine #16919 Animator2d.Render() loads literal float0 and
calls #16920 Render(float), then #16927 uses actual current source
position/animation/frame/texture/palette/flip/color/scale/rotation.
#16996 Animator2dData.Render forwards its actual layer-depth argument9
to Renderer.DrawTexture (0x14d/14f), #15565 passes float position and
actual layerDepth argument9 to SpriteBatch.Draw. Source noarg numeric
priority0, NOT inherited selection text depth or inverted/named default.
Original #18628 actual RenderPriorityManager assigns
Clamp(1.f - index*(1.f/count),0,1); current source named native depth
mapping has same orientation, but that named lookup is not reached
by noarg Animator.Render. Original #15549 Renderer.Begin SpriteBatch
sort0 Deferred, AlphaBlend, PointClamp, DepthStencilState.None for
actual ordinary menu context. Ordered submissions; native existing
ordinary Context renderer C3D_DepthTest(false,...). #16904 SetPosition
and #16892 Position2D setter write actual float pose, #16891 literal
field getter; no floor or rounding. Original main StateMainMenu #1870
assigns GameColors.MainMenuSelection #6 literal White, same actual
authored CursorColor; notification Animator constructor default White.

Existing stock animDrawFrameColored pixel helper floors each piece
and clips to 400x240 (3DS stock viewport), unacceptable for fractional
source slide and source 480x270 menu positions. Opt-in new native
function only under TMNX_MARVEL_ORIGINAL_MENU_ANIM_DRAW, existing
stock draw/geometry/cull code unmodified. Same actual v4 retained
source current prepared clip/frame/one source piece, single variant,
source paletteRows0 with one actual native GPU_L4 indexed palette group0,
same real resident sheet and palette. Native fractional placement
left=x+original offX, top=y+original offY, passed unchanged to actual
C2D.DrawImageAt native source target. Exact numeric depth0, no pre-cull.
Existing native physical target raster clips to its actual logical
W/H; new source adapter proves original retained logical 480x270,
actual current retained original post/display target, no custom
projection, same current frame/exclusive target. No simulated frame.

Independent Asset actual physical V32 approved package readback:
Common/Cursor exact original329B and native2840B TANM, one sheet
1153B/256x32, Cursorarrow clip4 global frames8..15 each 0.06s;
original frame rects (-5,-6,13,13),(-5,-5,13,11),(-5,-4,13,9),
(-5,-2,13,5),(-5,-1,13,3),(-5,-2,13,5),(-5,-4,13,9),(-5,-5,13,11).
Each exactly one native piece with frame rect offset and size,
actual sheet atlas placements independently verified, no same-frame
overlap, zero source messages. Notification exact original97B/
native1217B, single clip0 frame0 duration0.1, rect(-4,-6,9,12),
one actual sheet16x16 piece atlas(1,1,9,12), same offset, no messages
or overlapping pieces. Both actual native format10 GPU_L4, group0,
paletteRows0, single variant, existing approved native package,
no conversion. New direct function intentionally restricts to that
source-proven one-frame-piece geometry and same actual ready sheet.

marvel_product_main_selection_native_anim direct future root callback
for R67 same actual retained current Main/Story selection draw, actual
same current source frame and original native owner, requires exact
independent native cursor Animator and same retained lease/clip and
actual stored current cursor source pose; or actual Main Extras row2
notification only after original actual flag owner proves live
HasNotification and not Disabled, same original Notification ctor
Animator/lease and actual right-aligned source position (+5,-10).
Retains actual per-notification source Animator2d.SetPosition backing
in its independent owner. Native current frame/palette/source texture
variant exact, prepare actual source clip and existing sheet usage;
no duplicate animator or source selection. Original notification
source animator Tick remains separate original SelectionItem.Tick
#2264 reached from SelectionMenuControl.Tick #15418, not simulated by
render. Future root actual occurrence and actual notification flags/
full Main section input/state authority remain mandatory, not stubbed.
No current accepted persisted source Save path, so R67 still fail closed.

Verification: exact three-file no-fuzz source patch on actual V32,
native NXDK i386 COFF3/3 new renderer, adapter, original native
MainServices with new source per-item pose fields. Host pure original
fractional source placement/depth0 arithmetic 3+/6- UBSan PASS
(including right/bottom positions beyond stock 400x240). No guest,
source action or synthesized frame. Any eventual full product ABI
consumer rebuild must select new explicit macro/source C/H and R67.
