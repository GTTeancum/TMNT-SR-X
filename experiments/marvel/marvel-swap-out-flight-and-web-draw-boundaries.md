# Marvel integration boundaries: swap-out, flight, and WebSwing

Source review only. This note changes no engine code or build path. There is no runtime validation.

## Reuse the Character state machine for the outgoing hero

Selection changes before the incoming body's physical activation. The outgoing body stays active until its own swap-out finishes; it is not retired or replaced. The shared Character state machine can host the product-only states, but the original state's numbers collide with unrelated native states. Use named product states, not numeric aliases.

The outgoing actor's own swap-effect animation determines completion. The main body animation, a HUD timer, and scene-wide effect ticks cannot substitute. After swap-out completes, the inactive transition must check that the fixed hero slot is still unselected before disabling the body through the existing activation path. The one-frame swap latch and actual reserve-body inactivity are separate gates: clearing the latch does not make an outgoing, still-active body eligible to swap back in. The existing fixture's flag assignment does not update physics or collision state.

Unresolved: binding the fixed seat/actor owner and the separate authored effect timeline to actual native instances. Keep this route disabled until those bindings are available.

## Keep flight-aware ground state separate from raw contact history

The native Character tick and its existing clock can be reused in the ordinary player path. Fresh construction already clears the clock; ordinary placement or swap is not a reset. Do not run the normal clock update on a scene-freeze entry even if the freeze timer reaches zero during that call. Reaching the native player tick from a direct update call is not on its own proof that the original scene tick was taken.

Do not globally replace the raw previous-ground field: stock landing effects also read it. Audit only the product consumers that actually need the flight-aware ground result. Silver Surfer additionally uses specific flight states and an over-pit check, so the inherited query is not his complete policy.

## Reuse one Stage draw item for a qualified WebSwing line

For a player already admitted to Stage's ordinary sorted draw list, the existing item can carry a line-only draw when Stage subsequently culls the body. This does not cover players rejected earlier by the collector. It does not add a sort slot, use an unrelated shadow sort key, or revive a sprite or overlay.

A 1×1 white sampled region is not a standalone 1×1 Xbox texture. The native allocator requires backing of at least 8×8. Use a verified opaque-white subtexture of a supported backing, with a valid material and a lifetime through the queued draw. The existing rotated-image path can take the line geometry, but the ordinary actor item does not prove this material is bound. No line is enabled on the strength of this note.
