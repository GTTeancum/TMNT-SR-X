#include "marvel_product_character_setup.h"
#include <string.h>
static const char*const ids[MARVEL_CHARACTER_SOURCE_ANIM_IDS]={
 "IdleAnimation","WalkStartAnimation","WalkAnimation","WalkEndAnimation","RunStartAnimation","RunAnimation","LandAnimation",
 "SprintStopAnimation","DodgeAnim","BlockStartAnim","BlockLoopAnim","BlockEndAnim","ParryAnim","WebSwingAnim","WebPullTugAnim",
 "AirAttackBounceAnimation","GrabAnim","GrabAnticAnim","GrabAbortAnim","AirGrabAnim","AirGrabAnticAnim","AirGrabAbortAnim"};
static bool fail(MarvelProductCharacterSetup*s){if(s)s->failed=true;return false;}
static bool live(const MarvelProductCharacterSetup*s){
 return s&&s->prepared&&!s->failed&&s->ops&&s->catalog&&s->catalog->count==15&&s->palettes&&
    s->palettes->catalog==s->catalog&&s->content&&s->content->prepared&&s->content->generation==s->generation&&s->global&&s->global->prepared&&s->global->source_product_mode&&
    s->global->dictionary.source_generation==s->generation&&s->player_max==4&&s->ops->owns_catalog(s->ops->ctx,s->catalog);
}
bool marvel_product_character_setup_prepare(MarvelProductCharacterSetup*s,const MarvelProductCharacterSetupOps*o,
 const MarvelSourceCharacterCatalog*c,MarvelCharacterPaletteOwner*p,MarvelProductFrontendContentOwner*content,MarvelOriginalGlobalPoolRuntime*g,uint64_t gen,unsigned max,uint64_t*serial)
{
 if(!s||s->prepared||s->failed||!o||!c||!p||p->catalog!=c||!content||!content->prepared||content->generation!=gen||!g||!gen||max!=4||!serial||
    !o->owns_original_worker||!o->owns_catalog||!o->begin_global_content||!o->end_global_content||
    !o->resolve_actual_animator_source||!o->initialize_original_animator||!o->owns_initialized_animator||
    !o->assign_source_animation_id||!o->owns_source_animation_id||!o->assign_rank_palette_source||!o->set_character_id||
    !o->owns_initialized_character||!o->add_impact_pool||!o->owns_impact_pool||!o->add_hero_pool||!o->owns_hero_pool||
    !o->owns_catalog(o->ctx,c)||c->count!=15||!g->prepared||!g->source_product_mode||g->dictionary.source_generation!=gen)return false;
 s->ops=o;s->catalog=c;s->palettes=p;s->content=content;s->global=g;s->generation=gen;s->serial=serial;s->player_max=max;s->prepared=true;return true;
}
static bool tagged(const MarvelCookedRoleField*f,const char*tag)
{return f&&f->kind==MARVEL_ROLE_STRING&&f->width==1&&marvel_cooked_string_equals(f->wire_type,tag);}
static bool row_init(MarvelProductCharacterSetup*s,size_t i)
{
 const MarvelProductCharacterSetupOps*o=s->ops;MarvelProductCharacterRow*r=s->rows+i;
 if(r->character||i>=s->catalog->count||*s->serial==UINT64_MAX)return false;
 r->character=s->catalog->rows[i];
 MarvelCookedBytes raw={0};uint64_t gen=0;
 if(!r->character||!r->character->animator.size||
    !o->resolve_actual_animator_source(o->ctx,r->character,&raw,&gen)||gen!=s->generation||
    !marvel_character_palette_owner_load(s->palettes,r->character,raw,gen)||
    !(r->animator=marvel_character_palette_owner_read(s->palettes,r->character))||
    !(r->native_asset=marvel_product_frontend_anim_require_paged_metadata(s->content,r->character->animator))||
    r->native_asset->source_data.data!=raw.data||r->native_asset->source_data.size!=raw.size||
    r->native_asset->source_generation!=gen||
    !marvel_product_frontend_anim_owns_metadata(s->content,r->character->animator,r->native_asset)||
    !o->initialize_original_animator(o->ctx,r->animator,&r->native_metadata)||r->native_metadata!=&r->native_asset->base||
    !o->owns_initialized_animator(o->ctx,r->animator,r->native_metadata))return false;
 r->animator_initialized=true;
 r->rank_palette=marvel_stage01_character_info_field(r->character,"RankRewardPalette");
 if(!tagged(r->rank_palette,"ParisSerializer.CharacterPaletteIDReadWriter"))return false;
 r->rank_character_id=++*s->serial;
 if(!o->assign_rank_palette_source(o->ctx,r))return false;r->rank_source_assigned=true;
 for(unsigned j=0;j<MARVEL_CHARACTER_SOURCE_ANIM_IDS;++j){
    MarvelProductCharacterBinding*b=r->animation+j;
    b->typed_id=marvel_stage01_character_info_field(r->character,ids[j]);
    if(!tagged(b->typed_id,"ParisSerializer.AnimationIDReadWriter"))return false;
    b->source_data=r->animator;b->native_metadata=r->native_metadata;
    /* Original BaseAnimationCollectionID.set_SourceData assigns actual
     * data, raises SourceData, clears old instance, invalidates cache.
     * Empty source animation ID remains empty; no clip fallback. */
    if(!o->assign_source_animation_id(o->ctx,r,j,b))return false;
    b->source_assigned=true;b->cache_invalidated=true;
    if(!o->owns_source_animation_id(o->ctx,r,j,b))return false;
 }
 const MarvelCookedRoleField*f=marvel_stage01_character_info_field(r->character,"AirAttackGroundImpactFXPath");
 if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;
 r->impact_pool=f->value.text[0];
 /* Actual all15 source fields empty, but preserve exact original guard. */
 if(r->impact_pool.size){
    if(!o->add_impact_pool(o->ctx,r->impact_pool,(int32_t)(10*s->player_max),true)||
       !o->owns_impact_pool(o->ctx,r->impact_pool,(int32_t)(10*s->player_max),true))return false;
    ++s->impact_pools;
 }
 r->internal_id=r->character->internal_name;
 if(!r->internal_id.size||!o->set_character_id(o->ctx,r))return false;r->character_id_set=true;r->initialized=true;
 return o->owns_initialized_character(o->ctx,r);
}
static bool owns_exact_pool(const MarvelProductCharacterSetup*s,const MarvelProductCharacterRow*r)
{
    if(!r||!r->character||!marvel_original_global_pool_runtime_begin(s->global))return false;
    const MarvelOriginalGlobalPoolEntry*e=marvel_original_global_pool_find(&s->global->dictionary,r->character->actor_template);
    bool ok=e&&e->persistent&&e->actual_pool&&e->actual_pool->count==(int)s->player_max&&
        s->ops->owns_hero_pool(s->ops->ctx,r,(int32_t)s->player_max,true);
    return marvel_original_global_pool_runtime_end(s->global)&&ok;
}
bool marvel_product_character_setup_run(MarvelProductCharacterSetup*s)
{
 if(!live(s)||s->started||!s->ops->owns_original_worker(s->ops->ctx,s->catalog->manager))return fail(s);
 s->started=true;if(!s->ops->begin_global_content(s->ops->ctx))return fail(s);
 bool ok=true;
 /* Original Setup Init all CharacterInfo BEFORE PreloadActors. */
 for(size_t i=0;i<15&&ok;++i){
    /* Same actual native identity/dictionary recursive lock across source
     * workers. No wait for another worker inside one metadata visit. */
    if(!marvel_original_global_pool_runtime_begin(s->global)){ok=false;break;}
    ok=row_init(s,i);
    if(!marvel_original_global_pool_runtime_end(s->global))ok=false;
    if(ok)++s->initialized;
 }
 for(size_t i=0;i<15&&ok;++i){
    MarvelProductCharacterRow*r=s->rows+i;
    ok=r->initialized&&r->character->actor_template.size&&
        s->ops->owns_original_worker(s->ops->ctx,s->catalog->manager)&&
        s->ops->add_hero_pool(s->ops->ctx,r,(int32_t)s->player_max,true)&&
        owns_exact_pool(s,r);
    if(ok){r->pool_added=true;++s->pools;}
 }
 if(!s->ops->end_global_content(s->ops->ctx))ok=false;
 if(!ok)return fail(s);
 s->complete=true;return marvel_product_character_setup_still_live(s)||fail(s);
}
bool marvel_product_character_setup_still_live(const MarvelProductCharacterSetup*s)
{
 if(!live(s)||!s->complete||s->initialized!=15||s->pools!=15||!marvel_character_palette_owner_complete(s->palettes))return false;
 for(size_t i=0;i<15;++i){
    const MarvelProductCharacterRow*r=s->rows+i;
    if(r->character!=s->catalog->rows[i]||!r->initialized||!r->pool_added||!r->animator_initialized||
       !r->rank_source_assigned||!r->rank_character_id||!r->character_id_set||
       r->animator!=marvel_character_palette_owner_read(s->palettes,r->character)||!r->native_asset||
       !marvel_product_frontend_anim_owns_metadata(s->content,r->character->animator,r->native_asset)||
       r->native_metadata!=&r->native_asset->base||
       !s->ops->owns_initialized_animator(s->ops->ctx,r->animator,r->native_metadata)||
       !s->ops->owns_initialized_character(s->ops->ctx,r)||
       !owns_exact_pool(s,r))return false;
    for(unsigned j=0;j<MARVEL_CHARACTER_SOURCE_ANIM_IDS;++j){
       const MarvelProductCharacterBinding*b=r->animation+j;
       if(!b->source_assigned||!b->cache_invalidated||b->source_data!=r->animator||b->native_metadata!=r->native_metadata||
          b->typed_id!=marvel_stage01_character_info_field(r->character,ids[j])||
          !s->ops->owns_source_animation_id(s->ops->ctx,r,j,b))return false;
    }
    if(r->impact_pool.size&&!s->ops->owns_impact_pool(s->ops->ctx,r->impact_pool,(int32_t)(10*s->player_max),true))return false;
 }
 return true;
}
