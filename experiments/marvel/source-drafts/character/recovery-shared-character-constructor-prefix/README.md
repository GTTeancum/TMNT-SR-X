# Original shared Character constructor prebase prefix

Game.exe SHA256 4042e138d6f03a9f3ab27078d630e7136e79a81f096f055aa49d9c0df30b1f58 and ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original Character #4989 IL0000–00d7 exact retained child construction and field publication. Genuine shared #20171 HealthStat, #20126 DamageTaker, #20163 Freezable, #20218 Pushback, #20233 Shakable and #2356 ShadowRenderer; distinct actual typed newobj occurrences and external CLR constructor providers; actual common R186 AnimationID nested methods. Original typed arrays and retained Queue/List plus literal/Boolean/Int32/Vector2 field writes. No actual actor or resource allocation, no source base Actor2d call or complete ctor claimed.

Host GCC C11 O2 strict UBSan PASS10 exact source trace, 12 generic retained children,8 direct child visits, 4 AnimationID constructor chains (verify actual 17049/50,16777/78,9156/57), fail nested health/duplicate array/reused ID child/incorrect Shadow shared owner/failed Shadow ctor; prior original partial effects retained. Actual R186 C linked. Fixture does not run native or held.

Reproduce at workspace root:
    P=marvel-drafts/character/recovery-shared-character-constructor-prefix
    M=marvel-drafts/max; C=marvel-drafts/character
    gcc -O2 -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all $(for d in "$M"/recovery-* "$C"/recovery-*; do printf '%s ' "-I$d"; done) "$P/"*.c "$M/recovery-r186-shared-animation-constructors/marvel_original_animation_constructors.c" -o /tmp/root-char-ctor-prefix && /tmp/root-char-ctor-prefix
