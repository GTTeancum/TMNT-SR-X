#include "marvel_level01_live_draw_bridge.h"
#include "marvel_level01_original_basic_shadow_floor.h"
#include <stdlib.h>
#include <string.h>
#include "data.h"
#include "marvel_original_animated_visibility.h"

#define KEY(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
typedef struct {bool opacity,priority,shadow;float a;MarvelCookedBytes p;int type;} Globals;
static bool engine_field(void *v,const MarvelCookedEngineSharedField *f)
{
    Globals*g=v;
    if(!strcmp(f->name,"ShadowOpacity")){
        if(g->opacity||f->kind!=MARVEL_ENGINE_SHARED_F32||!isfinite(f->value.vector[0]))return false;
        g->opacity=true;g->a=f->value.vector[0];
    }else if(!strcmp(f->name,"ShadowPriority")){
        if(g->priority||f->kind!=MARVEL_ENGINE_SHARED_TEXT||!f->value.text.size)return false;
        g->priority=true;g->p=f->value.text;
    }
    return true;
}
static bool game_field(void*v,const MarvelCookedGlobalField*f)
{
    Globals*g=v;
    if(!f->list&&!strcmp(f->owner,"GameSettings")&&!strcmp(f->name,"ShadowType")){
        if(g->shadow||f->kind!=MARVEL_GLOBAL_I32||f->width!=1)return false;
        g->shadow=true;g->type=f->u.ints[0];
    }
    return true;
}
static bool verify_globals(void*ctx,const MarvelCookedPlayfield*p,MarvelCookedBytes priorities,
    MarvelCookedBytes shadow_priority,float opacity,int type)
{
    MarvelLevel01LiveDrawBridge*b=ctx;
    return b&&b->prepared&&b->source&&b->source->admitted&&p==&b->source->original.playfield&&
       eq(priorities,b->priorities)&&eq(shadow_priority,b->shadow_priority)&&
       opacity==b->shadow_opacity&&type==b->shadow_type;
}
static bool sheet(void*ctx,const MarvelNativeArtifactManifest*m,const char*path)
{
    MarvelLevel01LiveDrawBridge*b=ctx;
    if(!b||m!=b->artifacts)return false;
    size_t bytes=0;void*raw=dataReadFile(path,&bytes);
    bool ok=raw&&marvel_native_artifact_verify(m,path,1,raw,bytes);
    free(raw);return ok;
}
static bool sprite_append(void*ctx,const Stage*st,size_t index,size_t ordinal)
{
    MarvelLevel01LiveDrawBridge*b=ctx;
    return b&&b->prepared&&b->room->stage==st&&index<st->hdr->spriteCount&&
        b->sprite_source_plus_one[index]==ordinal+1;
}
static bool anim_append(void*ctx,const Stage*st,size_t index,size_t ordinal)
{
    MarvelLevel01LiveDrawBridge*b=ctx;
    return b&&b->prepared&&b->room->stage==st&&index<st->hdr->animCount&&
        b->anim_source_plus_one[index]==ordinal+1;
}
static bool actor_join(void*ctx,const Scene*scene,size_t emitted,const LvlObject*row,const SceneObject*a)
{
    MarvelLevel01LiveDrawBridge*b=ctx;
    return b&&b->prepared&&marvel_stage01_room_verify_actor_join(b->room,scene,emitted,row,a);
}
static MarvelLevel01LiveBasicBinding *by_body(MarvelLevel01LiveDrawBridge*b,const BasicAnim*body)
{
    if(!b||!body)return NULL;
    for(size_t i=0;i<b->basics->count;i++)if(b->bindings[i].body==body)return b->bindings+i;
    return NULL;
}
static bool verify_body(void*ctx,const BasicAnim*body,const MarvelStage01BasicReceipt*r,const AnimSet*view)
{
    MarvelLevel01LiveBasicBinding*x=by_body(ctx,body);
    return x&&x->source==r&&x->body_view.native_view==view&&x->body_view.native_data==body->anim.set&&
        x->body_view.actual_blob==body->anim.set->blob&&x->body_view.bytes;
}
static bool verify_shadow(void*ctx,const BasicAnim*body,MarvelCookedBytes name,const AnimSet*view)
{
    MarvelLevel01LiveBasicBinding*x=by_body(ctx,body);
    return x&&eq(name,x->source->blob_animation)&&x->blob_view.native_view==view&&
        x->blob_view.actual_blob==view->blob&&x->blob_view.bytes;
}
static bool live_message_actor(void*ctx,const Scene*scene,const BasicAnim*body,const Animator*a)
{
    MarvelLevel01LiveBasicBinding*x=ctx;
    return x&&x->body==body&&a==&body->anim&&actor_join(x->bridge,scene,x->emitted,x->exact_native_row,&body->obj);
}
#ifdef TMNX_MARVEL_ORIGINAL_BASIC_SHADOW_FLOOR
static bool live_shadow_floor(void*ctx,const Scene*scene,const BasicAnim*body,float*out)
{
    MarvelLevel01LiveBasicBinding*x=ctx;return x&&live_message_actor(ctx,scene,body,&body->anim)&&
      marvel_level01_original_basic_shadow_floor(x->bridge->room,scene,body,out);
}
#endif
static bool live_action_actor(void*ctx,const Scene*scene,const BasicAnim*body)
{return live_message_actor(ctx,scene,body,&body->anim);}
static bool message_origin(void*ctx,const BasicAnim*body,const AnimSet*origin)
{
    MarvelLevel01LiveBasicBinding*x=ctx;
    return x&&body==x->body&&origin==x->body_view.native_data&&origin==body->anim.set;
}
static bool message_gate(void*ctx,const Scene*room,const BasicAnim*body,bool*enabled)
{
    MarvelLevel01LiveBasicBinding*x=ctx;MarvelLevel01LiveDrawBridge*b=x?x->bridge:NULL;
    return b&&room==b->room->scene&&b->services.original_message_gate&&
        b->services.original_message_gate(b->services.ctx,b->room,body,enabled);
}
static bool message_sound(void*ctx,const BasicAnim*body,const AnimSet*origin,const char*key)
{
    MarvelLevel01LiveBasicBinding*x=ctx;MarvelLevel01LiveDrawBridge*b=x?x->bridge:NULL;
    return b&&message_origin(ctx,body,origin)&&b->services.qualify_original_sound&&
        b->services.qualify_original_sound(b->services.ctx,body,key);
}
static bool qualify_custom(void*ctx,const BasicAnim*body,const AnimSet*origin,const MarvelTypedAnimationValue*v)
{
    MarvelLevel01LiveBasicBinding*x=ctx;MarvelLevel01LiveDrawBridge*b=x?x->bridge:NULL;
    return b&&message_origin(ctx,body,origin)&&b->services.qualify_original_custom&&
        b->services.qualify_original_custom(b->services.ctx,body,origin,v);
}
static bool deliver_custom(void*ctx,BasicAnim*body,const AnimSet*origin,const MarvelTypedAnimationValue*v)
{
    MarvelLevel01LiveBasicBinding*x=ctx;MarvelLevel01LiveDrawBridge*b=x?x->bridge:NULL;
    return b&&message_origin(ctx,body,origin)&&b->services.deliver_original_custom&&
        b->services.deliver_original_custom(b->services.ctx,body,origin,v);
}
typedef struct {MarvelLevel01LiveBasicBinding*x;bool shadow;unsigned clip;} Request;
static bool qualify_request(void*ctx,const char*key,int row,unsigned clip,unsigned variant)
{
    Request*q=ctx;MarvelLevel01LiveBasicBinding*x=q?q->x:NULL;
    if(!x||!x->source||clip!=q->clip)return false;
    const MarvelStage01BasicReceipt*r=x->source;
    return marvel_native_artifact_has(x->bridge->artifacts,key,0)&&
        (q->shadow?(!strcmp(key,"anim/Animations/Shadow/Shadow.anm")&&!row&&!variant):
          (!strcmp(key,r->material.canonical_native_key)&&row==(r->palette_row<0?0:r->palette_row)&&
           (int)clip==r->clip&&(int)variant==r->variant));
}
static bool verify_art(void*ctx,const char*key,const void*raw,size_t n,const void*data,const void*view)
{
    Request*q=ctx;MarvelLevel01LiveBasicBinding*x=q?q->x:NULL;const AnimSet*d=data,*v=view;
    return x&&d&&v&&v->blob==d->blob&&marvel_native_artifact_verify_anim(x->bridge->artifacts,key,raw,n,d,sheet,x->bridge);
}
static int shadow_clip(const AnimSet*s,MarvelCookedBytes name)
{
    int found=-1;
    for(unsigned i=0;i<s->hdr->animCount;i++){
        const TanmAnim*a=&s->anims[i];if(a->name>=s->hdr->stringBytes||
           !memchr(s->strings+a->name,0,s->hdr->stringBytes-a->name))return -1;
        if(marvel_cooked_string_equals(name,s->strings+a->name)){
            if(found>=0||a->frameCount!=1)return -1;found=(int)i;
        }
    }
    return found;
}
bool marvel_level01_prepare_live_draw_bridge(MarvelLevel01LiveDrawBridge*b,MarvelStage01RoomOwner*p)
{
    if(!b||!p||b->prepared||b->shadow_metadata.blob||!p->stage||!p->stage->hdr||!p->scene||!p->plan||
       p->failed||p->phase!=MARVEL_STAGE01_ROOM_STAGED||!p->native_level||!b->source||!b->source->admitted||
       p->plan->original!=&b->source->original||!b->paired_stage||!b->placed||!b->basics||
       p->plan->catalog!=b->placed->catalog||p->plan->joins!=b->placed->joins||p->plan->join_count!=b->placed->count||
       !b->artifacts||!b->artifacts->accepted||b->artifacts->conversion!=b->placed->conversion||
       !b->bindings||b->binding_capacity<b->basics->count||
       !b->sprite_source_plus_one||b->sprite_capacity<p->stage->hdr->spriteCount||
       !b->anim_source_plus_one||b->anim_capacity<p->stage->hdr->animCount||
       b->paired_stage->stage_extent!=p->stage_extent||
       memcmp(p->stage->blob,b->paired_stage->decoded_stage,p->stage_extent)||
       !marvel_stage01_verify_paired_stage_metadata(b->paired_stage,b->placed,b->basics,b->stage_appends,b->stage_append_count))
       return false;
    b->room=p;Globals g={0};MarvelCookedBootEngineSettings engine;MarvelCookedStage01Globals game;
    MarvelCookedEngineSharedOps eo={.ctx=&g,.field=engine_field};
    MarvelCookedGameSettingsOps go={.ctx=&g,.field=game_field};
    if(!marvel_cooked_boot_engine_settings_visit(b->source->visits[MARVEL_SOURCE_ENGINE].decoded,&eo,&engine)||
       marvel_cooked_game_settings_read(b->source->visits[MARVEL_SOURCE_GAME].decoded,&go,&game,NULL)!=MARVEL_GAME_SETTINGS_OK||
       !g.opacity||!g.priority||!g.shadow||g.type!=2||g.a<0||g.a>1)return false;
    MarvelXboxOwnedFiles files={.compressed_limit=sizeof b->priorities_buffer};
    MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&files);
    if(marvel_cooked_open_typed(KEY("Global/RenderPriorities"),&ops,b->path,sizeof b->path,
        b->priorities_buffer,sizeof b->priorities_buffer,b->scratch,sizeof b->scratch,&b->priorities)!=MARVEL_COOKED_CONTENT_OK)return false;
    b->shadow_priority=g.p;b->shadow_opacity=g.a;b->shadow_type=g.type;
    /* Match actual live Stage canonical sheet bytes, not just accepted metadata. */
    for(unsigned i=0;i<p->stage->hdr->sheetCount;i++){
        const char*key=marvel_draw_native_string(p->stage,p->stage->sheetNames[i]);
        if(!key||!p->stage->sheets[i].data||!sheet(b,b->artifacts,key))return false;
    }
    for(size_t i=0;i<b->stage_append_count;i++){
        const MarvelStage01StageAppend*a=b->stage_appends+i;
        if(a->role==MARVEL_STAGE_SPRITE)b->sprite_source_plus_one[a->index]=(uint32_t)a->source_ordinal+1;
        else if(a->role==MARVEL_STAGE_ANIM)b->anim_source_plus_one[a->index]=(uint32_t)a->source_ordinal+1;
    }
    /* An independent bounded schema read of actual canonical original
     * Shadow lets the native view request later select exact source clip ID. */
    size_t bytes=0;const char*shadow="anim/Animations/Shadow/Shadow.anm";
    void*raw=dataReadFile(shadow,&bytes);
    if(!raw||!marvel_native_artifact_verify(b->artifacts,shadow,0,raw,bytes)){free(raw);return false;}
    if(!animDataParse(&b->shadow_metadata,raw,bytes))return false;
    if(!marvel_native_artifact_verify_anim(b->artifacts,shadow,raw,bytes,&b->shadow_metadata,sheet,b)){
        animDataFree(&b->shadow_metadata);return false;
    }
    memset(b->bindings,0,b->basics->count*sizeof*b->bindings);
    b->owner=(MarvelLevel01OriginalDrawOwner){.ctx=b,.stage=(Stage*)p->stage,.room=p->scene,
        .typed_playfield=&b->source->original.playfield,.placed=b->placed,.basics=b->basics,
        .original_priorities=b->priorities,.original_shadow_priority=b->shadow_priority,
        .original_shadow_opacity=b->shadow_opacity,.original_shadow_type=b->shadow_type,
        .sprite_source_plus_one=b->sprite_source_plus_one,.anim_source_plus_one=b->anim_source_plus_one,
        .sprite_count=p->stage->hdr->spriteCount,.anim_count=p->stage->hdr->animCount,
        .verify_sprite_append=sprite_append,.verify_anim_append=anim_append,.verify_actor_join=actor_join,
        .verify_body_view=verify_body,.verify_shadow_view=verify_shadow,.verify_original_global_receipt=verify_globals};
    b->prepared=true;
    int shadow_index;
    if(!marvel_draw_match_priority_rows(&b->owner,&shadow_index)){b->prepared=false;return false;}
    return true;
}
static bool acquire_views(MarvelLevel01LiveDrawBridge*b,MarvelLevel01LiveBasicBinding*x,
    MarvelStage01RoomOwner*p,const MarvelStage01BasicReceipt*r,const LvlBasicAnim*record)
{
    Request req={x,false,(unsigned)r->clip};
    GameRunProductOriginalAnimationRequest request={.ctx=&req,.canonical_key=r->material.canonical_native_key,
        .palette_row=r->palette_row<0?0:r->palette_row,.clip=(unsigned)r->clip,.variant=(unsigned)r->variant,
        .qualify_original_request=qualify_request,.verify_actual_native_art=verify_art};
    if(!gameProductAcquireOriginalAnimationView(p->native_level,p->scene,&request,&x->body_view))return false;
    if(record->hasShadow){
        int clip=shadow_clip(&b->shadow_metadata,r->blob_animation);if(clip<0)return false;
        req=(Request){x,true,(unsigned)clip};
        request=(GameRunProductOriginalAnimationRequest){.ctx=&req,.canonical_key="anim/Animations/Shadow/Shadow.anm",
            .palette_row=0,.clip=(unsigned)clip,.variant=0,.qualify_original_request=qualify_request,.verify_actual_native_art=verify_art};
        if(!gameProductAcquireOriginalAnimationView(p->native_level,p->scene,&request,&x->blob_view))return false;
    }
    return true;
}
bool marvel_level01_owns_live_basic_shell(void*ctx,const MarvelStage01RoomOwner*p,const MarvelStage01ActorJoin*j,const SceneObject*a)
{
    MarvelLevel01LiveDrawBridge*b=ctx;const BasicAnim*body=a&&a->kind==OBJ_BASICANIM?(const BasicAnim*)a:NULL;
    if(!b||!p||!j||!body||!b->prepared||p!=b->room||p->phase!=MARVEL_STAGE01_ROOM_STAGED||
       p->failed||j->emitted_index>=b->placed->count||j!=b->placed->joins+j->emitted_index||
       j->packed_kind!=LVL_OBJ_BASICANIM||j->packed_data<0||(size_t)j->packed_data>=b->basics->count||
       !body->marvelOriginalShell||body->obj.initialized||body->scene!=p->scene||!body->anim.set||!body->data)return false;
    const MarvelStage01BasicReceipt*r=b->basics->receipts+j->packed_data;
    const LvlHeader*h=p->plan->admission->admitted;
    if(!h||r->native_index!=(size_t)j->packed_data||r->emitted_index!=j->emitted_index||
       r->source_ordinal!=j->source_ordinal||memcmp(r->guid.identity,j->source_guid.identity,16))return false;
    const LvlBasicAnim*record=(const LvlBasicAnim*)((const uint8_t*)h+h->basicAnimsOffset)+j->packed_data;
    return body->data==record&&!memcmp(record,b->basics->records+j->packed_data,sizeof*record)&&
       !strcmp(record->animSet,r->material.canonical_native_key);
}
bool marvel_level01_bind_live_actor_visual(void*ctx,MarvelStage01RoomOwner*p,size_t emitted,const LvlObject*row,SceneObject*a)
{
    MarvelLevel01LiveDrawBridge*b=ctx;
    if(!b||!b->prepared||b->finished||p!=b->room||!a||
       !marvel_level01_bind_source_actor_order(&b->owner,emitted,row,a))return false;
    if(a->kind!=OBJ_BASICANIM)return true;
    if(row->kind!=LVL_OBJ_BASICANIM||row->data<0||(size_t)row->data>=b->basics->count)return false;
    MarvelLevel01LiveBasicBinding*x=b->bindings+row->data;BasicAnim*body=(BasicAnim*)a;
    const MarvelStage01BasicReceipt*r=b->basics->receipts+row->data;
    if(x->body||r->emitted_index!=emitted||r->clip<0||r->variant<0||
       !marvel_level01_owns_live_basic_shell(b,p,b->placed->joins+emitted,a))return false;
    x->bridge=b;x->body=body;x->emitted=emitted;x->exact_native_row=row;x->source=r;
    if(!acquire_views(b,x,p,r,body->data)||x->body_view.native_data!=body->anim.set)return false;
    x->shell_constructed=true;
    MarvelLevel01BasicMessageOwner*messages=NULL;
    if(body->anim.set->marvelClipMeta){
        x->messages=(MarvelLevel01BasicMessageOwner){.ctx=x,.room=p->scene,.body=body,
            .original_concrete_basic_type=b->placed->catalog->objects[r->source_ordinal].type==MARVEL_COOKED_STAGE_BASIC_SHADOW?2u:1u,
            .current_original_owner=live_message_actor,.owns_original_origin=message_origin,
            .original_message_gate=message_gate,.qualify_exact_sound=message_sound,
            .qualify_custom=qualify_custom,.deliver_custom=deliver_custom};
        messages=&x->messages;
    }
    if(!marvel_level01_bind_original_basic_product_shell_draw(&b->owner,emitted,row,body,x->body_view.native_view,
        x->blob_view.native_view,messages))return false;
#ifdef TMNX_MARVEL_ORIGINAL_BASIC_SHADOW_FLOOR
    if(body->data->hasShadow){body->marvelShadowFloorOwner=x;body->marvelReadOriginalShadowFloor=live_shadow_floor;}
#endif
    x->actions=(MarvelLevel01BasicLiveActionOwner){x,p->scene,body,r->material.canonical_native_key,live_action_actor};
    return true;
}
bool marvel_level01_finish_live_draw(void*ctx,MarvelStage01RoomOwner*p)
{
    MarvelLevel01LiveDrawBridge*b=ctx;
    if(!b||b->room!=p||!b->prepared||b->finished||!b->services.collect_other_actor_draw||!b->services.verify_other_actor_draw||
       !marvel_level01_finish_original_draw(&b->owner))return false;
    b->finished=true;return true;
}
bool marvel_level01_collect_live_other_actor(void*ctx,const GameRunProductLaunchView*launch,const Scene*scene,
    const void*object,void*output,size_t capacity,size_t*written)
{
    MarvelLevel01LiveDrawBridge*b=ctx;const SceneObject*a=object;
    if(!b||!b->finished||!launch||!scene||b->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||
       scene!=b->room->scene||!a||!a->active||a->kind==OBJ_BASICANIM||a->index<0||
       a->index>=scene->objectCount||scene->objects[a->index]!=a||!written||(!output&&capacity))return false;
    *written=0;
    return b->services.collect_other_actor_draw(b->services.ctx,b->room,a,output,capacity,written)&&
        *written<=capacity;
}
bool marvel_level01_verify_live_draw_actors(void*ctx,const GameRunProductLaunchView*launch,const Scene*scene,
    const void*stage,const void*array,size_t count)
{
    MarvelLevel01LiveDrawBridge*b=ctx;const StageActor*draw=array;
    if(!b||!b->finished||!launch||!scene||b->room->phase!=MARVEL_STAGE01_ROOM_PUBLISHED||
       scene!=b->room->scene||stage!=b->room->stage||(!array&&count))return false;
    for(size_t i=0;i<count;i++){
        const StageActor*d=draw+i;const SceneObject*a=d->marvelActualObject;
        if(!a||a->index<0||a->index>=scene->objectCount||scene->objects[a->index]!=a||!a->active)return false;
        if(a->kind!=OBJ_BASICANIM){
            if(!b->services.verify_other_actor_draw(b->services.ctx,b->room,a,d))return false;
            continue;
        }
        const BasicAnim*body=(const BasicAnim*)a;MarvelLevel01LiveBasicBinding*x=by_body(b,body);
        if(!x||!live_message_actor(x,scene,body,&body->anim)||d->set!=body->marvelBodyView||
           d->frame!=animatorFrame(&body->anim)||d->variant!=body->marvelVariant||d->layer!=body->marvelLayerName||
           d->x!=a->pos.x||d->y!=a->pos.y||d->z!=a->pos.z||d->flipX!=a->flipped||
           d->marvelOriginalFlat!=body->marvelFlatDraw||!d->marvelOriginalBasicColor||
           d->marvelDrawOffsetX!=body->marvelAnimationOffset.x||d->marvelDrawOffsetY!=body->marvelAnimationOffset.y||
           d->marvelDrawOffsetZ!=body->marvelAnimationOffset.z||
           d->marvelSourceOrdinalPlusOne!=a->marvelSourceOrdinalPlusOne||
           (body->data->hasShadow&&(!body->marvelShadowCurrent||!d->shadow||
               d->shadowBlobSet!=body->marvelBlobSet||d->shadowBlobFrame!=body->marvelBlobFrame)))
            return false;
        unsigned srcA=(unsigned)(fminf(fmaxf(body->alpha,0),1)*255.f+.5f);
        float factor=(float)srcA/255.f;
        uint32_t composed=C2D_Color32((uint8_t)(body->marvelAnimRGBA[0]*factor),
            (uint8_t)(body->marvelAnimRGBA[1]*factor),(uint8_t)(body->marvelAnimRGBA[2]*factor),(uint8_t)(srcA*factor));
        if(d->marvelComposedColor!=composed||d->hidden!=(srcA==0)||
           body->anim.anim<0||!animRequiredVariantClipReady(body->marvelBodyView,
                 (unsigned)body->anim.anim,body->marvelVariant))return false;
        if(body->data->hasShadow){
            float air=fmaxf(a->pos.z-fmaxf(body->marvelShadowFloor,0),0);
            float scale=.75f+.25f*(1.f-fminf(air/80.f,1.f));
            if(d->floorHeight!=body->marvelShadowFloor||
               d->shadowDX!=body->marvelShadowPosition.x-a->pos.x||
               d->shadowDY!=body->marvelShadowPosition.y-a->pos.y||
               d->shadowBlobScale!=scale||d->shadowReticle)return false;
        }
        for(size_t k=0;k<i;k++)if(draw[k].marvelActualObject==a)return false;
    }
    for(size_t i=0;i<b->basics->count;i++){
        const BasicAnim*a=b->bindings[i].body;
        if(!a||!b->bindings[i].source_init||!b->bindings[i].source_reset||!b->bindings[i].source_postreset||
           !b->source_registry||b->bindings[i].postreset_registry_generation!=b->source_registry->generation||
           !a->marvelVisualBound||a->marvelVisualFault||animatorMarvelMessageFault(&a->anim))return false;
        if(a->obj.active&&a->anim.visible&&(a->alpha>0||a->data->hasShadow)){
            bool drawn=false;for(size_t k=0;k<count;k++)if(draw[k].marvelActualObject==&a->obj)drawn=true;
            if(!drawn)return false;
        }
    }
    return true;
}
void marvel_level01_retire_live_draw_bridge(MarvelLevel01LiveDrawBridge*b)
{
    if(!b)return;
    if(b->shadow_metadata.blob)animDataFree(&b->shadow_metadata);
    b->finished=false;b->prepared=false;b->room=NULL;
}

static bool product_member(MarvelLevel01LiveBasicBinding*x,const MarvelStage01RoomOwner*p,const BasicAnim*body)
{
    MarvelLevel01LiveDrawBridge*b=x?x->bridge:NULL;
    const MarvelStage01SourceRegistryRow*r=NULL;MarvelCommonContext c;
    return b&&p==b->room&&p->phase>=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&p->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&!p->failed&&b->finished&&
       x->shell_constructed&&body==x->body&&b->source_registry&&b->source_registry->room==p&&
       !b->source_registry->class_proof&&b->source_common&&b->source_common->room==p&&!b->source_common->class_local_scene&&
       !b->source_common->class_only&&marvel_stage01_product_common_read_context(b->source_common,&c)&&
       c.active_scene==p->scene&&c.room_generation==p->room_generation&&
       marvel_stage01_source_registry_find_body(b->source_registry,&body->obj,&r)&&r&&!r->texture&&!r->external&&!r->pooled&&!r->pending&&
       r->native_row==x->exact_native_row&&r->source==b->placed->catalog->objects+x->source->source_ordinal&&
       r->member_id==p->storage.receipts[x->emitted].actor_id&&live_message_actor(x,p->scene,body,&body->anim)&&
       verify_body(b,body,x->source,x->body_view.native_view)&&body->marvelVisualBound&&!body->marvelVisualFault&&
       !animatorMarvelMessageFault(&body->anim);
}
static bool product_current(MarvelLevel01LiveBasicBinding*x,MarvelStage01RoomOwner*p,const BasicAnim*body)
{return p&&p->phase>=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&p->phase<=MARVEL_STAGE01_ROOM_PUBLISHED&&gContextLoading&&product_member(x,p,body);}
static bool product_init_links(void*u,BasicAnim*b,Scene*s,bool changed)
{
    MarvelLevel01LiveBasicBinding*x=u;
    return x&&s==b->scene&&product_current(x,x->bridge->room,b)&&!b->obj.pooled&&!changed&&
       !memcmp(b->data->animationColor,b->data->triggeredColor,4);
}
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
static bool product_invalidate(void*u,Scene*s,BasicAnim*b)
{
    MarvelLevel01LiveBasicBinding*x=u;
    return x&&x->source_init&&x->source_reset_inflight&&s==b->scene&&product_current(x,x->bridge->room,b)&&
       b->obj.pos.x==b->obj.initialPos.x&&b->obj.pos.y==b->obj.initialPos.y&&b->obj.pos.z==b->obj.initialPos.z&&
       marvel_stage01_common_runtime_invalidate_game_object(&x->bridge->source_common->common,&b->obj);
}
#endif
bool marvel_level01_live_basic_visit(void*u,MarvelStage01RoomOwner*p,SceneObject*a,MarvelLevel01BasicSourceVisit v)
{
    MarvelLevel01LiveDrawBridge*b=u;BasicAnim*body=a&&a->kind==OBJ_BASICANIM?(BasicAnim*)a:NULL;
    MarvelLevel01LiveBasicBinding*x=b&&body?by_body(b,body):NULL;
    if(!product_current(x,p,body)||!b->services.owns_actual_basic_visit||
       !b->services.owns_actual_basic_visit(b->services.ctx,p,body,v))return false;
    switch(v){
    case MARVEL_BASIC_SOURCE_INIT:
        if(p->phase!=MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED||x->source_init||a->initialized||!basicAnimCompleteOriginalInit(body,p->scene,product_init_links,x))return false;
#ifdef TMNX_MARVEL_BASIC_SOURCE_INVALIDATION
        body->marvelSourceInvalidationOwner=x;body->marvelInvalidateOriginalGameObject=product_invalidate;
#else
        return false; /* production needs the original source logical invalidation route */
#endif
        x->source_init=true;x->source_has_focus=true;x->init_registry_generation=b->source_registry->generation;break;
    case MARVEL_BASIC_SOURCE_RESET:
        if(!x->source_init||x->source_reset_inflight||x->source_reset_visits!=x->source_postreset_visits||
           x->init_registry_generation>=b->source_registry->generation||
           x->reset_registry_generation>=b->source_registry->generation||!a->initialized||!a->vt||!a->vt->reset||
           !b->services.owns_actual_source_rng||!b->services.owns_actual_source_rng(b->services.ctx,p->scene))return false;
        x->source_reset_inflight=true;
        a->vt->reset(a,p->scene);
        x->source_reset_inflight=false;
        if(!b->services.owns_actual_source_rng(b->services.ctx,p->scene)||body->anim.anim!=x->source->clip||
           a->active!=a->startActive||body->anim.visible!=(a->startActive&&body->data->startVisible)||
           a->pos.x!=a->initialPos.x||a->pos.y!=a->initialPos.y||a->pos.z!=a->initialPos.z)return false;
        x->source_reset=true;x->source_has_focus=true;x->source_postreset=x->source_visibility=false;
        x->reset_registry_generation=b->source_registry->generation;x->source_reset_visits++;break;
    case MARVEL_BASIC_SOURCE_POSTRESET:
        if(!x->source_reset||x->source_postreset||x->source_postreset_visits+1!=x->source_reset_visits||x->reset_registry_generation!=b->source_registry->generation)return false;
        /* Concrete source Basic/BasicShadow inherit literal empty PostReset. */
        x->source_postreset=true;x->postreset_registry_generation=b->source_registry->generation;x->source_postreset_visits++;break;
    case MARVEL_BASIC_SOURCE_VISIBILITY:
        if(!x->source_postreset||x->source_visibility||x->postreset_registry_generation!=b->source_registry->generation||!b->services.read_actual_visible_rect)return false;
        if(a->active){bool visible=false;Rect z;
            if(!marvel_original_visibility_frame_rect(&body->anim,(Vec3){a->pos.x+body->marvelAnimationOffset.x,
                a->pos.y+body->marvelAnimationOffset.y,a->pos.z+body->marvelAnimationOffset.z},
                a->flipped,false,body->scale,0,&z)||!b->services.read_actual_visible_rect(b->services.ctx,p->scene,z,&visible))return false;
            a->visibleOnScreen=visible;a->animAudible=visible;
        }
        x->source_visibility=true;x->visibility_registry_generation=b->source_registry->generation;x->source_visibility_visits++;break;
    default:return false;
    }
    return product_current(x,p,body);
}
bool marvel_level01_live_basic_verify_visit(void*u,const MarvelStage01RoomOwner*p,const SceneObject*a,MarvelLevel01BasicSourceVisit v)
{
    MarvelLevel01LiveDrawBridge*b=u;const BasicAnim*body=a&&a->kind==OBJ_BASICANIM?(const BasicAnim*)a:NULL;
    MarvelLevel01LiveBasicBinding*x=b&&body?by_body(b,body):NULL;
    if(!product_current(x,(MarvelStage01RoomOwner*)p,body))return false;
    switch(v){
    case MARVEL_BASIC_SOURCE_INIT:return x->source_init&&a->initialized;
    case MARVEL_BASIC_SOURCE_RESET:return x->source_reset&&x->reset_registry_generation==b->source_registry->generation;
    case MARVEL_BASIC_SOURCE_POSTRESET:return x->source_postreset&&x->postreset_registry_generation==b->source_registry->generation;
    case MARVEL_BASIC_SOURCE_VISIBILITY:return x->source_visibility&&x->visibility_registry_generation==b->source_registry->generation;
    default:return false;
    }
}

bool marvel_level01_live_basic_focus(void*u,MarvelStage01RoomOwner*p,SceneObject*a,MarvelLevel01SourceFocusVisit v)
{
    MarvelLevel01LiveDrawBridge*b=u;BasicAnim*body=a&&a->kind==OBJ_BASICANIM?(BasicAnim*)a:NULL;
    MarvelLevel01LiveBasicBinding*x=b&&body?by_body(b,body):NULL;
    if(!product_member(x,p,body)||!x->source_postreset||x->postreset_registry_generation!=b->source_registry->generation||!b->services.owns_actual_basic_focus||
       !b->services.owns_actual_basic_focus(b->services.ctx,p,body,v))return false;
    /* Original Basic concrete classes inherit ParisObject.LoseFocus,
     * GameObject2d.RegainFocus, ParisObject.PostRegainFocus literal ret. */
    switch(v){
    case MARVEL_SOURCE_FOCUS_LOSE:x->source_has_focus=false;x->source_lose_focus++;break;
    case MARVEL_SOURCE_FOCUS_REGAIN:x->source_has_focus=true;x->source_just_regained_focus=true;x->source_regain_focus++;break;
    case MARVEL_SOURCE_FOCUS_POST_REGAIN:if(!x->source_has_focus||!x->source_just_regained_focus||x->source_post_regain_focus>=x->source_regain_focus)return false;x->source_post_regain_focus++;break;
    default:return false;
    }
    return product_member(x,p,body);
}
bool marvel_level01_live_basic_verify_focus(void*u,const MarvelStage01RoomOwner*p,const SceneObject*a,MarvelLevel01SourceFocusVisit v)
{
    MarvelLevel01LiveDrawBridge*b=u;const BasicAnim*body=a&&a->kind==OBJ_BASICANIM?(const BasicAnim*)a:NULL;
    MarvelLevel01LiveBasicBinding*x=b&&body?by_body(b,body):NULL;
    if(!product_member(x,p,body)||!x->source_postreset||x->postreset_registry_generation!=b->source_registry->generation)return false;
    switch(v){
    case MARVEL_SOURCE_FOCUS_LOSE:return !x->source_has_focus&&x->source_lose_focus;
    case MARVEL_SOURCE_FOCUS_REGAIN:return x->source_has_focus&&x->source_just_regained_focus&&x->source_regain_focus;
    case MARVEL_SOURCE_FOCUS_POST_REGAIN:return x->source_has_focus&&x->source_just_regained_focus&&x->source_post_regain_focus==x->source_regain_focus;
    default:return false;
    }
}
