# R151 — inherited ordinary selected-player predicate on the first movement path

Independent source-only opt-in, not an activated native root or guest run. Original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Original MethodDef rows and hexadecimal method-relative IL offsets below were read without executing the assembly.

## Concrete control-path gap

Player.StateIdle #9778 first visits original virtual UpdateIdle and IsActivePlayerObject, then genuine Animator and Sprint.Update, then IsKO/HasControl. Its normal HasControl branch invokes #9678 CheckIdleInputs at 0263. Original #9678 performs CheckHeroSwap followed by ShouldDodgeBlockParry at 000a, even when there is no requested action. If ordinary branches do not transition, source SelectMovementState(dt,false) at 0107 invokes HandleMovement and conditionally moves to state6. The state6 update #9779 similarly runs actual UpdateWalking, HandleMovement, Sprint.Update, GetDirection, and source animation branch, then again visits ShouldDodgeBlockParry at 0144. Thus an unavailable late predicate here can stop ordinary real neutral/first movement before any positive dodge command. It must not be suppressed on the assumption that no command arrived.

Original #9634 ShouldDodgeBlockParry gates authority, IsKO=false, not doing room exit, HasControl, virtual ground, no GrabTarget (0001–0030). It calls virtual CanDodgeBlockParry #9635 at 0033, then original slot5 IsBackBufferActive(false) at 003f, slot4 IsBackBufferActive(true) at 0049 only if slot5 false. #9648 consumes an active slot only on true clear argument. Base #9635 excludes states21/25 (grab predicate #9489) and state13 (rising predicate #9502), so these gates permit the base virtual for actual ordinary state5/6/7, subject to the surrounding original checks.

Fresh TypeDef/MethodDef inspection:
- Player TypeDef396, base Character; #9635 flags 0x01c6 (newslot virtual).
- WebUsingPlayer400 inherits Player396. Venom401 and Spiderman402 inherit WebUsingPlayer400. None of these three TypeDefs declares CanDodgeBlockParry or an explicit MethodImpl override of #9635. Both actual web source types inherit Player's method.
- CaptainAmerica394 inherits Player396 and declares actual virtual override #9381 flags 0x00c6, which checks actual HasShield (#9367 tests its retained shield projectile reference null) before the base call. This is a distinct future source requirement; no shield approximation or changes to the existing non-web branch in this patch.

The existing product source experiments/marvel/marvel_stage01_native_hero_class.c Git blob ba01e8e89e516deb40fe4702101d57d37ebea0e9 registers Spiderman and Venom with exact body template keys and INIT_WEB, and each source state5/6/7 handler is Player.StateIdle/Walk/Sprint. Its class-spec function (699–707) checks actual decoded body type, exact source actor-template key, actual web-using and rope class shape. The materializer retains this class spec and has_web derives from the authenticated body input's has_web_rope (materializer blob 84fb167791be2e09023f9ea3d65b3d4141d26e96 lines728/741/878). No new class or guessed actor identity.

The inspected actual selected runtime marvel_stage01_source_hero_runtime.c predecessor blob e4db41fc1b41e1691a78e5353fcc5dee55c1fff2 lines632–668 already checks actor_live, authority, actual selected PlayerInfo/HeroInfo health/control, room, original ground, grab target and ordinary state. However line665 unconditionally sends any rope-body case to the generic later input predicate; the selected class's inherited original base is already implemented by the existing slot5/slot4 check and consumption. Note rope presence includes original chain class, so blanket removal is not qualified.

## Narrow opt-in

The one-hunk web-base-dodge.opt-in.patch replaces only the broad has_web break with exact MARVEL_BODY_TEMPLATE_SPIDERMAN and MARVEL_BODY_TEMPLATE_VENOM checks against the retained selected body plan's decoded source type. Every surrounding original proof, current actor, authority, ground, action-slot and state condition remains unchanged. Other rope types and nonordinary states still require their existing provider. This is not a workaround for a cutscene lock/ground/owner/input denial; it removes an unsupported delegation where original source has no override. It does not alter active-set/input scanning, synthesize any edge/action, add combat state handlers, change CaptainAmerica or chain handling, or bind a root.

For context the current native first-live source already implements ground movement #9630 source branch, current retained actor and CharacterInfo speed caps, facing and reversal; its source-runtime hooks require genuine input direction/sprint/action providers. Verified product_hero_input.c blob 3dfb3209275cb838ab1634391ba0c770f2a5f9b6 qualifies same selected source controller, accepted persisted Save and published room under exact fixed context visit. This patch does not replace any of those requirements, resolve a missing real provider, claim actual movement, or change previously audited flight/ground work. Original actual sprint state #9780 remains separate with its genuine Sprint helper/source state branches.

## Exact isolated validation

Predecessor Git blob e4db41fc1b41e1691a78e5353fcc5dee55c1fff2 / SHA256 e492c7a4580b105081bae79336fc36f996fb8f02960a0c623d51a438be941f30.
Patch SHA256 c6719aa5498c302260dcc27c4c54100e0ead0999d33d3e8822980a35549a19f2.
Patched single C-file Git blob 1819db7f0dae7e55340513239ae53d049d5db30c / SHA256 f4eae9cc084553ec9fa5e801df1da8aa019123c1519acc04b73777379b01bafe.
Exact patch application with --fuzz=0 on independent predecessor copy: one hunk, no offset, output compared byte-for-byte. Source enum predecessor header blob 6cac3258d54e39842cfad355779a854dd4438eb3 / SHA256 0328a2bb742ba29771aa680b68040ac07b58ed46225eb212ce13cd54ae867707.

Host unit fixture script extracts the exact patched routing fragment and actual enum declaration from supplied source files, compiles C with -Wall -Wextra -Werror -fsanitize=undefined, checks 15 enum types × rope false/true = 30/30 (base route only exact two when rope true; unaffected existing route for rope false). The fixture creates no product actor/actual player, raw or simulated input, gameplay, root or native target, and is not an entire source translation-unit/native compile:
    python3 verify-web-class-branch.py /path/to/patched/marvel_stage01_source_hero_runtime.c /path/to/marvel_stage01_body_template_input.h

No original assembly execution, native full object build/link, selected room activation, guest run, actual input, gameplay, screenshots, assets, or held verification. This source-only optional patch should be considered only against verified selected-body predecessor and real root callback evidence.
