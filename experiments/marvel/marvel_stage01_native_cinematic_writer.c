#include "marvel_stage01_native_cinematic_writer.h"
#include <limits.h>
#include <string.h>

static bool same_role(const MarvelStage01PlacedRoleEmission *a,const MarvelStage01PlacedRoleEmission *b)
{
    return a&&b&&!strcmp(a->carrier_type,b->carrier_type)&&a->packed_kind==b->packed_kind&&
        a->packed_data==b->packed_data&&a->native_kind==b->native_kind&&!a->flags&&
        !a->box.x&&!a->box.y&&!a->box.w&&!a->box.h;
}
static bool qualify_cinematic(void *ctx,uint64_t tx,const MarvelStage01TypedActor *source,
                              const MarvelStage01PlacedRoleEmission *role)
{
    const MarvelStage01CinematicWriter *w=ctx;
    if (!w||w->conversion!=tx||w->count>=w->cut_capacity) return false;
    const MarvelStage01NativeCinematicSections *s=w->sections+w->count;
    const MarvelStage01PlacedRoleEmission expected={.carrier_type="CutscenePlayer",
        .packed_kind=LVL_OBJ_CUTSCENE_PLAYER,.packed_data=(int32_t)w->count,.native_kind=OBJ_CUTSCENE};
    return s->source.room==w->catalog&&source==w->catalog->objects+s->source.actor_ordinal&&
        same_role(role,&expected)&&marvel_stage01_native_cinematic_matches_complete(s,w->cuts+w->count,
            w->controllers+w->count,w->casts+w->cast_count,s->cutscene.castCount,
            w->actions+w->action_count,s->cutscene.actionCount,w->vos+w->vo_count,s->vo_count);
}
bool marvel_stage01_emit_native_cinematic(MarvelStage01CinematicWriter *w,MarvelStage01PlacedWriter *p,
                                        const MarvelStage01CinematicRoomSource *source)
{
    if(!w) return false;
    if(w->failed||!p||!source||!w->catalog||w->catalog!=p->catalog||w->catalog!=source->room||
       !w->conversion||p->conversion!=w->conversion||!w->cuts||!w->controllers||!w->casts||
       !w->actions||!w->vos||!w->sections||!w->cast_receipts||!w->action_receipts||
       w->count>=w->cut_capacity||w->cut_capacity>INT32_MAX||
       w->cast_count>w->cast_capacity||w->action_count>w->action_capacity||w->vo_count>w->vo_capacity) goto fail;
    MarvelStage01NativeCinematicSections *s=w->sections+w->count;
    if(s->accepted) goto fail;
    *s=(MarvelStage01NativeCinematicSections){.casts=w->casts+w->cast_count,
        .actions=w->actions+w->action_count,.vos=w->vos+w->vo_count,.vo_capacity=w->vo_capacity-w->vo_count,.cast_receipts=w->cast_receipts+w->cast_count,
        .action_receipts=w->action_receipts+w->action_count,.cast_capacity=w->cast_capacity-w->cast_count,
        .action_capacity=w->action_capacity-w->action_count};
    if(!marvel_stage01_project_native_cinematic_complete(source,w->count,w->cast_count,w->action_count,w->vo_count,s)) goto fail;
    w->cuts[w->count]=s->cutscene;w->controllers[w->count]=s->controller;
    const MarvelStage01PlacedRoleEmission role={.carrier_type="CutscenePlayer",
        .packed_kind=LVL_OBJ_CUTSCENE_PLAYER,.packed_data=(int32_t)w->count,.native_kind=OBJ_CUTSCENE};
    if(!marvel_stage01_emit_placed_row(p,source->actor_ordinal,&role,qualify_cinematic,w)) goto fail;
    w->cast_count+=(size_t)s->cutscene.castCount;w->action_count+=(size_t)s->cutscene.actionCount;
    w->vo_count+=s->vo_count;
    ++w->count;return true;
fail:
    w->failed=true;return false;
}
bool marvel_stage01_finish_native_cinematics(const MarvelStage01CinematicWriter *w,
                                             const MarvelStage01PlacedWriter *p,
                                             MarvelStage01NativeSections *out)
{
    if(!w||!p||!out||w->failed||p->failed||w->catalog!=p->catalog||!w->catalog||
       w->conversion!=p->conversion||!w->conversion||!w->count||w->count>w->cut_capacity||
       w->cast_count>w->cast_capacity||w->action_count>w->action_capacity||w->vo_count>w->vo_capacity||
       out->cutscenes.complete||out->cutscene_players.complete||out->cutscene_casts.complete||
       out->cutscene_actions.complete||out->cutscene_vos.complete) return false;
    size_t cuts=0,casts=0,actions=0,vos=0;
    for(size_t i=0;i<w->catalog->object_count;++i) {
        const MarvelStage01TypedActor *a=w->catalog->objects+i;
        if(a->is_texture||a->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER) continue;
        if(cuts>=w->count) return false;
        const MarvelStage01NativeCinematicSections *s=w->sections+cuts;
        const LvlCutscene *c=w->cuts+cuts;
        if(s->source.actor_ordinal!=i||c->firstCast!=(int32_t)casts||c->firstAction!=(int32_t)actions||
           c->castCount<0||c->actionCount<0||(size_t)c->castCount>w->cast_count-casts||
           (size_t)c->actionCount>w->action_count-actions||s->first_vo!=vos||s->vo_count>w->vo_count-vos||
           !marvel_stage01_native_cinematic_matches_complete(s,c,w->controllers+cuts,
            w->casts+casts,c->castCount,w->actions+actions,c->actionCount,w->vos+vos,s->vo_count)) return false;
        bool emitted=false;
        for(size_t k=0;k<p->count;++k) if(p->joins[k].source_ordinal==i) {
            if(emitted||p->joins[k].emitted_index!=k||p->rows[k].kind!=LVL_OBJ_CUTSCENE_PLAYER||
               p->rows[k].data!=(int32_t)cuts||p->joins[k].native_kind!=OBJ_CUTSCENE||
               memcmp(p->joins[k].source_guid.identity,a->common.id.identity,sizeof a->common.id.identity))return false;
            emitted=true;
        }
        if(!emitted)return false;
        ++cuts;casts+=(size_t)c->castCount;actions+=(size_t)c->actionCount;vos+=s->vo_count;
    }
    if(cuts!=w->count||casts!=w->cast_count||actions!=w->action_count||vos!=w->vo_count)return false;
#define SECTION(FIELD,PTR,COUNT) out->FIELD=(MarvelStage01LevelSection){ \
    .bytes=w->PTR,.size=w->COUNT*sizeof w->PTR[0],.count=w->COUNT,.conversion=w->conversion,.complete=true}
    SECTION(cutscenes,cuts,count);SECTION(cutscene_players,controllers,count);
    SECTION(cutscene_casts,casts,cast_count);SECTION(cutscene_actions,actions,action_count);
    SECTION(cutscene_vos,vos,vo_count);
#undef SECTION
    return true;
}

static bool qualify_marker(void *ctx,uint64_t tx,const MarvelStage01TypedActor *a,
                          const MarvelStage01PlacedRoleEmission *role)
{
    const MarvelStage01PlacedWriter *w=ctx;
    if(!w||w->conversion!=tx||!a||a->is_texture)return false;
    if(a->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE) {
        const MarvelStage01PlacedRoleEmission expected={.carrier_type="CutsceneNode",
            .packed_kind=LVL_OBJ_OTHER,.packed_data=-1,.native_kind=OBJ_MARVEL_CUTSCENE_NODE};
        return same_role(role,&expected)&&!a->field_count&&
            marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.CutsceneNodeReadWriter");
    }
    if(a->type!=MARVEL_COOKED_STAGE_CURVE||a->common.name.size>=sizeof(((LvlObject*)0)->name))return false;
    const MarvelStage01PlacedRoleEmission expected={.carrier_type="CurveObject",
        .packed_kind=LVL_OBJ_OTHER,.packed_data=-1,.native_kind=OBJ_MARVEL_CURVE_OBJECT};
    if(!same_role(role,&expected))return false;
    LvlObject candidate={.kind=LVL_OBJ_OTHER,.data=-1,.pos={a->common.x,a->common.y,a->common.z},
        .startActive=a->common.starts_active?1:0};
    memcpy(candidate.name,a->common.name.data,a->common.name.size);
    memcpy(candidate.type,"CurveObject",sizeof "CurveObject");
    MarvelNYCutCurveKey keys[4];MarvelStage01CurveSourceMetadata meta;
    return marvel_stage01_native_curve_source(w->catalog,(size_t)(a-w->catalog->objects),
                                               &candidate,keys,4,&meta);
}
bool marvel_stage01_emit_native_cutscene_node(MarvelStage01PlacedWriter *w,size_t i)
{
    const MarvelStage01PlacedRoleEmission r={.carrier_type="CutsceneNode",
        .packed_kind=LVL_OBJ_OTHER,.packed_data=-1,.native_kind=OBJ_MARVEL_CUTSCENE_NODE};
    return marvel_stage01_emit_placed_row(w,i,&r,qualify_marker,w);
}
bool marvel_stage01_emit_native_curve(MarvelStage01PlacedWriter *w,size_t i)
{
    const MarvelStage01PlacedRoleEmission r={.carrier_type="CurveObject",
        .packed_kind=LVL_OBJ_OTHER,.packed_data=-1,.native_kind=OBJ_MARVEL_CURVE_OBJECT};
    return marvel_stage01_emit_placed_row(w,i,&r,qualify_marker,w);
}
