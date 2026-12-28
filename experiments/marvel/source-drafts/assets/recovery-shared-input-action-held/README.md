# Original shared ordinary InputAction.IsTriggered source body

Independent source-only exact successor to `recovery-shared-input-action-edges`, adding actual reusable held source methods #11786/#11663/#11787, not a negation of fresh/release or a raw input scanner. Reuses the **same** original row-query implementation where held/fresh source behaviors agree and preserves the actual distinct held methods/flags/combo masks. Existing action-edge and GetValue source APIs unchanged. Read current `experiments/marvel/AGENTS.md`. No authored controller/action/hero/room mapping, physical device/platform access, synthetic scan/state, actual root binding, native compile/guest, original assembly execution or held verification.

## Exact original source evidence

Read-only metadata/IL from authorized `ParisEngine.dll` SHA256 `ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805`. MethodDef numbers one-based, IL offsets method-relative hex. Actual `InputAction.IsTriggered(type,comboGroupIndex)` #11786 (protected virtual), actual one-argument nonvirtual #11787 directly invokes this virtual with -1. Actual `RecordableInputAction` virtual override #11663 is separate. These are original shared methods, not guessed device state.

- #11786 starts actual WasJustReset #11769 (0001) then false for reset/Network8/Debug9 at 0011. Actual PrioritizedAction #11771 at 0014, nonnull reread at 001c and actual virtual same held method with **same incoming type and comboGroupIndex** at 0023. True suppresses current (false), false continues. Real null first priority is normal; null reached virtual receiver failure distinct. Actual GetInputs(type) #11776 at 0032 and genuine List<InputData>.GetEnumerator 0037. Two original local masks start zero (002c–002f). MoveNext 01f1 first, actual Current 0044. Actual finally 01fd–020a disposes acquired value enumerator (normal/early/unwind). Source lookup/actual current input rows remain mandatory callback providers; no created list or default input mapping.
- **Requested group filter and actual repeated getters**: only incoming comboGroupIndex != -1 visits actual current row ComboGroupIndex at 004f; mismatch skips row before all other source reads. Reached row separately reads ComboGroupIndex at 005b; -1 skips group mask initialization. Non-1 rereads at 0066, tests `seenGroups & bit`; only if unused rereads at 0075 and OR into seen, then separately rereads at 0083 and OR into active. Every bit operation is original `1 << (group & 31)` (unsigned equivalent for exact bit pattern), no assumed stable per-row value/cached getter or guessed group validity. A failed grouped row does not reset seen; later matching true rows must not resurrect its active bit unless original distinct setter path reinitializes. No artificial four-group limit in held method (fresh-edge later combo confirmation's 0..3 bound is distinct).
- Actual current InputData.Source at 0092 and original row branches: GamepadButton0, nonkeyboard only, actual GetPreswappedInputID(type) then singleton then actual `IsButtonPressed` 00ff; GamepadAxis1 nonkeyboard only, singleton before actual InputID and Deadzone then actual `GetGamePadAxis(type,id,deadzone,false,false,false)` at 00d1, source returned Single !=0 (unordered treated nonzero by original ceq sequence). Keyboard2 only type6: InputID, independent source singleton+Ctrl/Alt/Shift queries then actual `IsKeyPressed(key,false)` 0194; same original exclusion constants 162/163, 164/165, 160/161 and evaluation order as previous edge source. Mouse3 only type6: singleton, InputID, actual `IsMouseButtonClicked` 01be. Other/default row source no hit. Refactored previous private row query shares original field/method visitation, singleton/argument order and modifier logic; held selects distinct real manager held callbacks, not generic fresh/edge/negation. No actual hardware read performed by this helper; callbacks must implement actual reached source methods, no guessed state. Null callvirt after reached parameter argument reads remains operational failure.
- Post-query original actual ComboGroupIndex reread: true row at 01ca, if -1 standalone returns true after finally (01d2–01d5), otherwise no mask mutation. False row at 01d8, if !=-1 **again** reads ComboGroupIndex at 01e3 and clears matching active bit (`active &= ~bit`), leaving seen unchanged. After actual finally normal return tests active mask nonzero at 020b (not seen mask, not actual final whole-action fresh edge). Standalone hit can still return true after prior group failure. Preserve independent getter values and actual unsigned mask behavior even for unusual group indices; no hardcoded authored group count.
- #11663 actual Recordable override gets actual UseRecordedData #11659 at 0001. True actual RecordedData #11661 at 0009 then actual RecordedIsTriggered #11640 at 000e (no type/group/base reset/priority/list guard). False direct #11786 base at 0017. #11787 actual wrapper passes `-1` and invokes actual virtual method, preserving specialization. Unknown virtual body is operational failure, not forced base. Existing scalar/repeat/action-value helpers' underlying held callback can later bind this exact source method; this work itself binds no actual owner or root.

## Exact successor and shared implementation

Predecessor action-edge manifest SHA256 `78fe6eb5f5b0ece80142109b35d0747912d7f9ee717aca8d6fce26bff0c151ec`. `action-held-source.opt-in.patch` SHA256 `91da2de641fee099a0f7a59f9638afc488f0a8ee156ebef3aca6900c160278be` applied independently to fresh exact preceding C/H with `patch --fuzz=0 -p1` (2 files, no offset/conflict), output byte-for-byte equals authored successor:

| File | Predecessor SHA256 | Successor SHA256 | Successor Git blob |
|---|---|---|---|
| `marvel_source_input_action_edges.c` | `7fcc91ab4c247df908ec4b4bc99fee5aae74e7d8f381ff468d0d4576844f8058` | `28bfaccbcff4205ef4d56cffd07e8050eedfb97f57f3bc157cdcee96956a3222` | `53a02c2adda0266ab15509082fae64c5e2b5e9b1` |
| `marvel_source_input_action_edges.h` | `f013ea832cb3dd64d2e397967f58bbf5a716968fb15f8056054687a268f9bda7` | `a5fe9fe9ed766538d38c1068a39981a1bf320f363349c7a6bff1546d0cdb11db` | `f490c80623f92f25cbc916bea840a61366897913` |

Existing `MarvelSourceInputActionEdgeOps` struct and source API unchanged; private shared row/keyboard query now permits actual held-method provider selection, preserves distinct original fresh/release axis behavior and all original callbacks. `MarvelSourceInputActionHeldOps` points to this same actual edge owner, with actual held virtual method qualifier, ButtonPressed/KeyPressed/MouseClicked and actual recorded-triggered getter. Same previous actual scalar/action identity, InputData list and manager owner; no second production input state or scanner. Exact original held group algorithm separate from edge group confirmation. Success writes actual bool; false operational status leaves caller output untouched, every actually acquired enumerator disposed. Direct source body requires genuine receiver/body qualification. No invented data, raw pad queries, virtual fallback or root binding.

Other immutable manifests verified unchanged: scalar `0e1a30938cc087159900140d71c0aa3d997a202ce824227452a5fe798849bd42`; repeat lifecycle `f79f61f6b26b220dfa501fdd374682d692eeb27952ec9be8633159bc53921c80`; controller/actionset `07bce23f8328028c1342d5978a1ff3b8d5b97e65d744e33fe0eeee923ed848f0`; direction `7677ad5d792a099e6da2b5f01e91ce2c976b03d620163b57a92c504e365c3e46`; previous action-value `0edef5a6f5113e7476eafd5d6145cff7c401d5193f1e52a75b5779d75367ade9`.

## Isolated host proof

Exact independent successor C/H compiled with unchanged prior scalar C/H, host C99 warnings-as-errors+UBSan. **Previous fresh-edge 1100/1100 and previous action-value 746/746 regressions still PASS** unchanged. New `verify_source_input_action_held.c`: **PASS 1276 abstract original held action/combo/order/failure checks**. Abstract callbacks/identity tokens verify actual reset/type guard and priority specialization, actual held button/axis/key/mouse distinct methods/arguments/flags and modifier order, original requested combo exact filter, repeated group getters including distinct returned values, seen/active masks, miss clears without reinitialization, mask alias and non-four-range groups, standalone early true, actual recorded override/wrapper, source finally cleanup and every reached provider failure preserving caller out. All test outcomes abstract input-provider permutations, not real game input, actual device query, original scan, or native/guest behavior.

Reproduce only isolated source fixtures from this directory:

```sh
src=../recovery-shared-input-action-edges
pre=../recovery-shared-input-scalar-source
life=../recovery-shared-input-repeat-lifecycle
base=../recovery-shared-controller-actionset-lifecycle
dir=../recovery-shared-input-direction-source
value=../recovery-shared-input-action-value
for x in "$src" "$pre" "$life" "$base" "$dir" "$value"; do (cd "$x" && sha256sum -c SHA256SUMS); done
work=$(mktemp -d)
cp "$src"/marvel_source_input_action_edges.c "$src"/marvel_source_input_action_edges.h "$work/"
patch --fuzz=0 -d "$work" -p1 < action-held-source.opt-in.patch
cp "$src"/verify_source_input_action_edges.c "$work/"
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
 -I "$work" -I "$pre" -I "$life" -I "$base" -I "$dir" -o "$work/verify_edges" \
 "$work/verify_source_input_action_edges.c" "$work/marvel_source_input_action_edges.c" "$pre/marvel_source_input_scalar.c" -lm
"$work/verify_edges"
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
 -I "$work" -I "$pre" -I "$life" -I "$base" -I "$dir" -o "$work/verify_value" \
 "$value/verify_source_input_action_value.c" "$value/marvel_source_input_action_value.c" \
 "$work/marvel_source_input_action_edges.c" "$pre/marvel_source_input_scalar.c" -lm
"$work/verify_value"
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
 -I "$work" -I "$pre" -I "$life" -I "$base" -I "$dir" -o "$work/verify_held" \
 verify_source_input_action_held.c "$work/marvel_source_input_action_edges.c" "$pre/marvel_source_input_scalar.c" -lm
"$work/verify_held"
```

Actual source typed action/list/priority/recorded/manager current input query providers and real scan/context/root remain mandatory; none established or activated here. No native/guest/original execution/held startup verification touched.
