# R214 — original shared Context disposal and retained metadata lifecycle

Independent original ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Coordination with Wave: no overlap with its ContextManager stack/query
methods. Uses common R160 object+life references, remains source-only.

* #19968 Context.Dispose() (14 IL bytes): virtual #19969 Dispose(true),
  then GC.SuppressFinalize(this), only after virtual return. #19969
  base Dispose(bool) literal ret can be used only with actual base-dispatch
  authority. No derived override assumed/fallback.
* #19956 Context.Finalize (17): virtual Dispose(false) in try, source
  finally direct Object.Finalize at IL000a. If the attempted virtual
  callback fails while authority remains, still invokes original base
  finally callback; never upgrades failed execution to success. Missing
  callbacks or lost same receiver occurrence fail closed (not emulation
  of a managed exception object/GC). No actual cleanup or finalization.
* #19964/#19965 (7/8): CurrentMessage nullable reference backing
  field 0x04002ae1 direct get/set. No dispatch, pending queue, or message
  invention. Getter preserves genuine null; invalid provider reference
  fails with unchanged output.
* #19957/#19958 (6/7): DefaultValidationLogType raw static field
  0x04002ae0 get/set, actual retained static backing.
* #19987 (16): actual ldtoken 0x02000c05 DebugContextValidateLog, actual
  Type.GetTypeFromHandle, direct static field store. Same genuine
  static constructor occurrence and static backing required. No type
  substitution, validator instantiation, validation invocation or live
  static initialization.

Other base methods with literal returns are not duplicated here; actual
#19974 Uninit invokes network channel setter, so intentionally excluded.
No live disposal, GC, message/network, resource or Scene state. Callback
source contract only, same actual qualified context and typed/nullable
reference providers. No root/native/guest/held output.

Strict host:
```sh
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I experiments/marvel/source-drafts/mission/round160-shared-original-scene-get-player \
 experiments/marvel/source-drafts/mission/round214-shared-original-context-lifecycle/verify-original-context-lifecycle.c \
 -o /tmp/verify-r214 && /tmp/verify-r214
```
PASS 36 abstract callback checks. Exact Dispose/finalize ordering, finally
on virtual failure, no SuppressFinalize on failed disposal, wrong actual
occurrence/absent callbacks, lost ownership, base-dispatch rejection,
nullable and malformed CurrentMessage, actual static type token and
Type-before-store, failure/ownership loss prefixes, wrong static
occurrence and retained getter failure without publication.
