# R215 — original shared Scene2d GameObject2dList retained getter/setter

Original supplied ParisEngine.dll SHA256
ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805.
Independent source-only owner for actual #13109 (117 IL bytes), previously
external missing dependency of R210 #16404 and #16421 Layer.Init, and
#13110 (8 IL bytes). No actual save/serialization/asset/scene/actor use.

* #13109 raw _saving field 0x04001f07. False branch IL006e direct actual
  nullable _goList field 0x04001f10 return, no new list or filtering.
* True branch IL0008 actual fresh List<GameObjectData> TypeSpec819,
  original source _goList field and its enumerator. Fresh destination
  separate from actual original backing; no raw field overwrite.
* Each actual current GameObjectData, its first actual GameObject,
  then fresh ParisObject.SerializingScope #9686 (actual PropertyScope
  enum Int32 backing, not boolean; signature 000011a81c, TypeDef2567,
  value__ signature 0608), then actual virtual #9706 GetProperties
  (scope, true). The latter is original overload forwarding to #9708
  with extra false. It must be the actual property-list return; no
  reflection or serialization performed by this owner itself.
* Second fresh GameObject from same current GameObjectData, then actual
  virtual IsBaseSceneObject #9688. Only true reads actual returned
  PropertyData List Count; <=1 skips. False does not query Count, so
  genuine null property list can be ignored on non-base branch.
  Included entry adds exact same Data reference, no actor cloning.
* Fresh MoveNext loop and original finally Dispose, only then destination
  return. On attempted enumeration callback failure still calls Dispose
  if actual retained authority exists. Lost authority fails closed;
  no surrogate disposal/managed exception emulation.
* #13110 direct set same nullable raw backing, no event, copy, reset
  or dispatch. Provider must supply genuine retained Scene/list/property
  and actor identities. No root/activation or R210 binding modified;
  this shared source method is available for qualified future callback.

Strict source-only host:
```sh
gcc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -fno-sanitize-recover=all \
 -I experiments/marvel/source-drafts/mission/round160-shared-original-scene-get-player \
 experiments/marvel/source-drafts/mission/round215-shared-original-scene-object-list-metadata/verify-original-scene-object-list-metadata.c \
 -o /tmp/verify-r215 && /tmp/verify-r215
```
PASS 194 abstract callback checks: normal nullable backing getter,
source saving branch fresh destination and exact source Data membership,
changed actor identity between original getters, full enum scope values
and original true argument, property count conditional, all callback
failure/ownership-loss prefixes with finally, null source/first and
second actor/property list, no output on failed getter, actual nullable
raw setter/wrong owner. No live save/serialization, files, scene,
actor, graphics, asset, network, native build, guest or held startup.
