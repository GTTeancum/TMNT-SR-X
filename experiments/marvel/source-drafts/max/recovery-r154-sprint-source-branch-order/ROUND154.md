# R154 — original grounded Sprint helper visit and vertical-dominant walk transition

Independent source-only optional patch on exact existing selected-player first-live state source. Original Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; one-based MethodDef rows and method-relative hexadecimal offsets from read-only original method inspection. No original assembly execution, assets or raw IL bodies included.

## Source owner and existing callbacks

Original PlayerSprint is retained on each actual Player: #9824 Reset clears the original analog-flick, analog-doubletap/digital-doubletap timers, doubletap flags, and Dir. #9825 Start uses the same source GamePlayerController's analog just-direction and actual saved sprint-on-analog-flick selection, then digital just-direction; only strictly horizontal-dominant components set the respective real timer and Dir. #9826 Update decrements the applicable positive timers, clears expired armed flags, and arms the actual flags only on non-moving visits. #9743 TrySprint requires authority, then its real original room-exit branch or selected genuine controller directions/timers; #9744 DoSprintCheck invokes actual grounded predicate after TrySprint succeeds, and #9690 StartSprint requests original FSM7. These are not independent native pad input.

Current marvel_stage01_source_hero_runtime.c blob e4db41fc1b41e1691a78e5353fcc5dee55c1fff2 lines741–806 owns Sprint.Dir and the existing source locomotion callbacks, backed by retained Player fields, real source current controller/saved setting/direction providers, current actor/room and authority qualification. Native first-live marvel_stage01_native_first_live.c already uses those real callbacks via visit(), direction(), predicate(), next(), and reads current_run_speed from retained CharacterInfo and original movement factor (659–663). Keep every existing gate and this same retained owner. These optional branch corrections do not change Sprint Start/Update math or ground/physics/flight ownership.

## Two exact source control-flow differences

1. Game #9780 StateSprint enters with original optional passive attack, current acceleration/cap, actual Dir/facing, reversal, virtual StartRunning, and actor localTimer=0. On update original room-exit/passive-attack branches precede virtual UpdateRunning and localTimer increment. At 0225–0230 it reads actual CurrentRunSpeed. If nonzero branch goes directly to 0263 (IsKO), skipping the entire Sprint.Start(current Controller), GetDirection()!=Zero, Sprint.Update(delta,moving) group at 0232–025e. Only zero takes those three original visits in order. Existing native code at 704–709 made Start conditional but GetDirection and Update unconditional. That changes the original retained Sprint timer/arming lifecycle in ordinary nonzero-speed sprint. The patch limits the existing group to speed==0, preserving its exact order, each error guard and the later unconditional source tail direction read. No extra speed mutation or inferred input.
2. After existing input/room/ground and authority duration/collision branches, original #9780 obtains actual direction at 03f0. The neutral/minimum-duration source branch is unchanged. At 0432–044a if abs(direction.X)<abs(direction.Y), original jumps to the common walk-transition tail at 0474. Otherwise only nonzero X reads actual Sprint.Dir, and a different sign also reaches that same tail. The common tail tests genuine IsDoingRoomExit; false requests actual FSM6 at 0483, true continues current state. Equal axes are the horizontal branch; neutral does not read Dir or enter this transition. Existing native code at 759–765 handled only horizontal reversal, omitting the entire vertical-dominant condition. The patch restores source branch selection and genuine current room-exit requirement, with no extra Dir query on the vertical branch. It does not alter the later original vertical cap computation or previously audited flight predicate.

The original concrete room-exit/collision-duration/ordinary state root provider requirements remain unchanged. No claim that any such provider was reached. The optional passive combat branches remain outside this work. No fabricated timer, direction, state change, character, or actual input.

## Exact standalone and composed verification

Single C file marvel_stage01_native_first_live.c:
- Predecessor Git blob 21b8d1058e955b390b41633ee803fa6f1bc4db8e; SHA256 7d8749e0fa9bdce5bbe4f0ac30620c832f2826782eb5349d5c020c87f0259859.
- Patch sprint-branch-order.opt-in.patch SHA256 8bc74c59920f8a883d9e51bc570bd7956637c5bbd289108e647122bf19307ec1.
- Patched Git blob 97ce5479949044ffdf1f65f444371e5f7d084e84; SHA256 faf7afd2889fd244bf3217c05b53c96f0ac52330c4dbbefa5d7cde0dcb4b53ae.
- Exact independent replay: two hunks, no offset or fuzz, byte-for-byte equal.

Separately applied R151→R153→R154 to the exact two canonical source files. No fuzz/conflict, R153 source-runtime offset +6 from R151 as before, R154's two first-live hunk offsets +3 solely from R153 first-live edit:
- Combined first-live Git f168a49206eb9d8ebeb6feb35a2f5af9e1fd4078; SHA256 059a3097725093d4a39a1bbc8a1ade99f8d357c69546155de7f3606ec0561f12.
- Combined source-runtime remains Git f6d589734640413b4a2df9f941cff7aef190a107; SHA256 342cd60accec8605b60b4e2b9c884d5ab2509a0234e752012bb2ea7372d4f13f.

Supplied host fixture extracts the two actual patched local excerpts and checks callback count/order for zero/nonzero speed, failure propagation, moving/neutral argument, vertical-dominant branch, same/opposite horizontal signs, tie/neutral, real room-exit predicate invocation and resulting state-request callback. Host C warnings-as-errors + UBSan passed 16/16 standalone, 16/16 with R151/R153 composed. Previously supplied R151 class-route fixture 30/30 and R153 local fragment fixture 12/12 still pass composed. These are isolated source unit branch fixtures, no actual actor or controller input.
    python3 verify-sprint-fragments.py /path/to/patched/marvel_stage01_native_first_live.c

No whole translation-unit/native build/link, activation, actual selected actor, simulated input, guest, gameplay, or held startup work. Source-only opt-in remains private and should be considered only with genuine original selected-product owner evidence.
