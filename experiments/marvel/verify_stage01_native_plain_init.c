/* Host diagnostic: exact actual source Scene and sealed native Level row
 * identities, actual native SceneAdd/membership and source plain virtual
 * Init/Reset in original order; not selected-story Scene admission. */
#include "marvel_stage01_native_scene_roles.h"
#include "marvel_stage01_native_cutscene_node.h"
#include "marvel_stage01_native_curve.h"
#include "marvel_stage01_native_sound_trigger.h"
#include "marvel_stage01_product_level_format.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
typedef struct Plain {
    union {MarvelStage01NativeSceneRole role;MarvelStage01NativeCutsceneNode node;
        MarvelStage01NativeCurve curve;MarvelStage01NativeSoundTrigger sound;} object;
    MarvelNYCutCurveKey keys[4];
    SceneObject *actor;
    MarvelSceneIdentity id;
    size_t ordinal;
} Plain;
static MarvelCookedBytes file(const char*p)
{
    FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
    uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};
}
/* SoundTrigger does NOT play a sound during source Init/Reset. This
 * diagnostic guard refuses any unexpected reached audio call, no claim
 * of an actual source sound resource/receiver. */
static bool no_audio(void*ctx,const MarvelStage01SoundTriggerSource*key,int trigger)
{ (void)key;(void)trigger;*(bool*)ctx=true;return false; }
int main(int argc,char**argv)
{
    assert(argc==3);MarvelCookedBytes raw=file(argv[1]),level=file(argv[2]);
    MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
    c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
    c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
    MarvelCookedSceneData data;assert(marvel_stage01_typed_catalog_read(&c,raw,&data)&&c.object_count==417);
    MarvelProductLevelView v;assert(marvel_product_level_profile_parse(level.data,level.size,&v)&&
        marvel_product_level_match_source_stamp(&v,MARVEL_PRODUCT_SOURCE_SCENE,raw.data,raw.size));
    const LvlObject*rows=(const LvlObject*)(level.data+v.header->objectsOffset);
    Scene*s=calloc(1,sizeof *s);SceneNativeMembership*membership=calloc(1,sizeof *membership);
    MarvelSceneIdentitySlot*slots=calloc(100,sizeof *slots);MarvelSceneIdentityOwner ids={0};
    uint64_t native_serial=0,id_serial=0;
    assert(s&&membership&&slots&&marvel_stage01_install_native_membership(s,membership,&ids,slots,100,&native_serial,&id_serial));
    Plain*plain=calloc(100,sizeof *plain);assert(plain);
    bool unexpected_audio=false;
    const MarvelStage01SoundOps sound_ops={.ctx=&unexpected_audio,.play_original_sound=no_audio};
    size_t count=0,roles=0,nodes=0,curves=0,sounds=0;
    for(size_t i=0;i<v.trailer->join_count;++i){
        const MarvelProductActorJoin*j=v.joins+i;
        const MarvelStage01TypedActor*a=c.objects+j->source_ordinal;
        Plain*p=plain+count;SceneObject*m=NULL;
        switch(a->type){
        case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:case MARVEL_COOKED_STAGE_WAYPOINTS:
            assert(marvel_stage01_native_scene_role_admit(&p->object.role,s,&c,j->source_ordinal,rows+i));
            m=&p->object.role.obj;++roles;break;
        case MARVEL_COOKED_STAGE_CUTSCENE_NODE:
            assert(marvel_stage01_native_cutscene_node_admit(&p->object.node,s,&c,j->source_ordinal,rows+i));
            m=&p->object.node.obj;++nodes;break;
        case MARVEL_COOKED_STAGE_CURVE:
            assert(marvel_stage01_native_curve_admit(&p->object.curve,s,&c,j->source_ordinal,rows+i,p->keys,4));
            m=&p->object.curve.obj;++curves;break;
        case MARVEL_COOKED_STAGE_SOUND_TRIGGER:
            assert(marvel_stage01_native_sound_trigger_admit(&p->object.sound,s,&c,j->source_ordinal,rows+i,&sound_ops));
            m=&p->object.sound.obj;++sounds;break;
        default:continue;
        }
        assert(m&&!m->initialized&&count<100&&marvel_scene_identity_bind(&ids,m,&p->id));
        p->actor=m;p->ordinal=j->source_ordinal;
        for(size_t g=0;g<c.group_count;++g)if(c.groups[g].type==3)
            for(size_t k=0;k<c.groups[g].member_count;++k)
                assert(memcmp(c.members[c.groups[g].first_member+k].identity,a->common.id.identity,16));
        ++count;
    }
    assert(count==roles+nodes+curves+sounds&&count==(size_t)s->objectCount&&count==native_serial);
    int spawn_count=0;
    for(size_t i=0;i<count;++i){
        Plain*p=plain+i;SceneObject*m=p->actor,*again=NULL;
        switch(m->kind){
        case OBJ_MARVEL_PLAYER_SPAWN_POINT:case OBJ_MARVEL_ROOM_ENTRANCE:case OBJ_MARVEL_WAYPOINT_CONTAINER:
            assert(marvel_stage01_native_scene_role_member(&p->object.role,s,&ids,p->id)&&
                   marvel_stage01_native_scene_role_init(&p->object.role,s,marvel_stage01_native_scene_role_base_init,s));
            if(m->kind==OBJ_MARVEL_PLAYER_SPAWN_POINT)assert(p->object.role.player_index==spawn_count++);
            assert(p->object.role.original_base.has_focus);break;
        case OBJ_MARVEL_CUTSCENE_NODE:
            assert(marvel_stage01_native_cutscene_node_member(&p->object.node,s,&ids,p->id)&&
                   marvel_stage01_native_cutscene_node_init(&p->object.node)&&p->object.node.original_base.has_focus);break;
        case OBJ_MARVEL_CURVE_OBJECT:
            assert(marvel_stage01_native_curve_member(&p->object.curve,s,&ids,p->id)&&
                   marvel_stage01_native_curve_init(&p->object.curve)&&p->object.curve.original_base.has_focus);break;
        case OBJ_MARVEL_SOUND_TRIGGER:
            assert(marvel_stage01_native_sound_trigger_member(&p->object.sound,s,&ids,p->id)&&
                   marvel_stage01_native_sound_trigger_init(&p->object.sound,marvel_stage01_native_sound_trigger_base_init,s)&&
                   p->object.sound.original_base.has_focus);break;
        default:assert(0);
        }
        assert(m->initialized&&!m->disposed&&marvel_scene_identity_resolve(&ids,p->id,&again)&&again==m);
    }
    for(size_t z=count;z>0;--z){
        Plain*p=plain+z-1;SceneObject*m=p->actor;
        m->flipped=true;m->pos=(Vec3){-100,-100,-100};
        assert(m->vt&&m->vt->reset);m->vt->reset(m,s);
        assert(m->initialized&&!m->flipped&&m->pos.x==m->initialPos.x&&m->pos.y==m->initialPos.y&&m->pos.z==m->initialPos.z&&m->active==m->startActive);
        if(m->kind==OBJ_MARVEL_SOUND_TRIGGER)assert(p->object.sound.body_type==COL_TRIGGER&&p->object.sound.body_mask==COL_PLAYER&&p->object.sound.collide_with_tiles==0);
    }
    assert(spawn_count==4&&!unexpected_audio);
    assert(marvel_stage01_revoke_native_membership(s,membership,&ids));
    printf("%zu original physical plain-source native actors complete genuine Init/Reset: %zu spawn/entrance/waypoint (%d source player indices), %zu CutsceneNode, %zu CurveObject, %zu SoundTrigger. All native incarnation IDs preserved until revoke; no sound emitted.\n",
      count,roles,spawn_count,nodes,curves,sounds);
    free(plain);free(slots);free(membership);free(s);free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)raw.data);free((void*)level.data);return 0;
}
