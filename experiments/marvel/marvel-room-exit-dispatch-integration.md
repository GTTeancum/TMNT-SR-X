# Room-exit dispatch: physical actor, not controller seat

Keep TMNT's stock path and room/Level lifecycle. The Marvel-only routing must begin with the actual colliding actor and the enrolled door before stock effects. The earlier typed Stage callback carries the door, but loses the collider and runs after TMNT's seat loop. Leave that product path disabled until the correct sender and recipients are bound.

## Sender and recipients

- An enabled overlapping player body is not proof of a selected hero. Retail adds the eligible player interface and door visibility, performs the normal trigger notification to the physical collider, honors the once-only rule, then rereads door Active. An already-consumed door does not continue.
- The Stage route additionally needs door authority. It takes the shared seed and generates the complete configured delay array before sending the local room-exit message. The door is deactivated after synchronous dispatch. The sender does not skip this work because the movement delay is nonpositive.
- Retail delivers the room-exit message through the focused, nondisposed receiver chain in reverse link order, limiting object receivers to the same Scene. Player movement accepts a positive door delay and selects its sample by the actual PlayerID modulo configured MaxPlayers. The linked reserve can receive even if it could not physically trigger the door. Treat the absent-array default as its own path, not as a fabricated sample.
- Do not iterate controller seats or use the physical collision set as the recipient list. Neither controller readiness nor current hero is the player receiver gate. Do not move the Stage callback ahead of player, bumper, or autoscroll effects without proving actual recipient order.

## Native reuse and remaining evidence

The isolated delay headers reuse the stock local generator. They do not bind the live Marvel shared RNG cursor, authorize doors, or dispatch. Reuse native per-body exit state fields only after verifying the actor identity, timer and target setup with qualified geometry and draw order. The native forward-only movement wrapper is not yet qualified as a whole. Keep TMNT's separate default route unchanged.

## Correct collision phase

The native door candidate loop runs just after each player moves. Marvel checks contacts only after the all-body movement, camera and first terrain phases and the link update. It dispatches from inside the ordered pair pass, before the second terrain phase and linked-owner publication. A callback at the end of the native body loop is still too early for some links; the stock post-tick is too late, after attacks and HUD.

Use the existing isolated post-link pair callback only when its provider can supply the live ordered body cache. Preserve source-list order, Y then X, ascending mask bits, and each bucket's insertion order. The enrolled door is the source trigger body; use the other body's actual player owner. Do not reverse the pair, recompute overlap, or deduplicate axis visits. Normal trigger contact refuses physical solving even when it causes an effect; distinguish that from an unavailable owner binding. Keep both body slots and owners alive throughout iteration; deactivation may enqueue an invalidation but must not remove or free cached entries synchronously. No native callback has been installed.

## Door body ownership

The cooked object reader now preserves the authored local box and one-shot rule. The stock packed rectangle is already positioned in world coordinates using the live position at export; its separately packed pose may come from the starting position. Subtracting one from the other is not a reliable way to reconstruct the original local trigger.

Marvel's trigger owns a distinct body, not a Character body and not just its packed geometry. Init attaches that body to the door and passes the live position through the existing RigidBody position operation. On reset the enabled setter queues an invalidation before trigger type, player mask, and no-terrain mask are assigned. Base reset then publishes the final Active and Position through the actual setters. On teardown release the body only when the collision cache and any in-flight callbacks can no longer see it.

The next cache drain must see the same body, motion record, and active-scene owner with the final settings. Do not register eagerly in source or loader order. The player-only mask bypasses camera clamping and terrain movement; it does not bypass the ordinary 3D post-pass floor read and previous/intermediate pose bookkeeping. Initial displacement, tick-driven movement, and passive-speed participation are off for this trigger. Reuse compatible existing body services without borrowing Actor2d movement initialization. The body owner is not yet mounted.

### Placement and retirement

Placed triggers construct bodies in the initial GameObject layer visit, after Scene setup has installed its manager and associated the genuine typed object rows, but before the scene Reset. Only the actual product Trigger owner may allocate and attach the body there. Preserve the cooked local rectangle and match the provisional loader occurrence to the same Scene and owner. A native ordinal receipt identifies the placed object; it does not grant a body or make the stock RoomExit an uninitialized Trigger. Do not use the later tick-time Init fallback or clear a stock initialized flag to force the visit.

During teardown the Trigger runs its base uninitialization, then checks and rereads the body attachment. Destroy acts on the captured physical body: if an active Scene exists, invalidate that body through the live manager before clearing its owner; with a known absent Scene, clear the owner without the queue operation. After a successful Destroy the Trigger clears its current attachment without an equality check. The Destroy step neither sets Enabled nor immediately frees anything. Keep the pair-to-body association and body storage available to the pending queue and retained contact caches until their owning lifecycle retires them. The native Scene roster and the typed active-object membership check are separate; a missing receipt is not known absence.

## Composing the optional startup overlays

The RoomExit ordinal-loader patch is a sibling of the Level/Stage admission chain, not a patch that can be applied on top of it unchanged. Both variants replace the lifecycle guard and edit the settings-only fallback. Keep the individual profiles independent when combining those hunks:

- Any selected lifecycle requires decoded Level admission, revoke, and a publisher. The required Stage-room profile additionally needs key selection, per-room byte verification, and adopted publication. The typed RoomExit profile independently requires the typed-sender compile flag and both door match/enroll callbacks. Neither profile may use the settings-only fallback. The stock null lifecycle is unchanged.
- The selected door path still matches the emitted room/object/payload before stock construction and checks actual Scene membership after it. That proves provisional native placement only. Do not run retail target cleanup in that per-row callback: later placed actors are not registered yet, and cleanup resolves through the actual active Scene registry.
- The Stage chain checks adoption while the decoded allocation is still live, then publishes only after normal startup and the final reserve check. When an adopted publisher is present, refusal revokes; it never falls back to legacy publication. This late hook cannot supply the typed, complete Scene registry for earlier Trigger initialization or Reset.

This is a source composition boundary, not a mounted typed door owner or a tested patch stack.

Review was static. Neither the optional route nor the delay helpers have been compiled or run.
