# Original shared GameObjectLayer Add/Insert and GameObjectData constructor

Source-only exact original ParisEngine GameObjectLayer.AddGameObject #16437 (19 IL bytes), InsertGameObject #16438 (20 IL), and actual GameObjectData .ctor(GameObject2d,bool) #16385 (50 IL). ParisEngine.dll SHA ab7f5e3a2b2526a9508e9c5f31e0c0c488e3fa9d1ea42f91f5229a391d9b1805. Actual shared R208 Playfield.Init overlay dependency, not authored scene/actor. No actual actor/layer/allocation/render/resource/physics/scene/native/held activity.

## Exact #16385 source
- Original pre-base fields _goTemplate="" 0x25b0, Saveable=true 0x25b1, SceneOwner="" 0x25b3. Actual nonvirtual System.Object ctor. Then original GameObject setter #16388 (literal backing field 0x25af), supplied actual nullable actor; actual Saveable setter #16393 with supplied bool. Do not omit initial true write when caller false. Exact actual new object constructor occurrence required, no data/actor construction provider artificially made.

## Exact #16437/#16438 source
- First actual global Scene2d.Active getter, retain exact original receiver. Then original newobj GameObjectData(actor,saveable): provider must return actual newly allocated unconstructed GameObjectData ref/ctor occurrence, direct above original #16385. No publish or reused fake data before actual ctor returns.
- After constructor, original retained Active Scene (not fresh Active, not supplied layer.Scene) gets direct existing R167 #13190 AddGameObject(data,true) or #13191 InsertGameObject(index,data,true). Actual same Scene/mutex owner qualification required. Original index supplied unchanged, original generate-name argument true; actual R167 method owns its original list monitor/OnObjectAdded and editor predicate, no duplicate list insertion/name generation.
- Original null Active receiver still precedes actual constructor evaluation; completes constructor before null virtual call failure. Adapter refuses normal return after that, never selects a replacement Scene. Actual nullable actor is passed to constructor; R167 later actual OnObjectAdded gate fails if source cannot dereference it. No synthetic actor/body or default receiver, no layer-specific state access beyond actual method-owner qualification.
- Exact original data and same actual Scene/source callback identities; no actual provider installed. Required actual allocation and owner callbacks are source contracts only; fixture uses abstract tokens.

Host GCC C11 Wall Wextra Werror UBSan PASS47. Original constructor exact pre/base/post writes, saveable true/false, direct actual shared R167 Add vs Insert source methods (abstract scene lists and monitor). Actual Scene Active changed during constructor still uses initial retained receiver; failure at every reached callback, null Active constructor evaluation, null actor constructor and later source insertion failure, stale/wrong Scene ownership and monitor Enter acquired-failure finally. No actual actors/layers/Scene/resource or graphics operations executed.

Compile from this directory:
    m=..
    cc -std=c11 -Wall -Wextra -Werror -fsanitize=undefined -I "$m/round160-shared-original-scene-get-player" -I "$m/round167-shared-original-scene-object-insertion" verify-original-layer-object-insertion.c -o /tmp/verify-r209 && /tmp/verify-r209

Directly reuses original R167 existing source owner; no duplicate scene list or source actor lifecycle code.
