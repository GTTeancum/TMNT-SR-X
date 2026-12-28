# R155 — original ordinary Walk animation read/visit ordering

Independent source-only opt-in on the exact retained first-live selected player source; original authorized Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Method numbers are one-based MethodDef rows and offsets are original method-relative hexadecimal offsets read without executing the original assembly. This correction changes only actual branch-local source animation getter/visit order, not physics, input, combat, or root.

## Walk state chronology checked

Original #9779 Player.StateWalk:
- Enter 0022–0097 invokes original virtual StartWalking, updates actual same body Displacement.Acceleration Z, if not flying updates MaxSpeed Z, original HandleMovementReversal, original HandleMovement(0,true,true), then same actual Sprint.Start(Controller). Current native first-live state has these callback groups, not an independent speed integration.
- Update at 0098 calls virtual UpdateWalking; then actual HandleMovement(dt,true,true), same Sprint.Update(dt,moved), actual GetDirection, original animation correction branch described below. KO, CheckHeroSwap, ShouldDodgeBlockParry, rise/launch/jump, grounded, attack/power/special source branches remain unchanged. Source DoSprintCheck(true) at 0212 always reached if these earlier branches do not consume state. If false and !moved, source then DoSprintCheck(false) at 021f; only when false and actual Sprint.HasFailedToTrigger true (022d) requests state5 at 023e. If moved, source instead continues its existing heavy-input path. These existing native source callback branches match; no extra idle/sprint transition or input visit is added.
- Exit 0297–02c3 uses actual IsTurningAround and NextState !=5 before flip/clear. Existing state code already owns that branch. Prior source inherited predicate, facing and Sprint corrections (R151/R153/R154) remain separate.

## Two precise branch-local animation source reads

Original Player.UpdateWalking #9675 uses actual Animator.Finished first (0006), immediately returns when false (000b). Only true reads actual Animator.CurrentAnimationName and actual retained CurrentCharacterInfo.WalkAnimation.ID (0013–0028). Equal returns; different reads actual source WalkAnimation.ID again (0036) before original PlayAnimation(name,false,1) at 0046. Original Player.UpdateRunning #9677 has the same exact ControlFlow with RunAnimation. Existing shared update_motion_anim initially reads CharacterInfo clip regardless of actual Animator.Finished, then compares animation and may reuse one read. Restore original Finished gate and actual subsequent comparison/repeated source getter. Retain actual usable(b) at entry. No missing clip is inferred or ignored on a branch that reaches its authored read.

Original #9779's later animation correction (00bc–0124) first checks actual IsTurningAround false. Reads actual current clip and actual WalkAnimation.ID; equal skips all remaining corrective animation reads. Only different reads actual current clip a second time and original WalkStartAnimation.ID (00ec–0101). If both differ, it re-reads source WalkAnimation.ID and calls virtual PlayAnimation(name,true,1) at 011f. Existing native walk_state reads both fields before either comparison. Restore original branch-local reads, repeated source getter, original keep=true playback, with unchanged surrounding GetDirection and subsequent input/idle/sprint control. No extra clip is played and no reached source lookup is suppressed.

Actual source ownership already qualifies these calls. Native first-live marvel_stage01_native_first_live.c uses source_actor_live (16–21) for the same native member and scene, actual state/ops and finite Tick delta in source-state dispatch (813 onward); usable (9–15) qualifies same native materialized body, current_character (33–41) verifies actual retained CharacterInfo/HeroInfo and body lease; info_clip (367–372) requires the actual typed source field and exact current source info. Real actual native Animator state/name and animation callback are on the same retained Character body, first-live PlayAnimation (358–365) calls actual common actor play. Original input/source room callbacks are unchanged. No new AnimationID lookup or fallback; this patch addresses only existing source names and actual Finished bool already used.

## Exact standalone and composed proof

One-file marvel_stage01_native_first_live.c predecessor Git blob 21b8d1058e955b390b41633ee803fa6f1bc4db8e / SHA256 7d8749e0fa9bdce5bbe4f0ac30620c832f2826782eb5349d5c020c87f0259859.
Optional walk-animation-source-order.opt-in.patch SHA256 14483386361f518903558df896c0615c1aa0fba973d0bae0b2e9ef0fb53b9a6b.
Patched Git blob c6dfd482f1f9a9449cb8558549bf66d62bc1ea8f / SHA256 62daba6103d56eaf304dbb3fc191023310961b2331d621800b39a59bb579314d.
Exact independent replay 2 hunks, no offsets/fuzz, byte-for-byte equal.

Composed on fresh exact original two source files R151→R153→R154→R155, no conflict or fuzz; earlier R153/R154 expected context offsets (+6/+3) only, R155 applies without offset:
- first-live Git b3e87fbea8a8c81408a17c922c3f78fe3017936d / SHA256 3817fb0f37e4b143bb11db8f11854c8a72ed145859d6033e4c83a63c3da8a327.
- source-runtime unchanged R151/R153 composition Git f6d589734640413b4a2df9f941cff7aef190a107 / SHA256 342cd60accec8605b60b4e2b9c884d5ab2509a0234e752012bb2ea7372d4f13f.

Supplied exact excerpt host C callback-order fixture with warnings-as-errors + UBSan: 18/18 standalone and 18/18 combined. Checks actual local branch semantics for unusable guard, unfinished/finished, matching/different clip, walk vs run field, actual repeated getter order, unknown reached getter failure, playback failure, turning guard, and original corrective keep=true. Unit values only, no product player/actual input or real game execution. Earlier composed R151 30/30, R153 12/12, R154 16/16 fragment fixtures remain passing.
    python3 verify-walk-animation-fragments.py /path/to/patched/marvel_stage01_native_first_live.c

No entire native translation unit compile/link, root activation, actual actor, simulation/input, guest or held startup work. No gameplay milestone is claimed. Existing genuine selected-product source ownership remains mandatory before activation.
