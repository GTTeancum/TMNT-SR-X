# Original shared MenuObject and GameMenu base constructor source

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact Engine #14002 GameMenu actual typed List<MenuObject> construction and field before direct System.Object ctor; #14049 MenuObject actual Visible=true, source Vector2.Zero render offset, original typed List<String> dependencies then direct GameObject2d #9330 constructor. #15217 GroupControl same direct base, #14417 SubMenuControl original source empty path before same direct base. Real completed source newobj/base providers required; no fake GUID, no actual allocations or hierarchy, no actual UI.

GCC C11 O2 strict UBSan PASS11 bounded source order and negative gates, real full constructor callback refuses in abstract fixture. Only prefix positive tests, no full runtime ctor receipt, no native/held.

    P=marvel-drafts/character/recovery-shared-menu-base-constructors
    M=marvel-drafts/max; S=marvel-drafts/mission
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I"$M/recovery-r176-shared-animator-query" -I"$M/recovery-r177-shared-animator-play-request" $(for d in "$S"/round*; do printf '%s ' "-I$d"; done) "$P/"*.c -o /tmp/root-menu-base-ctor && /tmp/root-menu-base-ctor
