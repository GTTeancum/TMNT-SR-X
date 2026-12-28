# R156 — original Idlewait/SprintStopAnimation branch-local read

Final independent source-only opt-in in this ordinary movement set. Original authorized Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Method numbers are one-based MethodDef rows; offsets are method-relative hexadecimal from read-only original IL inspection, no raw bodies or asset data included.

## Actual early Idle chronology

Game #9778 Player.StateIdle update at 01c8 first calls original virtual UpdateIdle, discards its returned bool, checks actual IsActivePlayerObject and requests state40 if false but continues this source visit. Original #5567 UpdateIdle compares actual current clip with virtual IdleAnimName, returns true on differing unfinished clip or plays original idle on differing finished clip; #5566 StartIdle compares and plays as needed. Existing native helpers return operation success, and the original UpdateIdle boolean is unused by this source caller. No speculative helper redesign here.

#9778 continues with actual Animator.Finished (01ea), then, only when true, compares current animation name to Idlewait at 0201. Equal goes straight to actual IdleAnimName play at 022a–0237. Only if different does it read the current Animator name again and original retained CurrentCharacterInfo.SprintStopAnimation.ID at 0208–0223, and compare; equal then shares the idle play. The original subsequent Sprint.Update(dt,false) at 0244, KO/Kill test, actual HasControl and source CheckIdleInputs(dt,false) or EndIdle are unchanged. Current early Idle/Sprint/ordinary input/state ordering matches the audited source beyond the narrow branch below.

Existing native first-live idle_state read SprintStopAnimation before testing Idlewait even when original source does not access that field. It had the same actual retained Animator and info_clip callback, but wrong branch-local lookup sequence. The optional one-hunk patch first evaluates actual Idlewait name, only on false reads actual current Animator name and original SprintStopAnimation field, then uses the same existing idle play helper. It preserves reached field failure, real play error, actual current clip comparison, and existing original first-live source/actor/CharacterInfo ownership guards. No invented clip, source getter fallback, simulated input, or new state transition.

Actual native owner remains the existing marvel_stage01_native_first_live.c: same body/room member source_actor_live (16–21), usable actual materialized body (9–15), current_character exact retained typed CharacterInfo owner/PlayerInfo/HeroInfo and lease (33–41), original info_clip (367–372), native actual Animator comparison (373–377), and actual common actor play (358–365). The patch deliberately does not change the common IdleAnimName helper, source state5/selection provider, movement or Sprint callback logic.

## Isolated exact replay

One-file predecessor marvel_stage01_native_first_live.c Git 21b8d1058e955b390b41633ee803fa6f1bc4db8e / SHA256 7d8749e0fa9bdce5bbe4f0ac30620c832f2826782eb5349d5c020c87f0259859.
Patch idle-animation-source-order.opt-in.patch SHA256 1288b2de7ea115ba949dbc9e278d4bc164d8f4a0e8ee2ad3cf102d26d4345509.
Patched Git 8b97c345dbbbf4c9b9cc0cd58d06aef71dbfcc64 / SHA256 baf47eb888842305cd344e541ee21c28d7c76b4a415d6dfd81321d31b3c6a8a2.
Exact independent replay one hunk no offset/fuzz, output byte-for-byte equal.

Fresh independent R151→R153→R154→R155→R156 two-source composition no fuzz/conflict. R156 context offset +7 from R155 first-live helper. Combined first-live Git 61698156d98fb63ab7bc6b886f03b8c5ab4b36d4 / SHA256 37e286c69d5a442a7604fc2e61e514ad3461e313d04e57366364627a9c95f208; source-runtime prior same Git f6d589734640413b4a2df9f941cff7aef190a107 / SHA256 342cd60accec8605b60b4e2b9c884d5ab2509a0234e752012bb2ea7372d4f13f. Earlier isolated branch fixtures 30/30,12/12,16/16,18/18 remain passing.

Supplied host C warnings-as-errors/UBSan fixture extracts the exact patched local branch and verifies 8 callback-order cases (unfinished, Idlewait, matching stop, other/current null, reached field error, actual play errors), 8/8 standalone and combined. Unit callback probes only, no product Player, asset, actual user action or input. Reproduce:
    python3 verify-idle-animation-fragment.py /path/to/patched/marvel_stage01_native_first_live.c

No full translation-unit/native build, root activation, selected actor, guest, actual gameplay, user input, or held startup verification. The movement source audit set stops here, before further speculative changes.
