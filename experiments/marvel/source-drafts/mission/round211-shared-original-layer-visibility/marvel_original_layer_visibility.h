#ifndef MARVEL_ORIGINAL_LAYER_VISIBILITY_H
#define MARVEL_ORIGINAL_LAYER_VISIBILITY_H
#include "marvel_original_scene_repopulate_groups.h"
typedef struct MarvelOriginalLayerVisibilityOps {
    void *ctx;
    bool (*owns_layer)(void *,MarvelOriginalRepresentativeRef);
    bool (*hidden)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*force_hidden)(void *,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalLayerVisibilityOps;
static inline bool molv_owned(MarvelOriginalRepresentativeRef r,const MarvelOriginalLayerVisibilityOps*o)
{return o&&o->owns_layer&&marvel_original_representative_valid(r)&&o->owns_layer(o->ctx,r);}
/* #16487 base Layer.ShouldRender, no graphics. */
static inline MarvelOriginalRepresentativeResult marvel_original_layer_should_render(MarvelOriginalRepresentativeRef layer,const MarvelOriginalLayerVisibilityOps*o,bool*out)
{
    if(!out||!molv_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    bool b;
    if(!o->hidden||!o->hidden(o->ctx,layer,&b)||!molv_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    if(b){*out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;}
    if(!o->force_hidden||!o->force_hidden(o->ctx,layer,&b)||!molv_owned(layer,o))return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    *out=!b;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
}
typedef struct MarvelOriginalLayerObjectVisibilityRef {
    MarvelOriginalRepresentativeRef layer,actor,scene;
} MarvelOriginalLayerObjectVisibilityRef;
typedef struct MarvelOriginalLayerObjectVisibilityOps {
    void *ctx;
    bool (*owns_occurrence)(void *,const MarvelOriginalLayerObjectVisibilityRef*);
    bool (*editor_group)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*group_type)(void *,MarvelOriginalRepresentativeRef,int32_t *);
    bool (*tag_group_mode)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*group_members)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*actor_id)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid *);
    bool (*contains_key)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalGroupGuid,bool *);
    bool (*visible_when_editing_other_groups)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*editor_filter)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef *);
    bool (*invoke_filter)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
    /* Original fresh nullable enum getter, not effective difficulty. */
    bool (*editor_difficulty)(void *,MarvelOriginalRepresentativeRef,bool *,int32_t *);
    bool (*actor_difficulties)(void *,MarvelOriginalRepresentativeRef,uint32_t *);
    bool (*editor_hidden)(void *,MarvelOriginalRepresentativeRef,bool *);
    bool (*scene_should_process)(void *,MarvelOriginalRepresentativeRef,MarvelOriginalRepresentativeRef,bool *);
} MarvelOriginalLayerObjectVisibilityOps;
static inline bool molov_owned(const MarvelOriginalLayerObjectVisibilityRef*r,const MarvelOriginalLayerObjectVisibilityOps*o)
{return r&&o&&o->owns_occurrence&&marvel_original_representative_valid(r->layer)&&marvel_original_representative_nullable(r->actor)&&marvel_original_representative_nullable(r->scene)&&o->owns_occurrence(o->ctx,r);}
#define MOLOV(op,...) (o->op&&o->op(o->ctx,__VA_ARGS__)&&molov_owned(r,o))
/* Original #16431 predicate only. No render, no editor activation, no actor
 * mutation, and no synthetic group/filter/scene membership. */
static inline MarvelOriginalRepresentativeResult marvel_original_game_object_layer_should_render_object(const MarvelOriginalLayerObjectVisibilityRef*r,const MarvelOriginalLayerObjectVisibilityOps*o,bool*out)
{
    if(!out||!molov_owned(r,o))return MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    MarvelOriginalRepresentativeRef group={0},members={0},filter={0};MarvelOriginalGroupGuid id;
    bool b=false,has=false;int32_t v=0;uint32_t mask=0,flags=0;
    if(!MOLOV(editor_group,r->layer,&group)||!marvel_original_representative_nullable(group))goto incomplete;
    if(group.object){
        if(!MOLOV(editor_group,r->layer,&group)||!marvel_original_representative_valid(group)||!MOLOV(group_type,group,&v))goto incomplete;
        if(!v)goto rejected;
        if(!MOLOV(tag_group_mode,r->layer,&b))goto incomplete;
        if(!b){
            if(!MOLOV(editor_group,r->layer,&group)||!marvel_original_representative_valid(group)||
               !MOLOV(group_members,group,&members)||!marvel_original_representative_nullable(members)||
               !r->actor.object||!MOLOV(actor_id,r->actor,&id)||!members.object||!MOLOV(contains_key,members,id,&b))goto incomplete;
            if(!b){
                if(!MOLOV(visible_when_editing_other_groups,r->actor,&b))goto incomplete;
                if(!b)goto rejected;
            }
        }
    }
    if(!MOLOV(editor_filter,r->layer,&filter)||!marvel_original_representative_nullable(filter))goto incomplete;
    if(filter.object){
        if(!MOLOV(editor_filter,r->layer,&filter)||!marvel_original_representative_valid(filter)||
           !MOLOV(invoke_filter,filter,r->actor,&b))goto incomplete;
        if(!b)goto rejected;
    }
    if(!MOLOV(editor_difficulty,r->layer,&has,&v))goto incomplete;
    if(has){
        if(!MOLOV(editor_difficulty,r->layer,&has,&v)||!has)goto incomplete;
        mask=UINT32_C(1)<<((uint32_t)v&31u);
        if(!r->actor.object||!MOLOV(actor_difficulties,r->actor,&flags))goto incomplete;
        if(flags&&mask&&!(flags&mask))goto rejected;
    }
    if(!r->actor.object||!MOLOV(editor_hidden,r->actor,&b))goto incomplete;
    if(b)goto rejected;
    if(!r->scene.object||!MOLOV(scene_should_process,r->scene,r->actor,&b))goto incomplete;
    *out=b;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
rejected:
    *out=false;return MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED;
incomplete:
    return MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
}
#undef MOLOV
#endif
