# Shared original Scene2d.ResetCache and object-list resize notification methods

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Source-only original method owners supporting the actual #13192 OnObjectAdded submethod callbacks in R167. No editor activation, actual game object change/event dispatch, native/root/guest/held operation.

#13204 ResetCache (57 IL bytes): actual _getGameObjectCache field 0x04001f12, get_Values IL0006, GetEnumerator IL000b; each MoveNext/Current actual GameObjectCache value invokes Reset #13257 IL001a. Finally Dispose at IL0032. No dictionary.Clear, removal/recreation of cached values, individual active actor removal or replacement cache. Empty dictionary Values still acquires/disposes actual enumerator.

#13257 GameObjectCache.Reset (19 bytes) calls set_Updated(false) IL0002, actual get_Objects IL0008, List.Clear IL000d. #13254 is raw Updated backing field 0x04001f4f setter; #13255 returns retained Objects field 0x04001f50. No global Scene list clear. Actual #13258 constructor creates a real List before base Object constructor; this draft resets existing genuine values, does not recreate them. Same actual per-value incarnation and its object list must be retained and qualified by provider.

#13174 EditorNotifyGameObjectListResized (36 bytes): actual fresh ContextManager.Singleton and virtual EditorMode, false return. True reads actual source event delegate field 0x04001f4b once at IL000e; null returns. Nonnull actual retained delegate snapshot, new original EventArgs at IL0019 then Invoke(actual Scene,actual args) at IL001e. No event registration changes, no reusable EventArgs, no delegate reread, no forced EditorMode. R167 OnObjectAdded editor-side call must retain this separate actual EditorMode recheck.

Explicit source Scene/cache dictionary or Scene/event backing identity and actual typed reference providers. Real callback identities, original enumeration, backing-field stores and delegate snapshot must be provided, not guessed. Incomplete missing/invalid callback is not original normal return; partial mutation not rolled back/replayed; acquired source iterator disposes while authority valid. These headers can provide the existing R167 actual submethod contract only once real providers are bound. No live binding or activation here.

R160 unchanged shared ref declaration dependency (manifest 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b), from this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player verify-original-scene-cache-reset.c -o /tmp/verify-original-scene-cache-reset
  /tmp/verify-original-scene-cache-reset

Host abstract fixture PASS 36: empty and two actual ordered cache values, per-value Updated setter before Objects getter and Clear, failure at each reached callback with acquired iterator disposal, null cache incomplete, noneditor skips event, editor null delegate normal, actual new EventArgs then Invoke with correct sender/delegate/args, wrong backing and stale cache dictionary rejected. No actual editor/game state or native verification.
