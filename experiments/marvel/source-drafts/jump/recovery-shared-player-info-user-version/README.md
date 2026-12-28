# Original shared AssemblyInfo and PlayerInfo version metadata

ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact #10261 PlayerInfo.UserVersion: direct original #10263 IsLocal getter, false returns actual retained _version, true uses actual source EntryAssembly / #9908 VersionRevision / Convert.ToInt32 string. Shared original static #9903 AssemblyInfo.Version and #9908 actual Version.Revision then Int32.ToString, preserving signed values and source conversion order. Genuine source metadata providers only; no host assembly inspection or actual player/network/Save. Actual nested same object/visit identity required.

C11 O2 strict UBSan PASS26 isolated callback tests, including direct prior #10263 source composition, negative revision and all reached failures/no output. No actual source assembly inspected, no native/held.

    P=marvel-drafts/jump/recovery-shared-player-info-user-version
    J=marvel-drafts/jump
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I"$J/recovery-shared-player-info-ctor-prefix" -I"$J/recovery-shared-player-info-lifecycle" "$P/"*.c "$J/recovery-shared-player-info-ctor-prefix/marvel_original_player_info_ctor_prefix.c" -o /tmp/root-player-info-version && /tmp/root-player-info-version
