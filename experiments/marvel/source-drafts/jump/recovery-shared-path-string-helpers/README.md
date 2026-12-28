# Original shared PathManager source string utilities
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #12517 NormalizePath calls actual alternate/directory separator and String.Replace, #12510 GetFolderSafe directly uses original shared Normalize, then actual last index of directory separator and source substring through separator; #12512 original direct folder same body, no separator returns same input; #12511 source GetFileName or GetFileNameWithoutExtension branch. No actual IO, host path/asset/file interaction, native or held operation. Source BCL providers required; no hardcoded platform separators.

Strict C11 O2 UBSan PASS24 abstract cases for exact source reference order, normalized vs raw identity, failures and nullable filename.

    P=marvel-drafts/jump/recovery-shared-path-string-helpers
    gcc -std=c11 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all "$P/"*.c -o /tmp/root-path-strings && /tmp/root-path-strings
