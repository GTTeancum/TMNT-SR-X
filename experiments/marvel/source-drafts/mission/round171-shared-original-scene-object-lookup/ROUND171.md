# Shared original Scene2d name and object-reference lookup

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805, #13222 GetGameObjectDataByName (58 IL bytes), #13223 GetGameObject2dByName (20 bytes), #13225 GetGameObject (69 bytes). Reusable original object lookup methods adjacent to R169 monitored Guid lookup and R170 generic Type cache. These methods are distinct source paths; no duplicate Guid implementation, authored name/GUID table, format discovery, root/native/guest/held operation.

#13222 source index starting at zero; IL002c fresh actual Scene.GameObject2dList getter and Count each condition; if index within count, fresh actual list getter IL0005 and Item(index), actual Data.GameObject getter IL0012 and actor.Name at IL0017, original System.String.op_Equality at IL001d with passed name. First match returns that actual Data; miss returns null. Real nullable name permitted (CLR String equality original semantics, ordinal value, not case-folding or reference comparison). Null reached Data/actor cannot supply virtual getter; incomplete, not skip. No monitor in this method, unlike #13224.

#13223 calls exact shared #13222 then, if actual Data nonnull, fresh actual Data.GameObject getter and returns that result unchanged. It does not reuse actor reference previously visited during name comparison; the returned reference can genuinely differ. Null Data returns null.

#13225 source actual list GetEnumerator, MoveNext, Current Data, actual Data.GameObject getter, source managed reference comparison with passed object (same qualified incarnation, not Equals/name/Guid or type cache). On equal, **fresh** Data.GameObject getter stores returned actual reference; leave loop; finally Dispose, then return that result. Absent returns null after Dispose. Actual passed null may match actual null first getter, and second getter may return different actual reference. No monitor or mutation. Null Data cannot furnish getter.

Explicit typed same actual Scene reference/lifetime and actual getter/collection/equality provider. Actual same source list as other methods; real source list getter semantics may differ on each access, not a sorted copied list. No live source provider bound. Incomplete failure is not original null; output only on successful source return, actual iterator disposal while authority valid, no stale access or automatic replay. R160 unchanged shared refs manifest 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b.

From this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player verify-original-scene-object-lookup.c -o /tmp/verify-original-scene-object-lookup
  /tmp/verify-original-scene-object-lookup

Host abstract PASS 101 cases: ordered actual first match, distinct string refs/value equality callback, shared #13222 call with fresh actor result, nullable name, empty and missing list, reference comparison with fresh changed returned actor, actual null matched then fresh nonnull, missing reference, failure at every reached callback with disposal, null actor incomplete on name lookup. No actual source actor/selected gameplay or native proof.
