# Original shared Helpers.NumberFormat metadata getter
ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual #12236 retained static field 0x04001de7; on null first read, original InstalledUICulture then NumberFormat then Clone then castclass NumberFormatInfo, same static field store, fresh field read, source literal 0x70001b5b, actual set_NumberDecimalSeparator. Always fresh final field read, warm path does not call providers for clone or set. Genuine source actual BCL operations required. No real host culture, runtime formatter, serializer, file or native/held execution.

Strict C11 O2 UBSan PASS21 abstract source callback cases (11 cold failure prefixes, warm/cache cases, fresh rereads, nullable identities and no premature output).

    P=marvel-drafts/jump/recovery-shared-number-format
    gcc -std=c11 -O2 -Wall -Wextra -Werror -pedantic -fsanitize=undefined -fno-sanitize-recover=all "$P/"*.c -o /tmp/root-number-format && /tmp/root-number-format
