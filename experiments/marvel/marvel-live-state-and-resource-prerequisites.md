# Live state and resource prerequisites

Static source findings. No game, build, renderer, or tests were run; this note does not enable any path.

## Inactive is not the wait state

The original Player's Inactive constructor has no independent work besides conditionally disabling the body. With no actual PlayerInfo, or if this body's fixed hero is still selected, it leaves Active unchanged. The state itself is not a blanket veto on the active-hero predicate. Reuse the Character transition mechanism, but do not substitute TMNT's wait state: that state turns the body off and later on as part of its own lifecycle. The existing narrow guard covers the constructor decision only; it does not assume the outgoing animation or deactivation already ran.

## Silver Surfer does not need a new heightmap format

After the inherited ground result, the Block and PostAirAttack paths consult the active playfield's selected heightmap entry. For a verified rectangular map, the existing cooked lookup matches the original row clamping and diagonal selection, including selection across a diagonal boundary. The stock physics ground lookup is not equivalent. The existing packed map can carry the necessary pit and diagonal bits; the blocker is authentic full-room data and a live active-playfield binding at the read. Preserve the playfield selected before the actor's coordinate reads; do not derive it afterward from the actor's room or use missing data as a non-pit answer.

## WebSwing can use the existing direct-color loader

The existing direct Tex3DS route can carry a verified opaque-white subtexture. Stock game-run glyphs demonstrate the useful ownership pattern: acquire once before Stage graphics, keep through room changes, drain queued draws and release on game-run exit. They do not themselves provide a verified white pixel. At draw submission the renderer retains the texture descriptor; it reads backing pixels and render state when the queue drains. A descriptor or material seen only at submission does not establish that lifetime. Leave the line disabled until a qualified material is bound; no new texture manager is needed.
