
#if defined(TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT) && !defined(MARVEL_PROLOGUE_CAMERA_RENDER_LIST_H)
#define MARVEL_PROLOGUE_CAMERA_RENDER_LIST_H
typedef struct MarvelPrologueRenderList MarvelPrologueRenderList;
typedef struct MarvelPrologueRenderListEntry {
 const void *sublayer;
 MarvelPrologueLayerItem row; /* only actual primary GO rows */
 MarvelPrologueSceneObjectRef actor;
 uint64_t incarnation;
 size_t insertion;
 float priority;
 uint8_t forced_tint[4],type; /* source types 0 normal, 1 flat, 2 shadow */
 bool has_forced_tint,primary;
} MarvelPrologueRenderListEntry;
typedef enum {MPRL_NONE=0,MPRL_COLLECT,MPRL_NORMAL,MPRL_FLAT,MPRL_SHADOW_DRAW,MPRL_SHADOW_BEGIN,MPRL_SHADOW_END,MPRL_SHADOW_COMPOSITE,MPRL_COLLISION,MPRL_RENDER_PREFIX,MPRL_PLAYFIELD_PREFIX} MarvelPrologueRenderListVisit;
typedef struct MarvelPrologueRenderListOps {
 void *ctx;
 /* Actual source Playfield._renderList and _items ownership, source Monitor
    and exact current selected Scene.Render -> Playfield.Render boundary. */
 bool (*owns_list)(void*,const MarvelPrologueRenderList*);
 bool (*owns_render)(void*,const MarvelPrologueRenderList*);
 /* #16540 after Monitor.Enter, actual Renderer.GetSingleton, Paris.EditorMode,
    EngineSettings.GetSingleton discarded reads, BEFORE Clear. */
 bool (*playfield_prefix)(void*,const MarvelPrologueRenderList*);
 /* #16370 Layer.ShouldRender, short circuit Hidden before ForceHidden.
    begin_layer is original SubLayers getter; tint follows getter and before enumeration. */
 bool (*layer_hidden)(void*,const MarvelPrologueRenderList*,const void*,bool force,bool*);
 bool (*begin_layer)(void*,const MarvelPrologueRenderList*,const void*,const void**);
 bool (*layer_tint)(void*,const MarvelPrologueRenderList*,const void*,bool*,uint8_t[4]);
 bool (*open_layer_enumerator)(void*,const MarvelPrologueRenderList*,const void*,const void**);
 bool (*end_layer)(void*,const MarvelPrologueRenderList*,const void*);
 /* #16458 current GameObjectData.GetGameObject then Active, Initialized,
    #16431 actual editor filters and current Scene.ShouldProcess. No Visible filter. */
 bool (*actor_gate)(void*,const MarvelPrologueRenderList*,const MarvelPrologueLayerItem*,const MarvelPrologueSceneObjectRef*,unsigned gate,bool*);
 /* #16458 actual actor.SubLayers after yielding own primary; null getter
    means no enumeration. Actual nonnull children enumerator is consumed in order. */
 bool (*begin_children)(void*,const MarvelPrologueRenderList*,const MarvelPrologueSceneObjectRef*,const void**);
 bool (*next_child)(void*,const MarvelPrologueRenderList*,const void*,const void**,uint64_t*,bool*);
 bool (*end_children)(void*,const MarvelPrologueRenderList*,const void*);
 /* Actual source virtual priority and Is3D reads at #16372, active item lifetime. */
 bool (*owns_sublayer)(void*,const MarvelPrologueRenderList*,const void*,uint64_t);
 bool (*tile_identity)(void*,const MarvelPrologueRenderList*,const void*,uint64_t*);
 bool (*read_is3d)(void*,const MarvelPrologueRenderList*,bool*);
 bool (*read_can_flat)(void*,const MarvelPrologueRenderList*,const void*,bool*);
 bool (*read_priority)(void*,const MarvelPrologueRenderList*,const void*,bool flat,float*);
 bool (*read_shadow_priority)(void*,const MarvelPrologueRenderList*,float*);
 /* #16376 actual render prefix, source editor getter, ignored ForcedTint
    getter, source ShadowRenderTarget same real Playfield shadow. */
 bool (*read_render_editor)(void*,const MarvelPrologueRenderList*,bool*);
 bool (*read_shadow_state)(void*,const MarvelPrologueRenderList*,const void**);
 bool (*set_tint)(void*,const MarvelPrologueRenderList*,const MarvelPrologueRenderListEntry*);
 bool (*read_shadows)(void*,const MarvelPrologueRenderList*,bool*);
 /* Actual source normal/flat/shadow subtype dispatch, or source RenderList
    Push/Pop/DrawTexture at outer shadow marker. No synthetic no-op. */
 bool (*render_entry)(void*,MarvelPrologueRenderList*,const MarvelPrologueRenderListEntry*,MarvelPrologueRenderListVisit);
 /* #16540 CollisionLayer.ColorTint = Color.FromNonPremultiplied(255,255,255,192),
    followed by actual CollisionLayer.Render even when its own branch returns. */
 bool (*collision_tint)(void*,const MarvelPrologueRenderList*,const void*,const uint8_t[4]);
 bool (*collision_render)(void*,MarvelPrologueRenderList*,const void*);
} MarvelPrologueRenderListOps;
struct MarvelPrologueRenderList {
 const MarvelPrologueRenderListOps*ops;
 MarvelPrologueCameraPass*camera;
 MarvelProloguePlayfieldRuntime*playfield;
 const void*source_list;
 SDL_mutex*monitor;
 MarvelPrologueRenderListEntry*items;
 size_t capacity,used;
 const MarvelPrologueRenderListEntry *current,*marker;
 uint64_t outer,serial,current_visit;
 unsigned layer_visits;
 MarvelPrologueRenderListVisit visit;
 bool prepared,locked,refresh,rendering,failed;
};
bool marvel_prologue_render_list_prepare(MarvelPrologueRenderList*,const MarvelPrologueRenderListOps*,MarvelPrologueCameraPass*,MarvelProloguePlayfieldRuntime*,const void*,SDL_mutex*,MarvelPrologueRenderListEntry*,size_t);
bool marvel_prologue_render_list_run(MarvelPrologueRenderList*);
/* R114 direct callback pair, only actual synchronous primary Texture normal entry. */
bool marvel_prologue_render_list_read_static(void*,const MarvelPrologueCameraPass*,const MarvelProloguePhysicalTexture*,MarvelPrologueRenderListItem*);
bool marvel_prologue_render_list_owns_static(void*,const MarvelPrologueCameraPass*,const MarvelPrologueRenderListItem*);
#endif
