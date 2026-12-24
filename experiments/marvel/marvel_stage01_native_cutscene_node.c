#include "marvel_stage01_native_cutscene_node.h"
#include <math.h>
#include <string.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelStage01NativeCutsceneNode,obj)==0,"native base first");

static bool exact_text(MarvelCookedBytes t,const char *p,size_t capacity)
{
    size_t n=0;
    while (n<capacity && p[n]) ++n;
    return n<capacity && n==t.size && t.data && !memcmp(p,t.data,n);
}
static bool source_matches(const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *r)
{
    if (!c||!r||c->staged||!c->accepted_scene.data||!c->accepted_scene.size||
        !c->objects||c->object_count>c->object_capacity||
        i>=c->object_count||!c->fields||c->field_count>c->field_capacity)
        return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    return !a->is_texture&&a->type==MARVEL_COOKED_STAGE_CUTSCENE_NODE&&
        a->field_count==0&&a->first_field<=c->field_count&&
        marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.CutsceneNodeReadWriter")&&
        exact_text(a->common.name,r->name,sizeof r->name)&&
        memchr(r->type,0,sizeof r->type)&&!strcmp(r->type,"CutsceneNode")&&
        r->kind==LVL_OBJ_OTHER&&!(r->flags&LVL_OBJ_POOLED)&&
        (r->startActive==0||r->startActive==1)&&
        a->common.starts_active==(r->startActive!=0)&&
        isfinite(a->common.x)&&isfinite(a->common.y)&&isfinite(a->common.z)&&
        a->common.x==r->pos[0]&&a->common.y==r->pos[1]&&a->common.z==r->pos[2];
}
static bool member_now(const MarvelStage01NativeCutsceneNode *n,const Scene *s)
{
    return n&&s&&n->admitted&&!n->failed&&n->scene==s&&
        n->obj.kind==OBJ_MARVEL_CUTSCENE_NODE&&!n->obj.pooled&&!n->obj.transient&&
        !n->obj.disposed&&n->obj.index>=0&&n->obj.index<s->objectCount&&
        s->objects[n->obj.index]==&n->obj;
}
static void reset(SceneObject *obj,Scene *s)
{
    MarvelStage01NativeCutsceneNode *n=(MarvelStage01NativeCutsceneNode *)obj;
    if (!member_now(n,s)||!n->original_init_done) { n->failed=true;return; }
    /* Original common GameObject2d Reset for ordinary non-visibility
     * group source object. There is no typed CutsceneNode subclass
     * payload to reset; do not apply any WaveProxy reset or spawn logic. */
    if(!marvel_stage01_plain_role_base_reset(obj,&n->original_base,s))n->failed=true;
}
static const ObjectVT node_vt={.reset=reset};

bool marvel_stage01_native_cutscene_node_admit(
    MarvelStage01NativeCutsceneNode *n,Scene *s,
    const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *r)
{
    if (!n||!s||n->admitted||n->failed||n->scene||s->started||
        s->objectCount<0||s->objectCount>=SCENE_MAX_OBJECTS||
        s->levelCount<0||s->levelCount>=SCENE_MAX_OBJECTS||
        !source_matches(c,i,r))
        return false;
    const MarvelStage01TypedActor *a=c->objects+i;
    const int index=s->objectCount,level_index=s->levelCount;
    *n=(MarvelStage01NativeCutsceneNode){
        .obj={.vt=&node_vt,.kind=OBJ_MARVEL_CUTSCENE_NODE,
              .name=r->name,
              .active=a->common.starts_active,.startActive=a->common.starts_active,
              .pos={a->common.x,a->common.y,a->common.z},
              .initialPos={a->common.x,a->common.y,a->common.z}},
        .scene=s,.catalog=c,.native_row=r,.source_ordinal=i,.source_id=a->common.id
    };
    sceneAdd(s,&n->obj);
    n->admitted=s->objectCount==index+1&&s->levelCount==level_index+1&&
        s->objects[index]==&n->obj&&s->level[level_index]==&n->obj&&n->obj.index==index;
    n->failed=!n->admitted;
    return n->admitted;
}
bool marvel_stage01_native_cutscene_node_init(MarvelStage01NativeCutsceneNode*n)
{
    if(!n||!member_now(n,n->scene)||n->original_init_done||!source_matches(n->catalog,n->source_ordinal,n->native_row)||
       !marvel_stage01_plain_role_base_init(&n->obj,&n->original_base))return false;
    n->original_init_done=true;return true;
}
bool marvel_stage01_native_cutscene_node_member(
    const MarvelStage01NativeCutsceneNode *n,const Scene *s,
    const MarvelSceneIdentityOwner *ids,MarvelSceneIdentity id)
{
    SceneObject *object=NULL;
    return member_now(n,s)&&n->obj.vt==&node_vt&&ids&&ids->scene==s&&
        source_matches(n->catalog,n->source_ordinal,n->native_row)&&
        !memcmp(n->source_id.identity,n->catalog->objects[n->source_ordinal].common.id.identity,
                sizeof n->source_id.identity)&&
        marvel_scene_identity_resolve(ids,id,&object)&&object==&n->obj;
}
