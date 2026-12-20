# Exit and Team Special binding lifetimes

Static findings. This does not wire a runtime path.

- Native room exits already have a lifetime long enough for delayed reads. The Level owns the exit array and its row bytes; a room graphics swap does not free either. A Marvel active-room receipt still ends before room teardown, independent of that backing lifetime. A retained native exit row does not establish the original nullable target or entrance.
- Resolve Team Special during the product's SetupAttacks phase before activation, from the current body's fixed hero. The native attack array is populated by name, so the existing Special pointer alone does not prove the authored attack. Binding needs the exact emitted row, its signed cost, and the current body and attack-list lifetimes.
- A hidden prompt animation can advance without a resident texture. Hidden native frames suppress sounds, not state-affecting event callbacks. The eligible hidden update can also encounter the initial clip before either Team Special clip is selected. Qualify the authored timing and event path for every reachable clip before adopting the existing Animator call; an entry-time pack borrow alone does not do that.

## Admission is not initialization

- Retail looks up the first matching attack ID without initializing the other rows. It then runs that exact row's virtual initializer before the subtype check. Even a row that will fail the Player subtype check can register effect or projectile pools or initialize referenced attacks. A static wrong-class result is not permission to clear the live Special slot. Only a completed runtime resolution supplies a real null assignment; no character info leaves it untouched.
- For the original door, require actual enrollment in the live Scene object list and the matching typed lifetime. The level's lookup list can still point at an object that has left the live list, and admission can fail at capacity. Routine exit deactivation does not retire that storage.
- The parsed animation borrow authenticates metadata from the current DataSet generation. It does not prove that the selected frame's texture pieces are resident or retain them until the native draw queue flushes.

- The original nonempty damage-type lookup can mutate its cached index even if the attack needs no effect pool. A cold lookup chooses the last exact name match; a warm lookup uses that index against the current list without rechecking the name. A read-only replacement therefore needs a verified stable catalog generation, or the original cache behavior. A no-projectile, no-FX check alone is not enough.
- Prompt artwork uses the prompt's own variant and shader palette, not the hero's. Native Animator fields do not carry either value. Use the prompt's verified palette view and pass its actual variant to the existing draw. Some animation sheets are intentionally not loaded by all-sheets preload; explicitly qualify the required pieces.

## Packer and backing handoff

- For an authenticated typed RoomExit occurrence, record the payload index at the existing RoomExit append in `pack_level.py:859–866`, then record the actual placed-object index when the corresponding level object is appended at `:972–973`. Commit the pair with the accepted Level, not from a fresh path lookup. The loader selects the Scene during the object pass and uses the object's data index for both the RoomExit payload and storage slot. Confirm both indices, exact typed occurrence, and actual enrollment before assigning a lifetime.
- A completed texture descriptor is published by the native decode completion handler, after successful flush. A failed decode removes its descriptor. A sheet marked in use or allocated is not necessarily ready. The nonloading lookup can only be used after known completed decode, with the selected frame's backing retained through the usual renderer flush.

## Native call sites

- RoomExit calls the Scene receiver after applying the exit effects and before deactivating the issuing object. The stock receiver sees only the packed record; a Marvel opt-in at that boundary needs the original enrolled exit and Scene. Reset restores position and active state without retiring the exit. Resolve target and entrance when the delay expires, while the issuing room still owns the request. Revoke active-room access at the committed focus handoff and storage access before room teardown.
- The delayed exit and the pending path are different state. A second positive-delay exit unconditionally replaces the retained door, even when a nonempty path is already pending. The code first reads delay to choose the delayed branch, stores the door, then reads delay again for the timer without retesting. An immediate request does not clear the earlier delayed door. Expiry uses one retained door for the target and then the entrance, tries the pending-path guard, and clears the delayed slot even if the request is blocked.
- The ordered typed attack catalog can establish the first matching Player attack and signed cost from the fixed body's attack ID before names are collapsed. It cannot establish a native hit. Capture the actual packed row ordinal when the writer appends that attack and verify the live hit carries that row in the current attack list.
- Fresh prompt installation selects the first authored clip and ends with zero delay. Reset instead restarts the current clip at its authored first-frame delay without dispatching frame-entry messages. Native Animator initialization loads a delay immediately; replacing the animation data matches the zero-delay tail but can dispatch entry messages. Neither operation alone proves the startup clip's authored event behavior.

## Authored RoomExit to exporter

- In the original managed Scene reader, the earliest reliable handoff is the successful insertion into the owning Scene’s object-data list. At that point, the authored row ordinal, object-data record, and actual typed object are all known together. Stage that relation during the read; make it visible only after the entire Scene is accepted. The source-only reader now also rejects exit lookups from partial reads and supplies the exact accepted byte span alongside the authored ordinal.
- Carry the relation forward to the actual JSON append, where the same data/actor pair can be checked. A GUID-only join or the later position in the live list does not prove the emitted row came from that authored occurrence. Decoded target strings likewise cannot establish live nullness. The producer joining these seams is not wired.

## Shared attack table ordinals

- TATK v1 has one flat row count and no second-lane marker. The stock attack exporter has already collapsed rows by name before the attack-table packer receives them. Any opt-in ordered source input must therefore originate before that name-keying step. Use the existing writer and record the absolute ordinal at the actual append. Zero is a valid row.
- The Level packer rebuilds its own name-to-index map, and the shared field encoder writes a signed ordinal or silently emits minus one for an unknown key. Any opt-in typed references must instead use the map from the actual completed attack artifact. Otherwise an attack can be dropped or refer to a different row without a packing error. Preserve the native format and stock writer behavior. This is a source-backed constraint, not an implemented writer or live binding.

## Team Special native reuse boundaries

- Native Player initialization rebuilds the cached attack slots from the character file's name fields, including on a room transfer. The stock Special constructor then selects that slot again. A Marvel entry needs the verified attack for the actual fixed body and the original energy and state sequence; it cannot enter through the stock name lookup or Ninja Power gate. The shared pushback-reset helper is reusable after damage and homing setup and before the attack phase and animation are committed. Reusing the whole stock start would play the animation earlier.
- Xbox ordinary texture deletion flushes submitted draws before releasing the backing, but failed background decoding uses a lower-level delete without that flush. A ready flag, allocator address, or aggregate finished count does not prove the selected prompt texture is safe. Qualify the actual successful load and ensure no pending replacement of the same descriptor before the prompt enters the draw queue. This does not enable the prompt or claim a rendered result.

## Prompt sheet output lineage

- The existing animation writer has the definitive clip append, flattened frame ranges, and per-variant piece ranges. Connect the authenticated source clip and frame to those exact appends, then resolve each emitted piece through the writer's sheet list. Capture the relationship from the completed animation write, not just from source names or a later directory listing.
- No authored shader palette does not mean no native palette groups. The stock atlas can palettize when the input lacks a shader palette. The animation writer can then emit zero authored palette rows and still emit the atlas's own color table and per-sheet group assignments. The runtime check needs the actual emitted palette and group, not the source flag alone.
- Keep the Xbox staging receipt provisional until the whole output transaction succeeds. An explicitly transformed sheet has the bytes sent to the destination writer; an ordinary copy rereads the source, so attest the closed destination instead of a prior source inspection. Staging deletes the whole destination on a later failure. These are observation points, not a claim that the chosen prompt has been packed or decoded.
