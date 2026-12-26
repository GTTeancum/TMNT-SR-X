# R66 — owned-port source named Hero Read, passive digest

Source-only successor to High R65 read-only MRP1 root. R63/R64/R65 remain prerequisites; apply this patch with -p1/fuzz=0 after R65. No user file read/write, EULA acceptance, input, gameplay, selected Stage, reward, restart writer, or guest execution.

## Original source

Game.exe SaveGame.Read #432 consumes each serialized HeroInfo name via ReadString at IL006b, reaches actual CharacterManager.Singleton #1100 at IL0071 and GetCharacterIndexByInternalName #1105 at IL0077. #1105 loops canonical Characters list, reads CharacterInfo.InternalName (#2462), ldc.i4.3 at IL0022 and calls memberref1208 System.String.Equals(string,string,StringComparison) at IL0023; 3 is InvariantCultureIgnoreCase. It returns first matching index or -1. The original then applies HeroInfo.Read #381 to that actual canonical index or consumes via temporary HeroInfo if unknown. The port-owned strict subset only permits the actual canonical spelling for all15 named source keys; unknown/missing/ambiguous keys remain rejected, no claims for other spellings or original desktop saves.

Complete source-name bijection preserves exact serialized order and stored values, independent of source ListPriority ties. Actual owner re-queries same real CharacterManager getter for each serialized file row, checks current source canonical name and retained bijection, and stores state on the matching actual replacement HeroInfo identity. Post-load root independently checks current names and inverse bijection, all60 replacement identities distinct from every ctor identity and each other. Source base row0 true vs rows1..3 false unchanged. Same actual SaveSystem mutex, actual original worker and DoneLoading order unchanged.

## Passive diagnostic

MRP1 read-only macro record grows from 648 to 658 words. Existing slots624..647 unchanged. New slots648 actual byte extent,649 digest-valid marker,650..657 eight little-endian uint32 words of SHA256 derived from the actual retained row0 native-open record, compared to its actual storage receipt, only after four real completed reads and retained Progress verification. No second file access or writes. For independently named TEST-ONLY-REOPEN fixture only, expected extent 1991, marker1, digest words hexadecimal 91b7ef4b 70b6b488 57500684 d6bd4af7 9cd71092 cdd17b20 bc1e4001 d5d521a2. This is test expected data, not hardcoded guest results. No fixture binary committed.

## Verification scope

Host UBSan actual codec/projection: previous 2 positive/10 negative plus 2 positive reverse-manager order mapping (canonical name association, unchanged values/order) and 2 negative duplicate source/serialized name checks (output unchanged). Native NXDK actual changed projection, native reopen owner, MRP1 root all3 Intel i386 COFF compile-only on R65 exact source projection. Full source link/build and actual read-only guest are separate and unclaimed pending coordinator. All prior V33 genuine passive title proof unchanged.
