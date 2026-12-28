# Shared original Scene2d.RepopulateGroupInfo

Source-only reusable #13187 (269 IL bytes) from authorized ParisEngine.dll SHA256 ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Original Scene object/group list/map lifecycle, independent of startup or selected stage. No format discovery, authored group/actor recreation, native build, guest or held operation.

First phase:
- IL0001 actual Scene.UntaggedObjects getter, Clear. IL000c actual GameObject2dList getter, GetEnumerator.
- Each actual Current GameObjectData, actual get_GameObject IL0022. Real null object skips. Nonnull initializes untagged=true.
- IL002e fresh Groups getter and actual group enumerator for each nonnull object. Current actual group, virtual Members getter (0x060032ab), actual actor Id getter (0x06002480) **each reached group**, then actual Members.ContainsKey(actual Guid). First true sets untagged=false and leaves, otherwise continue. No group Type/Difficulty/Active test, no synthetic or deduplicated GUID.
- IL006c finally dispose group enumerator before possible IL0076 fresh UntaggedObjects getter and Add(original GameObjectData), ignored bool. IL0095 finally dispose outer object enumerator before second phase.

Second phase:
- IL009c actual GroupsByTypes getter, Clear. Index=0. IL0100 **fresh Groups getter and Count each iteration**; if index < Count, fresh Groups again at IL00ac then Item(index).
- IL00be current GroupsByTypes getter, actual group Type getter, TryGetValue(Type).
- Absent only: allocate actual group list, fresh GroupsByTypes getter and fresh same group Type getter, map Add(type,new list). Present uses actual returned list. Then List.Add(actual group); increment index. No sorting, deduplication or injected type.
- Group Type is actual enum TypeDef2593 (.GroupType), underlying Int32 from value__ signature 0608; pass original int32 value without filtering. Id is actual System.Guid value, represented as its fields for source callback, not a byte-format decoder or fabricated identity. Provider carries actual native equality semantics.

Header reuses unchanged R160 ref declarations (manifest SHA256 9e65a59b7df4e9c171d0449b869e26abe0a82ad870e7e9d2fe06a70b04f79c6b). Real provider supplies genuine retained source collection identities, actual getter results, original enumeration and equality/lifetimes; no duplicate data map built here. Status incomplete on invalid/missing callback, not a normal return. Entered enumerators dispose while authority valid on callback failure, no stale dereference or replay of partial mutations. No actual provider is bound. Actual group Id membership may contain duplicate authored GUIDs; this method uses real ContainsKey only, never assigns replacement GUIDs.

Host abstract test from this directory:
  cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I ../round160-shared-original-scene-get-player verify-original-scene-repopulate-groups.c -o /tmp/verify-original-scene-repopulate-groups
  /tmp/verify-original-scene-repopulate-groups

PASS 76 cases, exact reached getter/iterator/collection calls: empty outer/groups; null actor skips; tagged actor early leave; untagged actor scans both groups and appends original data despite ignored bool; two same-type groups one list, fresh Type only on insertion; failures at each reached callback and nested/outer disposal, invalid Scene lifetime. Actual source-only host verification, no authored or gameplay execution.
