#include "marvel_stage01_guid_attack_lease.h"
#include "marvel_stage01_enemy_input.h"
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
typedef struct {MarvelCookedAttackCatalog catalog;size_t values[5];} Verify;
static bool check(void*u,const MarvelCookedRoleField*f){
    Verify*v=u;MarvelStage01GlobalAttackCast k=MARVEL_ATTACK_CAST_BASE;
    if(f->kind!=MARVEL_ROLE_GUID)return true;
    if(f->width==3){
        static const char melee[]="ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.MeleeAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]";
        static const char enemy[]="ParisSerializer.DerivedAttackIDReadWriter`1[[Paris.Game.Attacks.EnemyAttackStats, Game, Version=1.0.0.12208, Culture=neutral, PublicKeyToken=null]]";
        if(marvel_cooked_string_equals(f->wire_type,melee))k=MARVEL_ATTACK_CAST_MELEE;
        else if(marvel_cooked_string_equals(f->wire_type,enemy))k=MARVEL_ATTACK_CAST_ENEMY;
        else return true;
    } else if(f->width!=2||!marvel_cooked_string_equals(f->wire_type,"ParisSerializer.AttackIDReadWriter"))return true;
    MarvelStage01GuidAttackSource s={0};
    MarvelStage01GuidAttackResult result=marvel_stage01_guid_attack_source(&v->catalog,f,k,&s);
    ++v->values[result];assert(result!=MARVEL_GUID_ATTACK_INVALID);
    if(result==MARVEL_GUID_ATTACK_FOUND){
        MarvelCookedGuid final=f->value.guid[f->width-1];assert(!memcmp(&s.final_id,&final,sizeof final));
        assert(s.occurrence&&s.occurrence->source_ordinal<v->catalog.count);
        assert(!marvel_stage01_guid_attack_verify(&v->catalog,f,k,NULL,0,NULL,&s));
    }
    return true;
}
static bool row(void*u,size_t i,const MarvelCookedObjectPrefix*p,MarvelCookedReader*r){
    (void)i;MarvelCookedStageType t=marvel_cooked_stage01_role_type(p->reader_name);
    if(t==MARVEL_COOKED_STAGE_ENEMY||t==MARVEL_COOKED_STAGE_ENEMY_RUSHER||t==MARVEL_COOKED_STAGE_TROOPER_SHIELD||t==MARVEL_COOKED_STAGE_BEETLE)
        return marvel_cooked_stage01_role_read(r,t,check,u);
    r->at=r->bytes.size;return true;
}
static bool gm(void*u,size_t g,MarvelCookedGuid id){(void)u;(void)g;(void)id;return true;}
static bool gc(void*u,size_t g,int32_t id,MarvelCookedBytes nm,int32_t n){(void)u;(void)g;(void)id;(void)nm;(void)n;return true;}
static MarvelCookedBytes file(const char*p){
    FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
    uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
    assert(argc==5);MarvelCookedBytes blobs[4];for(size_t i=0;i<4;i++)blobs[i]=file(argv[i+1]);
    MarvelCookedAttackOccurrence*rows=calloc(2048,sizeof(*rows));assert(rows);
    Verify v={0};assert(marvel_cooked_attack_catalog_read(blobs[0],rows,2048,&v.catalog)&&v.catalog.count==576);
    MarvelCookedObjectPrefix p={0};
    assert(marvel_cooked_nova_template_read(blobs[1],&p,check,&v));
    assert(marvel_cooked_spiderman_template_read(blobs[2],&p,check,&v));
    MarvelCookedSceneOps ops={.ctx=&v,.read_native_row=row,.group_member=gm,.group_complete=gc};
    MarvelCookedSceneData d={0};assert(marvel_cooked_scene_read(blobs[3],&ops,&d));
    printf("Actual global GUID refs: found=%zu empty=%zu missing=%zu wrong class=%zu invalid=%zu; no native mount proof\n",
      v.values[0],v.values[1],v.values[2],v.values[3],v.values[4]);
    assert(v.values[0]>0&&v.values[MARVEL_GUID_ATTACK_INVALID]==0);
    free(rows);for(size_t i=0;i<4;i++)free((void*)blobs[i].data);return 0;
}
