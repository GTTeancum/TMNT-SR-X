# R137 — selected Player flight backing owner (source audit only)

Scope: future genuinely selected Stage01 gameplay, original Game.exe #8860. This
does not select a hero, toggle flight, supply input, activate a root callback,
modify executable source, exercise a guest, or change held CharacterInfo
startup. No new movement math is proposed.

## Original occurrence and backing

- #8860 IL000d casts the actual actor to IFlying (TypeDef375), then virtual
  IsFlying #8856 at IL001a. Player #9497 reads actual backing field4815.
  Authored CharacterInfo.Flying is a capability, not this live predicate.
- Genuine true branch: actual GameSettings.Singleton #3647 (IL0024) and
  source drag getter #2988 (moving) or #2990 (not moving). Actual virtual
  FlightFloorOffset #8857 at IL0044 and IL006b; Player #9577 each independently
  calls GameSettings.Singleton then #2992. Neither occurrence is the
  native current_flying_z_offset approximation.
- The first offset is added to actual BodyComponent.FloorHeightIgnoringPits
  (ParisEngine backing field8217, body getter IL004a/004f). Read actual
  owner GameObject2d.Position.Z (IL0057), second offset, actual #2994 Z
  max speed (IL0083), #2996 Z acceleration (IL008e), and actual Position
  again (IL0097). Then actual same BodyComponent.Displacement.Speed.Z
  (IL00a6–00b5), and original ActorTick dt. Conditional Speed.WithZ
  store IL00f8 precedes MaxSpeed.WithZ store IL0128 and Acceleration
  (XY drag/Z) store IL0141. Do not integrate position here.
- Original ParisEngine RigidBody.PostTick #13679 is the source writer
  of both FloorHeight and FloorHeightIgnoringPits. Constructor zero
  backing is retained; Reset #13671 does not clear these fields.
  No new terrain query or reinitialized floor at this occurrence.

## Existing source and missing live owner

Existing `marvel_flight_delta.c::marvel_flight_update_speeds` performs the
speed/acceleration/max-speed writes, not integration. It currently reconstructs
max(c.floorHeight,0). Reuse is qualified only if same actual source-backed
body's `common.floor_height_ignoring_pits` equals that expression from
its genuine prior PostTick/constructor lifetime. Do not infer that
qualification from a terrain query or a detached actor's defaults.
`marvel_flight_settings_projection` already projects all six finite
GameSettings values; the selected source must own the actual singleton
and repeated offset reads, not a substitute settings instance.

Existing `marvel_stage01_native_first_live.c::grounded_move` reads actual
source IsOnGround/HasControl/GetDirection then FLYING predicate, invokes
the existing flight movement callback only if genuinely flying, and
returns before the nonflight neutral cap. R134 virtual ground source
correction is separate. `marvel_stage01_source_hero_runtime.c::flying`
forwards the room hook `flying_movement`, which still has no concrete
selected root callback. The future root must qualify same actual
Player/BodyComponent/Displacement physical lease, selected source actor
and original ActorTick/frame occurrence.

Existing `marvel_stage01_common_actor_body_post_tick` writes
c->floorHeight=fminf(best,p.z) then
a->floor_height_ignoring_pits=fmaxf(c->floorHeight,0). Existing
`marvel_stage01_common_actor_tick_body_displacement` retains source
speed/acceleration/maxSpeed and intermediate body position. The original
frame owner executes actor PreTick/Tick then actual body collision
source phase. Thus flight Speed/MaxSpeed/Acceleration updates belong
before that single original collision step, not another integrator.

The selected product root is absent. Stop at the source boundary;
no positive selected flight or controllable gameplay milestone follows
from this audit.
