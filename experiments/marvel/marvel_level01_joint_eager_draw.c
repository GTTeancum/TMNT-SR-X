#include "marvel_level01_joint_eager_draw.h"
#include "marvel_stage01_class_enemy_render.h"
#include "marvel_stage01_eager_batch_adapter.h"
#include <math.h>
#include <string.h>

static bool finite3(Vec3 v){return isfinite(v.x)&&isfinite(v.y)&&isfinite(v.z);}
static bool same3(Vec3 a,Vec3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static int exact_priority(const Stage*s,MarvelCookedBytes key,const char**native)
{
    if(!s||!s->hdr||!s->priorities||!native||!key.data||!key.size)return -1;
    int selected=-1;
    for(unsigned i=0;i<s->hdr->priorityCount;i++){
        const char*n=marvel_draw_native_string(s,s->priorities[i].name);if(!n)return -1;
        if(marvel_cooked_string_equals(key,n)){if(selected>=0)return -1;selected=(int)i;*native=n;}
    }return selected;
}
static void mark(volatile uint32_t*progress,uint32_t v){if(progress)*progress=v;}
#ifdef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
bool marvel_level01_class_all_character_draw_row(const MarvelStage01ClassLocalScope*scope,const MarvelStage01EagerSession*eager,
    const MarvelStage01BossEagerRuntime*boss,const MarvelStage01BreakableEagerRuntime*breakable,const MarvelLevel01FullVisibilityRecord*source_visibility,
    const SceneObject*obj,StageActor*out,size_t cap,size_t*written,volatile uint32_t*progress)
#else
bool marvel_level01_class_character_draw_row(const MarvelStage01ClassLocalScope*scope,const MarvelStage01EagerSession*eager,
    const MarvelStage01BossEagerRuntime*boss,const SceneObject*obj,StageActor*out,size_t cap,size_t*written,volatile uint32_t*progress)
#endif
{
    const MarvelStage01SourceRegistryRow*reg=NULL;mark(progress,1);
    if(!scope||!scope->proof||!eager||!eager->prepared||eager->failed||eager->common!=scope->common||eager->registry!=&scope->registry||
       !obj||!out||!cap||!written||!marvel_stage01_source_registry_class_ready(&scope->registry)||
       !marvel_stage01_product_common_class_scene_live(scope->common)||
       !marvel_stage01_source_registry_find_body(&scope->registry,obj,&reg)||!reg||!reg->source||
       reg->external||reg->pooled||reg->pending||!reg->native_row||!reg->member_id||
       !obj->initialized||!obj->active||obj->disposed)return false;
    *written=0;mark(progress,2);const MarvelStage01ClassAdmissionProof*p=scope->proof;
#ifndef MARVEL_JOINT_BOSS_DRAW_BUILD
    (void)boss;
#endif
    mark(progress,3);
#ifdef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
    bool source_current_camera=source_visibility!=NULL;
    if((obj->kind!=OBJ_ENEMY&&obj->kind!=OBJ_BREAKABLE)||
       (source_current_camera&&(!source_visibility->completed||source_visibility->actual_scene!=p->room.scene||source_visibility->actual_proof!=p||source_visibility->actual_camera_runtime!=scope->camera_runtime||source_visibility->registry_generation!=scope->registry.generation||source_visibility->authored_physical!=412||source_visibility->authored_textures!=5||source_visibility->visited!=417+source_visibility->dynamic||!scope->camera_runtime||!scope->owns_camera_runtime||!scope->owns_camera_runtime(scope->camera_runtime,scope)))||
       !(source_current_camera?marvel_stage01_eager_batch_verify_init((void*)eager,p,obj):
          marvel_stage01_eager_batch_verify_reset((void*)eager,p,obj)))return false;
#else
    if(obj->kind!=OBJ_ENEMY||(reg->source->type!=MARVEL_COOKED_STAGE_ENEMY&&reg->source->type!=MARVEL_COOKED_STAGE_BEETLE)||
       !marvel_stage01_eager_batch_verify_reset((void*)eager,p,obj))return false;
#endif
    size_t emitted=SIZE_MAX;
    for(size_t i=0;i<412;i++)if(eager->included[i]&&eager->factory.slots[i].actor==obj){
        if(emitted!=SIZE_MAX)return false;emitted=i;}
    if(emitted==SIZE_MAX)return false;mark(progress,4);
    const MarvelStage01ActorJoin*j=p->joins+emitted;
    const MarvelStage01LiveFactorySlot*slot=eager->factory.slots+emitted;
    if(slot->cls!=MARVEL_FACTORY_CHARACTER||slot->index>=eager->factory.character_count||
       !slot->source_init||reg->source!=p->plan.catalog->objects+j->source_ordinal||
       reg->native_row!=p->receipts[emitted].admitted_row||reg->member_id!=p->receipts[emitted].actor_id||
       obj->marvelSourceOrdinalPlusOne!=j->source_ordinal+1||obj->pooled)return false;
    const MarvelStage01LiveCharacter*b=eager->factory.characters+slot->index;
    Character*c=(Character*)&b->native.common;
    MarvelStage01CommonRuntime*r=&scope->common->common;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(r,c);
    const MarvelStage01NativeAnimatedBase*a=&b->base.animated;const Animator*n=&c->anim;
    mark(progress,5);if(&c->obj!=obj||!b->reset_done||
#ifdef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
       b->post_reset_done!=source_current_camera||
#else
       b->post_reset_done||
#endif
       b->failed||b->scene!=p->room.scene||
       !marvel_stage01_live_character_matches(b,obj)||!e||e->eager!=b||e->character!=c||e->common!=&b->base||
       !e->primary||!marvel_retained_anim_owns(r->animations,e->primary))return false;
    mark(progress,6);if(!marvel_stage01_native_animated_is_live(a)||a->object!=obj||a->animator!=n||a->orientation!=0||
       !n->set||!n->set->hdr||n->anim<0||(unsigned)n->anim>=n->set->hdr->animCount||n->frame<0||
       (unsigned)n->frame>=n->set->anims[n->anim].frameCount||animatorMarvelMessageFault(n)||!finite3(obj->pos)||
       !finite3(a->animation_offset)||!finite3(a->animator_position)||
       !same3(a->animator_position,(Vec3){obj->pos.x+a->animation_offset.x,obj->pos.y+a->animation_offset.y,obj->pos.z+a->animation_offset.z})||
       !isfinite(c->scale)||c->scale<=0||c->animRotation!=0)return false;
    mark(progress,7);int variant=0;
    if(e->palette.live){
        if(n->set!=&e->palette.native_view||!marvel_retained_anim_owns_view(r->animations,&e->palette))return false;
        variant=e->palette.variant;
    }else if(n->set!=&e->primary->base)return false;
    if(variant<0||(unsigned)variant>=n->set->hdr->variantCount)return false;
    MarvelLevel01ClassHeroRenderState state={0};MarvelCookedBytes priority={0};bool overridden=false;
    const Stage*stage=p->stage;
    mark(progress,8);
#ifdef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
    const bool is_breakable=reg->source->type==MARVEL_COOKED_STAGE_BREAKABLE||
        reg->source->type==MARVEL_COOKED_STAGE_CUBE_BREAKABLE;
    const bool is_boss=reg->source->type==MARVEL_COOKED_STAGE_BEETLE;
    if(!marvel_stage01_class_character_render_state_owned((void*)scope,
        is_breakable?NULL:&eager->enemies,is_boss?boss:NULL,is_breakable?breakable:NULL,
        source_current_camera,b,e,stage,&state)||
#else
    if(!(reg->source->type==MARVEL_COOKED_STAGE_BEETLE?
#ifdef MARVEL_JOINT_BOSS_DRAW_BUILD
         (boss&&marvel_stage01_class_boss_render_state_owned((void*)scope,boss,b,e,stage,&state)):
#else
         false:
#endif
         marvel_stage01_class_enemy_render_state_owned((void*)scope,&eager->enemies,b,e,stage,&state))||
#endif
       !marvel_stage01_common_runtime_read_render_priority(r,c,&priority,&overridden)||
       (priority.size&&!eq(priority,state.effective_priority))||(state.animator_visible_rendered&&!n->visible))return false;
    mark(progress,9);const char*layer=NULL;int i=exact_priority(stage,state.effective_priority,&layer);
    /* Original source BackgroundVFX is a genuine normal upright
     * Character priority (Garbage240 and CosmicCube357). Orientation
     * alone chooses the normal vs flat renderer; source background
     * priority only suppresses Y-depth variation. Native stage source
     * priority key already preserves exact background layer/tie order. */
    if(i<0)return false;
    mark(progress,10);if(!state.layer_eligible)return true;
    if(!state.other_passes_empty||c->hasEquip
#ifndef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
       ||c->overlay.visible
#endif
       )return false;
    bool primary=a->master_visibility&&!a->invisible_from_blinking&&state.animator_visible_rendered;
    bool shadow=state.shadow_draw;
    if(!primary&&!shadow)return true;
    mark(progress,11);uint32_t frame=animatorFrame(n);
    if(frame>=n->set->hdr->frameCount||!animLoadRequiredVariantClip((AnimSet*)n->set,(unsigned)n->anim,(unsigned)variant)||
       !animRequiredVariantClipReady((AnimSet*)n->set,(unsigned)n->anim,(unsigned)variant))return false;
    *out=(StageActor){.set=n->set,.frame=frame,.x=obj->pos.x,.y=obj->pos.y,.z=obj->pos.z,.flipX=obj->flipped,
       .layer=layer,.variant=(uint8_t)variant,.scale=c->scale,.hidden=!primary,.marvelOriginalBasicColor=true,
       .marvelHasOriginalSortY=true,.marvelOriginalSortY=a->animator_position.y,
       .marvelDrawOffsetX=a->animation_offset.x,.marvelDrawOffsetY=a->animation_offset.y,.marvelDrawOffsetZ=a->animation_offset.z,
       .marvelActualObject=obj,.marvelSourceOrdinalPlusOne=(uint32_t)j->source_ordinal+1,.marvelSourceDrawSuborder=1};
    float alpha=(float)a->current_rgba[3]/255.f;
    out->marvelComposedColor=C2D_Color32((uint8_t)(a->current_rgba[0]*alpha),(uint8_t)(a->current_rgba[1]*alpha),
       (uint8_t)(a->current_rgba[2]*alpha),(uint8_t)(a->current_rgba[3]*alpha));
    if(shadow){mark(progress,12);
        /* Scope is before source PostReset/Tick. The original
         * ShadowRenderer's _shadowPosition remains its actual CLR
         * constructor zero until original UpdateShadowPosition/PostTick;
         * this is a separate verified source initial-pose receipt. Never
         * invent a floor or pretend PostTick occurred. */
        const MarvelCommonRuntimeShadow*h=&e->shadow;const Animator*blob=&h->blob;
        if(state.shadow_posttick==state.shadow_ctor_pose||!h->initialized||!h->visible||!h->has_blob||h->type!=2||h->force_from_pit||
           !h->asset||!marvel_retained_anim_owns(r->animations,h->asset)||blob->set!=&h->asset->base||
           blob->anim<0||(unsigned)blob->anim>=blob->set->hdr->animCount||blob->frame<0||
           (unsigned)blob->frame>=blob->set->anims[blob->anim].frameCount||!isfinite(h->floor)||!isfinite(h->x)||!isfinite(h->y)||
           !animLoadRequiredVariantClip((AnimSet*)blob->set,(unsigned)blob->anim,0))return false;
        mark(progress,13);float floor=state.shadow_ctor_pose?b->base.shadow_floor:h->floor;
        const Vec3 object_position=state.shadow_ctor_pose?b->base.shadow_position:h->object_position;
        if(!isfinite(floor)||!finite3(object_position)||(state.shadow_ctor_pose&&(h->x!=0||h->y!=0)))return false;
        out->shadow=true;out->floorHeight=floor;out->shadowDX=h->x-obj->pos.x;
        /* Native drawShadow subtracts floor from y; source _shadowPosition
         * already includes the source projected floor. Compensate once. */
        out->shadowDY=h->y-obj->pos.y+fmaxf(floor,0);out->hasShadowZ=true;out->shadowZ=object_position.z;
        out->shadowBlobSet=blob->set;out->shadowBlobFrame=animatorFrame(blob);
        const float air=fmaxf(object_position.z-fmaxf(floor,0),0);out->shadowBlobScale=.75f+.25f*(1.f-fminf(air/80.f,1.f));
    }
    mark(progress,14);*written=1;return true;
}
#ifdef MARVEL_JOINT_FULL_CHARACTER_DRAW_BUILD
bool marvel_level01_class_character_draw_row(const MarvelStage01ClassLocalScope*scope,const MarvelStage01EagerSession*eager,
    const MarvelStage01BossEagerRuntime*boss,const SceneObject*obj,StageActor*out,size_t cap,size_t*written,volatile uint32_t*progress)
{
    /* Existing alternate route/pre-PostReset draw caller unchanged.
     * New full current source camera is a separate explicitly owned API. */
    return marvel_level01_class_all_character_draw_row(scope,eager,boss,NULL,NULL,obj,out,cap,written,progress);
}
#endif
static bool collect(void*u,const MarvelStage01ClassLocalScope*scope,const SceneObject*obj,
    StageActor*out,size_t cap,size_t*written)
{
    MarvelStage01JointEagerScope*o=u;
    if(!o||!o->finished||o->failed||!scope||scope!=o->scope||!obj||!written)return false;
    if(obj->kind==OBJ_CAMBLOCK){
        const MarvelStage01SourceRegistryRow*reg=NULL;
        *written=0;mark(o->joint.extra_draw_progress,2);
        return marvel_stage01_source_registry_class_ready(&scope->registry)&&
          marvel_stage01_source_registry_find_body(&scope->registry,obj,&reg)&&reg&&reg->source&&
          reg->source->type==MARVEL_COOKED_STAGE_CAMERA_BLOCK&&marvel_stage01_class_camblocks_verify_reset(&o->blocks,scope->proof,obj);
    }
    return marvel_level01_class_character_draw_row(scope,&o->eager,NULL,obj,out,cap,written,o->joint.extra_draw_progress);
}
bool marvel_level01_joint_eager_draw_enable(MarvelStage01JointEagerScope*o)
{
    if(!o||!o->prepared||o->failed||o->scope||o->finished||o->joint.ctx!=o||
       o->joint.extra!=&o->extra||!o->joint.lifecycle_only||o->joint.attach_hero||o->joint.collect_actual_extra_draw)return false;
    o->joint.collect_actual_extra_draw=collect;o->joint.compare_actual_enemies=true;o->joint.lifecycle_only=false;return true;
}
