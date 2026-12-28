# R187 — shared original animation collection ID copy, clone, equality and update event

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #16787 BaseAnimationCollectionID.CopySources, #16792 explicit ICloneable.Clone, #16790 Equals, #16791 GetHashCode, #9159 CollectionIDString.TriggerUpdateListEvent. Generic shared source metadata identity, not authored stage/actor; no actual dispatch/clone/load/renderer.

- #16787 tests actual old _source then fresh same slot for source event remove of exact original handler; store supplied source, fresh source test and read for actual add of same handler; directly store supplied sourceData and invoke actual virtual InvalidateCache (R175 exact shared base/AnimationID/TextureID methods). This differs from #16780 SetSource: no RaisePropertyChanged and no deriving SourceData from supplied Animator. Even same-source rebind removes/adds.
- #16792 actual MemberwiseClone with source typed BaseAnimationCollectionID cast, then original object's actual Source and SourceData getters in order, actual clone CopySources (only named #16787 body in original) and return actual clone reference. Same actual cloned receiver and source visit required, distinct identity from original; no new fake ID or field copy in product.
- #9159 captures actual UpdatedList event delegate once. Null returns; nonnull source EventHandler.Invoke(sender=same actual CollectionIDString receiver, args=null), external actual event provider. Directly usable by R175 base cache invalidation callback when qualified. Actual #9158 property-change normalization and generic CollectionID<T> notification are deliberately not implemented here; Wave owns that separate audit. No actual event dispatch in this draft/fixture.
- #16790 actual isinst BaseAnimationCollectionID on supplied object; null typed result false; otherwise actual virtual ID getters left then right, original String.Equals comparison enum3 InvariantCultureIgnoreCase. #16791 actual ID test; null returns 0; otherwise actual StringComparer.OrdinalIgnoreCase getter then fresh actual ID and comparer GetHashCode. Preserve original different Equals vs hash comparer semantics rather than harmonize. Actual source comparison/hash provider external.

Standalone source C/H directly links unchanged R175 actual cache invalidation and uses same source fields/event contracts. Qualified actual receiver/source occurrence and genuine typed other/clone reference required. C false means failed/unavailable callback, possible partial effects, not permission to retry or fabricate output. No active binding or alteration of prior frozen R175.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **29/29 O0 and O2** linking original shared R175 C. Fixture exact copy chronology, same/null source, source-data supplied not derived, actual linked cache→R187 UpdatedList nullable event callback, clone source/receiver and distinct identity, original comparison vs hash mode, genuine null/wrong typed identity, every reached copy callback failure. Opaque local reference tokens and trace only; no actual object/clone/dispatch/cache/event/actor or native behavior. Original assembly not executed; no asset format, actual asset load, root/guest/held scope.

Reproduce:

    I=../recovery-r175-shared-animation-id-resolver
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$I" \
        marvel_original_animation_id_copy_notify.c test_animation_id_copy_notify.c \
        "$I/marvel_original_animation_id.c" -o /tmp/animation-id-copy-notify-test && /tmp/animation-id-copy-notify-test
    done
