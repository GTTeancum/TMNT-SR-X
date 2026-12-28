# Original shared ContextManager registry queries

Original ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Exact #20010 current info uses three actual retained list field reads, first Count gate, second actual list receiver, third Count -1 index. #20012 Count, #20011 current Context, #20022 Content with actual #20033 GlobalContentManager fallback, #20023 Path with actual empty source literal if nullable. Shared actual raw getter #20033 GlobalContentManager, #20005 NextContext, #20020 Services; #20025 ContextLoaded equals actual raw next string to actual empty, no synthetic loader readiness or default selected context. Original nullable source values preserved. No actual resource, context root, network, asset, state transition or load.

Strict GCC C11 O2 UBSan PASS35 isolated abstract source checks: changing count, nullable row/fields/global, exact lookup receiver/order, each failure prefix, raw refs, source actual equality including null. Source uses existing R160 typed refs.

    P=marvel-drafts/wave/recovery-shared-context-stack-queries
    gcc -std=c11 -O2 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all -I marvel-drafts/mission/round160-shared-original-scene-get-player "$P/verify-original-context-stack-queries.c" -o /tmp/root-context-stack && /tmp/root-context-stack
