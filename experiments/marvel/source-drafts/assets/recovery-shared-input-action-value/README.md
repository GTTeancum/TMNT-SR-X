# Shared original InputAction.GetValue and Single Clamp

Independent source-only reusable actual original action scalar-value class methods, directly composing existing shared actual fresh-edge #11788/#11664 and exact scalar/trigger/list owner contracts. No authored controller/action/hero/room mapping, raw device input, synthetic scan/state, root binding, native compile/guest, original assembly execution or held verification. Read current `experiments/marvel/AGENTS.md`. This is the actual action-level virtual value method distinct from previous `InputActionIDBase.GetValue` (#11837) repeat/ID owner; both must use genuine actual source providers when integrated.

## Exact original source evidence

Read-only metadata/IL of authorized `ParisEngine.dll` SHA256 `ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805`. MethodDef rows 1-based, offsets method-relative hex. Original InputSource enum and actual callback identities same preceding action-edge module.

### #11791 InputAction.GetValue(controllerType,justPressed,smooth)

- Actual WasJustReset getter #11769 at 0001; true or **Network8 only** returns 0.0 at 000c. Unlike fresh-edge/held methods, this base value guard does not skip Debug9. Initialize actual local accumulation 0, actual `GetInputs(type)` #11776 at 001a, actual source List<InputData>.GetEnumerator 001f. The previous action-edge package describes actual GetInputs custom/alternate/default source dependencies; this helper requires the same genuine callback, not a new list or fabricated action. Actual MoveNext at 00ed first, Current 002c then InputData.Source 0033; all reached rows visited, actual finally Dispose at 00f9–0106 before final result. No source-level premature exit after attaining 1.
- Source1 Axis: actual ComboGroupIndex at 0055, source `brfalse` 005a means **group==0 skips whole-action trigger check; any nonzero (including -1)** reaches source check. Actual justPressed true invokes virtual #11788 IsJustTriggered at 0061; false invokes nonvirtual #11787 one-argument IsTriggered at 0070 (wrapper calls virtual #11786(type,-1)). Actual false result skips this row. Only afterwards source Keyboard6 excludes axis (0077–0079); do not skip the earlier reached group/query even for keyboard. True eligible row obtains actual manager singleton 007c, actual InputID 0083, actual Deadzone 0089, actual GetGamePadAxis(type,id,deadzone,justPressed,true,smooth) at 0091; add Math.Abs(Single) result at 0096–009c. Those three bool arguments are literal original semantics, not a guessed device mapping or native scan. Source null manager callvirt fails after actual reached parameter reads; unavailable/failed callback never treated as 0.
- Source0 Button: only non-Keyboard6, source justPressed selects actual whole Action.IsJustTriggered at 00a9 or IsTriggered at 00b9, converts bool to Single and adds. Source2 Keyboard and Source3 Mouse: only Keyboard6, same whole Action queries at 00d0/00e0, bool to Single add. **No per-row button/keyboard/mouse input ID, preswap or individual physical query here**; original re-invokes actual whole Action method for every reached row, even if previous result same or already saturated. Actual fresh query uses preceding shared original virtual edge method (this code directly composes it), which itself may perform a genuine nested input-list enumeration and its own finally. Actual ordinary query is prior genuine virtual held provider via #11787(type,-1); this underlying #11786 body is not implemented here, and no controller-held/fresh substitution. Other source enum/default skip. Source priority filtering occurs only inside actual reached whole-Action query, not an additional base GetValue guard.
- After complete actual enumerator finally, original Math.Abs(Single) at 0108, original `ParisMath.Clamp(sum,0,1)` at 0117, return. Clamp only after all source rows and cleanup. No early clamping, normalizing, finite sanitization, range substitution, or invented default scalar. Actual non-finite source arithmetic follows source comparisons (NaN can remain NaN).

### #12378 ParisMath.Clamp(Single,Single,Single)

Actual `bge.un` max/min at 0002; reversed ordered bounds assign both args from original minimum (0004–0008), **collapse to original min, not swap**. Then `bge.un` value/min at 000c (ordered less returns min), `ble.un` value/max at 0012 (ordered greater returns max), otherwise actual original value. Unordered comparisons skip the corresponding clamp. Reusable `marvel_source_paris_clamp_single` implements these exact Single comparison semantics; #11791 uses actual bounds 0/1. No host/native FPU parity claim beyond isolated source arithmetic tests.

### #11665 RecordableInputAction.GetValue override

Actual `UseRecordedData` #11659 at 0001. False direct #11791 base at 0027. True branches by actual justPressed: false actual `RecordedData` #11661 then `RecordedValue` getter at 0011; true same actual data getter then `RecordedValueJustPressed` at 001d. This original actual recorded branch **does not pass through base reset/type/row/Clamp**, and may return source value outside [0,1] or nonfinite. Requires genuine actual recorded owner and separate field getter; no invented recorded data, normalization or fallback. Known actual virtual value method base/recordable qualification required; unknown actual body operational failure.

## Shared source implementation

`marvel_source_input_action_value.[ch]` uses **same** previous scalar action identity, repeat actual underlying trigger provider, controller/actionset actual manager singleton, direction actual InputData list/enumerator identity, and previous action-edge callbacks for actual source list/row metadata/recorded values. It directly invokes previous `marvel_source_action_virtual_edge` for actual fresh Action method, preserving virtual Recordable/priority and nested source cleanup, without duplicate action-edge logic. Added explicit actual value-method body qualifier and separate genuine recorded value/just-value getters only. `MarvelSourceInputActionValueOps` points to the existing actual edge owner; no alternative scanner, input mapping, action allocation or duplicate retained state. Source 0/false/null/nonfinite distinct from unavailable/operation error. Success writes actual result, failure leaves caller result unchanged and disposes every actually acquired list enumerator (including nested previous method before outer). Source callbacks must come from real owners, not synthetic state. Existing scalar ID GetValue callback may later bind this actual action method only with genuine exact action/virtual provider; this draft itself binds no root.

Predecessor immutable manifests verified: scalar `0e1a30938cc087159900140d71c0aa3d997a202ce824227452a5fe798849bd42`; repeat lifecycle `f79f61f6b26b220dfa501fdd374682d692eeb27952ec9be8633159bc53921c80`; controller/actionset `07bce23f8328028c1342d5978a1ff3b8d5b97e65d744e33fe0eeee923ed848f0`; direction `7677ad5d792a099e6da2b5f01e91ce2c976b03d620163b57a92c504e365c3e46`; action edges `78fe6eb5f5b0ece80142109b35d0747912d7f9ee717aca8d6fce26bff0c151ec`. No changes to previous C/H.

## Isolated host proof

Complete new helper plus actual unchanged action-edge and scalar C/H compiled via host C99 warnings-as-errors and UBSan. `verify_source_input_action_value.c`: **PASS 746 abstract original action value/clamp/order/failure checks**. Abstract callback identities/results cover actual reset/Network guard vs Debug, every source row branch and repeated whole-Action query rather than per-row digital input, axis combo==0 versus nonzero guard before keyboard skip, exact manager/argument order and bool flags, actual abs+all-row accumulation+final clamp including reversed range/nonfinite semantics, original recorded override bypass and distinct field, actual previously recovered fresh-edge nested traversal/inner-before-outer cleanup, every reached callback failure and unchanged caller result. Two smooth arguments tested. These are abstract source callback outcomes, not actual hardware input, native output, real source objects or original game execution. Reproduce from this directory:

```sh
pre=../recovery-shared-input-scalar-source
life=../recovery-shared-input-repeat-lifecycle
base=../recovery-shared-controller-actionset-lifecycle
dir=../recovery-shared-input-direction-source
edge=../recovery-shared-input-action-edges
for x in "$pre" "$life" "$base" "$dir" "$edge"; do (cd "$x" && sha256sum -c SHA256SUMS); done
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
  -I "$pre" -I "$life" -I "$base" -I "$dir" -I "$edge" -o /tmp/verify-source-input-action-value \
  verify_source_input_action_value.c marvel_source_input_action_value.c \
  "$edge/marvel_source_input_action_edges.c" "$pre/marvel_source_input_scalar.c" -lm
/tmp/verify-source-input-action-value
```

Actual original GetInputs/custom/default, virtual IsTriggered #11786/recorded provider, InputManager axis owner, underlying input scan/typed context and real source root remain required before activation. No native/live input/original execution/root/guest/held operation performed.
