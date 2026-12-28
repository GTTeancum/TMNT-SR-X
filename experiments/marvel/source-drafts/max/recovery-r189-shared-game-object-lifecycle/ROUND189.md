# R189 — shared original ParisObject / GameObject2d base lifecycle and Link source property

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #9699/#9700/#9702 ParisObject.Init/Reset/Uninit, #9727 InitDefaultPropertyValues(Boolean), #9448/#9457/#9480 GameObject2d.Init/Reset/Uninit, #9411 source Link setter. Generic shared object source boundary used directly by AnimatedGameObject/BasicAnimatedGameObject source methods R185/R188; no concrete actor or physical engine.

- #9699 ParisObject.Init direct _hasFocus=true, Initialized=true, actual PoolObject; only nonpool calls actual virtual AddMessageLinks. #9700 Reset sets _hasFocus=true, actual PoolObject and only pool calls AddMessageLinks (opposite branches). #9702 Uninit actual nonvirtual UnlinkAllMessages, direct SerializedData=null, Initialized=false. Actual links providers remain external; no message dispatch. #9727 original literal ret, including bool argument, no invented reflected defaults.
- #9448 original nonvirtual ParisObject.Init then #9727(false), actual virtual Disposed=false. #9480 nonvirtual ParisObject.Uninit then Creator=null, virtual Disposed=true, actual #9411 Link=null.
- #9457 actual nonvirtual ParisObject.Reset then ActivateByScreenVisibility=false. Actual ContextManager.Singleton.EditorMode; editor actual virtual Active=true; noneditor actual IsMemberOfVisibilityActivationGroup and only nonmember virtual StartActive; Active=false for group member, else actual StartActive; then ActivateByScreenVisibility=member. Continue virtual HorizontalFlipped=false, ForceNetworkSync=false, actual #9411 Link=null, LinkType0, actual OverrideRenderPriority.Clear (existing generic owner remains external), actual _hitsProcessed.Clear, handOfftimer=0, handOffReason=0, actual virtual InitialPosition then virtual Position setter. Actual nullable Scene2d.Active; null returns; present independent fresh Scene2d.Active then actual CollisionManager.InvalidateGameObject(same object) external source callback, no actual solver/physics or scene activation.
- #9411 exact source Link: first actual _link comparison with supplied link; changed reads old field and, if nonnull, re-reads its actual Children and Remove(same object), original bool result ignored. Store supplied link; when nonnull re-read actual link.Children and Add(same object). After both changed and unchanged, fresh _link test; nonnull independently reads left _link and right _link then actual linked object's Link, Assert.Throw(left!=linkedLink, original Circular link diagnostic). Preserve this exact source condition (not a guessed circular graph traversal or comparison to this). Successful original assertion then actual virtual ResetLinkPosition. Unchanged nonnull still reaches assertion/reset. No fallback or fake link/list.
- Same actual retained source object/visit and per-body proof, actual property, list/event, scene and position provider callbacks required. C false is unavailable/failed original callback, including partial writes, not permission to retry. Uses common R188/R185 object and Vec3 source contracts; no active product binding. Actual actor/body/FSM derived source methods not touched.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **46/46 O0 and O2**. Fixture exact nonpool/pool Init and Reset differences, editor/group/start gates, full linked reset chronology/active scene tail, Uninit order, Link detach/attach/unchanged/actual assertion cases, actual Remove(false) ignored, failure at every reached full Reset callback. Opaque local reference tokens and trace only; no actual actor, object, message dispatch, collision invalidation, network synchronization, renderer/audio/playback, asset load, guest/native or held work. Original assembly never executed.

Reproduce:

    O=../recovery-r188-shared-animated-object-reset
    A=../recovery-r185-shared-animated-object-init
    R=../recovery-r184-shared-animation-metadata-registration
    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    I=../recovery-r175-shared-animation-id-resolver
    for OPT in 0 2; do
      cc -O$OPT -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined \
        -I "$O" -I "$A" -I "$R" -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" -I "$I" \
        marvel_original_game_object_lifecycle.c test_game_object_lifecycle.c -o /tmp/game-object-lifecycle-test && /tmp/game-object-lifecycle-test
    done
