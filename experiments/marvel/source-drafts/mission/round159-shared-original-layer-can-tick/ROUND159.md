# Shared original GameObjectLayer.CanTickGameObject

Source-only original-method owner; shared across all GameObjectLayer instances and Scene2d subclasses, not a Stage01 actor/level adapter. No native compile, link, guest, selected root, or held CharacterInfo work. This is an independent implementation of the original predicate; it does not claim a bound live layer provider.

Authorized original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805, offline read-only MethodDef inspection. Actual #16424 (0x06004028, 42 IL bytes):

- IL0001: actual actor virtual get_Active (#9420). False returns original false, no Scene Ready read.
- IL0009: actual supplied Scene2d virtual get_Ready (#13074). If true skip next getter.
- IL0011: actual actor virtual get_IsTickedWhenNotReady (#9432). False returns original false.
- IL0019: actual actor virtual get_ShouldTick (#9380). False returns original false.
- IL0022: actual supplied Scene2d virtual ShouldProcessGameObject(actor) (#13188). Return its actual result. The original base implementation returns true, but this call is virtual; do not hardcode the base result.
- IL0028: common original false return.

The Scene argument is the caller's actual retained source reference, **not a per-actor new global Active lookup**. Normal Tick #16425 calls base then checks actual List, initializes/loads every uninitialized actual entry, tests static Active once (IL004c), returns if null, calls Active again (IL0054), retains that returned reference in local 0, clears actual _objectsToTick and calls #16424 for each actual entry at IL0080; accepted entries are added, then the retained list receives all PreTick before all Tick. Freeze Tick #16426 instead calls base, reads Active once into local 0 at IL0007, checks actual list+Scene nonnull, clears the list, uses the same #16424 at IL003d and directly calls each accepted actor's TickFreezeFrame. It does not add accepted actors to the retained list in this method. Both share this predicate and source-order short circuit; neither calls TestEveryoneReady from this predicate.

Owner requires explicit same layer, Scene, Ready backing, actor and their lifetimes. Current source getter callback must read the genuine retained Scene.Ready field (#13074); R157's actual qualified read_current is compatible as a provider adapter if the same backing and lifetime match. No constructor/setter invocation here, no roster/consent/readiness inference. Callback status separates returned false from unavailable/incomplete authority. Output changes only on complete original return. Guard checks only authority; they must not themselves read or synthesize source properties. An unavailable callback on an actually skipped branch is not required. Failure after original callbacks begin is incomplete, not an original false, and must not be replayed as a fresh occurrence.

Distinct original #16444 IsInObjectsToTick is an actual retained list Contains query (with original list equality semantics), not recomputation of #16424. No new speculative list provider or predicate alias; separate source membership may be owned later when the actual list exists. Original #16427 PostTick similarly has distinct Active/Initialized/ShouldProcess and physical-body disable behavior, plus separate visibility pass; it must not reuse this predicate to substitute for its genuine gates.

Host abstract fixture only: `cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined verify-original-layer-can-tick.c -o /tmp/verify-original-layer-can-tick && /tmp/verify-original-layer-can-tick`. PASS 186 cases, 32 input combinations, exact reached getter order, failure/revocation at every reached callback, skipped callback absent, required callback absent, wrong actor, stale Scene lifetime, wrong Ready backing, invalid layer lifetime. None are actual authored actor inputs/guest execution.

Source draft is a header-only shared method; it adds no new authored identity/ordinal/name constant and modifies no existing production file. Integration requires genuine source-captured layer/Scene/actor occurrence authority and real virtual methods, not substitution of a test-owned object.
