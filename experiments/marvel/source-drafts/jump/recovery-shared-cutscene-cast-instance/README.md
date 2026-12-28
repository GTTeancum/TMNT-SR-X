# Original shared Cutscene.GetCastInstance
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original #18796 retained casting map field04002963 then direct actual MethodSpec2b000402 closed Dictionary<Guid,CutsceneCast> generic #12246, same typed Guid argument and genuine typed null default. Exact same map/source child and actual type qualification required. No actual cast lookup or actor/cutscene action, registry, source state/native/held.
Strict C11 O2 UBSan PASS14 abstract checks directly linking shared generic source; true hit, null, miss and source failures distinct.
    P=marvel-drafts/jump/recovery-shared-cutscene-cast-instance
    D=marvel-drafts/jump/recovery-shared-dictionary-value-or-default
    gcc -std=c11 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all -I "$D" "$P/"*.c "$D/marvel_original_dictionary_value_or_default.c" -o /tmp/root-cast-instance && /tmp/root-cast-instance
