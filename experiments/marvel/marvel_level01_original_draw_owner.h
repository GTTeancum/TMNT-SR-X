#ifndef MARVEL_LEVEL01_ORIGINAL_DRAW_OWNER_H
#define MARVEL_LEVEL01_ORIGINAL_DRAW_OWNER_H

#include <math.h>
#include <string.h>
#include "stage.h"
#include "fx.h"
#include "cooked_playfield_read.h"
#include "marvel_stage01_native_basic_writer.h"
#include "marvel_level01_basic_typed_message_owner.h"

/* The native product source transaction retains typed Scene, Playfield,
 * EngineSettings, GameSettings, and full RenderPriorityList rows. This
 * binding consumes genuine paired append receipts, not source file names
 * guessed from a native object's placement.  All pointers/arrays/views
 * below remain live through room reset, gameplay draw, and retirement.
 * Native source patch: level01-original-basic-flat-draw.opt-in.patch.
 */
typedef struct {
    void *ctx;
    Stage *stage;
    Scene *room;
    const MarvelCookedPlayfield *typed_playfield;
    const MarvelStage01PlacedWriter *placed;
    const MarvelStage01BasicWriter *basics;
    MarvelCookedBytes original_priorities;
    MarvelCookedBytes original_shadow_priority; /* typed EngineSettings */
    float original_shadow_opacity;
    int original_shadow_type; /* typed GameSettings */
    const uint32_t *sprite_source_plus_one,*anim_source_plus_one;
    size_t sprite_count,anim_count;
    /* Verify exact actual retained source conversion tokens and native
     * Stage row identities before accepting their source ordinal maps. */
    bool (*verify_sprite_append)(void*,const Stage*,size_t,size_t);
    bool (*verify_anim_append)(void*,const Stage*,size_t,size_t);
    bool (*verify_actor_join)(void*,const Scene*,size_t,const LvlObject*,const SceneObject*);
    bool (*verify_body_view)(void*,const BasicAnim*,const MarvelStage01BasicReceipt*,const AnimSet*);
    bool (*verify_shadow_view)(void*,const BasicAnim*,MarvelCookedBytes,const AnimSet*);
    bool (*verify_original_global_receipt)(void*,const MarvelCookedPlayfield*,
        MarvelCookedBytes,MarvelCookedBytes,float,int);
} MarvelLevel01OriginalDrawOwner;

static inline const char *marvel_draw_native_string(const Stage *st,uint32_t off)
{
    return st&&st->hdr&&st->strings&&off<st->hdr->stringBytes&&
        memchr(st->strings+off,0,st->hdr->stringBytes-off)?st->strings+off:NULL;
}

static inline bool marvel_draw_match_priority_rows(const MarvelLevel01OriginalDrawOwner *o,int *shadow_layer)
{
    if(!o||!o->stage||!o->stage->hdr||!o->stage->priorities||!shadow_layer||!o->original_priorities.data)
        return false;
    const Stage *st=o->stage;
    MarvelCookedReader p={.bytes=o->original_priorities};
    MarvelCookedBytes tag,description,source_name;int32_t count;int shadow=-1;
    if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityListReadWriter")||
       !marvel_cooked_i32(&p,&count)||count<=0||count>256||count!=st->hdr->priorityCount)return false;
    for(int i=0;i<count;i++) {
        bool bg;
        const char *name=marvel_draw_native_string(st,st->priorities[i].name);
        if(!name||!*name||!marvel_cooked_string(&p,&tag)||
           !marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityInfoReadWriter")||
           !marvel_cooked_string(&p,&description)||!marvel_cooked_flag(&p,&bg)||
           !marvel_cooked_string(&p,&source_name)||!marvel_cooked_string_equals(source_name,name)||
           st->priorities[i].background!=(uint8_t)bg)return false;
        for(int j=0;j<i;j++)if(!strcmp(name,marvel_draw_native_string(st,st->priorities[j].name)))return false;
        if(marvel_cooked_string_equals(o->original_shadow_priority,name))shadow=i;
    }
    if(p.at!=p.bytes.size||shadow<0)return false;
    *shadow_layer=shadow;return true;
}

/* Parse source priority identity, not raw stock layer name heuristic. The
 * original Basic Reset clears override; absent/empty authored ID selects
 * the original renderer's cached Default row. */
static inline int marvel_draw_basic_priority(const Stage *st,MarvelCookedBytes raw)
{
    int fallback=-1;
    for(uint32_t i=0;i<st->hdr->priorityCount;i++){
        const char *name=marvel_draw_native_string(st,st->priorities[i].name);
        if(!name)return -1;
        if(marvel_cooked_string_equals(raw,name))return (int)i;
        if(!strcmp(name,"Default"))fallback=(int)i;
    }
    return fallback;
}

static inline bool marvel_draw_same_actual_actor(const MarvelLevel01OriginalDrawOwner *o,
    size_t emitted,const LvlObject *exact_native_row,SceneObject *a)
{
    if(!o||!o->stage||!o->room||!o->placed||!o->basics||!o->placed->catalog||
       o->basics->catalog!=o->placed->catalog||o->basics->conversion!=o->placed->conversion||
       !o->placed->conversion||emitted>=o->placed->count||!exact_native_row||!a||
       a->index<0||a->index>=o->room->objectCount||o->room->objects[a->index]!=a||
       !o->verify_actor_join||!o->verify_actor_join(o->ctx,o->room,emitted,exact_native_row,a))
        return false;
    const MarvelStage01ActorJoin *j=o->placed->joins+emitted;
    if(j->source_ordinal>=o->placed->catalog->object_count||j->emitted_index!=emitted||
       j->native_kind!=a->kind||memcmp(exact_native_row,o->placed->rows+emitted,sizeof *exact_native_row))return false;
    uint32_t source=(uint32_t)j->source_ordinal+1;
    for(int i=0;i<o->room->objectCount;i++)
        if(o->room->objects[i]!=a&&o->room->objects[i]->marvelSourceOrdinalPlusOne==source)return false;
    return !a->marvelSourceOrdinalPlusOne||a->marvelSourceOrdinalPlusOne==source;
}

/* Every placed original actor receives the real authored order before
 * lifecycle, including non-drawn markers. Dynamic objects do not get an
 * invented authored occurrence. Actual Basic requires an extra visual
 * binding; room publication refuses if any body is unbound. */
static inline bool marvel_level01_bind_source_actor_order(MarvelLevel01OriginalDrawOwner *o,
    size_t emitted,const LvlObject *exact_native_row,SceneObject *actor)
{
    if(!marvel_draw_same_actual_actor(o,emitted,exact_native_row,actor))return false;
    actor->marvelSourceOrdinalPlusOne=(uint32_t)o->placed->joins[emitted].source_ordinal+1;
    return true;
}

static inline bool marvel_level01_bind_original_basic_draw_internal(MarvelLevel01OriginalDrawOwner *o,
    size_t emitted,const LvlObject *exact_native_row,BasicAnim *body,AnimSet *body_view,
    AnimSet *blob_view,MarvelLevel01BasicMessageOwner *message_owner,
    bool class_reset_only,bool product_shell,void *class_scope,bool(*owns_class_reset)(void*,const Scene*,const BasicAnim*))
{
    if((product_shell&&(!body||!o||class_reset_only||!body->marvelOriginalShell||body->obj.initialized))||
       (class_reset_only&&(!body||!o||!class_scope||!owns_class_reset||!owns_class_reset(class_scope,o->room,body)||
        !body->marvelOriginalShell||body->obj.initialized||o->room->marvelOriginalSourceCount||o->stage->marvelOriginalSourceCount))||
       !body||body->marvelVisualBound||!marvel_draw_same_actual_actor(o,emitted,exact_native_row,&body->obj)||
       body->obj.kind!=OBJ_BASICANIM||body->scene!=o->room||!body->data||!body->anim.set||!body_view||
       !body_view->hdr||!body_view->blob||body_view->blob!=body->anim.set->blob||
       !o->typed_playfield||!o->typed_playfield->is_3d||o->original_shadow_type!=2||
       exact_native_row->kind!=LVL_OBJ_BASICANIM||exact_native_row->data<0||
       (size_t)exact_native_row->data>=o->basics->count||!o->verify_body_view||
       !o->verify_anim_append||!o->anim_source_plus_one||o->anim_count!=o->stage->hdr->animCount||
       !o->stage->animLive||!o->stage->animSetNames)return false;
    int shadow_layer;
    if(!marvel_draw_match_priority_rows(o,&shadow_layer))return false;
    const MarvelStage01BasicReceipt *r=o->basics->receipts+exact_native_row->data;
    const MarvelStage01ActorJoin *j=o->placed->joins+emitted;
    const MarvelStage01TypedActor *src=o->placed->catalog->objects+j->source_ordinal;
    if(r->source_ordinal!=j->source_ordinal||r->emitted_index!=emitted||
       r->native_index!=(size_t)exact_native_row->data||memcmp(&r->guid,&j->source_guid,sizeof r->guid)||
       memcmp(body->data,o->basics->records+r->native_index,sizeof *body->data)||
       !o->verify_body_view(o->ctx,body,r,body_view)||r->clip<0||r->variant<0||
       r->variant>=body_view->hdr->variantCount||r->clip>=body_view->hdr->animCount||
       (r->orientation!=0&&r->orientation!=1))return false;
    size_t si=SIZE_MAX;
    for(size_t k=0;k<o->anim_count;k++)if(o->anim_source_plus_one[k]==r->source_ordinal+1){
        if(si!=SIZE_MAX)return false;si=k;
    }
    if(si==SIZE_MAX||!o->verify_anim_append(o->ctx,o->stage,si,r->source_ordinal))return false;
    const TstgAnim *a=&o->stage->anims[si];
    int layer=marvel_draw_basic_priority(o->stage,src->common.render_priority);
    if(layer<0||a->priority!=layer||a->set>=o->stage->hdr->animSetCount||a->initialFrame!=body->data->initialFrame||
       a->x!=src->common.x||a->y!=src->common.y||a->z!=src->common.z||a->parallaxX||a->parallaxY||
       a->variant!=r->variant||a->palette!=(r->palette_row<0?0:r->palette_row)||
       memcmp(a->color,body->data->animationColor,4))return false;
    const char *path=marvel_draw_native_string(o->stage,o->stage->animSetNames[a->set]);
    const char *clip=marvel_draw_native_string(o->stage,a->anim);
    const char *layer_name=marvel_draw_native_string(o->stage,o->stage->priorities[layer].name);
    if(!path||!clip||!layer_name||strcmp(path,body->data->animSet)||
       strcmp(path,r->material.canonical_native_key)||strcmp(clip,body->data->currentAnimation))return false;
    unsigned flags=(body->data->horizontalFlip?TSTG_FLIP_H:0)|
       ((!body->obj.startActive||!body->data->startVisible)?TSTG_START_OFF:0)|
       (body->data->useRandomFrame?TSTG_RANDOM_FRAME:0);
    if(a->flags!=flags)return false;
    if(r->palette_row>=0&&(!body_view->hdr->paletteRows||
       r->palette_row>=body_view->hdr->paletteRows||body_view->paletteRow!=r->palette_row))return false;
    if(r->palette_row<0&&body_view->hdr->paletteRows)return false;
    if(r->orientation==1&&(!o->stage->priorities[layer].background||body->data->hasShadow))return false;
    if(r->fresh_required&&body->anim.anim!=0)return false;
    if(!animLoadRequiredVariantClip(body_view,(unsigned)r->clip,(unsigned)r->variant))return false;
    uint32_t bc=0,bf=0;
    if(body->data->hasShadow){
        if(!blob_view||!blob_view->hdr||!blob_view->blob||blob_view->hdr->paletteRows||
           blob_view->hdr->variantCount!=1||!r->blob_animation.size||!o->verify_shadow_view||
           !o->verify_shadow_view(o->ctx,body,r->blob_animation,blob_view))return false;
        bool found=false;
        for(uint32_t k=0;k<blob_view->hdr->animCount;k++){
            const TanmAnim *anim=&blob_view->anims[k];
            if(anim->name>=blob_view->hdr->stringBytes||
               !memchr(blob_view->strings+anim->name,0,blob_view->hdr->stringBytes-anim->name))return false;
            if(marvel_cooked_string_equals(r->blob_animation,blob_view->strings+anim->name)){
                if(found||anim->frameCount!=1||anim->firstFrame>=blob_view->hdr->frameCount)return false;
                found=true;bc=k;bf=anim->firstFrame;
            }
        }
        if(!found||!animLoadRequiredVariantClip(blob_view,bc,0))return false;
    }else if(blob_view)return false;
    if(body->anim.set->marvelClipMeta){
        if(!message_owner||message_owner->body!=body||message_owner->room!=o->room||
           !marvel_level01_bind_basic_typed_messages(message_owner)||
           (!class_reset_only&&!product_shell&&!animatorRequireMarvelClip(&body->anim,(unsigned)r->clip)))return false;
        /* A separate scoped actual class Reset does NOT promise later clip
         * Tick/Play events. The current reached v4 message always passes
         * real source gate/qualify/deliver, no silent fallback. */
    }else if(message_owner)return false;
    body->obj.marvelSourceOrdinalPlusOne=(uint32_t)r->source_ordinal+1;
    body->marvelVisualBound=true;body->marvelFlatDraw=r->orientation==1;
    body->marvelLayerName=layer_name;body->marvelPaletteRow=a->palette;body->marvelVariant=a->variant;
    body->marvelBodyView=body_view;body->marvelBlobSet=blob_view;
    memcpy(body->marvelAnimRGBA,body->data->animationColor,4);
    body->marvelBlobClip=bc;body->marvelBlobFrame=bf;
    /* Exact paired source row is now live; stage cannot draw a duplicate. */
    o->stage->animLive[si]=true;
    return true;
}

static inline bool marvel_level01_bind_original_basic_draw(MarvelLevel01OriginalDrawOwner *o,
    size_t emitted,const LvlObject *row,BasicAnim *body,AnimSet *body_view,AnimSet *blob_view,MarvelLevel01BasicMessageOwner *messages)
{return marvel_level01_bind_original_basic_draw_internal(o,emitted,row,body,body_view,blob_view,messages,false,false,NULL,NULL);}
static inline bool marvel_level01_bind_original_basic_class_draw(MarvelLevel01OriginalDrawOwner *o,
    size_t emitted,const LvlObject *row,BasicAnim *body,AnimSet *body_view,AnimSet *blob_view,MarvelLevel01BasicMessageOwner *messages,
    void*scope,bool(*owns_class_reset)(void*,const Scene*,const BasicAnim*))
{return marvel_level01_bind_original_basic_draw_internal(o,emitted,row,body,body_view,blob_view,messages,true,false,scope,owns_class_reset);}

/* Only the actual product RoomOwner factory adapter may use this
 * deferred shell binding before source Init. Actual per-frame message
 * delivery retains the typed receiver; no class-proof state is installed. */
static inline bool marvel_level01_bind_original_basic_product_shell_draw(MarvelLevel01OriginalDrawOwner *o,
    size_t emitted,const LvlObject *row,BasicAnim *body,AnimSet *body_view,AnimSet *blob_view,MarvelLevel01BasicMessageOwner *messages)
{return marvel_level01_bind_original_basic_draw_internal(o,emitted,row,body,body_view,blob_view,messages,false,true,NULL,NULL);}

/* Called only after genuine factory joins/visual owners were bound. Match
 * all source priorities, art append rows, actual current actor identities,
 * and original EngineSettings shadow composite. Original RenderList uses
 * ColorHelper.WithAlpha then Renderer.DrawTexture Color * (A/255).
 * Actual original shadow texture is black with binary transparent/opaque
 * texels; the native depth-union compositing darkens a covered pixel once.
 */
static inline bool marvel_level01_finish_original_draw(MarvelLevel01OriginalDrawOwner *o)
{
    int shadow;
    if(!o||!o->stage||!o->room||!o->placed||!o->basics||!o->placed->catalog||
       !o->typed_playfield||!o->typed_playfield->is_3d||o->stage->listOrder||
       !o->verify_original_global_receipt||!o->verify_original_global_receipt(o->ctx,o->typed_playfield,
           o->original_priorities,o->original_shadow_priority,o->original_shadow_opacity,o->original_shadow_type)||
       o->original_shadow_type!=2||!isfinite(o->original_shadow_opacity)||o->original_shadow_opacity<0||
       o->original_shadow_opacity>1||!marvel_draw_match_priority_rows(o,&shadow)||
       !o->stage->priorities[shadow].background||!o->verify_sprite_append||!o->verify_anim_append||
       !o->sprite_source_plus_one||!o->anim_source_plus_one||o->sprite_count!=o->stage->hdr->spriteCount||
       o->anim_count!=o->stage->hdr->animCount||o->stage->marvelOriginalSourceCount||
       o->room->marvelOriginalSourceCount||o->placed->catalog->object_count>SCENE_MAX_OBJECTS)
       return false;
    const size_t source_count=o->placed->catalog->object_count;
    for(size_t i=0;i<o->sprite_count;i++){
       uint32_t source=o->sprite_source_plus_one[i];
       if(!source||source>source_count||!o->verify_sprite_append(o->ctx,o->stage,i,source-1))return false;
       for(size_t j=0;j<i;j++)if(o->sprite_source_plus_one[j]==source)return false;
    }
    for(size_t i=0;i<o->anim_count;i++){
       uint32_t source=o->anim_source_plus_one[i];
       if(!source||source>source_count||!o->stage->animLive[i]||
          !o->verify_anim_append(o->ctx,o->stage,i,source-1))return false;
       for(size_t j=0;j<i;j++)if(o->anim_source_plus_one[j]==source)return false;
    }
    for(size_t i=0;i<o->placed->count;i++){
       const MarvelStage01ActorJoin *j=o->placed->joins+i;
       SceneObject *a=NULL;
       for(int k=0;k<o->room->objectCount;k++)
           if(o->room->objects[k]->marvelSourceOrdinalPlusOne==j->source_ordinal+1){
               if(a)return false;a=o->room->objects[k];
           }
       if(!a||a->kind!=j->native_kind)return false;
       if(a->kind==OBJ_BASICANIM){
           BasicAnim *b=(BasicAnim*)a;
           if(!b->marvelVisualBound||b->marvelVisualFault||
              animatorMarvelMessageFault(&b->anim)||!b->marvelBodyView||
              (b->data->hasShadow&&!b->marvelBlobSet))return false;
       }
    }
    unsigned alpha=(unsigned)(o->original_shadow_opacity*255.f);
    unsigned composed=(unsigned)((float)alpha*((float)alpha/255.f));
    o->stage->marvelSpriteSourceOrdinals=o->sprite_source_plus_one;
    o->stage->marvelOriginalShadowAlpha=(float)composed/255.f;
    o->stage->shadowLayer=shadow;
    o->stage->marvelOriginalSourceCount=(uint32_t)source_count;
    o->room->marvelOriginalSourceCount=(uint32_t)source_count;
    return true;
}

#endif
