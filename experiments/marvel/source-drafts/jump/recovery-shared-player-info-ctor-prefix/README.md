# Original shared PlayerInfo constructor prefix and raw metadata

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #10245 pre-Controller prefix IL0000–002b only: original direct local=true; interned empty String and direct ReadyContext field; Object ctor; source local=(input type enum !=8), supplied UInt8 _playerID. Original #10263/#10264 direct local/inverse logical field, #10258/#10278 direct stored byte metadata. Reuses existing PlayerInfo logical field/claim provider; no real player/ID assignment or selection, controller/Save/device/network absent, no complete constructor or actual runtime.

Host strict C11 O2 Werror UBSan PASS17 abstract source checks exact prefix and fields, failure at every reached callback, nullable empty failure, signed enum and UInt8 edge cases. No native/held.

    P=marvel-drafts/jump/recovery-shared-player-info-ctor-prefix
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I marvel-drafts/jump/recovery-shared-player-info-lifecycle "$P/"*.c -o /tmp/root-player-info-ctor && /tmp/root-player-info-ctor
