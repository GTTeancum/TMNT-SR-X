#include "marvel_stage01_native_curve.h"
#include <math.h>
#include <stddef.h>
#include <string.h>
_Static_assert(offsetof(MarvelStage01NativeCurve,obj)==0,"native base first");

typedef struct CurveSource {
    size_t keys;
    float end,min,max;
    int32_t pre,post;
    bool in_z;
} CurveSource;

static bool exact_text(MarvelCookedBytes t,const char *p,size_t capacity)
{
    size_t n=0;while (n<capacity&&p[n]) ++n;
    return n<capacity&&n==t.size&&t.data&&!memcmp(t.data,p,n);
}
static const MarvelStage01TypedActor *row_matches(const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *r)
{
    if (!c||!r||c->staged||!c->accepted_scene.data||!c->accepted_scene.size||
        !c->objects||!c->fields||c->object_count>c->object_capacity||i>=c->object_count||
        c->field_count>c->field_capacity) return NULL;
    const MarvelStage01TypedActor *a=c->objects+i;
    if (a->is_texture||a->type!=MARVEL_COOKED_STAGE_CURVE||
        a->first_field>c->field_count||a->field_count>c->field_count-a->first_field||
        !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.CurveObjectReadWriter")||
        !exact_text(a->common.name,r->name,sizeof r->name)||!memchr(r->type,0,sizeof r->type)||
        strcmp(r->type,"CurveObject")||r->kind!=LVL_OBJ_OTHER||(r->flags&LVL_OBJ_POOLED)||
        (r->startActive!=0&&r->startActive!=1)||a->common.starts_active!=(r->startActive!=0)||
        !isfinite(a->common.x)||!isfinite(a->common.y)||!isfinite(a->common.z)||
        a->common.x!=r->pos[0]||a->common.y!=r->pos[1]||a->common.z!=r->pos[2])
        return NULL;
    return a;
}
static bool field(const MarvelCookedRoleField *f,const char *owner,const char *name,
                  MarvelCookedRoleValueKind kind,size_t depth,size_t key)
{
    if (!f||!f->owner||!f->name||strcmp(f->owner,owner)||strcmp(f->name,name)||
        f->kind!=kind||f->depth!=depth) return false;
    if (depth>=1&&(!f->list[0]||strcmp(f->list[0],"Curve")||f->index[0]!=0)) return false;
    if (depth==2&&(!f->list[1]||strcmp(f->list[1],"Keys")||f->index[1]!=key)) return false;
    return true;
}
static bool same_key(const MarvelNYCutCurveKey *a,const MarvelNYCutCurveKey *b)
{
    return a->continuity==b->continuity&&a->position==b->position&&
        a->value==b->value&&a->tangent_in==b->tangent_in&&a->tangent_out==b->tangent_out;
}
static bool decode_curve(const MarvelStage01TypedCatalog *c,const MarvelStage01TypedActor *a,
    MarvelNYCutCurveKey *keys,const MarvelNYCutCurveKey *expected,size_t capacity,CurveSource *out)
{
    if (!a||!out||a->field_count<8||(!keys&&!expected)) return false;
    const MarvelCookedRoleField *p=c->fields+a->first_field;
    if (!field(p,"CurveObject","Curve",MARVEL_ROLE_NESTED_OBJECT,0,0)||
        !field(p+1,"ParisCurve","Keys",MARVEL_ROLE_LIST_COUNT,1,0))
        return false;
    const size_t count=p[1].value.count;
    if (!count||count>capacity||count>(SIZE_MAX-8)/5||
        a->field_count!=8+5*count) return false;
    p+=2;
    float previous=0.f;
    for (size_t i=0;i<count;++i,p+=5) {
        if (!field(p,"ParisCurveKey","Continuity",MARVEL_ROLE_I32,2,i)||
            !field(p+1,"ParisCurveKey","Position",MARVEL_ROLE_F32,2,i)||
            !field(p+2,"ParisCurveKey","TangentIn",MARVEL_ROLE_F32,2,i)||
            !field(p+3,"ParisCurveKey","TangentOut",MARVEL_ROLE_F32,2,i)||
            !field(p+4,"ParisCurveKey","Value",MARVEL_ROLE_F32,2,i))
            return false;
        const MarvelNYCutCurveKey k={
            .continuity=p[0].value.intv[0],.position=p[1].value.floatv[0],
            .tangent_in=p[2].value.floatv[0],.tangent_out=p[3].value.floatv[0],
            .value=p[4].value.floatv[0]};
        if ((k.continuity!=0&&k.continuity!=1)||!isfinite(k.position)||!isfinite(k.tangent_in)||
            !isfinite(k.tangent_out)||!isfinite(k.value)||(i&&k.position<=previous)) return false;
        previous=k.position;
        if (expected&&!same_key(expected+i,&k)) return false;
        if (keys) keys[i]=k;
    }
    if (!field(p,"ParisCurve","MaxY",MARVEL_ROLE_F32,1,0)||
        !field(p+1,"ParisCurve","MinY",MARVEL_ROLE_F32,1,0)||
        !field(p+2,"ParisCurve","PostLoop",MARVEL_ROLE_I32,1,0)||
        !field(p+3,"ParisCurve","PreLoop",MARVEL_ROLE_I32,1,0)||
        !field(p+4,"CurveObject","EndOffset",MARVEL_ROLE_F32,0,0)||
        !field(p+5,"CurveObject","PathInZ",MARVEL_ROLE_BOOL,0,0))
        return false;
    CurveSource s={.keys=count,.max=p[0].value.floatv[0],.min=p[1].value.floatv[0],
        .post=p[2].value.intv[0],.pre=p[3].value.intv[0],.end=p[4].value.floatv[0],
        .in_z=p[5].value.flag};
    if (!isfinite(s.max)||!isfinite(s.min)||!isfinite(s.end)||s.min>s.max||
        s.pre!=0||s.post!=0) return false; /* actual first-room Constant loop curves */
    *out=s;
    return true;
}
bool marvel_stage01_native_curve_source(const MarvelStage01TypedCatalog *c,size_t i,
    const LvlObject *row,MarvelNYCutCurveKey *keys,size_t capacity,MarvelStage01CurveSourceMetadata *out)
{
    const MarvelStage01TypedActor *a=row_matches(c,i,row);
    CurveSource source;
    if (!out||!keys||!capacity||!decode_curve(c,a,keys,NULL,capacity,&source)) return false;
    *out=(MarvelStage01CurveSourceMetadata){.key_count=source.keys,.end_offset=source.end,
        .min_y=source.min,.max_y=source.max,.pre_loop=source.pre,.post_loop=source.post,
        .path_in_z=source.in_z};
    return true;
}
static bool member_now(const MarvelStage01NativeCurve *n,const Scene *s)
{
    return n&&s&&n->admitted&&!n->failed&&n->scene==s&&
        n->obj.kind==OBJ_MARVEL_CURVE_OBJECT&&!n->obj.pooled&&
        !n->obj.disposed&&!n->obj.transient&&n->obj.index>=0&&n->obj.index<s->objectCount&&
        s->objects[n->obj.index]==&n->obj;
}
static void reset(SceneObject *o,Scene *s)
{
    MarvelStage01NativeCurve *n=(MarvelStage01NativeCurve*)o;
    if (!member_now(n,s)||!n->original_init_done) {n->failed=true;return;}
    /* CurveObject derives GameObject2d and has no Reset override. */
    if(!marvel_stage01_plain_role_base_reset(o,&n->original_base,s))n->failed=true;
}
static const ObjectVT curve_vt={.reset=reset};

bool marvel_stage01_native_curve_admit(MarvelStage01NativeCurve *n,Scene *s,
    const MarvelStage01TypedCatalog *c,size_t i,const LvlObject *r,
    MarvelNYCutCurveKey *keys,size_t capacity)
{
    const MarvelStage01TypedActor *a=row_matches(c,i,r);
    CurveSource source;
    if (!n||!s||n->admitted||n->failed||n->scene||s->started||
        s->objectCount<0||s->objectCount>=SCENE_MAX_OBJECTS||
        s->levelCount<0||s->levelCount>=SCENE_MAX_OBJECTS||
        !keys||!capacity||!decode_curve(c,a,keys,NULL,capacity,&source))
        return false;
    const int index=s->objectCount,level_index=s->levelCount;
    *n=(MarvelStage01NativeCurve){
        .obj={.vt=&curve_vt,.kind=OBJ_MARVEL_CURVE_OBJECT,.name=r->name,
              .active=a->common.starts_active,.startActive=a->common.starts_active,
              .pos={a->common.x,a->common.y,a->common.z},
              .initialPos={a->common.x,a->common.y,a->common.z}},
        .scene=s,.catalog=c,.native_row=r,.source_ordinal=i,.source_id=a->common.id,
        .keys=keys,.key_count=source.keys,.key_capacity=capacity,
        .end_offset=source.end,.min_y=source.min,.max_y=source.max,
        .pre_loop=source.pre,.post_loop=source.post,.path_in_z=source.in_z
    };
    sceneAdd(s,&n->obj);
    n->admitted=s->objectCount==index+1&&s->levelCount==level_index+1&&
        s->objects[index]==&n->obj&&s->level[level_index]==&n->obj&&n->obj.index==index;
    n->failed=!n->admitted;
    return n->admitted;
}
bool marvel_stage01_native_curve_init(MarvelStage01NativeCurve*n)
{
    if(!n||!member_now(n,n->scene)||n->original_init_done||!row_matches(n->catalog,n->source_ordinal,n->native_row)||
       !marvel_stage01_plain_role_base_init(&n->obj,&n->original_base))return false;
    n->original_init_done=true;return true;
}
bool marvel_stage01_native_curve_member(const MarvelStage01NativeCurve *n,const Scene *s,
    const MarvelSceneIdentityOwner *ids,MarvelSceneIdentity id)
{
    SceneObject *obj=NULL;
    if (!member_now(n,s)||n->obj.vt!=&curve_vt||!ids||ids->scene!=s||
        !marvel_scene_identity_resolve(ids,id,&obj)||obj!=&n->obj||
        !n->keys||n->key_count>n->key_capacity)
        return false;
    const MarvelStage01TypedActor *a=row_matches(n->catalog,n->source_ordinal,n->native_row);
    CurveSource source;
    return a&&!memcmp(n->source_id.identity,a->common.id.identity,sizeof n->source_id.identity)&&
        decode_curve(n->catalog,a,NULL,n->keys,n->key_count,&source)&&
        source.keys==n->key_count&&source.end==n->end_offset&&source.min==n->min_y&&source.max==n->max_y&&
        source.pre==n->pre_loop&&source.post==n->post_loop&&source.in_z==n->path_in_z;
}
bool marvel_stage01_native_curve_sample(const MarvelStage01NativeCurve *n,const Scene *s,
    const MarvelSceneIdentityOwner *ids,MarvelSceneIdentity id,float ratio,MarvelNYCutCurve *out)
{
    if (!out||!n||!n->original_init_done||!isfinite(ratio)||!marvel_stage01_native_curve_member(n,s,ids,id)) return false;
    float evaluated;
    if (!marvel_ny_cut_evaluate_curve(n->keys,n->key_count,n->pre_loop,n->post_loop,ratio,&evaluated))
        return false;
    const Vec3 pos=n->obj.pos;
    if (!isfinite(pos.x)||!isfinite(pos.y)||!isfinite(pos.z)||!isfinite(evaluated))
        return false;
    /* ParisCurve.Evaluate #17432 returns XNA Curve.Evaluate directly;
     * MinY/MaxY are retained source settings, not a runtime clamp.
     * CurveObject.GetPositionAtRatio #17575 reads live Position and
     * EndOffset/PathInZ then performs exact formula in typed driver. */
    *out=(MarvelNYCutCurve){.position={pos.x,pos.y,pos.z},.end_offset=n->end_offset,
        .evaluated_y=evaluated,.path_in_z=n->path_in_z};
    return true;
}
