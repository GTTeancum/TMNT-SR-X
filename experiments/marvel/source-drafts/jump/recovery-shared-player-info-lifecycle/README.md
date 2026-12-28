# Original shared base PlayerInfo logical lifecycle

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Source actual #10250/51 ReadyContext direct metadata, #10249 Ready uses actual nested getter then String.Length>0; null source string invalid callvirt not fake false. #10275 ResetReady true source interned empty string then #10251. #10252/53 StartedGame direct Boolean; actual #10266 base Reset calls setter false, #10268 base StartGame calls true, #10267/#10269 literal source return. Exact same retained owner/distinct nested source visit required. No actual readiness/selection, save, player, device or network; derived #608 and #10276/#10327 not executed or implemented.

Host strict C11 O2 Werror UBSan PASS30 abstract checks original callback ordering, nullable field/invalid length, every reached nested callback failure, same-owner and reused child visit rejection, base-only return. No actual source root/native/held.

    P=marvel-drafts/jump/recovery-shared-player-info-lifecycle
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all "$P/"*.c -o /tmp/root-player-info-life && /tmp/root-player-info-life
