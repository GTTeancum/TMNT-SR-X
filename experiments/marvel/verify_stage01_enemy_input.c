/* Host verification accepts a privately decompressed actual Scene2d blob.
 * No assets are embedded. Non-enemy rows are not claimed verified here. */
#include "marvel_stage01_enemy_input.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
enum{CAP=2048};
typedef struct {size_t enemies,rushers,shields,bosses,fields,local[4],refs[MARVEL_ENEMY_REF_SCENE_NAME+1];} Counts;
static bool row(void*ctx,size_t ordinal,const MarvelCookedObjectPrefix*p,MarvelCookedReader*r){
    Counts*c=ctx;MarvelCookedStageType t=marvel_cooked_stage01_role_type(p->reader_name);
    switch(t){case MARVEL_COOKED_STAGE_ENEMY:c->enemies++;break;
    case MARVEL_COOKED_STAGE_ENEMY_RUSHER:c->rushers++;break;
    case MARVEL_COOKED_STAGE_TROOPER_SHIELD:c->shields++;break;
    case MARVEL_COOKED_STAGE_BEETLE:c->bosses++;break;
    default:r->at=r->bytes.size;return true;}
    MarvelStage01EnemySource source={.scene_owner=1,.source_generation=1,.ordinal=ordinal,.prefix=*p,.typed_tail=*r};
    MarvelStage01EnemyField *fields=calloc(CAP,sizeof(*fields));assert(fields);
    MarvelStage01EnemyInput out={0};assert(marvel_stage01_enemy_input_read(&source,fields,CAP,&out));
    assert(out.type==t&&out.animator_key.size);
    c->fields+=out.field_count;
    for(size_t i=0;i<out.field_count;i++){
        ++c->refs[fields[i].dependency];
        if(fields[i].dependency==MARVEL_ENEMY_REF_LOCAL_ATTACK){
          MarvelStage01LocalAttack a={0};MarvelStage01LocalAttackResult result=marvel_stage01_enemy_local_attack_source(&out,&fields[i],&a);
          assert(result!=MARVEL_ENEMY_LOCAL_INVALID);++c->local[result];
          if(result==MARVEL_ENEMY_LOCAL_FOUND)assert(a.settings_id);
        }
    }
    assert(!marvel_stage01_enemy_input_lease_matches(&out,NULL,1));
    /* Test transactional rejection, not a false claim that source is live.
     * IDs above are test sentinels, never a production lease. */
    size_t n=out.field_count;MarvelStage01EnemyInput keep=out;
    assert(!marvel_stage01_enemy_input_read(&source,fields,n-1,&out));assert(out.field_count==keep.field_count);
    source.typed_tail.bytes.size--;
    assert(!marvel_stage01_enemy_input_read(&source,fields,CAP,&out));assert(out.field_count==keep.field_count);
    free(fields);r->at=r->bytes.size;return true;
}
static bool gm(void*u,size_t g,MarvelCookedGuid id){(void)u;(void)g;(void)id;return true;}
static bool gc(void*u,size_t g,int32_t id,MarvelCookedBytes nm,int32_t n){(void)u;(void)g;(void)id;(void)nm;(void)n;return true;}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
    assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
    uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    Counts c={0};MarvelCookedSceneOps ops={.ctx=&c,.read_native_row=row,.group_member=gm,.group_complete=gc};
    MarvelCookedSceneData d={0};assert(marvel_cooked_scene_read((MarvelCookedBytes){b,(size_t)n},&ops,&d));
    assert(c.enemies==123&&c.rushers==79&&c.shields==8&&c.bosses==1);
    assert(c.refs[MARVEL_ENEMY_REF_PRIMARY_ANIMATOR]==211&&c.refs[MARVEL_ENEMY_REF_ATTACK]>0);
    printf("Enemy=%zu Rusher=%zu Shield=%zu Beetle=%zu fields=%zu exact typed EOF per row; no live leases\n",c.enemies,c.rushers,c.shields,c.bosses,c.fields);
    for(size_t i=1;i<=MARVEL_ENEMY_REF_SCENE_NAME;i++)printf("reference_kind_%zu=%zu (authored includes empty, not reached proof)\n",i,c.refs[i]);
    printf("Local EnemyAttackID: found=%zu empty=%zu missing=%zu\n",c.local[0],c.local[1],c.local[2]);
    free(b);return 0;
}
