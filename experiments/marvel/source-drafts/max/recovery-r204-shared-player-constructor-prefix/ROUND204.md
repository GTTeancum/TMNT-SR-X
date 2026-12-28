# R204 — shared original Player constructor initial field/child prefix

Read-only Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58. Original #9581 Player::.ctor 545B, exact bounded [0000,00f4), before color-flash definitions and later actual Character base ctor. No whole ctor claim. Original class shared fields, no authored hero/Stage-specific algorithm. No actual object allocation or resource/input/FX/renderer/audio/actor/native/root/held.

- Original first #9827 PlayerSprint newobj: separate actual reserved source child and original Object::.ctor (sole #9827 body), then same child _sprint publication. Framework Vector2.Zero→_initialInputDir, _cutsceneCollisionsEnabled=true, _nextState=5 (actual PlayerState enum Int32, value__ metadata verified), _lastShowPlayerIDTime=Single.MaxValue, _stateBeforeDeactivated=255 (Byte). Source #2348 new Trail(5,0.03333333507180214f,1) real complete actual Trail/MotionTrail child constructor owner external; same reference _heroSwapTrail. No fake no-op Trail or physical filter creation, missing child stops. Vector2.Zero→_roomExitTarget.
- Three distinct actual Animator2d #16808 newobj at offsets0058/0063/006e; direct complete existing R186 shared constructor for each exact child receiver/visit before publishing _playerSpawnIDAnim, _swapInFX, _swapOutFX (original ctor order differs from Init). Distinct source object and occurrence identities, no alias or inferred default. Vector2.Zero→_swapFXOffset then Vector3.Zero→_climbOutPos.
- Actual source typed generic list constructors recovered using TypeSpec rows56/67/244: List<GameObject2d>()→_groundImpactTargets, fresh EngineSettings.Singleton→MaxPlayers then List<Byte>(capacity)→_specialTeamUpWaitingIDs; independent fresh settings/MaxPlayers then distinct List<Byte>(capacity)→_specialTeamUpActivatedIDs. No hardcoded seat count. Typed actual managed literal PlayerJump→DoubleTapTrackAction ctor→_flyDoubleTapAction (no input query or actual action). Three distinct List<PlayerAttackStats>()→_attacks/_powerAttacks/_parryAttacks. All source newobj references retained through corresponding typed store. Source list/child allocator and actual constructor provider required; no fictional source allocation.
- Stops before IL00f4 special flash definitions, later special HUD Animator/SoundID/replication and actual complete Character::.ctor #4989. No early parent invocation; original first field initializers precede parent. Source failure stops before next occurrence, no retry/rollback. No active binding.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **109/109 O0 and O2** directly links unchanged R186 actual Animator constructor source. Exact callback order, all 12 field publications, independent fresh settings yields different capacities in structural fixture, three distinct actual child visits before publication, every reached callback failure, alias/wrong/mismatched child visit rejection. Opaque references/scalars only; no actual source allocation, base constructor, actor, FX/input or native proof. Original executable not executed.

Reproduce:
    set -e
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
    cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$C" -I "$O" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" marvel_original_player_constructor_prefix.c test_player_constructor_prefix.c "$C/marvel_original_animation_constructors.c" -o /tmp/player-ctor-prefix-test && /tmp/player-ctor-prefix-test
    done
