# Exit and Team Special binding lifetimes

Static findings. This does not wire a runtime path.

- Native room exits already have a lifetime long enough for delayed reads. The Level owns the exit array and its row bytes; a room graphics swap does not free either. A Marvel active-room receipt still ends before room teardown, independent of that backing lifetime. A retained native exit row does not establish the original nullable target or entrance.
- Resolve Team Special during the product's SetupAttacks phase before activation, from the current body's fixed hero. The native attack array is populated by name, so the existing Special pointer alone does not prove the authored attack. Binding needs the exact emitted row, its signed cost, and the current body and attack-list lifetimes.
- A hidden prompt animation can advance without a resident texture. Hidden native frames suppress sounds, not state-affecting event callbacks. The eligible hidden update can also encounter the initial clip before either Team Special clip is selected. Qualify the authored timing and event path for every reachable clip before adopting the existing Animator call; an entry-time pack borrow alone does not do that.

## Native call sites

- RoomExit calls the Scene receiver after applying the exit effects and before deactivating the issuing object. The stock receiver sees only the packed record; a Marvel opt-in at that boundary needs the original enrolled exit and Scene. Reset restores position and active state without retiring the exit. Resolve target and entrance when the delay expires, while the issuing room still owns the request. Revoke active-room access at the committed focus handoff and storage access before room teardown.
- The ordered typed attack catalog can establish the first matching Player attack and signed cost from the fixed body's attack ID before names are collapsed. It cannot establish a native hit. Capture the actual packed row ordinal when the writer appends that attack and verify the live hit carries that row in the current attack list.
- Fresh prompt installation selects the first authored clip and ends with zero delay. Reset instead restarts the current clip at its authored first-frame delay without dispatching frame-entry messages. Native Animator initialization loads a delay immediately; replacing the animation data matches the zero-delay tail but can dispatch entry messages. Neither operation alone proves the startup clip's authored event behavior.
