# Shared original Scene2d.RemovePlayer and HasPlayer

Source-only methods #13184 and #13185 of authorized original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Shared Scene2d gameplay lifecycle, not a Stage01/hero/roster one-off. No spawned/selected actor, actual removal, native compile, guest, root, startup restoration, network or held CharacterInfo task.

#13184 RemovePlayer (153 IL bytes):

- IL0001–000c actual Scene._players dictionary (0x04001f11, same as R160) ContainsKey(passed actual PlayerInfo). If false, still invoke actual Remove(key) at IL0093 and return that bool. Do not simply return false.
- IL0015 actual dictionary Item(key), then GetEnumerator. IL0055 MoveNext; each Current at IL0024 castclass GameObject2d at IL0029; retain actual object.
- IL0030 fresh Scene.CurrentCamera for each actual member. If nonnull invoke actual GameCamera2d.RemoveTarget(object) IL003c. Then original virtual object.Active=false at IL0043, cast actual object to IPlayer IL0049, actual virtual Removed() at IL004e. Do not substitute only representative GetPlayer, skip other retained body members, or dispose/reassign the actor.
- IL0066 original finally Dispose after ordinary exhaustion. Then fresh Dictionary.Item(key) at IL0073 **not reused first list**; Clear at IL0078; actual Dictionary.Remove(key) IL0084 and discard its bool; return true. The fresh actual list may differ from the initially enumerated list and must not be guessed or cached.
- Actual castclass callbacks qualify source object and interface identities, not invented identity conversions; CLR null cast succeeds, so a null element reaches fresh camera query, and may reach camera RemoveTarget(null), before invalid virtual Active dereference. Report incomplete rather than silently skipping it. Source dictionary calls require a valid actual passed key; null key is not guessed missing. If callback or authority fails, mark incomplete without returning false/true, and dispose acquired enumerator only while actual authority remains valid. No rollback or repeated side effects.

#13185 HasPlayer (11 bytes) calls original #13186 GetPlayer then compares actual returned reference with null. Implemented directly via unchanged R160 shared selection, not Dictionary.ContainsKey. Actual null returns false; incomplete selection remains incomplete.

Original #13183 CleanupRemovedPlayers uses #13184 after collecting real missing keys with a separate second enumeration; no duplicate Stage01 SpawnPlayers/cleanup adapter is added. Existing real selected occurrence owner remains necessary for future integration. Typed retained Scene/dictionary/key and actual returned list/actor/interface/camera reference provider, with authority checks rather than added source property reads. Providers must implement actual collection equality and lifetime, casts, retained iterator semantics and virtual operations. No real provider is bound by this draft.

Unchanged R160 sibling header dependency; source manifest SHA256 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b. Host abstract verification in this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player verify-original-scene-remove-player.c -o /tmp/verify-original-scene-remove-player
  /tmp/verify-original-scene-remove-player
PASS 43 cases: absent-key Remove true/false, present empty list still clears and returns true even Remove false, two actual ordered members with fresh camera present/absent, fresh final list distinct from enumerated first, every reached callback failure and entered cleanup, actual null cast/camera before incomplete Active, stale dictionary rejected, R160-backed HasPlayer null and nonnull. No game/production provider or native proof.
