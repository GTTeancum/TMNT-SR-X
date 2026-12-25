#include "marvel_stage01_product_hero_clip_owner.h"
#include <string.h>

static bool ownership(const MarvelStage01ProductHeroClipOwner*o)
{
    const MarvelProductHeroPreloadSession*s=o?o->preload:NULL;
    const MarvelStage01RoomOwner*r=o?o->room:NULL;
    const MarvelStage01SourceRegistry*x=o?o->registry:NULL;
    return o&&o->prepared&&!o->failed&&o->source&&o->source->owns_actual_source_pass&&
        s&&s->catalog_only&&s->finished&&!s->failed&&s->receipt.completed&&
        s->receipt.body_count==60&&s->receipt.template_count==15&&s->player_manager_attached&&
        s->data&&s->data->players_ready&&!s->data->players.class_empty_only&&!s->data->players.failed&&
        s->runtime.roster.players==&s->data->players&&s->assets.players==&s->data->players&&
        s->common&&s->assets.source_metadata&&s->assets.animations==s->common->common.animations&&
        s->runtime.product==s->common&&s->common->prepared&&!s->common->failed&&
        !s->common->class_only&&!s->common->class_local_scene&&!s->common->pre_context&&s->common->room==r&&
        r&&!r->failed&&r->selection_observed&&r->selection.original_story_handoff&&
        r->phase==MARVEL_STAGE01_ROOM_PUBLISHED&&r->scene&&r->scene->started&&r->scene_id&&r->room_generation&&
        x&&x->prepared&&!x->failed&&!x->class_proof&&x->room==r&&s->runtime.registry==x&&
        s->runtime.room_hooks&&s->runtime.prepared&&!s->runtime.failed&&
        s->bodies.allocations&&!s->bodies.failed&&SDL_ThreadID()==o->thread;
}

static bool same_room(const MarvelStage01ProductHeroClipOwner*o)
{
    MarvelCommonContext c={0};
    return ownership(o)&&marvel_stage01_product_common_read_context(o->preload->common,&c)&&
        !c.editor&&!c.network_connected&&c.active_scene==o->room->scene&&
        c.room_generation==o->room->room_generation&&
        marvel_stage01_source_registry_active_scene(o->registry,o->room->scene);
}

typedef struct Subject {
    const MarvelStage01BodyOwnerSlot*slot;
    MarvelStage01DetachedBody*body;
    const Animator*anim;
    const MarvelStage01BodyNativeResourceView*resource;
    MarvelStage01ProductHeroClipReceipt record;
} Subject;

/* Authenticate the particular physical source incarnation and its fixed
 * HeroInfo, including the original Scene.Players binding. Do not require
 * current hero index here: an original active swap draw may legitimately
 * use another fixed slot. The actual layer/pass decides visibility. */
static bool subject(const MarvelStage01ProductHeroClipOwner*o,MarvelStage01DetachedBody*b,
    uint64_t visit,MarvelStage01ProductHeroClipPass pass,Subject*out)
{
    if(!out||!visit||!same_room(o)||!b||b->phase!=MARVEL_NATIVE_BODY_READY||!b->player_info||
       !b->fixed_hero||!b->character_info||!b->plan||!b->plan->lease||!b->plan->lease->input||
       b->owner!=&o->preload->bodies)return false;
    MarvelProductHeroPreloadSession*s=o->preload;
    SceneObject*obj=&b->player.c.obj;
    Scene*scene=o->room->scene;
    const MarvelStage01SourceRegistryRow*rr=NULL;MarvelStage01DetachedBody*actual=NULL;
    MarvelSceneBinding binding={0};uint64_t incarnation=0;
    if(obj->kind!=OBJ_PLAYER||!obj->initialized||!obj->active||obj->disposed||!obj->pooled||
       obj->index<0||obj->index>=scene->objectCount||scene->objects[obj->index]!=obj||
       b->player.c.scene!=scene||!b->player.marvelPlacementIdentity||
       !marvel_stage01_native_materialized_body(&s->bodies,&b->player,&actual)||actual!=b||
       !marvel_stage01_native_body_resource_scope_live(b)||
       !marvel_stage01_source_registry_find_body(o->registry,obj,&rr)||!rr||!rr->external||rr->pending||rr->pooled||
       rr->external_owner!=&s->runtime||rr->member_id!=b->player.marvelPlacementIdentity||
       !sceneNativeMembershipRead(scene->nativeMembership,scene,obj,&incarnation)||!incarnation||
       !marvel_scene_actor_binding(&o->room->participants,rr->member_id,&binding)||
       binding.participant!=b->player_info||binding.hero_index!=b->player.marvelPlayerIndex)return false;
    MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(&s->runtime,b);
    MarvelSourcePlayerManager*m=&s->data->players;
    const MarvelSourcePlayer*p=marvel_source_player(m,b->player_info);
    if(!e||!e->registered||e->pending||e->failed||e->body!=b||e->member!=rr->member_id||
       e->allocation!=b->allocation_generation||!p||!p->local||!p->live||!p->started||
       binding.hero_index>=p->hero_limit||binding.hero_index>=MARVEL_SOURCE_HERO_LIMIT||
       p->heroes[binding.hero_index].id!=b->fixed_hero||p->heroes[binding.hero_index].owner!=p->id||
       p->heroes[binding.hero_index].character_index<0||p->heroes[binding.hero_index].palette_index<0||
       marvel_source_player_character(m,p,binding.hero_index)!=b->source_character_info||
       !b->source_character_info||b->source_character_info->character_info!=b->character_info)return false;
    const MarvelStage01BodyInput*in=b->plan->lease->input;
    const MarvelStage01BodyOwnerSlot*slot=marvel_stage01_body_owner_find(&s->assets,b->character_info,in->source.template_id);
    if(!slot||slot->character!=b->source_character_info||&slot->input!=in||&slot->lease!=b->plan->lease||
       b->plan->assets!=&slot->registry||!slot->source_ready||
       !marvel_stage01_body_owner_owns(&s->assets,slot))return false;
    const MarvelStage01BodySelectedView*draw=&b->selected_draw;
    if(draw->selected.participant!=p->id||draw->selected.hero_info!=b->fixed_hero||
       draw->selected.character_info!=b->character_info||draw->selected.template_id!=in->source.template_id||
       draw->selected.original_character_index!=p->heroes[binding.hero_index].character_index||
       draw->selected.original_palette_index!=p->heroes[binding.hero_index].palette_index||
       !draw->native_view||draw->expected_native_variant<0||draw->expected_native_palette_row<0)return false;
    MarvelStage01CommonRuntimeActor*common=marvel_stage01_common_runtime_actor(&s->common->common,&b->player.c);
    if(!common||common->hero!=b||common->character!=&b->player.c||common->common!=&b->common||
       common->allocation_generation!=b->allocation_generation||common->failed||
       !marvel_stage01_native_animated_is_live(&b->common.animated))return false;
    const Animator*anim=NULL;
    const MarvelStage01BodyNativeResourceView*resource=NULL;
    MarvelStage01BodyResourceRole role=MARVEL_BODY_RES_PRIMARY_DATA;
    unsigned variant=0;
    int32_t palette=-1,source_palette=-1;
    switch(pass){
    case MARVEL_PRODUCT_HERO_CLIP_PRIMARY:
    case MARVEL_PRODUCT_HERO_CLIP_PRIMARY_FLASH:
        anim=&b->player.c.anim;resource=&b->primary_view;
        variant=(unsigned)draw->expected_native_variant;palette=draw->expected_native_palette_row;
        source_palette=draw->selected.original_palette_index;
        if(anim->set!=draw->native_view)return false;
        break;
    case MARVEL_PRODUCT_HERO_CLIP_OVERLAY_FLASH:
        if(!b->has_overlay)return false;
        anim=&b->player.c.overlay;resource=&b->primary_view;
        variant=(unsigned)draw->expected_native_variant;palette=draw->expected_native_palette_row;
        source_palette=draw->selected.original_palette_index;
        if(anim->set!=draw->native_view)return false;
        break;
    case MARVEL_PRODUCT_HERO_CLIP_SWAP_IN:
        anim=&b->swap_in;resource=&b->swap_view;role=MARVEL_BODY_RES_SWAP_DATA;
        if(anim->set!=resource->native_anim)return false;
        break;
    case MARVEL_PRODUCT_HERO_CLIP_WEB_TIP:
        /* Original WebUsingPlayer.Render #9980 renders the actual
           _webPullTipAnimator if Visible, after base Player.Render. */
        if(!in->is_web_using||!b->has_web)return false;
        anim=&b->web_tip;resource=&b->web_view;role=MARVEL_BODY_RES_WEB_ROPE_DATA;
        if(anim->set!=resource->native_anim)return false;
        break;
    case MARVEL_PRODUCT_HERO_CLIP_SHADOW_BLOB:
        if(!b->has_shadow||!common->shadow.initialized||!common->shadow.has_blob||
           !common->shadow.visible||common->shadow.type!=2||!common->shadow.asset)return false;
        anim=&common->shadow.blob;resource=&b->shadow_view;role=MARVEL_BODY_RES_SHADOW_DATA;
        if(anim->set!=resource->native_anim||anim->set!=&common->shadow.asset->base)return false;
        break;
    default:return false;
    }
    if(!anim||!resource||resource->typed_input!=in||
       resource->template_id!=in->source.template_id||resource->dependency.role!=role||
       !resource->dependency.requested_key.data||!resource->dependency.requested_key.size||
       !resource->native_anim||!anim->visible||!anim->set||!anim->set->hdr||
       anim->anim<0||(unsigned)anim->anim>=anim->set->hdr->animCount||
       anim->frame<0||(unsigned)anim->frame>=anim->set->anims[anim->anim].frameCount||
       variant>=anim->set->hdr->variantCount||
       /* These independent original retained source animators have no
          selected body palette. Only a physically single texture variant
          can certify their native draw here; never guess from label. */
       (role!=MARVEL_BODY_RES_PRIMARY_DATA&&anim->set->hdr->variantCount!=1)||
       animatorMarvelMessageFault(anim))return false;
    unsigned frame=animatorFrame(anim);
    if(frame>=anim->set->hdr->frameCount||
       !o->source->owns_actual_source_pass(o->source->ctx,o->room,visit,b,pass,anim))return false;
    *out=(Subject){.slot=slot,.body=b,.anim=anim,.resource=resource,
       .record={.render_visit=visit,.room_generation=o->room->room_generation,.registry_generation=o->registry->generation,
       .member=rr->member_id,.allocation=b->allocation_generation,.incarnation=incarnation,
       .template_id=in->source.template_id,.actual=anim->set,.pass=pass,.role=role,
       .variant=variant,.clip=(unsigned)anim->anim,.frame=frame,.source_palette_index=source_palette,.native_palette_row=palette}};
    return true;
}

static bool same_subject(const MarvelStage01ProductHeroClipOwner*o,const Subject*q)
{
    const MarvelStage01ProductHeroClipReceipt*a=&o->scope,*b=&q->record;
    return o->subject==q->body&&o->slot==q->slot&&o->animator==q->anim&&
       a->render_visit==b->render_visit&&a->room_generation==b->room_generation&&
       a->registry_generation==b->registry_generation&&a->member==b->member&&a->allocation==b->allocation&&
       a->incarnation==b->incarnation&&a->template_id==b->template_id&&a->actual==b->actual&&
       a->pass==b->pass&&a->role==b->role&&a->variant==b->variant&&a->clip==b->clip&&a->frame==b->frame&&
       a->source_palette_index==b->source_palette_index&&a->native_palette_row==b->native_palette_row;
}

bool marvel_stage01_product_hero_clip_owner_prepare(MarvelStage01ProductHeroClipOwner*o,
    MarvelProductHeroPreloadSession*s,MarvelStage01RoomOwner*r,MarvelStage01SourceRegistry*x,
    const MarvelStage01ProductHeroClipSourceOps*source)
{
    if(!o||o->prepared||o->inflight||!s||!s->common||!r||!x||!source||!source->owns_actual_source_pass)return false;
    *o=(MarvelStage01ProductHeroClipOwner){.preload=s,.room=r,.registry=x,.source=source,.thread=SDL_ThreadID(),.prepared=true};
    if(!same_room(o)){memset(o,0,sizeof *o);return false;}
    return true;
}

bool marvel_stage01_product_hero_clip_owns_reached_draw(void*u,const MarvelStage01BodyInput*d,
    const AnimSet*a,unsigned variant,unsigned clip)
{
    MarvelStage01ProductHeroClipOwner*o=u;Subject q={0};
    /* Actual body/resource proof during this exact synchronous Asset
       callback; no persistent cache, generic clip allowlist or cross-actor
       palette authority. */
    return o&&o->inflight&&o->subject&&o->slot&&d==&o->slot->input&&a==o->scope.actual&&
       clip==o->scope.clip&&variant==o->scope.variant&&
       subject(o,(MarvelStage01DetachedBody*)o->subject,o->scope.render_visit,o->scope.pass,&q)&&
       same_subject(o,&q);
}

bool marvel_stage01_product_hero_clip_prepare(MarvelStage01ProductHeroClipOwner*o,
    uint64_t visit,MarvelStage01DetachedBody*b,MarvelStage01ProductHeroClipPass pass,
    MarvelStage01ProductHeroClipReceipt*out)
{
    Subject q={0},again={0};
    if(!o||!out||o->inflight||!subject(o,b,visit,pass,&q))return false;
    o->subject=b;o->slot=q.slot;o->animator=q.anim;o->scope=q.record;o->inflight=true;
    /* BodyOwner proves the actual retained source/native object and
       loads only the current reached clip sheets. Its callback enters
       the exact authority above. */
    bool ok=marvel_stage01_body_owner_prepare_native_clip(&o->preload->assets,q.slot,q.record.role,
       q.resource->dependency.requested_key,q.record.actual,q.record.variant,q.record.clip)&&
       animRequiredVariantClipReady((AnimSet*)q.record.actual,q.record.clip,q.record.variant)&&
       subject(o,b,visit,pass,&again)&&same_subject(o,&again);
    o->inflight=false;o->subject=NULL;o->slot=NULL;o->animator=NULL;memset(&o->scope,0,sizeof o->scope);
    if(!ok)return false;
    *out=q.record;return true;
}
