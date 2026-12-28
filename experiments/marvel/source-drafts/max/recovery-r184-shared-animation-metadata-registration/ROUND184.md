# R184 — shared original HitBox.Setup metadata and Animator animation path registration

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #17004 HitBox.Setup (137-byte body), #16842 Animator2d.set_AnimationSetPath (51-byte), #16843 LoadAnimationData (14-byte). Original #16991 typed Animator2dData.Load signature (owner=IReloadableAssetUser, path=String, isReload=Boolean). Independent source-level metadata/registration owner, actual typed load stays external, no asset format conversion, collision, renderer, playback, dispatch, native or held work.

- #17004 first actual HitBox.Name local value, then six original String.op_Equality calls with actual managed string literals, in order: ShieldBox→BoxType2, BodyShieldBox→4, DodgeBox→32, InstantKO→64, BodyAttackBox→8, GrabBox→16. First actual equality true writes that one actual BoxType and returns; no match leaves prior field unchanged, including null Name. These are global original source semantic literal operands (not per-authored actor or scene algorithm). Callback maps original ldstr literal identity, uses genuine source String equality, actual typed enum setter. Metadata confirms .HitBoxType TypeDef2843 Int32 underlying. No new shape/reach/collision/physics behavior. R183 actual frame metadata HitBox.Setup provider may delegate here only with real retained box source visit.
- #16842 source AnimationSetPath setter saves actual AudioMessageEnabled, writes false logical flag, directly stores supplied nullable string field, calls actual String.IsNullOrEmpty on supplied parameter. Genuine empty/null skips load and data replacement. Otherwise calls exact #16843 LoadAnimationData(false) then actual R181 #16901 SetAnimationData(returned typed data,true), including genuine nullable result; source retains own reset/index/metadata/event chronology. Finally restores prior AudioMessageEnabled on normal completion. Source has no finally for this flag; failure before restoration does not fabricate rollback. No actual audio action invoked.
- #16843 reads actual retained path field and calls external original typed #16991 Load with same actual Animator as IReloadableAssetUser owner, passed path and actual isReload flag. Metadata confirms owner/path/isReload names/types. Actual source loader/registration, texture and initialization providers remain external, no invented data, local path sorting, file access or parser. This standalone wrapper directly reuses R181 data setter and its R178/R176 owners; it does not activate any process or source startup root.

C false is unavailable/failed actual original callback, potentially after earlier writes; not a genuine miss, safe retry or permission to synthesize data. Actual source method proof and receiver/source visit mandatory, no fallback. Both methods are generic original class logic.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **127/127 O0 and O2**, links unchanged R181/R178/R176 C and common R183/R177 headers. Host fixture tests every HitBox literal branch, no-match/null unchanged, fail each source equality/literal/setter occurrence; path null/empty no data replacement, direct reload owner/path/flag, nullable data source reset, full actual linked data-registration callback order with prior audio flag restoration only on normal completion and failure at every reached callback. Opaque local refs/trace only, no actual box, data, asset, object, event, renderer/audio/playback or gameplay. Original DLL never executed.

Reproduce:

    M=../recovery-r183-shared-animation-metadata-init
    L=../recovery-r181-shared-animator-data-lifecycle
    P=../recovery-r177-shared-animator-play-request
    Q=../recovery-r176-shared-animator-query
    S=../recovery-r178-shared-animator-setters
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$M" -I "$L" -I "$P" -I "$Q" -I "$S" \
        marvel_original_animation_metadata_registration.c test_animation_metadata_registration.c \
        "$L/marvel_original_animator_data_lifecycle.c" "$S/marvel_original_animator_setters.c" "$Q/marvel_original_animator_query.c" \
        -o /tmp/animation-metadata-registration-test && /tmp/animation-metadata-registration-test
    done
