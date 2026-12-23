/* Actual typed source curve objects in a small native host Scene fixture.
 * Input: privately decoded Level01.zpbn. Not an Xbox room/runtime test. */
#include "marvel_stage01_native_curve.h"
#include <stdio.h>
#include <string.h>

static uint8_t payload[4*1024*1024];
static MarvelStage01TypedActor objects[600];
static MarvelCookedRoleField fields[100000];
static MarvelStage01TypedGroup groups[300];
static MarvelCookedGuid members[4000];
static MarvelStage01TypedCatalog catalog={.objects=objects,.object_capacity=600,.fields=fields,
    .field_capacity=100000,.groups=groups,.group_capacity=300,.members=members,.member_capacity=4000};
static Scene scene;
static MarvelStage01NativeCurve curves[8];
static MarvelNYCutCurveKey keys[8][32];
static LvlObject rows[8];
static MarvelSceneIdentitySlot ids_storage[8];
static uint64_t serial;
static bool lifetime(void *ctx,const Scene *s,const SceneObject *o,uint64_t *out)
{
    if (ctx!=curves||s!=&scene)return false;
    for (unsigned i=0;i<8;++i)
        if (o==&curves[i].obj&&curves[i].admitted){*out=i+1;return true;}
    return false;
}
int main(void)
{
    size_t n=fread(payload,1,sizeof payload,stdin);
    MarvelCookedSceneData s;
    if (!n||!feof(stdin)||!marvel_stage01_typed_catalog_read(&catalog,(MarvelCookedBytes){payload,n},&s))
        return 1;
    sceneInit(&scene,NULL,NULL,NULL);
    MarvelSceneIdentityOwner ids={.ctx=curves,.scene=&scene,.slots=ids_storage,
        .capacity=8,.serial=&serial,.read_lifetime=lifetime};
    unsigned found=0;
    for(size_t i=0;i<catalog.object_count;++i){
        if(objects[i].type!=MARVEL_COOKED_STAGE_CURVE)continue;
        if(found>=8)return 2;
        const MarvelCookedObjectPrefix *a=&objects[i].common;
        LvlObject *row=&rows[found];
        *row=(LvlObject){.kind=LVL_OBJ_OTHER,.startActive=a->starts_active,.pos={a->x,a->y,a->z}};
        memcpy(row->type,"CurveObject",sizeof "CurveObject");
        if(a->name.size>=sizeof row->name)return 3;
        memcpy(row->name,a->name.data,a->name.size);
        MarvelStage01NativeCurve *curve=&curves[found];
        if(!marvel_stage01_native_curve_admit(curve,&scene,&catalog,i,row,keys[found],32))return 4;
        MarvelSceneIdentity id;
        if(!marvel_scene_identity_bind(&ids,&curve->obj,&id)||
            !marvel_stage01_native_curve_member(curve,&scene,&ids,id))return 5;
        MarvelNYCutCurve v0,v1,mid;
        if(!marvel_stage01_native_curve_sample(curve,&scene,&ids,id,0,&v0)||
           !marvel_stage01_native_curve_sample(curve,&scene,&ids,id,.5f,&mid)||
           !marvel_stage01_native_curve_sample(curve,&scene,&ids,id,1,&v1)||
           v0.evaluated_y!=curve->keys[0].value||v1.evaluated_y!=curve->keys[curve->key_count-1].value)
            return 6;
        printf("row %zu %s keys=%zu live origin=(%g,%g,%g) offset=%g inZ=%d evaluation(0,.5,1)=(%g,%g,%g)\n",
            i,row->name,curve->key_count,mid.position[0],mid.position[1],mid.position[2],
            mid.end_offset,mid.path_in_z,v0.evaluated_y,mid.evaluated_y,v1.evaluated_y);
        curve->obj.pos.x+=1.f;
        if(!marvel_stage01_native_curve_sample(curve,&scene,&ids,id,.5f,&mid)||mid.position[0]!=a->x+1.f)
            return 7;
        curve->obj.vt->reset(&curve->obj,&scene);
        if(!marvel_stage01_native_curve_sample(curve,&scene,&ids,id,.5f,&mid)||mid.position[0]!=a->x)
            return 8;
        ++found;
    }
    if(found!=4)return 9;
    puts("All four actual authored curve objects admitted in host native Scene fixture; live-origin sampling and source reset verified.");
    sceneFree(&scene);return 0;
}
