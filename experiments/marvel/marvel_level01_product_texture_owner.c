#include "marvel_level01_product_texture_owner.h"
#include <string.h>
#include <math.h>
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
#include "marvel_source_gameobject_collision_cache.h"
#endif
static bool eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool image(const Stage*st,size_t native,size_t*out)
{
    if(!st||!st->hdr||!st->sprites||!st->images||!st->pieces||!st->sheets||native>=st->hdr->spriteCount)return false;
    const TstgSprite*sp=st->sprites+native;
    if(sp->image>=st->hdr->imageCount)return false;
    const TstgImage*img=st->images+sp->image;
    if(!img->w||!img->h||!img->pieceCount||img->pieceFirst>st->hdr->pieceCount||img->pieceCount>st->hdr->pieceCount-img->pieceFirst)return false;
    for(size_t j=0;j<img->pieceCount;j++){
        const TanmPiece*p=st->pieces+img->pieceFirst+j;
        if(p->sheet>=st->hdr->sheetCount||!p->w||!p->h)return false;
        const C3D_Tex*t=st->sheets+p->sheet;
        if(!t->data||!t->size||(unsigned)p->x+p->w>t->width||(unsigned)p->y+p->h>t->height)return false;
    }
    *out=img->pieceCount;return true;
}
static bool static_carrier(const MarvelLevel01LiveDrawBridge*b,const MarvelStage01RoomOwner*p,size_t i,const MarvelStage01TypedActor*a,size_t*n,size_t*pieces)
{
    if(!b||!p||!b->prepared||b->room!=p||p->failed||!p->plan||i>=p->plan->catalog->object_count||
       a!=p->plan->catalog->objects+i||!a->is_texture||!a->common.starts_active||!p->stage||!p->stage->hdr)return false;
    const MarvelCookedTextureActor*t=&a->texture;
    static const uint8_t white[4]={255,255,255,255};
    if(t->crop_x||t->crop_y||t->crop_w||t->crop_h||t->hflip||t->vflip||t->translucent||t->rotation||
       memcmp(t->rgba,white,4)||memcmp(t->triggered_rgba,white,4))return false;
    for(size_t k=0;k<p->plan->catalog->member_count;k++)if(eq(p->plan->catalog->members[k],a->common.id))return false;
    size_t found=SIZE_MAX;
    for(size_t j=0;j<b->stage_append_count;j++){
        const MarvelStage01StageAppend*m=b->stage_appends+j;if(m->source_ordinal!=i)continue;
        if(found!=SIZE_MAX||m->role!=MARVEL_STAGE_SPRITE||!eq(m->guid,a->common.id))return false;
        found=m->index;
    }
    const Stage*st=p->stage;
    if(found>=st->hdr->spriteCount||!b->owner.verify_sprite_append(b->owner.ctx,st,found,i)||!st->spriteOff||!st->spriteAlpha||
       !image(st,found,pieces))return false;
    const TstgSprite*s=st->sprites+found;
    if(s->flags&(TSTG_START_OFF|TSTG_FLIP_H|TSTG_FLIP_V|TSTG_TRANSLUCENT)||memcmp(s->color,white,4)||
       s->x!=a->common.x||s->y!=a->common.y||s->z!=a->common.z||
       s->originX!=t->origin_x||s->originY!=t->origin_y||s->parallaxX!=t->parallax_x||s->parallaxY!=t->parallax_y||
       !isfinite(s->x-s->originX)||!isfinite(s->y-s->originY)||fabsf(s->x-s->originX)>536870912.f||fabsf(s->y-s->originY)>536870912.f)return false;
    *n=found;return true;
}
bool marvel_level01_product_texture_owns(void*u,const MarvelStage01RoomOwner*p,size_t i,const MarvelStage01TypedActor*a)
{
    MarvelLevel01ProductTextureOwner*o=u;size_t native,pieces;
    return o&&o->prepared&&static_carrier(o->draw,p,i,a,&native,&pieces);
}
bool marvel_level01_product_texture_prepare(MarvelLevel01ProductTextureOwner*o,MarvelLevel01LiveDrawBridge*b,MarvelLevel01ProductTextureOps ops)
{
    if(!o||o->prepared||!b||!b->prepared||!b->room||b->room->phase!=MARVEL_STAGE01_ROOM_STAGED||
       !ops.owns_actual_texture_visit||!ops.record_actual_texture_invalidation||!ops.read_actual_visible_rect)return false;
    const MarvelStage01TypedCatalog*k=b->placed->catalog;size_t count=0;
    for(size_t i=0;i<k->object_count;i++)if(k->objects[i].is_texture){
        size_t native,pieces;if(count>=5||!static_carrier(b,b->room,i,k->objects+i,&native,&pieces))return false;
        o->entries[count++].init=(MarvelLevel01TextureInitRow){.source=k->objects+i,.source_ordinal=i,.stage_sprite=native,.resident_pieces=pieces};
    }
    if(count!=5)return false;
    o->count=count;o->draw=b;o->ops=ops;o->prepared=true;return true;
}
static MarvelLevel01ProductTextureEntry* member(MarvelLevel01ProductTextureOwner*o,const MarvelStage01RoomOwner*p,size_t i,MarvelCommonContext*c)
{
    if(!o||!o->prepared||!o->draw||p!=o->draw->room||(p->phase<MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||p->phase>MARVEL_STAGE01_ROOM_PUBLISHED)||p->failed||
       !o->draw->source_registry||o->draw->source_registry->room!=p||o->draw->source_registry->class_proof||
       !o->draw->source_common||o->draw->source_common->room!=p||o->draw->source_common->class_only||
       !marvel_stage01_product_common_read_context(o->draw->source_common,c)||c->active_scene!=p->scene||
       c->room_generation!=p->room_generation)return NULL;
    const MarvelStage01SourceRegistry*r=o->draw->source_registry;
    if(!r->prepared||r->failed||r->texture_ctx!=o||r->owns_static_texture!=marvel_level01_product_texture_owns||
       !marvel_stage01_source_registry_active_scene(r,p->scene))return NULL;
    MarvelLevel01ProductTextureEntry*x=NULL;
    for(size_t k=0;k<o->count;k++)if(o->entries[k].init.source_ordinal==i){if(x)return NULL;x=o->entries+k;}
    size_t n,pieces;if(!x||!static_carrier(o->draw,p,i,x->init.source,&n,&pieces)||n!=x->init.stage_sprite||pieces!=x->init.resident_pieces)return NULL;
    size_t found=0;
    for(size_t j=0;j<r->count;j++){
        const MarvelStage01SourceRegistryRow*v=r->rows+j;if(!eq(v->id,x->init.source->common.id))continue;
        if(!v->texture||v->source!=x->init.source||v->body||v->member_id||v->external||v->pending||v->pooled||
           v->registration_generation!=r->generation||!v->source_start_active||
           v->source_initial_position.x!=x->init.source->common.x||v->source_initial_position.y!=x->init.source->common.y||
           v->source_initial_position.z!=x->init.source->common.z)return NULL;
        found++;
    }
    return found==1?x:NULL;
}
static MarvelLevel01ProductTextureEntry* current(MarvelLevel01ProductTextureOwner*o,const MarvelStage01RoomOwner*p,size_t i,MarvelCommonContext*c)
{return p&&p->phase>=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&p->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&gContextLoading?member(o,p,i,c):NULL;}
bool marvel_level01_product_texture_visit(void*u,MarvelStage01RoomOwner*p,size_t i,MarvelLevel01BasicSourceVisit v)
{
    MarvelLevel01ProductTextureOwner*o=u;MarvelCommonContext c;
    MarvelLevel01ProductTextureEntry*x=current(o,p,i,&c);
    if(!x||!o->ops.owns_actual_texture_visit(o->ops.ctx,p,i,v))return false;
    const Stage*st=p->stage;size_t n=x->init.stage_sprite;
    const MarvelStage01TypedActor*a=x->init.source;
    switch(v){
    case MARVEL_BASIC_SOURCE_INIT:
        if(p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||x->init.complete||st->spriteOff[n]||st->spriteAlpha[n])return false;
        x->init.init_registry_generation=o->draw->source_registry->generation;
        x->init.has_focus=x->init.initialized=x->init.default_property_call=x->init.complete=true;x->source_has_focus=true;o->inits++;break;
    case MARVEL_BASIC_SOURCE_RESET: {
        if(!x->init.complete||x->reset_visits!=x->postreset_visits||
           x->reset.registry_generation>=o->draw->source_registry->generation||c.collision_invalidation_disabled||
           x->init.init_registry_generation>=o->draw->source_registry->generation)return false;
        /* Actual source SetScene registry refresh is a prior required
         * source router operation, verified by current() and visit owner.
         * Base GameObject2d.Reset writes source Active/position BEFORE
         * logical collision invalidation, then derived color Reset. */
        x->reset=(MarvelLevel01TextureResetRow){.source=a,.source_ordinal=i,.stage_sprite=n,.registry_generation=o->draw->source_registry->generation,
            .position={a->common.x,a->common.y,a->common.z},.active=a->common.starts_active,.has_focus=true};
        st->spriteOff[n]=!x->reset.active;
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
        MarvelSourceGameObjectCollisionCache*cache=o->draw->source_common->common.gameobject_collision_cache;
        if(!cache||cache->registry!=o->draw->source_registry||cache->scene!=p->scene||
           !o->ops.record_actual_texture_invalidation(o->ops.ctx,p,i))return false;
        size_t found=0;
        for(size_t j=0;j<cache->invalidated.count;j++)if(cache->invalidated.rows[j].texture==a&&
           cache->invalidated.rows[j].texture_ordinal==i&&!cache->invalidated.rows[j].physical&&cache->invalidated.rows[j].room_generation==p->room_generation)found++;
        if(found!=1)return false;
#else
        return false;
#endif
        x->reset.collision_invalidated=true; x->postreset=false;memset(&x->visibility,0,sizeof x->visibility);
        memcpy(x->reset.color,a->texture.rgba,4);st->spriteAlpha[n]=NULL;x->reset.reset=true;x->source_has_focus=true;x->reset_visits++;o->resets++;break;
    }
    case MARVEL_BASIC_SOURCE_POSTRESET:
        if(!x->reset.reset||x->postreset||x->reset.registry_generation!=o->draw->source_registry->generation||x->postreset_visits+1!=x->reset_visits)return false;
        x->postreset=true;x->postreset_registry_generation=o->draw->source_registry->generation;x->postreset_visits++;o->postresets++;break; /* original inherited empty */
    case MARVEL_BASIC_SOURCE_VISIBILITY: {
        if(!x->postreset||x->postreset_registry_generation!=o->draw->source_registry->generation||x->visibility.computed||!x->reset.active)return false;
        const TstgSprite*sp=st->sprites+n;const TstgImage*im=st->images+sp->image;
        Rect z={(int)(sp->x-sp->originX),(int)(sp->y-sp->originY),im->w,im->h};bool visible=false;
        if(!o->ops.read_actual_visible_rect(o->ops.ctx,p->scene,z,&visible))return false;
        x->visibility=(MarvelLevel01SourceTextureVisibility){i,n,z,visible,visible,true};x->visibility_registry_generation=o->draw->source_registry->generation;x->visibility_visits++;o->visibility_visits++;break;
    }
    default:return false;
    }
    return current(o,p,i,&c)==x;
}
bool marvel_level01_product_texture_verify(void*u,const MarvelStage01RoomOwner*p,size_t i,MarvelLevel01BasicSourceVisit v)
{
    MarvelCommonContext c;MarvelLevel01ProductTextureOwner*o=u;MarvelLevel01ProductTextureEntry*x=current(o,p,i,&c);
    if(!x)return false;
    switch(v){
    case MARVEL_BASIC_SOURCE_INIT:return x->init.complete&&x->init.initialized;
    case MARVEL_BASIC_SOURCE_RESET:return x->reset.reset&&x->reset.collision_invalidated&&x->reset.registry_generation==o->draw->source_registry->generation;
    case MARVEL_BASIC_SOURCE_POSTRESET:return x->postreset&&x->postreset_registry_generation==o->draw->source_registry->generation;
    case MARVEL_BASIC_SOURCE_VISIBILITY:return x->visibility.computed&&x->visibility_registry_generation==o->draw->source_registry->generation;
    default:return false;
    }
}

bool marvel_level01_product_texture_focus(void*u,MarvelStage01RoomOwner*p,size_t i,MarvelLevel01SourceFocusVisit v)
{
    MarvelLevel01ProductTextureOwner*o=u;MarvelCommonContext c;MarvelLevel01ProductTextureEntry*x=member(o,p,i,&c);
    if(!x||!x->postreset||x->postreset_registry_generation!=o->draw->source_registry->generation||!o->ops.owns_actual_texture_focus||!o->ops.owns_actual_texture_focus(o->ops.ctx,p,i,v))return false;
    switch(v){
    case MARVEL_SOURCE_FOCUS_LOSE:x->source_has_focus=false;x->source_lose_focus++;break;
    case MARVEL_SOURCE_FOCUS_REGAIN:x->source_has_focus=true;x->source_just_regained_focus=true;x->source_regain_focus++;break;
    case MARVEL_SOURCE_FOCUS_POST_REGAIN:if(!x->source_has_focus||!x->source_just_regained_focus||x->source_post_regain_focus>=x->source_regain_focus)return false;x->source_post_regain_focus++;break;
    default:return false;
    }
    return member(o,p,i,&c)==x;
}
bool marvel_level01_product_texture_verify_focus(void*u,const MarvelStage01RoomOwner*p,size_t i,MarvelLevel01SourceFocusVisit v)
{
    MarvelLevel01ProductTextureOwner*o=u;MarvelCommonContext c;MarvelLevel01ProductTextureEntry*x=member(o,p,i,&c);
    if(!x||!x->postreset||x->postreset_registry_generation!=o->draw->source_registry->generation)return false;
    switch(v){
    case MARVEL_SOURCE_FOCUS_LOSE:return !x->source_has_focus&&x->source_lose_focus;
    case MARVEL_SOURCE_FOCUS_REGAIN:return x->source_has_focus&&x->source_just_regained_focus&&x->source_regain_focus;
    case MARVEL_SOURCE_FOCUS_POST_REGAIN:return x->source_has_focus&&x->source_just_regained_focus&&x->source_post_regain_focus==x->source_regain_focus;
    default:return false;
    }
}
