#include "marvel_prologue_playfield_runtime.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
#include <limits.h>
static bool fail(MarvelProloguePlayfieldRuntime*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProloguePlayfieldRuntime*r,MarvelProloguePlayfieldVisit v,unsigned round){
 return r&&r->prepared&&!r->failed&&r->ops&&r->stage_owner&&r->actual_registry&&r->actual_playfield&&r->scene&&r->context&&r->ticket&&r->scene_id&&r->incarnation&&r->ops->owns_actual_visit(r->ops->ctx,r,v,round)&&r->ops->owns_actual_playfield_source(r->ops->ctx,r,r->source_key,r->decoded);
}
static bool source(void*u,MarvelCookedBytes k,MarvelCookedBytes b){
 MarvelProloguePlayfieldRuntime*r=u;return live(r,MPF_INIT,0)&&k.data==r->source_key.data&&k.size==r->source_key.size&&b.data==r->decoded.data&&b.size==r->decoded.size;
}
/* Check exact native source map backing before dereference. Existing
 * mapCell uses strips of32; all lengths independently come from real
 * loader/extent authority. This routine never constructs native map. */
static bool map_match(MarvelProloguePlayfieldRuntime*r,const MarvelPrologueNativeMapLease*l)
{
 const CollisionMap*m=l?l->map:NULL;
 if(!m||m!=r->scene->map||!l->allocation||!r->ops->owns_actual_native_map(r->ops->ctx,r,l)||
    m->width!=357||m->height!=36||m->tileSize!=8||!m->tilePow2||m->tileShift!=3||m->tileInverse!=.125f||
    !m->heights||!m->flags||!m->pitHeights||!m->tileMasks||!m->tileMasksFlipped||!m->tileIds)return false;
 for(unsigned j=0;j<6;j++)if(!m->strips[j]||l->strip_count[j]<(r->count+31)/32||!l->value_count[j])return false;
 for(size_t i=0;i<r->count;i++){
    size_t s[6];for(unsigned j=0;j<6;j++){s[j]=(size_t)m->strips[j][i>>5]*32+(i&31);if(s[j]>=l->value_count[j])return false;}
    int32_t id;uint8_t effect;
    if(!marvel_cooked_tile_word(&r->collision,(int)(i%357),(int)(i/357),&id,&effect)||effect||!(id==4||id==5||id==13))return false;
    uint16_t tile=id==4?256:id==5?128:512;const MarvelCookedHeight*h=r->heights+i;
    if(m->heights[s[0]]!=h->height||m->flags[s[1]]!=h->flag||m->pitHeights[s[2]]!=h->pit_detection_height||
       m->tileMasks[s[3]]!=tile||m->tileMasksFlipped[s[4]]!=tile||m->tileIds[s[5]]!=id)return false;
 }
 return r->ops->owns_actual_native_map(r->ops->ctx,r,l);
}
static bool retained(MarvelProloguePlayfieldRuntime*r){
 return r&&r->initialized&&r->native.map==r->scene->map&&r->ops->owns_actual_native_map(r->ops->ctx,r,&r->native)&&
    r->ops->owns_actual_heightmap(r->ops->ctx,r,r->heights,r->count);
}
bool marvel_prologue_playfield_runtime_prepare(MarvelProloguePlayfieldRuntime*r,const MarvelProloguePlayfieldRuntimeOps*o,
 const void*stage,const void*playfield,const void*registry,Scene*scene,uint64_t context,uint64_t ticket,uint64_t id,uint64_t incarnation,
 const void*const layers[3],MarvelCookedBytes key,MarvelCookedBytes b,MarvelCookedHeight*h,size_t n)
{
 if(!r||r->prepared||!o||!stage||!playfield||!registry||!scene||!context||!ticket||!id||!incarnation||!layers||!h||n!=357u*36u||
    !o->owns_actual_visit||!o->owns_actual_playfield_source||!o->owns_actual_collision_manager_init||!o->read_shadow_target||
    !o->create_original_shadow_target||!o->bind_original_render_list_shadow||!o->read_editor||!o->insert_original_overlay||
    !o->init_original_layer||!o->hide_original_collision_layer||!o->clear_original_tilesets||!o->read_original_tileset||
    !o->reset_original_tileset||!o->append_original_tileset||!o->set_freeze_tile_animations||!o->tick_original_tileset||
    !o->publish_actual_heightmap||!o->read_actual_native_map||!o->owns_actual_native_map||!o->owns_actual_heightmap||!o->set_shadows_enabled||
    !o->set_hide_overlay||!o->reset_original_layer||!o->owns_actual_damage_reset||!o->reset_original_collision_manager||!o->owns_actual_collision_reset)return false;
 for(unsigned i=0;i<3;i++){if(!layers[i])return false;for(unsigned j=0;j<i;j++)if(layers[i]==layers[j])return false;}
 *r=(MarvelProloguePlayfieldRuntime){.ops=o,.stage_owner=stage,.actual_playfield=playfield,.actual_registry=registry,.scene=scene,
    .context=context,.ticket=ticket,.scene_id=id,.incarnation=incarnation,.source_key=key,.decoded=b,.heights=h,.count=n,.prepared=true};
 memcpy(r->layers,layers,sizeof r->layers);
 return live(r,MPF_INIT,0)||fail(r);
}
bool marvel_prologue_playfield_runtime_init(MarvelProloguePlayfieldRuntime*r)
{
 if(!live(r,MPF_INIT,0)||r->initialized||r->layer_inits||r->tile_count)return fail(r);
 const MarvelProloguePlayfieldRuntimeOps*o=r->ops;void*u=o->ctx;bool editor;
 if(!o->owns_actual_collision_manager_init(u,r)||!o->read_shadow_target(u,r,&r->shadow))return fail(r);
 if(!r->shadow&&(!o->create_original_shadow_target(u,r,&r->shadow)||!r->shadow||!o->bind_original_render_list_shadow(u,r,r->shadow)))return fail(r);
 if(!o->read_editor(u,&editor)||editor||!o->insert_original_overlay(u,r,false)||!o->insert_original_overlay(u,r,true))return fail(r);
 for(unsigned i=0;i<3;i++){
    if(!live(r,MPF_INIT,0)||!o->init_original_layer(u,r,i,r->layers[i]))return fail(r);
    ++r->layer_inits;if(i==0&&!o->hide_original_collision_layer(u,r,r->layers[0]))return fail(r);
 }
 if(!o->clear_original_tilesets(u,r))return fail(r);
 for(unsigned i=0;i<2;i++){const void*t=NULL;
    if(!o->read_original_tileset(u,r,r->layers[i],&t))return fail(r);
    /* Actual source collision layer Info path empty => no Tileset;
       actual Ground Info nonempty => one distinct retained Tileset. */
    if((i==0&&t)||(i==1&&!t))return fail(r);
    if(!t)continue;
    if(!o->reset_original_tileset(u,r,t)||!o->append_original_tileset(u,r,t))return fail(r);
    r->tilesets[r->tile_count++]=t;
 }
 if(!o->set_freeze_tile_animations(u,r,false))return fail(r);
 for(unsigned i=0;i<r->tile_count;i++)if(!o->tick_original_tileset(u,r,r->tilesets[i],0.f))return fail(r);
 MarvelPrologueCollisionSourceOps q={r,source};
 if(r->heightmap_generation_visits||r->heightmap_publish_live||
    !marvel_prologue_collision_heightmap(&q,r->source_key,r->decoded,&r->collision,r->heights,r->count))return fail(r);
 /* Original #16550 actual generated source rows are now complete. The
    native backing provider must enter only while this real visit lives. */
 ++r->heightmap_generation_visits;r->heightmap_publish_live=true;
 bool published=o->publish_actual_heightmap(u,r,&r->collision,r->heights,r->count);
 r->heightmap_publish_live=false;
 if(!published||!o->read_actual_native_map(u,r,&r->native)||!map_match(r,&r->native)||!o->owns_actual_heightmap(u,r,r->heights,r->count)||
    !o->set_shadows_enabled(u,r,true)||!live(r,MPF_INIT,0))return fail(r);
 r->initialized=true;return true;
}
bool marvel_prologue_playfield_runtime_owns_heightmap_publish(const MarvelProloguePlayfieldRuntime*r,const MarvelCookedTileLayer*l,const MarvelCookedHeight*h,size_t n){
 return live(r,MPF_INIT,0)&&!r->initialized&&r->heightmap_publish_live&&r->heightmap_generation_visits==1&&r->layer_inits==3&&r->tile_count==1&&l==&r->collision&&h==r->heights&&n==r->count&&n==357u*36u;
}
bool marvel_prologue_playfield_runtime_reset(MarvelProloguePlayfieldRuntime*r,unsigned round){
 if(!round||!live(r,MPF_RESET,round)||!retained(r)||r->resets==UINT_MAX||round!=r->resets+1||r->collision_resets!=r->resets)return fail(r);
 const MarvelProloguePlayfieldRuntimeOps*o=r->ops;void*u=o->ctx;
 if(!o->set_freeze_tile_animations(u,r,false)||!o->set_hide_overlay(u,r,false))return fail(r);
 for(unsigned i=0;i<3;i++)if(!o->reset_original_layer(u,r,i,r->layers[i],round)||!live(r,MPF_RESET,round))return fail(r);
 ++r->resets;return retained(r)||fail(r);
}
bool marvel_prologue_playfield_runtime_owns_collision_reset(MarvelProloguePlayfieldRuntime*r,unsigned round){
 return round&&live(r,MPF_COLLISION_RESET,round)&&retained(r)&&r->native.map&&r->native.allocation&&
    round==r->resets&&round==r->collision_resets+1&&r->ops->owns_actual_damage_reset(r->ops->ctx,r,round);
}
bool marvel_prologue_playfield_runtime_collision_reset(MarvelProloguePlayfieldRuntime*r,unsigned round){
 if(!round||!live(r,MPF_COLLISION_RESET,round)||!retained(r)||round!=r->resets||round!=r->collision_resets+1||
    !r->ops->owns_actual_damage_reset(r->ops->ctx,r,round)||!r->ops->reset_original_collision_manager(r->ops->ctx,r,round)||
    !r->ops->owns_actual_collision_reset(r->ops->ctx,r,round)||!retained(r)||!live(r,MPF_COLLISION_RESET,round))return fail(r);
 ++r->collision_resets;return true;
}
bool marvel_prologue_playfield_runtime_read_height(MarvelProloguePlayfieldRuntime*r,float x,float y,MarvelCookedHeight*out){
 return live(r,MPF_HEIGHT_QUERY,r?r->resets:0)&&retained(r)&&marvel_cooked_get_height(&r->collision,r->heights,r->count,x,y,out);
}
bool marvel_prologue_playfield_runtime_read_screen_height(MarvelProloguePlayfieldRuntime*r,float x,float y,float*out){
 return live(r,MPF_HEIGHT_QUERY,r?r->resets:0)&&retained(r)&&marvel_cooked_get_screen_height(&r->collision,r->heights,r->count,x,y,out);
}
#endif
