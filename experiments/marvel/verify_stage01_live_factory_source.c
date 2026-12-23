/* Actual original Scene source and sealed metadata extent test. This
 * allocates real native class storage from exact typed source joins. It
 * deliberately does not supply fake class resource/lifecycle providers. */
#include "marvel_stage01_live_actor_dispatch.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char *p)
{
    FILE *f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);
    assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t *b=malloc(n);
    assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char **argv)
{
    assert(argc==3||argc==4);
    MarvelCookedBytes scene=file(argv[1]),level=file(argv[2]);
    MarvelStage01TypedCatalog catalog={0};
    catalog.object_capacity=500;catalog.objects=calloc(500,sizeof *catalog.objects);
    catalog.field_capacity=70000;catalog.fields=calloc(70000,sizeof *catalog.fields);
    catalog.group_capacity=500;catalog.groups=calloc(500,sizeof *catalog.groups);
    catalog.member_capacity=1000;catalog.members=calloc(1000,sizeof *catalog.members);
    MarvelCookedSceneData source;
    assert(marvel_stage01_typed_catalog_read(&catalog,scene,&source)&&catalog.object_count==417);
    MarvelProductLevelView v;
    assert(marvel_product_level_profile_parse(level.data,level.size,&v)&&v.trailer->join_count==412);
    assert(marvel_product_level_match_source_stamp(&v,MARVEL_PRODUCT_SOURCE_SCENE,scene.data,scene.size));
    size_t total=0,particle_count=0;
    for(size_t i=0;i<catalog.object_count;++i){
        const MarvelStage01TypedActor *a=catalog.objects+i;
        assert(a->accepted_tail.bytes.data>=scene.data&&a->accepted_tail.bytes.data<=scene.data+scene.size&&
               a->accepted_tail.bytes.size<=scene.size-(size_t)(a->accepted_tail.bytes.data-scene.data)&&
               a->accepted_tail.at<=a->accepted_tail.bytes.size);
        ++total;
        if(a->type==MARVEL_COOKED_STAGE_PARTICLE_FX){
            MarvelParticleFXSource s;
            assert(marvel_particle_fx_source_read(&a->common,a->accepted_tail,1,1,&s)&&s.count==1);
            ++particle_count;
        }
    }
    assert(total==417&&particle_count==3);
    size_t boss_groups=0;
    for(size_t i=0;i<catalog.group_count;++i){
        const MarvelStage01TypedGroup *g=catalog.groups+i;
        assert(g->type!=2&&g->type!=4); /* original post-Init filters genuinely absent */
        const char *boss[]={"#Boss_wave01","#Boss_wave2P","#Boss_wave4P"};
        for(size_t k=0;k<3;++k)if(marvel_cooked_string_equals(g->name,boss[k])){
            assert(g->member_count>0);++boss_groups;
        }
    }
    assert(boss_groups==3);
    MarvelStage01ActorJoin joins[412];
    for(size_t i=0;i<412;++i){
        const MarvelProductActorJoin *j=v.joins+i;
        assert(j->emitted_index==i);
        joins[i]=(MarvelStage01ActorJoin){.source_ordinal=j->source_ordinal,.emitted_index=j->emitted_index,
            .native_kind=j->native_kind,.packed_kind=j->packed_kind,.packed_data=j->packed_data};
        memcpy(joins[i].source_guid.identity,j->guid,16);
    }
    MarvelStage01RoomPlan plan={.catalog=&catalog,.joins=joins,.join_count=412};
    MarvelStage01RoomOwner room={.plan=&plan};
    /* Zero callback tables are intentionally unusable as live providers;
     * only raw native allocations are requested in this test. */
    const MarvelStage01LiveCharacterOps character={0};
    const MarvelStage01LiveSpawnerOps spawner={0};
    const MarvelStage01LivePickupOps pickup={0};
    MarvelParticleRuntimeOwner *particle=calloc(1,sizeof *particle);
    MarvelStage01LiveFactoryOwner f={0};
    assert(particle&&marvel_stage01_live_factory_configure(&f,&room,1,1,&character,&spawner,&pickup,particle));
    assert(f.character_count==224&&f.spawner_count==11&&f.pickup_count==9&&f.particle_count==3);
    assert(!marvel_stage01_live_factory_ready(&f));
    for(size_t i=0;i<412;++i){assert(!f.slots[i].actor&&!f.slots[i].source_init);}
    assert(!marvel_stage01_live_factory_dispose(&f,NULL,NULL)); /* no proof native teardown */
    if(argc==4){
        MarvelCookedBytes receipt=file(argv[3]);
        assert(marvel_particle_runtime_prepare(particle,receipt,1,&f,marvel_stage01_live_factory_owns_particle_source));
        Scene *native=calloc(1,sizeof *native);MarvelSceneIdentitySlot ids[3]={0};
        uint64_t native_serial=0,id_serial=0;
        assert(native&&marvel_stage01_install_native_membership(native,&room.membership,&room.identities,ids,3,&native_serial,&id_serial));
        room.scene=native;room.phase=MARVEL_STAGE01_ROOM_STAGED;
        const LvlObject *rows=(const LvlObject *)(level.data+v.header->objectsOffset);
        size_t count=0;
        for(size_t i=0;i<412;++i){
            MarvelStage01LiveFactorySlot *slot=f.slots+i;
            if(slot->cls!=MARVEL_FACTORY_PARTICLE)continue;
            const MarvelStage01ActorJoin *j=joins+i;
            const MarvelStage01TypedActor *a=catalog.objects+j->source_ordinal;
            MarvelStage01LiveParticle *p=f.particles+slot->index;
            p->join=j;p->row=rows+i;
            assert(marvel_particle_fx_source_read(&a->common,a->accepted_tail,1,1,&p->source));
            assert(marvel_stage01_live_factory_owns_particle_source(&f,&p->source));
            assert(marvel_particle_runtime_prepare_direct_shell(particle,&p->source,p->row->name,&p->native));
            SceneObject *actual=&p->native.native.obj;
            assert(actual->vt&&actual->kind==OBJ_PARTICLEFX&&!actual->initialized&&p->native.native.systemCount==0);
            sceneAdd(native,actual);
            p->admitted=true;slot->actor=actual;
            assert(marvel_stage01_live_factory_qualify(&f,&room,j,a,actual));
            MarvelSceneIdentity id=0;SceneObject *found=NULL;
            assert(marvel_scene_identity_bind(&room.identities,actual,&id)&&id&&
                   marvel_scene_identity_resolve(&room.identities,id,&found)&&found==actual);
            ++count;
        }
        assert(count==3&&native->objectCount==3&&native->levelCount==3&&native_serial==3&&id_serial==3);
        assert(marvel_stage01_revoke_native_membership(native,&room.membership,&room.identities));
        /* No actual Particle.Init or project systems were begun here. */
        assert(!particle->direct_count&&!particle->pool_generation); /* receipt-only, no resources allocated */
        free(native);free((void*)receipt.data);room.scene=NULL;
        printf("Actual three original ParticleFX pre-Init physical native shells appended; lifetime identities issued/resolved/revoked by real native Scene sidecar; no project Init or mounted room claimed.\n");
    }
    printf("Actual 417 retained bounded row tails, 412 authentic joins, 224 native Character + 11 dedicated spawner + 9 Pickup + 3 ParticleFX storage allocations; allocation alone is not source Init or a mount, missing runtime providers fail closed.\n");
    /* Harness allocated but never created a native Scene/Level; no actual
     * source-owned native instance exists. Release raw memory only here. */
    free(f.slots);free(f.characters);free(f.spawners);free(f.pickups);free(f.particles);free(particle);
    free(catalog.objects);free(catalog.fields);free(catalog.groups);free(catalog.members);
    free((void *)scene.data);free((void *)level.data);return 0;
}
