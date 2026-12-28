# Original shared InputAction / ActionSet / ActionManager Reset

Independent source-only exact original-class lifecycle successor to `recovery-shared-controller-actionset-lifecycle`. Extends the **same** actual actionset owner, C/H and ordered list/collection traversal rather than writing parallel Reset-specific loops or level-specific code. Read current `experiments/marvel/AGENTS.md`. No authored input names, action indices, user/platform input, Steam device access, source runtime authority, root binding, original assembly execution, native compile/guest, or held verification.

## Original method evidence

Read-only IL/metadata inspection from actual authorized `ParisEngine.dll` SHA256 `ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805`. MethodDef numbers are one-based, offsets relative to original method hex. Source ordinary action `Reset` and action ID `Reset` are **distinct**:

- #11773 `InputAction.Reset`, virtual newslot flags 0x01c6, 8-byte body: actual same Action receiver, source true, actual nonvirtual `set_WasJustReset` #11770 at 0002, return. **Unconditional true write, no preceding getter** (even when actual field already true). #11770 stores actual WasJustReset backing field. No `InputActionIDBase.Reset` #11833 dictionary.Clear, no repeat-timer creation, no direction/physical input capture. Actual virtual action dispatch must qualify #11773 before use; named InputAction Reset methods examined in original engine/game/serializer assemblies revealed no other known action-body override. Unknown virtual body must fail operationally, not route to base by default.
- #11895 `InputActionSet.Reset`, nonvirtual 0x0086, actual `get_Actions` #11884 at 0001, actual JsonObservableCollection<InputAction>.GetEnumerator at 0006, source loop first actual MoveNext at 001a then Current 000f and actual virtual Action.Reset 0014, actual conditional Dispose if nonnull in finally 0023–002c. No DirectionActions getter, additional action filtering or source Tick. This is the exact same original ordered collection traversal and cleanup as #11899 Set.Tick; only the reached virtual Action method/argument differs.
- #11863 `InputActionManager.Reset`, nonvirtual 0x0086, actual `_actionSets` field 0001, actual List<InputActionSet>.GetEnumerator 0006, first MoveNext 001c then Current 0010 and Set.Reset 0015, actual list enumerator finally Dispose 0025–0032. No lookup by name, sorting, guessed set or action counts. Same original retained set list and exact traversal as #11864 Manager.Tick, differing by actual Set method. On unwinding, inner action enumerator disposed before outer set enumerator; completed prior source writes remain completed. Empty lists/collections are legitimate completed no-op, unavailable/failing callbacks and invalid reached receivers are operational failure.

Separate #11862 Manager.Init and #11894 Set.Init visit genuine direction actions; not included here or asserted by Reset. Existing #11784 actual Action.Tick reads WasJustReset and only when true calls same setter(false); this unchanged source helper is reused for Tick. Managed source method occurrence/actual root order remains independently required, not established here.

## Exact successor shape

Apply `actionset-reset-source.opt-in.patch` to the exact predecessor C/H in an isolated source directory, **not** as a second independent actionset implementation:

| File | Predecessor SHA256 | Successor SHA256 | Successor Git blob |
|---|---|---|---|
| `marvel_source_controller_actionset_lifecycle.c` | `4a56d4eaafe71b04e0b4f94e7f0c753d10e2788ecf6679075dfdeda11d268705` | `7cc5890a22c6fcf485c0f9fb488160b67d3633bd37f897cd8520d7edeb02a177` | `1fcd5df0dddea7b4c8b3f4a1a6fc7628aa5046c1` |
| `marvel_source_controller_actionset_lifecycle.h` | `fe2ca72aa012eaeeb35ee7706d8f6e6c305ef04e9505b39bfea963e817ea7bda` | `7b4926050c1c98ea15a1d40c8bc13986fc3ca01506c17de13829f9fd50d0d17d` | `96916d9bac2c2f857abb1b4fdc529bc5a98edfa4` |

Predecessor controller/actionset manifest SHA256 `07bce23f8328028c1342d5978a1ff3b8d5b97e65d744e33fe0eeee923ed848f0`; scalar predecessor manifest `0e1a30938cc087159900140d71c0aa3d997a202ce824227452a5fe798849bd42`; repeat lifecycle predecessor manifest `f79f61f6b26b220dfa501fdd374682d692eeb27952ec9be8633159bc53921c80`. All three verified unchanged. Patch SHA256 `8f48215a4f9ff1c3d71f0e532fc85c92c4f5374858becfe8d5b9934b1fa79872`; independently applied from a fresh exact predecessor copy with `patch --fuzz=0 -p1`, no offset or conflict; resulting C/H compared byte-for-byte with authored successor.

The successor factors identical actual set/action list traversal in existing C into `visit_sets` / `visit_actions`, with private selected actual method body visit (`tick_visit`/`reset_visit`), same original callbacks and finally order. Existing `MarvelSourceControllerActionSetOps` struct and public Tick API unchanged. Adds separate `MarvelSourceInputActionSetResetOps` referencing this same actual owner and actual virtual Reset body qualification callback, uses unchanged predecessor lifecycle's `set_was_just_reset` provider (requires actual setter true for Reset) and controller/scalar context. #11773 direct body API must be qualified by actual caller; Reset's virtual visit qualifies precisely the known method or fails. No second production owner, extra getter or timer mutation; no fake reset success when provider unavailable. Reset's internal method selector carries no source time or external callback argument. Existing `BaseController.Reset` literal no-op and other unrelated original methods unchanged.

## Isolated host verification

Exact independent successor C/H composed with previous unchanged lifecycle/scalar C/H, host C99 warnings-as-errors+UBSan. **Prior controller/actionset Tick/activation/lifecycle suite 330/330 PASS** unchanged; separately `verify_source_actionset_reset.c` **PASS 88 abstract shared action-set reset/order/failure/compose checks**. Reset fixture proves direct unconditional true setter without getter (including already-true), shared manager/set exact enumeration and nested disposal, empty lists/collections, each callback failure, preserved completed source writes, null/unsupported/missing actual owner branches, and separate direct set Reset entry. Composed abstract callback fixture visits the same retained action identities across manager Reset then existing manager Tick, with actual same backing true write then reads/false writes. These are abstract test tokens, not runtime controllers, a production timer or actual source input/authority. No ID repeat-map reset invoked by Reset. Reproduce only this source test in a fresh empty temporary directory:

```sh
src=../recovery-shared-controller-actionset-lifecycle
pre=../recovery-shared-input-scalar-source
life=../recovery-shared-input-repeat-lifecycle
(cd "$src" && sha256sum -c SHA256SUMS)
(cd "$pre" && sha256sum -c SHA256SUMS)
(cd "$life" && sha256sum -c SHA256SUMS)
work=$(mktemp -d)
cp "$src"/marvel_source_controller_actionset_lifecycle.c "$src"/marvel_source_controller_actionset_lifecycle.h "$work/"
patch --fuzz=0 -d "$work" -p1 < actionset-reset-source.opt-in.patch
cp "$src"/verify_source_controller_actionset_lifecycle.c "$work/"
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
   -I "$work" -I "$pre" -I "$life" -o "$work/verify_tick" "$work/verify_source_controller_actionset_lifecycle.c" \
   "$work/marvel_source_controller_actionset_lifecycle.c" "$life/marvel_source_input_repeat_lifecycle.c" "$pre/marvel_source_input_scalar.c" -lm
"$work/verify_tick"
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
   -I "$work" -I "$pre" -I "$life" -o "$work/verify_reset" verify_source_actionset_reset.c \
   "$work/marvel_source_controller_actionset_lifecycle.c" "$life/marvel_source_input_repeat_lifecycle.c" "$pre/marvel_source_input_scalar.c" -lm
"$work/verify_reset"
```

No actual selected game actor/controller, source root, source input action/reset occurrence, native object/link, original execution, or guest has been observed by this draft. No held verification touched.
