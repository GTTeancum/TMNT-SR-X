# R238 — shared original GameObjectLayer name validation source

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
After preview interruption original input hash and prior drafts verified;
Max restored read-only parser and exact IL reinspected. Distinct
original method dependency of R167 #13192 actual source name callback
when that source editor branch is reached; no editor activation.

* #16442 IsNameAlreadyInUse (70 IL bytes): nullable source data list
  null false; actual ordered enumeration, current GameObjectData,
  actual GameObject then Name, actual String.op_Equality to supplied
  name, first equal true; original finally Dispose. No actor/name
  substitution, no hash-set replacement (#16440 is distinct).
* #16443 GenerateObjectName (47): actual actor Filename then
  #12511 GetFilename(true), actual source Path.GetFileNameWithoutExtension
  string-only operation (no file read or lookup). Exact empty
  means actual Object.GetType and MemberInfo.Name; nullable result
  preserved. Direct actual ValidateObjectName.
* #16441 ValidateObjectName (85): exact empty calls GenerateObjectName
  and returns its tail result; source tail recurrence combined in
  shared loop (no managed-stack exception emulation).
  Otherwise original desired name and counter0, fresh #16404 actual
  GameObject2dList via R210 then #16442. While used, increment
  original unchecked Int32 counter, fresh actual list and check
  the same candidate again. Only if still used original actual
  String.Format("{0}_{1:000}", original desired name, counter).
  Loop until current candidate no longer used. Do not skip the
  original initial repeated lookup, format based on current suffix,
  invent names/culture, or cache Active/list. Actual source name
  providers required; no Name setter or source object creation.

R210 retained Active/list getter direct shared. R160 references
and R172 type dependency unchanged. No actual editor, actor,
scene, registry, pool, filesystem/assets, resource, live source
operation or native/guest/held work.

Strict host:
```sh
m=experiments/marvel/source-drafts/mission
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I "$m/round160-shared-original-scene-get-player" \
 -I "$m/round172-shared-original-scene-screen-visibility" \
 -I "$m/round210-shared-original-layer-init" \
 "$m/round238-shared-original-layer-name-validation/verify-original-layer-name-validation.c" \
 -o /tmp/verify-r238 && /tmp/verify-r238
```
PASS92. Exact fresh Active/list and repeated initial collision check,
source suffix order with original name/counter and independently
changed abstract list contents, source empty filename/type fallback,
nullable list/name, original enumeration finally, each full-path
failure and ownership loss, wrong provider context and null actor.
Abstract source providers only, no actual name generated or written.
