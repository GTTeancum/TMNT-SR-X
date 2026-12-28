# R180 — shared original Animator2d frame message index/time queries

Exact original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #16942 IndexOfStringMessage, #16943 LastIndexOfStringMessage, #16944 GetTimeUntilStringMessage, #16945 IndexOfCustomMessage, #16946 LastIndexOfCustomMessage, #16947 GetTimeUntilCustomMessage. Metadata verifies original CustomMessageTypes TypeDef2853 enum underlying Int32 (field9893), typed string message data System.String. No authored message constant/name or actual dispatch.

- Shared exact input prefix: actual AnimationData test; absent or negative animation index returns -1; otherwise fresh data.Animations.Count and if index>=count returns -1. Valid reads actual data.Animations[index] again and holds local actual Animation object. This is not R176 CurrentAnimation selection or a substituted fixed animation.
- Forward #16942/#16945 starts at original supplied frame index without clamp, checks fresh actual retained Animation.Frames.Count each iteration. If negative starting frame enters loop its actual list index access fails (no invented clamp). If at/after count returns -1. Reverse #16943/#16946 compares original start to actual Frames.Count-1, only excessive start repeats fresh count and changes local to last frame. Negative start scans nothing. Reverse loop decrements; no per-iteration Count because original doesn't read it.
- Each reached frame reads actual Frames[i].Messages, obtains original source list enumerator; actual MoveNext then Current then actual isinst AnimationStringMessage or AnimationCustomMessage. Failed cast genuine null skips property. Typed string actual Data and original String.op_Equality (external genuine equality callback, null equality allowed), custom actual enum Type equality. On earliest match return that actual frame after original foreach Dispose finally; normal exhaustion also Dispose once. After acquiring actual enumerator, transport failure still invokes same finally cleanup, no subsequent scans/result publication, no synthetic disposal on failed acquisition. Enumerator cursor identity is actual source occurrence, not guessed generic count. No message is sent/dispatched.
- Time methods call forward search exact source body, genuine no match returns -1 Single. Match calls unchanged R176 #16959 GetAnimationDuration(animationID,foundFrame) so sum covers preceding actual frames, not matched frame duration.

Standalone C/H leverages actual generic Animator query owner R176 and directly links exact R176 prefix duration. Actual typed frame/message/list/cursor callbacks external; source proof includes retained actual Animator and actual source visit, no fake metadata or actor. C false means unavailable/failed actual provider, not genuine misses. No active integration, root, native, guest, held, format, playback, audio, renderer or actual message effects.

Strict GCC C11 -Wall -Wextra -Werror -pedantic UBSan **54/54 O0 and O2**, actual R176 C linked. Host fixture exact forward/reverse traversal, source type distinction, first match after nonmatching/other type, null string equality, high reverse clamp, no low clamp, negative forward source failure, missing data/index/empty/no-match, per-frame enumerator disposal including callback failure at every reached occurrence, both actual source time methods. Opaque reference tokens/trace lists only, not actual Animator/frames/messages. Original assembly not executed.

Reproduce:

    Q=../recovery-r176-shared-animator-query
    for O in 0 2; do
      cc -O$O -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -I "$Q" \
        marvel_original_animator_message_index.c test_animator_message_index.c \
        "$Q/marvel_original_animator_query.c" -o /tmp/animator-message-index-test && /tmp/animator-message-index-test
    done
