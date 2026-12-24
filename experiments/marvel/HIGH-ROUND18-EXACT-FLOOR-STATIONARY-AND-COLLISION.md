# Round 18: exact source floor, stationary playfield and physical collision ownership

## Native receipts (other helpers' actual guest runs)

* Camera175 V3 passed the original scoped 175 Construct/Init/Reset chain, 100 genuine detached scene-instance clones, 30 complete original cutscene controllers with 140 typed casts, 16 CamBlock and actual Camera Reset + Intro permission. This is an explicit class scope, not a Story-selected game.
* Wave17 V2 passed all 56 original Enemy reverse PostReset and three source static SoundID qualifications during true Loading. Its 196 actor lifecycle includes three cutscene controllers and actual group writes/messages.
* Boss128 passed 128 authored scoped objects plus 100 detached native source clones and source Boss.Reset audio parameter write. Earlier HRO8 passed all five real detached original Nova pool bodies with original Init and genuine native animation render. No selected PlayerInfo or input is implied by these proofs.
* CameraHero source further integrates the same scoped scene/owner and complete original controller query; guest status is independently reported by the Xbox builder. This source checkpoint claims no selected hero, legal acceptance, controllable movement or published gameplay room.

## The exact original floor mapping defect

Original Playfield.ConvertPosToHeightMapTile uses Y = clamp(height - trunc(height*tileScale - worldY)/tileScale, 0, height-1). Stock native heightCell uses height-1-floor. On the actual Level01 702x102 scale8 map these differ in height/pit samples at 662 of 71,604 tested world cell centers. The earlier 214,812 source/native point-floor comparisons already used the exact source-specific TSTG floor view, not stock physicsHeightAt. The current source runtime now carries that exact same admitted room view into original CommonActor floor, rectangle PostTick and hero Climb source operations. The original HeightmapInfo.Empty height is 0, flag256; original rectangle floor assigns center sample if width or height exceeds tile scale, then samples four corners right-1/bottom-1, accepting only strictly greater heights. No native stock height-cell substitute. Wave independently applies this exact rectangle view to original BasicShadow.

## Scoped source collision lifecycle

The actual source CollisionManager body domain includes both Character and native Pickup Rigidbody instances. The new domain retains explicit physical Pickup body/owner identity, source registry membership and generation rather than casting a Pickup to Character. It supports original invalidation, enabled/cleanup sequence, ordered collision cache, body pose and original virtual source owner position synchronization. Pickup.Reset alone does not enqueue a body; actual original enabled setter/invalidation does. The source sidecar maintains physical body position/intermediate and source quadrant/correction. Exact collision/contact callbacks remain mandatory where original sweep/physics behavior is not yet implemented.

The original zero-displacement DoPlayfieldCollision3D branch skips axis sweeps but still executes original pit center and physical boundary logic. The original pit-center X uses Rectangle.Height/2 (not Width/2). Actual source center conversion, tile mask512, prior IsInsidePit, signed pit depth and boundary mask131 are retained. An actual OnInsidePit virtual event is required rather than silently suppressed if reached. Nonzero movement outside the existing conservative proven flat branch requires the full original source sweep owner: no stock approximation or guessed slope/contact rule.

Host UBSan actual typed nine authored Pickup shapes against the exact source Level01 terrain: conservative generic flat gate accepts 0/9; the original stationary branch accepts 9/9. Actual source ordinal366 y864 is corrected to y808, signed correction -56 and collision mask131, all other eight unchanged. Six of nine source Pickup bodies use gravity, so these are zero-displacement stationary receipts, not evidence that a later nonzero gravity-enabled frame is supported.

## Actual global pool extension

The original global pool owner can independently recognize actual registered loose ParticleFX class pools (e.g. SpawnDumpster) with a retained class-owner proof and GUID membership callback. Existing ordinary global FX, SpawnBin, Newspaper, scene-instance clone and hero registrations retain separate ownership. No recursive dictionary-only validation or fake source pool. Mission/Asset own the actual loose ParticleFX materializer and source class proof.

## Source files and validation

All accompanying C/H files are source-only. Native-header host syntax checks passed; exact actual Pickup stationary and conservative flat verification used host UBSan. All original assets, decoded source, private disassembly, binary/toolchain artifacts and test output remain outside Git.

Remaining work: qualify real full source nonzero collision sweeps, body contact callbacks and pit virtual events; integrate actual scoped camera/hero SpawnObject receipt into the same source room and real source draw, and only later source selected PlayerInfo/controller and actual movement. No rollout of the legacy stock collision approximation into unknown original behavior.
