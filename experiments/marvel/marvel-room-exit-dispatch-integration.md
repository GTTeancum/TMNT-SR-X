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

Review was static. Neither the optional route nor the delay helpers have been compiled or run.
