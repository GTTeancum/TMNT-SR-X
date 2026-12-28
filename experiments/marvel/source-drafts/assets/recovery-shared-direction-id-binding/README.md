# Shared original direction InputActionID base binding variant

Independent source-only exact successor to `recovery-shared-input-id-binding`. Reuses **one shared original CollectionID<String> setter/property body** for actual scalar and direction receiver kinds (no duplicate generic setter or cast of one source ID kind into another). Uses existing action lookup for original direction binding. Read current `experiments/marvel/AGENTS.md`. No authored names, controller/platform mapping, device/Steam request, actual source allocation or root activation, native compile, guest, original assembly execution or held verification.

## Exact original source evidence

Read-only IL/metadata of authorized `ParisEngine.dll` SHA256 `ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805`. MethodDef numbers one-based, IL offsets method-relative hex. Original `InputDirectionActionIDBase` does **not** override scalar `InputActionIDBase.set_ID` #11836. Source direction ID inherits original CollectionID<String>.set_ID #9673 and CollectionIDString.RaisePropertyChanged #9158; no actual direction-specific setter override was found in named original engine/game methods. Binding occurs only in its evidenced String constructor, not each set_ID. Preserve source generic/property behavior already recovered in the scalar draft.

- #11843 `InputDirectionActionIDBase::.ctor()` calls actual `CollectionIDString::.ctor` #9156 at 0001; that direct base calls generic CollectionID<String>::.ctor #9677, actual System.Object::.ctor at 0001, then original `Clear` #9679 at 0007. Clear invokes actual virtual `get_DefaultValue` at 0002 (known CollectionIDString #9153 literal empty String), then actual virtual `set_ID` at 0007. Known inherited actual direction setter #9673 only writes actual `_id` and visits original properties. This original no-argument base ctor **does not read manager or write `_action`**. The source body assumes an actual already allocated/reserved direction ID and actual Object constructor occurrence; no synthetic allocation/zeroing or arbitrary initialization is added by this helper.
- #11844 `InputDirectionActionIDBase::.ctor(String)` invokes actual CollectionIDString::.ctor #9157 at 0002; this calls generic #9678: actual Object::.ctor then virtual `set_ID` with incoming name. After completion, #11844 reads actual `InputActionManager.get_Singleton` at 0008, passes **original incoming argument** at 000d to actual `GetDirectionAction(String)` #11867 at 000e, then writes actual returned DirectionAction ref (including null) to this direction ID `_action` at 0013. No scalar action lookup, no Set lookup/publication, no reuse of potentially repaired current ID. In particular if the incoming argument is genuine null, inherited property repair can change this ID's retained name to empty, but the subsequent original manager lookup still receives the incoming null. This source distinction is tested with abstract null versus empty identities.
- #9673 actual shared inherited generic setter: actual `_id` field store at 0002, actual virtual `RaisePropertyChanged("ID")` then `"IsEmpty"`. #9158 actual CollectionIDString property body only reads the actual current virtual ID on the literal ID case. Genuine null reaches actual virtual `set_ID("")` at 001b. The final direct base #9682 -> #9683 is literal no-op. The shared generic implementation retains original property order and null repair through the actual receiver's virtual setter qualification: scalar receiver uses #11836 as previously; direction receiver uses inherited #9673 only. No fabricated event notification or readiness. Testable generic setter after construction changes only name/property lifecycle, never rebinds direction `_action` (the original does not do so).

Actual derived `InputDirectionActionID` constructors remain distinct: #11595 sets original retained previous/current Vector2.Zero and deadZone=-1 then base noarg; #11596 same initial fields then base String and additional platform-handle constructor tail. **These derived bodies are not implemented or claimed**, no platform handle construction or request, no invented controller state. Source caller must establish correct actual source object allocation and complete actual derived lifecycle independently. The new APIs implement the two exact base constructor bodies on actual reserved source receiver, not arbitrary allocation or publication.

## Exact successor / shared source ownership

`direction-id-binding-source.opt-in.patch` SHA256 `e7e6e183d8c695e2b956627ab1fcf8cf2c643580d59f2855c9822333e8dbc05b` applies to the exact predecessor scalar binding C/H in a fresh source folder. The predecessor manifest SHA256 `3ae6b1de1c04bd9dded57894131c8de4a84b34a6682e289aa13e92f6fa27b506` and all earlier lookup/type dependencies verified unchanged. Exact independent patch replay `--fuzz=0 -p1` on fresh prior C/H, no offset/conflict, output byte-for-byte equals authored successor:

| File | Predecessor SHA256 | Successor SHA256 | Successor Git blob |
|---|---|---|---|
| `marvel_source_input_id_binding.c` | `54456e666cbb5279050613b0c14a2955fdd936db48ad4289d44d9a81c478ee94` | `f4c94a248eb2dba98160d9689f7af2f71b28b1b0a45543986378f4681d4186d5` | `0f419277fdf187b78be8f5fe2fed29857b7a42ee` |
| `marvel_source_input_id_binding.h` | `4f68796f38c701ada02cc7169e3f67eea1f942ba0b3e99fb784ca00663a21435` | `a243e67e585137b478ae36cfc7c56d31c0d3d89bc97387a3650528e20a223d93` | `239483ce1cda4c4a99d23be3dda6f967c9d92516` |

Private `StringIdView` factors the identical actual #9673/#9158 method bodies, with typed scalar/direction adapters retaining their specific original receiver and source callback context. No generic pointer cast from scalar ID to direction ID or shared production object manufactured. Scalar public APIs and callback structure unchanged; new direction API includes actual Object constructor provider, actual direction `_id` field read/write, actual known Raise/set_ID/DefaultValue virtual method qualifications, genuine source empty String literal, actual manager singleton and genuine direction Action write. Reuses prior `marvel_source_input_manager_get_direction_by_name` exact existing source lookup logic with actual original incoming name, no duplicate search loops. Actual source values including null are distinct from operational failure; preserve previously completed source effects on later failure. Unknown virtual body, unavailable provider or invalid receiver fails, not a guessed base/default/no-op. Standalone generic setter or noarg constructor do not allocate/clear repeat timers or bind Action. All actual typed owner and lifecycle invariants still required, no actual root connection.

## Isolated host verification

Host C99 warnings-as-errors + UBSan on exact composed successor C/H and unchanged prior action lookup C/H. **Existing scalar ID binding suite 322/322 still PASS** unchanged; separately **PASS 189 abstract direction ID binding/order/failure checks** (`verify_source_direction_id_binding.c`). Abstract reserved receiver and typed callback identity fixtures prove original shared generic property order, null-name virtual repair with actual distinct empty token and no scalar binding, exact noarg Object/default/Clear/virtual setter order and no Action write, String base ctor passes *original incoming null* to true existing ordered direction lookup even after retained ID becomes empty, actual matched/missed direction reference writes, unsupported/failed callbacks, preservation of completed writes and nested enumeration disposal. No actual authored strings, allocated game objects, controller/device state, source runtime, or physical input is represented by these tests. Reproduce from this source-only directory with exact predecessor verified:

```sh
src=../recovery-shared-input-id-binding
pre=../recovery-shared-input-scalar-source
life=../recovery-shared-input-repeat-lifecycle
base=../recovery-shared-controller-actionset-lifecycle
dir=../recovery-shared-input-direction-source
lookup=../recovery-shared-input-action-lookup
for x in "$src" "$pre" "$life" "$base" "$dir" "$lookup"; do (cd "$x" && sha256sum -c SHA256SUMS); done
work=$(mktemp -d)
cp "$src"/marvel_source_input_id_binding.c "$src"/marvel_source_input_id_binding.h "$work/"
patch --fuzz=0 -d "$work" -p1 < direction-id-binding-source.opt-in.patch
cp "$src"/verify_source_input_id_binding.c "$work/"
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
  -I "$work" -I "$pre" -I "$life" -I "$base" -I "$dir" -I "$lookup" -o "$work/verify_scalar" \
  "$work/verify_source_input_id_binding.c" "$work/marvel_source_input_id_binding.c" "$lookup/marvel_source_input_action_lookup.c"
"$work/verify_scalar"
cc -std=c99 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=undefined \
  -I "$work" -I "$pre" -I "$life" -I "$base" -I "$dir" -I "$lookup" -o "$work/verify_direction" \
  verify_source_direction_id_binding.c "$work/marvel_source_input_id_binding.c" "$lookup/marvel_source_input_action_lookup.c"
"$work/verify_direction"
```

No actual original ID object allocation or complete derived construction, actual source input, platform/device action, native compile, original assembly execution, root activation, guest or held verification.
