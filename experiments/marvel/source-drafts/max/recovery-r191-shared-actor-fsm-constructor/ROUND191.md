# R191 — shared original Actor2d and FSM constructors / logical body source creation wrapper

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9027 Actor2d ctor, #9062 Actor2d.CreateBody, #9747 FSM ctor, #9748 Init, #9755 Uninit. Generic reusable source metadata/ownership; no actual actor, body, FSM, allocation, collision solver, physics, rendering, audio, playback, native, held or root work.

- #9747 actual FSM pre-base _currentState=255, _nextState=255, _previousState=255 (metadata confirms all three CLR Byte fields), original typed state collection newobj then same actual _states field, System.Object base ctor. #9748 Init sets only current state255 and _hasChanged=false, no next/previous reset, no state clear. #9755 Uninit sets only current state255 and actual retained state collection Clear, no other flag or transition. Actual list allocation/store/clear and typed state ownership remain external, no state entries invented.
- #9027 Actor2d pre-base original newobj FSM and actual #9747 ctor, publish actual _fsm only after completion, direct _collisionBox=Rectangle.Empty source typed value, nonvirtual AnimatedGameObject ctor #17718 (unchanged R186 actual C), then actual virtual FaceRightOnStart=true and BodyComponent=null setter. Distinct actual FSM child receiver and source visit required; CLR allocation external. R186 base GameObject constructor remains external.
- #9062 actual virtual CollisionBox getter, original Rectangle.IsEmpty on value; true returns before BodyComponent read. False actual BodyComponent; existing nonnull returns without any overwrite/reset. Null reads fresh actual CollisionBox again, external original typed RigidBody(owner=same actor, collisionRect=fresh value) newobj/ctor and publishes actual BodyComponent only on success. Then four independent actual BodyComponent getter occurrences: actual horizontal camera offset property followed by body setter, actual vertical offset property followed by body setter, actual virtual Position and source body Position setter, actual body Reset. Original metadata offsets are Int32. No inferred rectangle shape, actual body allocation, movement, collision or math beyond shared callback order; actual RigidBody constructor/body providers stay external.
- R190 actual CreateBody/FSM callback providers may delegate these shared bodies when actual original receiver/virtual resolution qualifies. Shared R190 retained body/position callback types and previous R186 source constructor owner reused. Actual source method/visit/identity proof required; C false means unavailable/failed source callback, potentially partial writes, not synthetic completion or permission to retry.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **73/73 O0 and O2**, direct unchanged R186 C linkage and R190 common source contracts. Fixture complete nested ctor actual order, FSM sentinel/collection and distinct Init/Uninit preservation, nullable/existing body and gated actual external new-body constructor call with fresh second collision rect, five total body reads and exact metadata setters, alias/wrong allocation rejection, every reached constructor and CreateBody callback failure. Opaque local references/scalar trace only, no actor, body, FSM, allocation, collision, playback, native or gameplay. Original DLL not executed.

Reproduce:

    C=../recovery-r186-shared-animation-constructors; F=../recovery-r190-shared-actor2d-lifecycle
    G=../recovery-r189-shared-game-object-lifecycle; O=../recovery-r188-shared-animated-object-reset
    A=../recovery-r185-shared-animated-object-init; R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init; L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request; Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters; I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$C" -I "$F" -I "$G" -I "$O" -I "$A" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_actor_fsm_constructor.c test_actor_fsm_constructor.c \
        "$C/marvel_original_animation_constructors.c" -o /tmp/actor-fsm-constructor-test && /tmp/actor-fsm-constructor-test
    done
