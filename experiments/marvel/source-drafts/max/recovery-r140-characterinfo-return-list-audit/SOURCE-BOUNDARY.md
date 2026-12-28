# R139–R140 original CharacterInfo return, list append, traversal

Read-only source audit; documentation only. No source implementation, guest run, input, consent, or asset conversion.

## Actual already-reached prefix
R108 strict PASS_ACTUAL_PLAYER_SAVE_CHARACTER_PREFIX, actual 1,152-word record SHA256 fee0920296bf753b568e62e69ab8890d2db4fb17f9307d63032821c3aa08d849, independently read. w976=100, published PlayerManager2384, first SaveGame2387 in progress (not registered), CharacterManager reserved2414/public0, retained SaveSystem499, CharacterManager list2415, DirectoryInfo2416, actual first FileInfo2417, returned FileInfo[]2432. Actual first filename PhylaVell.zpbn, 1597 bytes, existence confirmed. Popup process Scope1, cache loaded278/stack280/FNA270/content10 before CharacterInfo raw read. No actual CharacterInfo typed return, accepted list append, complete CharacterManager constructor, or first SaveGame return claimed.

Separate R152 Asset host proof: exact original PhylaVell raw1597 bytes (SHA prefix92e8124d), decoded10128 (SHA prefixbf67b813), existing strict typed parser full EOF 280 fields (145 root,135 nested), authored Disabled=false, ListPriority=6, InternalName=PhylaVell. This is host source projection, not an actual guest load or list append.

## Fresh original IL (Game.exe)
- #1106 AddCharactersInFolder: retained DirectoryInfo.GetFiles0x14, actual per-file array entry0x1e–21, ContextManager.Singleton0x22 and ContentManager0x27, nullable manager or actual FileExists0x3a; actual FullName/RemoveFileExtension0x47/GetContentManagerRelativePath0x50; singleton0x57 and default typed LoadContent<CharacterInfo> MethodSpec0x2b at0x5e.
- Store the real returned typed object0x63; null branch0x67 skips list append. Non-null actual Disabled getter0x6b (Game #2464 literal backing load; no invented disabled state). True branch0x70 skips append, not cache publication. False branch reads original _characterInfos List field0x73 and appends same returned object0x7a.
- Both append and skip paths increment actual file ordinal0x7f–82; retained FileInfo[] Length condition0x83–87 selects next actual file. File ordinal and accepted list count must remain distinct. Never infer second filename from alphabetic order, canonical sorted order, or a manifest list.
- After all files, actual GetDirectories0x8a returns array; recursive calls0xa3 traverse each actual directory then return0xb3. Original flat authored directory can be source-qualified only on actual enumeration, no invented recursive entries.
- #1099 ctor allocates original list then actual GlobalContentManager.GetFilePath("Characters") and invokes #1106; only after full traversal Sort0x5e. Comparator #11067 calls get_ListPriority (#2466 literal byte backing getter) on first and second object, CompareTo0x1b. No premature sorting or duplicate object insertion. #1100 publishes static field0x0d only after #1099 returns; reserved ID is not public singleton.

## Future source owner constraints
Use the same currently retained original FileInfo object and original process source cache. Actual typed load must preserve original #9777 nested cache chronology, current Popup caller-held Monitor, original BinaryContentManager #10502 Scope1→2→1 and actual single #10503 Read/EndRead return. CharacterInfo is plain System.Object, not ParisObject. No extra scope or GUID/unlink. Existing retained reader TypeDef155, linked Game assembly1 TypeDef201; actual reader #911, no own Begin/End override; #10520/#10521 literal return. Noneditor #2477 path setter stores actual source AnimationSetPath then EditorMode false returns without AnimatorData, textures, or CharacterInfo.Init. True publication of cache object and later list Add are separate actual receipts. First typed object read alone does not finish CharacterManager, PlayerManager, or SaveGame.

No new executable source or activation. Parent coordinator owns backup and future candidate selection.
