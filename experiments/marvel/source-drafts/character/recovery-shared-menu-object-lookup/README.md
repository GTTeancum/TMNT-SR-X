# Original shared menu object subtree lookup

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Source #14029 GameMenu.GetMenuObjectByName, #14414 SubMenuControl, actual typed MenuObject list enumerable; same #9408 Name equality and actual #9559 recursive child query. #9559 direct #9560 same receiver; recursion preserves separate parent argument, genuine #9430 list read, actual typed GameObject2d cursor, original castclass. First original direct/root or child name match returned; every acquired cursor disposed including failures. #14003/#14010 and #14007 retained property getters. Actual object/virtual occurrence/typed list/cast/string providers mandatory. No authored hierarchy/selection or active context.

C11 strict O2 UBSan PASS12 abstract token lookup/first-match/nested/absent and disposal/failure checks, actual original shared source only. No live input, actual selection, render or native/held.

    P=marvel-drafts/character/recovery-shared-menu-object-lookup
    M=marvel-drafts/max
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I"$M/recovery-r177-shared-animator-play-request" -I"$M/recovery-r176-shared-animator-query" "$P/"*.c -o /tmp/root-menu-object-lookup && /tmp/root-menu-object-lookup
