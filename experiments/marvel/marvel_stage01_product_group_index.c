#include "marvel_stage01_product_group_index.h"
#include <string.h>
static bool fail(MarvelStage01ProductGroupIndex*o){if(o)o->failed=true;return false;}
static bool guid_eq(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,sizeof a.identity);}
static bool same_ref(const MarvelStage01ProductFocusRef*a,const MarvelStage01ProductFocusRef*b)
{
    return a->body==b->body&&a->source==b->source&&a->member==b->member&&a->incarnation==b->incarnation&&
       a->room_generation==b->room_generation&&a->source_ordinal==b->source_ordinal&&a->native_overlay==b->native_overlay&&
       a->overlay_allocation==b->overlay_allocation&&a->texture==b->texture&&a->overlay==b->overlay&&a->dynamic==b->dynamic;
}
bool marvel_stage01_product_group_index_prepare(MarvelStage01ProductGroupIndex*o,MarvelStage01ProductStageContextOwner*s,
    MarvelStage01ClassCamBlocks*b,MarvelStage01LogicalOverlayRegistry*l,MarvelStage01ProductFocusRef*rows,size_t capacity)
{
    if(!o||o->prepared||!s||!s->prepared||!s->session||!s->registry||!b||!l||!rows||
       rows==s->focus_rows||capacity<s->focus_capacity||capacity<419)return false;
    *o=(MarvelStage01ProductGroupIndex){.stage=s,.blocks=b,.overlays=l,.untagged=rows,.untagged_capacity=capacity,.prepared=true};
    return true;
}
static bool scope(const MarvelStage01ProductGroupIndex*o,const MarvelStage01RoomOwner*r,
    const MarvelStage01ProductFocusRef*rows,size_t count,unsigned visit)
{
    const MarvelStage01ProductStageContextOwner*s=o?o->stage:NULL;
    const MarvelStage01ClassCamBlocks*b=o?o->blocks:NULL;
    if(!o||!o->prepared||o->failed||!s||!s->prepared||s->failed||!s->entering||!r||r!=&s->session->room||r->failed||
       !r->scene||!r->selection.original_story_handoff||visit<1||visit>4||
       !s->session->common||s->session->common->active!=r->scene||s->session->common->active_scene_stores!=visit+1u||
       !b||!b->prepared||b->failed||b->proof||b->room!=r||b->common!=s->session->common||b->registry!=s->registry||
       b->header!=r->plan->admission->admitted||b->groups.groupCount!=185||
       !s->registry||s->registry->class_proof||s->registry->room!=r||!marvel_stage01_source_registry_ready(s->registry)||
       !o->overlays||o->overlays->registry!=s->registry||rows!=s->focus_rows||count!=s->focus_count||
       count<419||count>o->untagged_capacity)return false;
    if(visit%2u){
        const bool repeat=visit==3u;
        return r->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&r->repeated_reset_running==repeat&&
           r->original_scene_reset_visits==(repeat?1u:0u)&&s->scene_init_done==repeat&&s->repeat_in_progress==repeat&&
           s->session->phases.phase_count==MARVEL_ROOM_RESET_GROUP_INFO_AND_HUD&&
           s->session->phases.reset_registry_generation==s->registry->generation&&
           marvel_stage01_product_room_phase_owns_context((void*)&s->session->phases,r);
    }
    return s->scene_init_done&&s->switch_groups_in_progress&&s->source_adjust_cameras&&r->phase==MARVEL_STAGE01_ROOM_READY&&
       visit==(s->stage_switch_visits+1u)*2u&&r->original_scene_reset_visits==visit/2u&&
       s->registry->generation==s->switch_registry_generation;
}
static bool group_rows(const MarvelStage01ProductGroupIndex*o,const MarvelStage01RoomOwner*r,bool verify)
{
    const MarvelStage01TypedCatalog*c=r->plan->catalog;
    const MarvelStage01ClassCamBlocks*b=o->blocks;const LvlHeader*h=b->header;const uint8_t*raw=(const uint8_t*)h;
    if(!c||c->group_count!=185||c->member_count!=255||h->groupCount!=c->group_count||h->groupMemberCount!=c->member_count||
       b->groups.groups!=(const LvlGroup*)(raw+h->groupsOffset)||b->groups.members!=(const int32_t*)(raw+h->groupMembersOffset))return false;
    size_t at=0;
    for(size_t i=0;i<c->group_count;++i){
        const MarvelStage01TypedGroup*g=c->groups+i;const LvlGroup*v=b->groups.groups+i;
        /* Actual original Stage01 only has type1 Activation groups. A
           changed source type is not treated as if original had none. */
        if(g->type!=1||g->first_member!=at||g->member_count>c->member_count-at||
           v->firstMember<0||v->memberCount<0||(size_t)v->firstMember!=at||(size_t)v->memberCount!=g->member_count)return false;
        if(verify&&(o->activation[i].source!=g||o->activation[i].native!=v||o->activation[i].ordinal!=i))return false;
        for(size_t j=0;j<g->member_count;++j){
            const int32_t emitted=b->groups.members[at];
            if(emitted<0||(size_t)emitted>=r->plan->join_count||!guid_eq(c->members[at],r->plan->joins[emitted].source_guid))return false;
            ++at;
        }
    }
    return at==c->member_count;
}
static bool actual_guid(const MarvelStage01ProductGroupIndex*o,const MarvelStage01RoomOwner*r,const MarvelStage01ProductFocusRef*x,MarvelCookedGuid*out)
{
    const MarvelStage01SourceRegistry*g=o->stage->registry;
    if(!out||x->room_generation!=r->room_generation)return false;
    if(x->overlay){
        return x->native_overlay&&x->overlay_allocation&&!x->body&&
           marvel_stage01_logical_overlay_owns_registered(o->overlays,g,x->native_overlay,x->overlay_allocation)&&
           marvel_stage01_logical_overlay_read_guid(o->overlays,r,x->native_overlay,x->overlay_allocation,out);
    }
    if(x->texture){
        const MarvelStage01SourceRegistryRow*found=NULL;
        if(x->source_ordinal>=r->plan->catalog->object_count||x->source!=r->plan->catalog->objects+x->source_ordinal||
           !x->source->is_texture||!g->owns_static_texture(g->texture_ctx,r,x->source_ordinal,x->source))return false;
        for(size_t j=0;j<g->count;++j){const MarvelStage01SourceRegistryRow*q=g->rows+j;
            if(!q->texture||q->source!=x->source)continue;
            if(found||q->body||q->pending||q->external||q->pooled||q->registration_generation!=g->generation)return false;
            found=q;}
        if(!found)return false;*out=found->id;return true;
    }
    const MarvelStage01SourceRegistryRow*q=NULL;uint64_t actual_life=0;
    if(!x->body||!x->member||!marvel_stage01_source_registry_find_body(g,x->body,&q)||!q||
       q->member_id!=x->member||q->source!=x->source||q->pending||q->texture||
       !sceneNativeMembershipRead(r->scene->nativeMembership,r->scene,x->body,&actual_life)||actual_life!=x->incarnation)return false;
    *out=q->id;return true;
}
static bool is_untagged(const MarvelStage01ProductGroupIndex*o,const MarvelStage01RoomOwner*r,
    const MarvelStage01ProductFocusRef*x,bool*out)
{
    MarvelCookedGuid id={0};const MarvelStage01TypedCatalog*c=r->plan->catalog;
    if(!actual_guid(o,r,x,&id))return false;
    /* Original each actual Groups.Members.ContainsKey(GameObject.Id):
       exact GUID dictionary keys, not native emitted row indexes. */
    *out=true;
    for(size_t i=0;i<c->group_count&&*out;++i){const MarvelStage01TypedGroup*g=c->groups+i;
       for(size_t j=0;j<g->member_count;++j)if(guid_eq(id,c->members[g->first_member+j])){*out=false;break;}}
    return true;
}
bool marvel_stage01_product_group_index_repopulate(void*u,MarvelStage01RoomOwner*r,const MarvelStage01ProductFocusRef*rows,size_t count,unsigned visit)
{
    MarvelStage01ProductGroupIndex*o=u;
    if(!scope(o,r,rows,count,visit)||o->repopulates+1!=visit||!group_rows(o,r,false))return fail(o);
    const MarvelStage01TypedCatalog*c=r->plan->catalog;
    /* Source Clear UntaggedObjects then forward live layer wrappers.
       Source Clear GroupsByTypes then forward original Groups list. */
    o->untagged_count=0;
    for(size_t i=0;i<count;++i){bool yes=false;if(!is_untagged(o,r,rows+i,&yes))return fail(o);
        if(yes)o->untagged[o->untagged_count++]=rows[i];}
    o->activation_count=0;
    for(size_t i=0;i<c->group_count;++i)o->activation[o->activation_count++]=(MarvelStage01ProductIndexedGroup){c->groups+i,o->blocks->groups.groups+i,i};
    o->source_members=c->member_count;o->layer_count=count;o->registry_generation=o->stage->registry->generation;
    o->room_generation=r->room_generation;++o->repopulates;return true;
}
bool marvel_stage01_product_group_index_verify(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ProductFocusRef*rows,size_t count,unsigned visit)
{
    const MarvelStage01ProductGroupIndex*o=u;
    if(!scope(o,r,rows,count,visit)||o->repopulates!=visit||o->activation_count!=185||o->source_members!=255||o->layer_count!=count||
       o->registry_generation!=o->stage->registry->generation||o->room_generation!=r->room_generation||!group_rows(o,r,true))return false;
    size_t at=0;
    for(size_t i=0;i<count;++i){bool yes=false;if(!is_untagged(o,r,rows+i,&yes))return false;
       if(yes){if(at>=o->untagged_count||!same_ref(rows+i,o->untagged+at))return false;++at;}}
    return at==o->untagged_count;
}

bool marvel_stage01_product_group_index_reset(MarvelStage01ProductGroupIndex*o,MarvelStage01RoomOwner*r)
{
    const MarvelStage01ProductFocusRef*rows=NULL;size_t count=0;unsigned visit=0;
    if(!o||!marvel_stage01_product_stage_read_reset_group_layer(o->stage,r,&rows,&count,&visit))return fail(o);
    return marvel_stage01_product_group_index_repopulate(o,r,rows,count,visit);
}
bool marvel_stage01_product_group_index_verify_reset(MarvelStage01ProductGroupIndex*o,MarvelStage01RoomOwner*r)
{
    const MarvelStage01ProductFocusRef*rows=NULL;size_t count=0;unsigned visit=0;
    return o&&marvel_stage01_product_stage_read_reset_group_layer(o->stage,r,&rows,&count,&visit)&&
       marvel_stage01_product_group_index_verify(o,r,rows,count,visit);
}

bool marvel_stage01_product_group_index_owns_reset_overlay(void*u,const MarvelStage01RoomOwner*r,const MarvelStage01ProductFocusRef*x)
{
    const MarvelStage01ProductGroupIndex*o=u;
    return o&&o->prepared&&!o->failed&&o->stage&&r==&o->stage->session->room&&r&&r->phase==MARVEL_STAGE01_ROOM_LIFECYCLE_ENTERED&&
       o->stage->session->phases.phase_count==MARVEL_ROOM_RESET_GROUP_INFO_AND_HUD&&x&&x->overlay&&!x->texture&&!x->dynamic&&
       !x->body&&!x->source&&!x->member&&!x->incarnation&&x->source_ordinal==SIZE_MAX&&x->room_generation==r->room_generation&&
       x->native_overlay&&x->overlay_allocation&&o->overlays->registry==o->stage->registry&&
       marvel_stage01_logical_overlay_owns_registered(o->overlays,o->stage->registry,x->native_overlay,x->overlay_allocation);
}
bool marvel_stage01_product_group_index_read_reset_overlays(void*u,const MarvelStage01RoomOwner*r,MarvelStage01ProductFocusRef out[2])
{
    const MarvelStage01ProductGroupIndex*o=u;
    if(!o||!o->overlays||!out||!r||!r->scene)return false;
    for(size_t i=0;i<2;++i){
       const MarvelStage01LogicalOverlayEntry*x=o->overlays->items+(1-i);
       out[i]=(MarvelStage01ProductFocusRef){.room_generation=r->room_generation,.source_ordinal=SIZE_MAX,
            .native_overlay=x->native,.overlay_allocation=x->allocation,.overlay=true};
       if(x->native!=(i==0?&r->scene->foregroundOverlay:&r->scene->backgroundOverlay)||
          !marvel_stage01_product_group_index_owns_reset_overlay(u,r,out+i))return false;
    }
    return true;
}
