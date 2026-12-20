# Room-exit dispatch: physical actor, not controller seat

Keep TMNT's stock path and room/Level lifecycle. The Marvel-only routing must begin with the actual colliding actor and the enrolled door before stock effects. The earlier typed Stage callback carries the door, but loses the collider and runs after TMNT's seat loop. Leave that product path disabled until the correct sender and recipients are bound.

## Sender and recipients

- An enabled overlapping player body is not proof of a selected hero. Retail adds the eligible player interface and door visibility, performs the normal trigger notification to the physical collider, honors the once-only rule, then rereads door Active. An already-consumed door does not continue.
- The Stage route additionally needs door authority. It takes the shared seed and generates the complete configured delay array before sending the local room-exit message. The door is deactivated after synchronous dispatch. The sender does not skip this work because the movement delay is nonpositive.
- Retail delivers the room-exit message through the focused, nondisposed receiver chain in reverse link order, limiting object receivers to the same Scene. Player movement accepts a positive door delay and selects its sample by the actual PlayerID modulo configured MaxPlayers. The linked reserve can receive even if it could not physically trigger the door. Treat the absent-array default as its own path, not as a fabricated sample.
- Do not iterate controller seats or use the physical collision set as the recipient list. Neither controller readiness nor current hero is the player receiver gate. Do not move the Stage callback ahead of player, bumper, or autoscroll effects without proving actual recipient order.

## Native reuse and remaining evidence

The isolated delay headers reuse the stock local generator. They do not bind the live Marvel shared RNG cursor, authorize doors, or dispatch. Reuse native per-body exit state fields only after verifying the actor identity, timer and target setup with qualified geometry and draw order. The native forward-only movement wrapper is not yet qualified as a whole. Keep TMNT's separate default route unchanged.

Review was static. Neither the optional route nor the delay helpers have been compiled or run.
