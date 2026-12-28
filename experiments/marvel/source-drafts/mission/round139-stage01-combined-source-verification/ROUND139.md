# R139 isolated independent combined Stage01 source verification

Verification-only of immutable source drafts; no implementation, root activation, held startup/CharacterInfo, asset, format, native link, guest or actual selected gameplay. Started fresh temporary directory from exact stage-r110 independent source versions for the affected files. Verified each prior frozen manifest in full (21 source/doc entries). Apply in this exact order (patch -p1 --fuzz=0):

1. Mission R132 original-stage01-fixed-spawnplayers-source.opt-in.patch (manifest f0d4bd9eec48b02c0279fe4fb5e6fa4c7d18437806e9d0da53823dcdc982b01b).
2. Mission R133 original-stage01-cutscene-all-spawn-source.opt-in.patch (7d89dade0eafada31acfdb4c0d26b946121b6faccc813021660b05f5f4fae363).
3. Mission R135 copy marvel_stage01_ordinary_spawn_source.[ch], apply original-stage01-ordinary-spawn-source.opt-in.patch (2ed2554ec2a66b92318d96b9bf43f0fdd0f74da6e79953b492b56a1a9ae21e49).
4. Mission R136 original-stage01-ordinary-physical-inner.opt-in.patch (9fe9d73cefe1d8453a1817a798f044c526fdb471139a9c7cfef0b1c44ccefc5b).
5. Mission R138 copy marvel_stage01_prepub_placement_scope.[ch], apply original-stage01-prepub-physical-scope.opt-in.patch (bdb7f92a45b31ae2e55e2cc2e2523c71c823bb6aabf304f5d05a5b13ad299813).
6. High R136 copy marvel_original_spawn_terrain_source.[ch] and marvel_stage01_ordinary_spawn_terrain.[ch], apply original-stage01-ordinary-spawn-terrain-source.opt-in.patch (d131593793d7ebff2802d22338040b835e8b93e40b7b39c1b2418fd21a396be6). Two C hunk contexts relocate by exactly +13 lines from Mission R136 positive source helper, zero fuzz, all hunks accepted; no conflict/rebase/edits. Remaining contexts exact.

COMBINED_SOURCE_SHA256SUMS records 19 exact merged C/H source files, verified from temporary directory. Does not include patch tool .orig backup, objects, assets, native binaries or full source checkout.

Native isolated compile 5 configurations × 30 source units = 150 i386 COFF PASS, actual Clang19 SDK same previous native target. NATIVE_UNITS.txt enumerates affected implementation units and the actual relevant independent Stage01 production consumers (cinematic, placement, room/session, phase, stage, camera, collision, registry and frame). No held startup or all-product root compile/link. Every configuration used same combined source overlay and forced exact modified source headers to resolve baseline quoted includes; existing TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT retained for source ABI.
* FULL: TMNX_MARVEL_SCENE_FIXED_SPAWN_SOURCE, TMNX_MARVEL_SCENE_CUTSCENE_SPAWN_SOURCE, TMNX_MARVEL_SCENE_ORDINARY_SPAWN_SOURCE, TMNX_MARVEL_SCENE_ORDINARY_PHYSICAL_SOURCE, TMNX_MARVEL_SCENE_PREPUB_PHYSICAL_SOURCE, TMNX_MARVEL_SCENE_ORDINARY_SPAWN_TERRAIN_SOURCE.
* PHYSICAL: full minus terrain.
* TERRAIN: fixed, cutscene, ordinary, terrain (no physical/prepub).
* PRIOR: fixed/cutscene only.
* LEGACY: all these six feature flags omitted.

Native flags: -target i386-pc-win32 -march=pentium3 -ffreestanding -nostdlib -fno-builtin -std=gnu11 -DNXDK -DXBOX -D__XBOX__ -D__STDC__=1 -Wno-builtin-macro-redefined -Wno-microsoft-include -Werror=implicit-function-declaration -Werror=incompatible-function-pointer-types. Include exact recovered NXDK SDK libc/winapi/SDL/zlib and stage-r110 Xbox compat/render/sound/include and egr-stage owned-load-local, marvel-paths, source/include; overlay first; forced overlay cooked_cutscene_actions_live.h, marvel_stage01_native_placement.h, marvel_stage01_product_scene_spawn_players.h, marvel_stage01_product_hero_placement.h, marvel_stage01_product_cinematic_owner.h. No host synthetic fixture rerun, no guest.

No source conflict. Scope limitations unchanged: actual bound original selected Stage/PlayerInfo/save, source initialized/attempted/registry and branch-local getter authority, actual source GameInfo dispatch/Message17 after insertion and synchronous prepub source claim remain mandatory. No actual selected placement or coordinate/result. Compile-only composition, not a runtime/boot/link claim.
