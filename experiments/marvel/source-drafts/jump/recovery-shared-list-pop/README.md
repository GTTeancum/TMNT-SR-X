# Original shared Helpers.PopAt, PopFront and PopBack
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #12250 calls original IList.get_Item then RemoveAt same index, returns exact typed retained item including null; #12251 direct PopAt(0), #12252 actual Count-1 then direct same generic PopAt (negative index reaches original BCL provider). Original frontend pool and FX source callers. No actual list, UI, scene/actor, FX or runtime mutation. Strict C11 O2 UBSan PASS24 abstract checks, no native/held.
    D=marvel-drafts/jump/recovery-shared-dictionary-value-or-default
    P=marvel-drafts/jump/recovery-shared-list-pop
    gcc -std=c11 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all -I "$D" "$P/"*.c -o /tmp/root-list-pop && /tmp/root-list-pop
