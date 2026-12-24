#include "marvel_level01_full_visibility.h"
#include "marvel_original_animated_visibility.h"
#include "marvel_stage01_live_pickup.h"
#include "marvel_stage01_live_spawner.h"
#include <math.h>
#include <string.h>
#include <limits.h>
#ifdef MARVEL_AUTHORED_SCENE_REFRESH_BUILD
#include "marvel_stage01_authored_scene_refresh.h"
#endif
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
#include "marvel_source_gameobject_collision_cache.h"
#endif
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
/* Source static real native Stage ownership, independent of current
 * source visibility and of the source lifecycle sidecar. */
static bool exact_static(const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i,size_t*out)
{
    if(!s||!s->proof||!k||!k->accepted||!out||s->proof->plan.catalog!=k->catalog||i>=k->catalog->object_count)return false;
    const MarvelStage01TypedActor*a=k->catalog->objects+i;const Stage*stage=s->proof->stage;
    const MarvelCookedTextureActor*t=&a->texture;const MarvelStage01StageAppend*m=NULL;
    static const uint8_t white[4]={255,255,255,255};
    if(!a->is_texture||!a->common.starts_active||t->crop_x||t->crop_y||t->crop_w||t->crop_h||
       t->hflip||t->vflip||t->translucent||t->rotation||memcmp(t->rgba,white,4)||memcmp(t->triggered_rgba,white,4)||
       !s->registry.owns_static_texture(s->registry.texture_ctx,&s->proof->room,i,a))return false;
    size_t registry_matches=0;
    for(size_t j=0;j<s->registry.count;j++){const MarvelStage01SourceRegistryRow*r=s->registry.rows+j;
      if(eq(r->id,a->common.id)){if(!r->texture||r->body||r->source!=a||r->registration_generation!=s->registry.generation||
         r->pooled||r->external||r->pending||r->member_id||!r->source_start_active||
         r->source_initial_position.x!=a->common.x||r->source_initial_position.y!=a->common.y||
         r->source_initial_position.z!=a->common.z)return false;registry_matches++;}}
    if(registry_matches!=1)return false;
    /* Source original activation group census, not a native guessed
     * class flag. All five actual texture source GUIDs absent. */
    for(size_t j=0;j<k->catalog->member_count;j++)if(eq(k->catalog->members[j],a->common.id))return false;
    for(size_t j=0;j<k->append_count;j++)if(k->appends[j].source_ordinal==i){
        if(m||k->appends[j].role!=MARVEL_STAGE_SPRITE||!eq(k->appends[j].guid,a->common.id))return false;m=k->appends+j;}
    if(!m||!stage||!stage->hdr||m->index>=stage->hdr->spriteCount||!stage->sprites||!stage->images||!stage->spriteOff||!stage->spriteAlpha)return false;
    const TstgSprite*p=stage->sprites+m->index;
    if(p->image>=stage->hdr->imageCount||p->flags&(TSTG_START_OFF|TSTG_FLIP_H|TSTG_FLIP_V|TSTG_TRANSLUCENT)||
       memcmp(p->color,white,4)||p->x!=a->common.x||p->y!=a->common.y||p->z!=a->common.z||
       p->originX!=t->origin_x||p->originY!=t->origin_y||p->parallaxX!=t->parallax_x||p->parallaxY!=t->parallax_y||
       !isfinite(p->x-p->originX)||!isfinite(p->y-p->originY)||fabsf(p->x-p->originX)>536870912.f||fabsf(p->y-p->originY)>536870912.f)return false;
    const TstgImage*img=stage->images+p->image;if(!img->w||!img->h)return false;
    *out=m->index;return true;
}
static bool resident_static_image(const MarvelStage01ClassLocalScope*s,size_t native,size_t*out)
{
    if(!s||!s->proof||!out)return false;
    const Stage*st=s->proof->stage;
    if(!st||!st->hdr||!st->sprites||!st->images||!st->pieces||!st->sheets||native>=st->hdr->spriteCount)return false;
    const TstgSprite*sp=st->sprites+native;
    if(sp->image>=st->hdr->imageCount)return false;
    const TstgImage*img=st->images+sp->image;
    if(!img->pieceCount||img->pieceFirst>st->hdr->pieceCount||img->pieceCount>st->hdr->pieceCount-img->pieceFirst)return false;
    for(size_t j=0;j<img->pieceCount;j++){
        const TanmPiece*p=st->pieces+img->pieceFirst+j;
        if(p->sheet>=st->hdr->sheetCount||!p->w||!p->h)return false;
        const C3D_Tex*tex=st->sheets+p->sheet;
        if(!tex->data||!tex->width||!tex->height||!tex->size||
           (unsigned)p->x+p->w>tex->width||(unsigned)p->y+p->h>tex->height)return false;
    }
    *out=img->pieceCount;return true;
}
bool marvel_level01_texture_init_begin(MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k)
{
    if(!o||o->init_begun||o->init_completed||o->init_count||o->physical_inits||!s||!s->proof||!k||!k->accepted||
       s->proof->plan.catalog!=k->catalog||k->catalog->object_count!=417||s->expected_class_count!=412||
       !s->init_active||s->reset_active||!gContextLoading||!marvel_stage01_source_registry_class_ready(&s->registry))return false;
    o->init_begun=true;return true;
}
static bool init_static(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i)
{
    size_t native,pieces;
    if(!o||!o->init_begun||o->init_completed||o->init_count>=5||
       !exact_static(s,k,i,&native)||!resident_static_image(s,native,&pieces))return false;
    const MarvelStage01TypedActor*a=k->catalog->objects+i;
    /* TextureGameObject has no Init override. Source ParisObject.Init
     * sets focus, Initialized; original placed nonpool AddMessageLinks
     * calls base empty and base pooled branch false, then source equal
     * TextureColor/TriggeredColor means no 21/22. Source GameObject2d
     * calls literal empty InitDefaultPropertyValues(false), then source
     * virtual set_Disposed(false) writes field and returns. Actual
     * deserialized source TexturePath native asset is independently
     * resident via exact Stage append/texture piece material owner.
     * Preserve actual source logical static identity, no native proxy. */
    MarvelLevel01TextureInitRow x={.source=a,.source_ordinal=i,.stage_sprite=native,
        .init_registry_generation=s->registry.generation,.resident_pieces=pieces,.has_focus=true,
        .initialized=true,.default_property_call=true,.complete=true};
    o->initialized_rows[o->init_count++]=x;
    return true;
}
bool marvel_level01_texture_init_before_physical(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    if(!o||!o->init_begun||o->init_completed||!s||p!=s->proof||!k||p->plan.catalog!=k->catalog||!b||b->initialized||
       o->physical_inits>=412||p->initialized!=o->physical_inits)return false;
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_find_body(&s->registry,b,&r)||!r||!r->source||r->texture)return false;
    size_t ordinal=SIZE_MAX;
    for(size_t j=0;j<k->catalog->object_count;j++)if(r->source==k->catalog->objects+j){ordinal=j;break;}
    if(ordinal<o->next_init_ordinal||ordinal>=k->catalog->object_count)return false;
    while(o->next_init_ordinal<ordinal){
        if(!init_static(o,s,k,o->next_init_ordinal))return false;
        ++o->next_init_ordinal;
    }
    if(k->catalog->objects[ordinal].is_texture)return false;
    ++o->next_init_ordinal;++o->physical_inits;return true;
}
bool marvel_level01_texture_init_finish(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,const MarvelStage01ClassAdmissionProof*p)
{
    if(!o||!o->init_begun||o->init_completed||!s||p!=s->proof||!k||p->plan.catalog!=k->catalog||
       !s->init_active||s->reset_active||!gContextLoading||o->physical_inits!=412||p->initialized!=412)return false;
    while(o->next_init_ordinal<k->catalog->object_count){
        if(!init_static(o,s,k,o->next_init_ordinal))return false;
        ++o->next_init_ordinal;
    }
    if(o->init_count!=5||o->next_init_ordinal!=417)return false;
    o->init_completed=true;return true;
}
static bool initialized_texture(const MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i)
{
    size_t native,pieces;
    if(!o||!o->init_completed||o->init_count!=5||o->physical_inits!=412||!exact_static(s,k,i,&native)||!resident_static_image(s,native,&pieces))return false;
    size_t found=0;
    for(size_t j=0;j<o->init_count;j++){
        const MarvelLevel01TextureInitRow*x=o->initialized_rows+j;
        if(x->source_ordinal!=i)continue;
        if(x->source!=k->catalog->objects+i||x->stage_sprite!=native||x->resident_pieces!=pieces||
           !x->init_registry_generation||x->init_registry_generation>=s->registry.generation||!x->has_focus||!x->initialized||
           x->disposed||x->pool_object||x->links21_or22||x->link18||!x->default_property_call||!x->complete)return false;
        found++;
    }
    return found==1;
}
#ifdef MARVEL_AUTHORED_SCENE_REFRESH_BUILD
bool marvel_level01_texture_reset_begin(MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,void*collision_owner,bool(*record)(void*,const MarvelStage01ClassLocalScope*,size_t))
{
    if(!o||o->begun||o->completed||o->count||o->physical_refreshes||!s||!s->proof||!k||!k->accepted||
       s->proof->plan.catalog!=k->catalog||k->catalog->object_count!=417||s->expected_class_count!=412||
       !s->reset_active||!gContextLoading||s->texture_scene_refreshes||s->authored_scene_refreshes||o->invalidated_count||!s->common||s->common->collision_invalidation_disabled||!o->init_completed)return false;
    size_t textures=0;
    for(size_t i=0;i<k->catalog->object_count;i++)if(k->catalog->objects[i].is_texture){
        size_t native;if(!initialized_texture(o,s,k,i)||!exact_static(s,k,i,&native))return false;
        if(s->proof->stage->spriteOff[native]||s->proof->stage->spriteAlpha[native])return false; /* fresh actual source scope */
        textures++;
    }
    if(textures!=5)return false;
    #ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
    MarvelSourceGameObjectCollisionCache*cache=s->common->common.gameobject_collision_cache;
    if(cache){
      if(!record||!collision_owner||!cache->prepared||cache->failed||cache->registry!=&s->registry||cache->scene!=s->proof->room.scene||
         cache->room_generation!=s->proof->room.room_generation)return false;
      o->unified_collision_cache=true;
      o->collision_owner=collision_owner;o->record_actual_texture_invalidation=record;
    }else if(record||collision_owner)return false;
#else
    if(record||collision_owner)return false;
#endif
    o->remaining_original_rows=k->catalog->object_count;o->begun=true;return true;
}
static bool reset_static(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i,bool already_refreshed)
{
    size_t native;
    if(!o||!o->begun||o->completed||o->count>=5||!initialized_texture(o,s,k,i)||!exact_static(s,k,i,&native)||
       !s->common||s->common->collision_invalidation_disabled||o->invalidated_count>=5||
       (!already_refreshed&&!marvel_stage01_class_local_scope_refresh_texture(s,i))||
       (already_refreshed&&(!o->repeating||o->repeat_generation!=s->registry.generation||
        !o->owns_actual_repeat||!o->owns_actual_repeat(o->repeat_ctx,s,2))))return false;
    const Stage*stage=s->proof->stage;
    const MarvelStage01TypedActor*a=k->catalog->objects+i;
    /* Actual source ParisObject.Reset and GameObject2d.Reset fresh
     * nonpooled placed static Texture path: focus true; no additional
     * pooled MessageLinks, no activation group, authored start/pose;
     * false flip/network sync, null Link, empty render override/hits,
     * no handoff. Texture.Reset: duration0,state0, authored TextureColor,
     * nullable OverrideTextureColor empty. Native stage's actual
     * unmodified RGBA and alpha-null representation preserve exactly
     * these source values, not source screen visibility. */
    MarvelLevel01TextureResetRow x={0};
    x.source=a;x.source_ordinal=i;x.stage_sprite=native;x.registry_generation=s->registry.generation;
    x.position=(Vec3){a->common.x,a->common.y,a->common.z};memcpy(x.color,a->texture.rgba,4);
    x.active=a->common.starts_active;x.has_focus=true;
    stage->spriteOff[native]=!x.active;stage->spriteAlpha[native]=NULL;
    /* Original Texture inherits CanBeTreatedByCollisionManager=true
     * (literal base getter) even though it has no rigid body. Original
     * InvalidateGameObject inserts its logical identity in HashSet if
     * actual DisableInvalidate=false. Retain that source membership
     * separately from native physical body cache, pending the actual
     * collision manager processing phase. No fabricated SceneObject. */
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
    if(o->unified_collision_cache){
      MarvelSourceGameObjectCollisionCache*cache=s->common->common.gameobject_collision_cache;
      if(!cache||cache->registry!=&s->registry||!o->record_actual_texture_invalidation||!o->record_actual_texture_invalidation(o->collision_owner,s,i))return false;
      size_t actual=0;
      for(size_t j=0;j<cache->invalidated.count;j++)if(cache->invalidated.rows[j].texture==a&&
        cache->invalidated.rows[j].texture_ordinal==i&&!cache->invalidated.rows[j].physical&&
        cache->invalidated.rows[j].room_generation==s->proof->room.room_generation)actual++;
      if(actual!=1)return false;
    }
#endif
    for(size_t j=0;j<o->invalidated_count;j++)if(o->invalidated_textures[j]==a)return false;
    o->invalidated_textures[o->invalidated_count++]=a;
    x.collision_invalidated=true;
    x.reset=true;o->rows[o->count++]=x;return true;
}
bool marvel_level01_texture_reset_before_physical(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    if(!o||!o->begun||o->completed||!s||p!=s->proof||!b||!k||p->plan.catalog!=k->catalog||
       o->physical_refreshes>=412||s->authored_scene_refreshes!=o->physical_refreshes)return false;
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_find_body(&s->registry,b,&r)||!r||!r->source||r->texture)return false;
    size_t ordinal=SIZE_MAX;
    for(size_t i=0;i<k->catalog->object_count;i++)if(r->source==k->catalog->objects+i){ordinal=i;break;}
    if(ordinal>=o->remaining_original_rows)return false;
    while(o->remaining_original_rows>ordinal+1){
        size_t next=o->remaining_original_rows-1;
        if(!reset_static(o,s,k,next,false))return false;
        --o->remaining_original_rows;
    }
    if(o->remaining_original_rows!=ordinal+1||k->catalog->objects[ordinal].is_texture||
       !marvel_stage01_class_local_scope_refresh_before_reset(s,p,b)||s->last_scene_refresh_ordinal!=ordinal)return false;
    --o->remaining_original_rows;++o->physical_refreshes;return true;
}
bool marvel_level01_texture_reset_finish(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,const MarvelStage01ClassAdmissionProof*p)
{
    if(!o||!o->begun||o->completed||!s||p!=s->proof||!k||p->plan.catalog!=k->catalog||
       o->physical_refreshes!=412||s->authored_scene_refreshes!=412)return false;
    while(o->remaining_original_rows){
        size_t next=o->remaining_original_rows-1;
        if(!reset_static(o,s,k,next,false))return false;
        --o->remaining_original_rows;
    }
    if(o->count!=5||o->invalidated_count!=5||s->texture_scene_refreshes!=5)return false;
    o->completed=true;return true;
}
bool marvel_level01_texture_repeat_begin(MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,
    void*ctx,bool(*owns)(void*,const MarvelStage01ClassLocalScope*,uint64_t))
{
    if(!o||!s||!k||!o->completed||o->repeating||o->count!=5||o->physical_refreshes!=412||o->invalidated_count!=5||
       !o->init_completed||!s->common||s->common->active_scene_stores!=3||!s->reset_active||!gContextLoading||!ctx||!owns||!owns(ctx,s,2))return false;
    for(size_t i=0;i<5;i++){
        const MarvelLevel01TextureResetRow*r=o->rows+i;size_t native;
        if(!r->reset||!r->registry_generation||r->registry_generation>=s->registry.generation||
           !initialized_texture(o,s,k,r->source_ordinal)||!exact_static(s,k,r->source_ordinal,&native)||native!=r->stage_sprite)return false;
    }
    memset(o->rows,0,sizeof o->rows);memset(o->invalidated_textures,0,sizeof o->invalidated_textures);
    o->count=o->invalidated_count=o->physical_refreshes=0;o->remaining_original_rows=417;o->completed=false;
    o->repeating=true;o->repeat_generation=s->registry.generation;o->repeat_ctx=ctx;o->owns_actual_repeat=owns;return true;
}
bool marvel_level01_texture_repeat_one(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i)
{
    if(!o||!o->repeating||!s||o->repeat_generation!=s->registry.generation||o->remaining_original_rows<=i||!o->owns_actual_repeat(o->repeat_ctx,s,2))return false;
    for(size_t j=i+1;j<o->remaining_original_rows;j++)if(k->catalog->objects[j].is_texture)return false;
    if(!reset_static(o,s,k,i,true))return false;o->remaining_original_rows=i;return true;
}
bool marvel_level01_texture_repeat_finish(MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t physical)
{
    if(!o||!o->repeating||!s||!k||o->repeat_generation!=s->registry.generation||physical!=412||o->count!=5||o->invalidated_count!=5||
       !o->owns_actual_repeat(o->repeat_ctx,s,2)||!marvel_stage01_source_registry_class_ready(&s->registry))return false;
    for(size_t j=0;j<o->remaining_original_rows;j++)if(k->catalog->objects[j].is_texture)return false;
    o->remaining_original_rows=0;o->physical_refreshes=physical;o->completed=true;return true;
}
#else
bool marvel_level01_texture_reset_begin(MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,void*u,bool(*r)(void*,const MarvelStage01ClassLocalScope*,size_t)){(void)o;(void)s;(void)k;(void)u;(void)r;return false;}
bool marvel_level01_texture_reset_before_physical(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,const MarvelStage01ClassAdmissionProof*p,SceneObject*b){(void)o;(void)s;(void)k;(void)p;(void)b;return false;}
bool marvel_level01_texture_reset_finish(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,const MarvelStage01ClassAdmissionProof*p){(void)o;(void)s;(void)k;(void)p;return false;}
bool marvel_level01_texture_repeat_begin(MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,void*u,bool(*f)(void*,const MarvelStage01ClassLocalScope*,uint64_t)){(void)o;(void)s;(void)k;(void)u;(void)f;return false;}
bool marvel_level01_texture_repeat_one(MarvelLevel01TextureResetOwner*o,MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i){(void)o;(void)s;(void)k;(void)i;return false;}
bool marvel_level01_texture_repeat_finish(MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t p){(void)o;(void)s;(void)k;(void)p;return false;}
#endif
bool marvel_level01_texture_reset_owns(const MarvelLevel01TextureResetOwner*o,const MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,size_t i)
{
    size_t native;
    if(!o||!o->completed||o->remaining_original_rows||o->count!=5||o->physical_refreshes!=412||o->invalidated_count!=5||!initialized_texture(o,s,k,i)||!exact_static(s,k,i,&native))return false;
    size_t found=0;const Stage*stage=s->proof->stage;const MarvelStage01TypedActor*a=k->catalog->objects+i;
    for(size_t j=0;j<o->count;j++){
        const MarvelLevel01TextureResetRow*x=o->rows+j;
        if(x->source_ordinal!=i)continue;
        if(o->invalidated_textures[j]!=a||x->source!=a||x->stage_sprite!=native||x->registry_generation!=s->registry.generation||
           !x->reset||!x->collision_invalidated||!x->active||!x->has_focus||x->activate_by_screen_visibility||x->visibility_group||
           x->horizontal_flipped||x->force_network_sync||x->linked||x->override_priority||x->hits_processed||x->override_texture_color||
           x->fade_duration||x->fade_state||x->handoff_timer||x->handoff_reason||x->link_type||
           x->position.x!=a->common.x||x->position.y!=a->common.y||x->position.z!=a->common.z||memcmp(x->color,a->texture.rgba,4)||
           stage->spriteOff[native]||stage->spriteAlpha[native])return false;
        found++;
    }
    return found==1;
}
static bool source_texture(MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,const MarvelLevel01TextureResetOwner*reset,size_t i,MarvelLevel01SourceTextureVisibility*out)
{
    size_t native;
    if(!marvel_level01_texture_reset_owns(reset,s,k,i)||!exact_static(s,k,i,&native))return false;
    const Stage*stage=s->proof->stage;const TstgSprite*p=stage->sprites+native;
    const TstgImage*img=stage->images+p->image;
    Rect z={(int)(p->x-p->originX),(int)(p->y-p->originY),img->w,img->h};bool visible;
    if(!marvel_stage01_class_local_scope_visible_rect(s,s->proof->room.scene,z,&visible))return false;
    *out=(MarvelLevel01SourceTextureVisibility){i,native,z,visible,visible,true};return true;
}
static bool physical(MarvelStage01ClassLocalScope*s,MarvelLevel01ClassBasicOwner*basics,const MarvelLevel01FullVisibilityOps*ops,
    SceneObject*b,const MarvelStage01SourceRegistryRow*r,MarvelLevel01FullVisibilityRecord*out)
{
    if(!b||!r||!r->member_id||r->pending||b->disposed||!b->initialized)return false;
    const MarvelCookedStageType t=r->source?r->source->type:MARVEL_COOKED_STAGE_UNSUPPORTED;
    /* Source Get_NeedsVisibilityCheck overrides literal false for these
     * four exact classes. No stock camera update or animation events. */
    if(!r->external&&!r->pooled){
        switch(t){
        case MARVEL_COOKED_STAGE_BEATEMUP_CAMERA:if(b->kind!=OBJ_CAMERA)return false;out->skipped_source_virtual++;return true;
        case MARVEL_COOKED_STAGE_CAMERA_BLOCK:if(b->kind!=OBJ_CAMBLOCK)return false;out->skipped_source_virtual++;return true;
        case MARVEL_COOKED_STAGE_CUTSCENE_PLAYER:if(b->kind!=OBJ_CUTSCENE)return false;out->skipped_source_virtual++;return true;
        case MARVEL_COOKED_STAGE_CUTSCENE_NODE:if(b->kind!=OBJ_MARVEL_CUTSCENE_NODE)return false;out->skipped_source_virtual++;return true;
        default:break;
        }
    }
    if(!b->active){out->skipped_inactive++;return true;} /* actual inherited NeedsVisibilityCheck */
    bool visible=false,audible=false;
    if(b->kind==OBJ_BASICANIM){
        BasicAnim*a=(BasicAnim*)b;Rect z;
        if(r->external||r->pooled||(t!=MARVEL_COOKED_STAGE_BASIC_ANIMATED&&t!=MARVEL_COOKED_STAGE_BASIC_SHADOW)||
           !marvel_level01_class_basic_owns_visibility(basics,a)||
           !marvel_original_visibility_frame_rect(&a->anim,(Vec3){b->pos.x+a->marvelAnimationOffset.x,b->pos.y+a->marvelAnimationOffset.y,b->pos.z+a->marvelAnimationOffset.z},
                b->flipped,false,a->scale,0,&z)||
           !marvel_stage01_class_local_scope_visible_rect(s,s->proof->room.scene,z,&visible))return false;
        audible=visible;b->visibleOnScreen=visible;b->animAudible=audible;
    }else if(b->kind==OBJ_ENEMY||b->kind==OBJ_BREAKABLE){
        Character*c=(Character*)b;MarvelStage01CommonRuntime*runt=&s->common->common;
        MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(runt,c);
        if(!e||e->hero||r->external||r->pooled||!e->eager||e->eager->source!=r->source||
           !marvel_stage01_common_runtime_visibility(runt,c,s,marvel_stage01_class_local_scope_visible_rect))return false;
        visible=b->visibleOnScreen;audible=b->animAudible;
    }else if(b->kind==OBJ_PICKUP){
        const MarvelStage01LivePickup*p=(const MarvelStage01LivePickup*)b;
        if(r->external||r->pooled||(t!=MARVEL_COOKED_STAGE_HEALTH_PICKUP&&t!=MARVEL_COOKED_STAGE_ENERGY_PICKUP&&t!=MARVEL_COOKED_STAGE_CUBE_PICKUP)||
           !marvel_stage01_live_pickup_matches(p,b)||!p->reset_done||
           !marvel_original_animated_visibility(s,&p->base,1,0,false,&visible,&audible))return false;
    }else if(b->kind==OBJ_MARVEL_ENEMY_SPAWNER){
        const MarvelStage01LiveSpawner*p=(const MarvelStage01LiveSpawner*)b;
        if(r->external||r->pooled||t!=MARVEL_COOKED_STAGE_ANIMATED_SPAWNER||!marvel_stage01_live_spawner_matches(p,b)||!p->reset_done||
           !marvel_original_animated_visibility(s,&p->base,1,0,false,&visible,&audible))return false;
    }else if(b->kind==OBJ_PARTICLEFX){
        const MarvelParticleFXNative*p=NULL;
        if((!r->external&&t!=MARVEL_COOKED_STAGE_PARTICLE_FX)||!ops->read_actual_particle(ops->ctx,b,&p)||!p||
           &p->native.obj!=b||!marvel_particle_fx_native_is_live(p)||
           !marvel_original_default_visibility(s,b,&visible,&audible))return false;
    }else{
        if(r->external||r->pooled)return false; /* other genuine dynamic source roles remain blocked */
        switch(t){
        case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:if(b->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)return false;break;
        case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:if(b->kind!=OBJ_MARVEL_ROOM_ENTRANCE)return false;break;
        case MARVEL_COOKED_STAGE_WAYPOINTS:if(b->kind!=OBJ_MARVEL_WAYPOINT_CONTAINER)return false;break;
        case MARVEL_COOKED_STAGE_CURVE:if(b->kind!=OBJ_MARVEL_CURVE_OBJECT)return false;break;
        /* SoundTrigger -> Trigger -> GameObject2d, no source visibility
         * override (RoomExit/Trigger3D differ; neither present here). */
        case MARVEL_COOKED_STAGE_SOUND_TRIGGER:if(b->kind!=OBJ_MARVEL_SOUND_TRIGGER)return false;break;
        default:return false;
        }
        if(!marvel_original_default_visibility(s,b,&visible,&audible))return false;
    }
    /* Source OnScreenVisibilityChanged has only GameObject2d base
     * implementation; its first predicate is Active, so true source
     * NeedsVisibilityCheck active visit cannot activate a group. */
    if(!b->active)return false;
    out->updated++;out->visible+=visible;out->audible+=audible;return true;
}
bool marvel_level01_full_visibility(MarvelStage01ClassLocalScope*s,const MarvelLevel01VisualPackage*k,
    const MarvelStage01NativeClassBatch*batch,const MarvelLevel01TextureResetOwner*reset,MarvelLevel01ClassBasicOwner*basics,const MarvelLevel01FullVisibilityOps*ops,MarvelLevel01FullVisibilityRecord*out)
{
    if(!s||!s->proof||!k||!k->accepted||!batch||!basics||!ops||!ops->owns_original_full_post_reset||!ops->read_actual_particle||
       !reset||!reset->completed||!out||out->visited||out->completed||batch->proof!=s->proof||!batch->completed||batch->constructed!=412||batch->initialized!=412||batch->reset!=412||
       s->expected_class_count!=412||s->proof->plan.catalog!=k->catalog||k->catalog->object_count!=417||
       !s->common->class_loading||!gContextLoading||!s->camera_runtime||!s->owns_camera_runtime||
       !s->owns_camera_runtime(s->camera_runtime,s)||!marvel_stage01_source_registry_class_ready(&s->registry)||
       !ops->owns_original_full_post_reset(ops->ctx,s))return false;
    const Scene*scene=s->proof->room.scene;int count=scene->objectCount;size_t physical_index=0;
    if(count<412||count>SCENE_MAX_OBJECTS||scene->levelCount!=412)return false;
    /* Original authored GameObject2dList source order, with five actual
     * static texture carriers restored at their true source ordinals.
     * Then same real native list appended dynamic order. */
    for(size_t i=0;i<417;i++){
        const MarvelStage01TypedActor*a=k->catalog->objects+i;out->last_source_ordinal=i;
        if(a->is_texture){
            if(out->authored_textures>=5||!source_texture(s,k,reset,i,out->textures+out->authored_textures))return false;
            const MarvelLevel01SourceTextureVisibility*v=&out->textures[out->authored_textures++];
            out->updated++;out->visible+=v->visible;out->audible+=v->audible;
        }else{
            if(physical_index>=412||s->proof->joins[physical_index].source_ordinal!=i)return false;
            SceneObject*b=scene->objects[physical_index];const MarvelStage01SourceRegistryRow*r=NULL;
            out->last_physical_index=physical_index;
            if(b!=batch->actors[physical_index]||b!=scene->level[physical_index]||
               !marvel_stage01_source_registry_find_body(&s->registry,b,&r)||!r||r->source!=a||r->external||r->pooled||
               !physical(s,basics,ops,b,r,out))return false;
            out->authored_physical++;physical_index++;
        }out->visited++;
    }
    if(physical_index!=412||out->authored_textures!=5||out->authored_physical!=412)return false;
    for(;physical_index<(size_t)count;physical_index++){
        SceneObject*b=scene->objects[physical_index];const MarvelStage01SourceRegistryRow*r=NULL;out->last_physical_index=physical_index;out->last_source_ordinal=SIZE_MAX;
        if(!marvel_stage01_source_registry_find_body(&s->registry,b,&r)||!r||(!r->external&&!r->pooled)||!b->transient||
           !physical(s,basics,ops,b,r,out))return false;
        out->dynamic++;out->visited++;
    }
    if(scene->objectCount!=count||scene->levelCount!=412||out->visited!=417+out->dynamic||
       out->updated+out->skipped_inactive+out->skipped_source_virtual!=out->visited)return false;
    out->actual_scene=scene;out->actual_proof=s->proof;
    out->actual_camera_runtime=s->camera_runtime;out->registry_generation=s->registry.generation;
    out->completed=true;return true;
}
