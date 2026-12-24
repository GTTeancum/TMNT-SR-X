#include "marvel_level01_class_hero_draw.h"
#include <math.h>
#include <string.h>
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool finite3(Vec3 v){return isfinite(v.x)&&isfinite(v.y)&&isfinite(v.z);}
static bool same3(Vec3 a,Vec3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
static int exact_priority(const Stage*s,MarvelCookedBytes key,const char**native)
{
    if(!s||!s->hdr||!s->priorities||!native||!key.data||!key.size)return -1;int selected=-1;
    for(unsigned i=0;i<s->hdr->priorityCount;i++){
        const char*n=marvel_draw_native_string(s,s->priorities[i].name);if(!n)return -1;
        if(marvel_cooked_string_equals(key,n)){if(selected>=0)return -1;selected=(int)i;*native=n;}
    }return selected;
}
bool marvel_level01_class_hero_draw_row(const MarvelStage01ClassHeroSpawn*x,const Stage*stage,const Scene*scene,const SceneObject*obj,
    const MarvelLevel01ClassHeroDrawOps*ops,StageActor*out,bool*drawn,MarvelLevel01ClassHeroDrawRecord*r)
{
    if(!x||!x->complete||x->failed||!x->body||!x->pool||!x->pool->runtime||!x->registry||!scene||!obj||!ops||
       !ops->read_actual_source_render_state||!out||!drawn||!r||!stage||!stage->hdr)return false;
    MarvelSourceHeroRuntime*source=x->pool->runtime;MarvelStage01ProductCommonOwner*product=source->product;
    MarvelStage01DetachedBody*b=x->body,*actual=NULL;Character*c=&b->player.c;const MarvelStage01SourceRegistryRow*rr=NULL;
    if(!product||source->registry!=x->registry||product->room!=x->registry->room||product->active!=scene||
       !marvel_stage01_product_common_class_scene_live(product)||product->room->scene!=scene||product->room->room_generation!=x->room_generation||
       scene->started||scene->playerCount||product->room->participants.count||!source->roster.players||source->roster.players->count||
       obj!=&c->obj||obj->kind!=OBJ_PLAYER||!obj->initialized||!obj->active||obj->disposed||c->scene!=scene||
       c->state!=MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO||c->bodyEnabled||b->player_info||b->fixed_hero||b->alternate_hero||b->character_info||
       b->phase!=MARVEL_NATIVE_BODY_READY||!marvel_stage01_native_materialized_body(source->bodies,&b->player,&actual)||actual!=b||
       !marvel_stage01_native_body_resource_scope_live(b)||!marvel_stage01_source_registry_find_body(x->registry,obj,&rr)||!rr||rr->pending||
       !rr->external||rr->external_owner!=source||!obj->pooled||rr->member_id!=x->member||!x->member||obj->marvelSourceOrdinalPlusOne||
       obj->index<0||obj->index>=scene->objectCount||scene->objects[obj->index]!=obj)return false;
    uint64_t incarnation;
    if(!sceneNativeMembershipRead(scene->nativeMembership,scene,obj,&incarnation)||incarnation!=x->incarnation)return false;
    MarvelStage01CommonRuntimeActor*e=marvel_stage01_common_runtime_actor(&product->common,c);
    const MarvelStage01NativeAnimatedBase*a=&b->common.animated;const Animator*n=&c->anim;
    if(!e||e->hero!=b||e->character!=c||e->common!=&b->common||!e->primary||
       e->allocation_generation!=b->allocation_generation||!marvel_retained_anim_owns(product->common.animations,e->primary)||
       !marvel_stage01_native_animated_is_live(a)||a->object!=obj||a->animator!=n||a->orientation!=0||
       !n->set||!n->set->hdr||n->anim<0||(unsigned)n->anim>=n->set->hdr->animCount||n->frame<0||
       (unsigned)n->frame>=n->set->anims[n->anim].frameCount||animatorMarvelMessageFault(n)||!finite3(obj->pos)||
       !finite3(a->animation_offset)||!finite3(a->animator_position)||!same3(a->animator_position,(Vec3){obj->pos.x+a->animation_offset.x,obj->pos.y+a->animation_offset.y,obj->pos.z+a->animation_offset.z})||
       c->scale!=1||c->animRotation!=0)return false;
    int variant=0,palette=0;
    if(e->palette.live){
        if(n->set!=&e->palette.native_view||!marvel_retained_anim_owns_view(product->common.animations,&e->palette))return false;
        variant=e->palette.variant;palette=e->palette.effective_source_palette;
    }else if(n->set!=&e->primary->base)return false;
    if(variant<0||(unsigned)variant>=n->set->hdr->variantCount)return false;
    MarvelLevel01ClassHeroRenderState state={0};MarvelCookedBytes base_priority={0};bool overridden=false;
    if(!ops->read_actual_source_render_state(ops->ctx,x,e,stage,&state)||
       !marvel_stage01_common_runtime_read_render_priority(&product->common,c,&base_priority,&overridden)||
       (base_priority.size&&!eq(base_priority,state.effective_priority))||(state.animator_visible_rendered&&!n->visible))return false;
    const char*layer=NULL;int priority=exact_priority(stage,state.effective_priority,&layer);
    if(priority<0||stage->priorities[priority].background)return false;
    uint32_t frame=animatorFrame(n);if(frame>=n->set->hdr->frameCount)return false;
    bool primary=state.layer_eligible&&state.cheat8_value<3&&a->master_visibility&&!a->invisible_from_blinking&&state.animator_visible_rendered;
    bool shadow=state.layer_eligible&&state.shadow_draw;
    *drawn=false;*r=(MarvelLevel01ClassHeroDrawRecord){.allocation=b->allocation_generation,.member=x->member,.palette_row=palette,.variant=variant,
        .source_priority=priority,.cheat8=state.cheat8_value,.frame=frame,.source_actor_position=obj->pos,.source_animator_position=a->animator_position,
        .actual_live_hero=true,.primary=primary,.shadow=shadow,.source_wait_player_info=true};
    if(!state.layer_eligible)return true;
    /* No unsupported source swap/overlay/flash/trail/equipment rendering may be dropped. */
    if(!state.other_passes_empty||c->hasEquip||c->overlay.visible||b->swap_in.visible)return false;
    if(!primary&&!shadow)return true;
    if(!animLoadRequiredVariantClip((AnimSet*)n->set,(unsigned)n->anim,(unsigned)variant)||
       !animRequiredVariantClipReady((AnimSet*)n->set,(unsigned)n->anim,(unsigned)variant))return false;
    *out=(StageActor){.set=n->set,.frame=frame,.x=obj->pos.x,.y=obj->pos.y,.z=obj->pos.z,.flipX=obj->flipped,
      .layer=layer,.variant=(uint8_t)variant,.scale=c->scale,.hidden=!primary,.marvelOriginalBasicColor=true,
      .marvelHasOriginalSortY=true,.marvelOriginalSortY=a->animator_position.y,
      .marvelDrawOffsetX=a->animation_offset.x,.marvelDrawOffsetY=a->animation_offset.y,.marvelDrawOffsetZ=a->animation_offset.z,
      .marvelActualObject=obj,.marvelSourceOrdinalPlusOne=0,.marvelSourceDrawSuborder=1};
    float alpha=(float)a->current_rgba[3]/255.f;
    out->marvelComposedColor=C2D_Color32((uint8_t)(a->current_rgba[0]*alpha),(uint8_t)(a->current_rgba[1]*alpha),
       (uint8_t)(a->current_rgba[2]*alpha),(uint8_t)(a->current_rgba[3]*alpha));
    if(shadow){
        const MarvelCommonRuntimeShadow*h=&e->shadow;const Animator*blob=&h->blob;
        if(!state.shadow_posttick||state.shadow_ctor_pose||!h->initialized||!h->visible||!h->has_blob||h->type!=2||h->force_from_pit||
           !h->asset||!marvel_retained_anim_owns(product->common.animations,h->asset)||blob->set!=&h->asset->base||
           blob->anim<0||(unsigned)blob->anim>=blob->set->hdr->animCount||blob->frame<0||
           (unsigned)blob->frame>=blob->set->anims[blob->anim].frameCount||!isfinite(h->floor)||!isfinite(h->x)||!isfinite(h->y)||
           !animLoadRequiredVariantClip((AnimSet*)blob->set,(unsigned)blob->anim,0))return false;
        out->shadow=true;out->floorHeight=h->floor;out->shadowDX=h->x-obj->pos.x;out->shadowDY=h->y-obj->pos.y+fmaxf(h->floor,0);out->hasShadowZ=true;out->shadowZ=h->object_position.z;
        out->shadowBlobSet=blob->set;out->shadowBlobFrame=animatorFrame(blob);
        const float air=fmaxf(obj->pos.z-fmaxf(h->floor,0),0);out->shadowBlobScale=.75f+.25f*(1.f-fminf(air/80.f,1.f));
    }
    *drawn=true;return true;
}
