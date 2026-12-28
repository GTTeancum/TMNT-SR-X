# Original shared context name string query

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #12239 static SimplifyContextName: original String.IsNullOrEmpty, true preserves existing ref; otherwise literal comma, actual String.IndexOf(string) current-culture overload; negative returns original; nonnegative actual Substring(0,index). Original ContextManager #20024 calls shared actual #20023 current path first then same helper, requires actual manager/ctx qualification. No trim, asset parsing, path discovery, live manager loading or mutation. Real string operations are external source providers; C fixture only models retained string callbacks.

Exact optional 2-file patch against previously verified context-stack query header and fixture, no fuzz, byte-identical replay. Strict C11 O2 UBSan PASS47 (35 prior,12 new). Actual nullable string, empty, leading/interior comma, spaces, first comma, every reached callback failure and same-owner composition. No locale change, asset, live or native/held.

    B=marvel-drafts/wave/recovery-shared-context-stack-queries
    P=marvel-drafts/wave/recovery-shared-context-name
    R=$(mktemp -d /tmp/context-name-replay.XXXXXX)
    cp "$B"/marvel_original_context_stack_queries.h "$B"/verify-original-context-stack-queries.c "$R"/
    patch --batch --fuzz=0 -p1 -d "$R" < "$P/context-name.opt-in.patch"
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I marvel-drafts/mission/round160-shared-original-scene-get-player "$R/verify-original-context-stack-queries.c" -o /tmp/root-context-name && /tmp/root-context-name
