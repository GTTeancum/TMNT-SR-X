# Original shared Helpers.Resize<T>
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #12248 Math.Max target0 then separate shrink/grow loops with actual fresh ICollection<T>.Count; shrink repeats Count then actual IList.RemoveAt(count-1), grow adds same typed fill. Actual source callers include TickerControl.RefreshItemCache. Retained list/typed source provider required, no replacement collection, real list allocation or mutation. Strict C11 O2 UBSan PASS28 abstract checks of exact order and original failure/edge behavior, no actual runtime/native/held. 
    D=marvel-drafts/jump/recovery-shared-dictionary-value-or-default
    P=marvel-drafts/jump/recovery-shared-list-resize
    gcc -std=c11 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all -I "$D" "$P/"*.c -o /tmp/root-list-resize && /tmp/root-list-resize
