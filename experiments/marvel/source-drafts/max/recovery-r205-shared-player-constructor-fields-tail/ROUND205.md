# R205 — original Player constructor pre-base field tail / replication ctor

Read-only Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58; ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9581 Player::.ctor 545B, exact bounded [00f4,01fc), after genuine R204 same source call initial field receipt. Stops before actual Character base constructor at 01fd. No complete Player ctor claim; no actual resource, FX/audio generation, replication traffic, actor/input/state/native/root/held.

- Original _specialPressFlash: source Color.White → ColorHelper.WithAlpha(.9f) → actual Color.Transparent → actual #17974 CreateLerp(mode0,start,end, delay0, blend.2f, hold0); store actual returned source flash. Source three exact #17976 CreatePulse definitions: MediumPurple WithAlpha(.5f), timings (.03,.016,.03,.016), steps5 → _specialTeamReadyFlash; Magenta WithAlpha(.5f), timings (.016,.016,.016,.016), steps3 → _specialSoloActivatedFlash; LimeGreen WithAlpha(.5f), same timings/steps3 → _specialTeamActivatedFlash. Source typed Color callback reuses R200 value contract; actual flash creation providers external and no generated frame data, rendering or active FX. No shared flash algorithm duplication.
- At 01b4 original fourth actual separate Animator2d newobj for _specialHUDAnimator; directly calls existing complete R186 #16808 shared source ctor with exact distinct actual child reference/occurrence before publication. CanInterruptSpecialAttackAfterHit backing field true at 01c0. Three separate actual SoundID default ctor #20431 at 01c6/01d1/01dc (actual base CollectionIDStringIndexed #9166 → #9156; external complete source logical ID owner, not audio or playback), then corresponding exact PassiveAbilityStartSound, AttackSound, ExpiredSound field publication. Source Color.Transparent on actual PassiveAbilityCustomFlashColor.
- Original PlayerReplication newobj #9822 at 01f2, same actual child #9822 immediately nonvirtual CharacterReplication ctor #5580. Added reusable source C for both: actual #5580 new Boolean[2] zero-initialized source allocation, store ReplicateHomingData, then actual Object ctor. Return same child after complete body and publish _replication. No replication, network, homing/gameplay behavior.
- Each of nine new source refs must genuinely be distinct from earlier R204 actual child references and from this segment's earlier refs and parent; actual allocation/typed owner callback required. Separate HUD and replication child occurrence identities. No invented Color values, default Sound IDs, fake base or synthetic receipt. C false unavailable/failed genuine provider, possibly partial source effects; no retry/rollback. Stops before Character::.ctor call at 01fd and post-base GameSettings/HP/shake/grab writes.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **73/73 O0 and O2** directly links unchanged R186 actual Animator ctor. Exact source sequence and pulse/lerp argument order, all nine genuine-required publications, actual replication base-array/Object ctor order, all reached callback failures, missing prior, alias/invalid new child and reused visit negatives. Opaque local callback tokens/scalars only, no actual child, resource, FX, Sound ID allocation, actor, gameplay or source runtime. Original binary not executed.

Reproduce:
    set -e
    F=../recovery-r200-shared-player-init-flash-definitions
    C=../recovery-r186-shared-animation-constructors
    O=../recovery-r185-shared-animated-object-init
    R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
    cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$F" -I "$C" -I "$O" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" marvel_original_player_constructor_fields_tail.c test_player_constructor_fields_tail.c "$C/marvel_original_animation_constructors.c" -o /tmp/player-ctor-fields-tail-test && /tmp/player-ctor-fields-tail-test
    done
