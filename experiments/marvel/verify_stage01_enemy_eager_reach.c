/* Actual source attack rows + exact native animator parsed source geometry.
 * Not an actor Init or live resource proof. Test first-Init source flags=2
 * and verifies actual 211 typed enemy authored equipment absence. */
#include "marvel_stage01_enemy_eager_reach.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p)
{
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};
}
static const MarvelCookedAttackRow*by_guid(const MarvelCookedAttackCatalog*c,MarvelCookedGuid id)
{
 for(size_t n=0;n<c->count;++n)if(!memcmp(c->occurrences[n].row.id.identity,id.identity,16))return &c->occurrences[n].row;
 return NULL;
}
static bool projectile(void*u,const MarvelCookedProjectileStep*p,const MarvelCookedAttackRow**out)
{
 const MarvelCookedAttackRow*r=by_guid(u,p->derived_id);
 *out=r&&r->kind==MARVEL_ATTACK_PROJECTILE?r:NULL;return true;
}
static bool equip(void*u,MarvelCookedBytes k,MarvelCookedBytes*out)
{(void)u;(void)k;*out=(MarvelCookedBytes){0};return true;}
int main(int argc,char**argv)
{
 assert(argc==4);MarvelCookedBytes scene=file(argv[1]),attack=file(argv[2]);
 MarvelStage01TypedCatalog c={.object_capacity=500,.field_capacity=70000,.group_capacity=500,.member_capacity=1000};
 c.objects=calloc(c.object_capacity,sizeof *c.objects);c.fields=calloc(c.field_capacity,sizeof *c.fields);
 c.groups=calloc(c.group_capacity,sizeof *c.groups);c.members=calloc(c.member_capacity,sizeof *c.members);
 MarvelCookedSceneData s;assert(marvel_stage01_typed_catalog_read(&c,scene,&s));
 MarvelCookedAttackOccurrence*rows=calloc(1000,sizeof *rows);MarvelCookedAttackCatalog attacks;
 assert(marvel_cooked_attack_catalog_read(attack,rows,1000,&attacks));
 MarvelStage01EnemyReachOps ops={&attacks,equip,projectile};
 AnimSet sets[16]={0};char keys[16][200]={{0}};size_t nsets=0,actors=0,checked=0,nonempty=0,body=0,death=0,burn=0;
 for(size_t i=0;i<c.object_count;++i){
    const MarvelStage01TypedActor*a=c.objects+i;
    const MarvelCookedRoleField*melee=marvel_stage01_typed_scalar(&c,a,"Enemy","MeleeAttacks");
    if(!melee)continue;
    ++actors;
    const MarvelCookedRoleField*e=marvel_stage01_typed_scalar(&c,a,"Character","EquipmentAnimationSet");
    const MarvelCookedRoleField*p=marvel_stage01_typed_scalar(&c,a,"Character","EquipmentAnimationPairs");
    assert(e&&p&&e->kind==MARVEL_ROLE_STRING&&e->value.text[0].size==0&&p->kind==MARVEL_ROLE_LIST_COUNT&&p->value.count==0);
    const MarvelCookedRoleField*k=marvel_stage01_typed_scalar(&c,a,"AnimatedGameObject","AnimationSet");assert(k&&k->kind==MARVEL_ROLE_STRING);
    char path[200];assert(k->value.text[0].size+10<sizeof path);
    int n=snprintf(path,sizeof path,"anim/%.*s.anm",(int)k->value.text[0].size,k->value.text[0].data);assert(n>0&&(size_t)n<sizeof path);
    for(char*z=path;*z;++z)if(*z=='\\')*z='/';
    size_t q=0;for(;q<nsets;++q)if(!strcmp(keys[q],path))break;
    if(q==nsets){assert(nsets<16);strcpy(keys[q],path);char full[1024];assert(snprintf(full,sizeof full,"%s/%s",argv[3],path)>0);
        MarvelCookedBytes raw=file(full);assert(animDataParse(sets+q,(void*)raw.data,raw.size));++nsets;}
    for(size_t j=0;j<a->field_count;++j){
      const MarvelCookedRoleField*f=c.fields+a->first_field+j;
      if(f->depth==0&&f->kind==MARVEL_ROLE_GUID&&f->width==3&&!strcmp(f->owner,"Enemy")){
        const MarvelCookedAttackRow*r=by_guid(&attacks,f->value.guid[2]);
        if(r){if(!strcmp(f->name,"BodyAttack"))++body;else if(!strcmp(f->name,"DeathExplosionAttack"))++death;else if(!strcmp(f->name,"BurnDetonationAttackID"))++burn;}
      }
      if(f->depth!=2||f->index[1]!=0||strcmp(f->owner,"CharacterAttackInfo")||strcmp(f->name,"AttackID"))continue;
      assert(f->kind==MARVEL_ROLE_GUID&&f->width==2);
      const MarvelCookedAttackRow*r=by_guid(&attacks,f->value.guid[1]);assert(r);
      if(r->kind<MARVEL_ATTACK_MELEE||r->kind>MARVEL_ATTACK_PLAYER)continue;
      Rect reach;Range depth;assert(marvel_stage01_enemy_attack_reach(r,sets+q,NULL,2,&ops,&reach,&depth));
      ++checked;if(!rectIsEmpty(reach))++nonempty;
      unsigned layers=0;assert(marvel_stage01_enemy_available_layers(!strcmp(f->list[0],"RangedAttacks"),true,reach,16,90,200,&layers)&&layers);
      assert(depth.min==r->depth[0]&&depth.max==r->depth[1]);
    }
 }
 assert(actors==211&&checked>0&&nonempty>0);
 printf("%zu original enemy rows, %zu native sets, %zu actual first-attack geometries, %zu nonempty, zero equipment deps; original resolved DeathExplosion=%zu Body=%zu Burn=%zu; no live combat.\n",actors,nsets,checked,nonempty,death,body,burn);
 for(size_t i=0;i<nsets;++i)animDataFree(sets+i);
 free(rows);free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)scene.data);free((void*)attack.data);
}
