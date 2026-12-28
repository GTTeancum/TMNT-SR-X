# Original shared Helpers.GetValueOrDefault
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #12246 exact actual closed Dictionary<TKey,TValue>.TryGetValue MemberRef0a00075d; true returns actual typed value including nullable reference, false returns actual supplied typed default. The original #2b000402 Guid/CutsceneCast specialization participates in multiple original cutscene methods; this generic owner does not inspect or allocate any actual collection or actor. Source provider BCL semantics/closed typed identity required, not an invented map.
Strict C11 O2 UBSan PASS16 abstract typed hit, null, miss and failure cases. No actual runtime/native/held.
    P=marvel-drafts/jump/recovery-shared-dictionary-value-or-default
    gcc -std=c11 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all "$P/"*.c -o /tmp/root-generic-dictionary && /tmp/root-generic-dictionary
