#include "marvel_native_attack_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes read_file(const char*p){
 FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 return (MarvelCookedBytes){b,(size_t)n};
}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes a=read_file(argv[1]),g=read_file(argv[2]);MarvelNativeAttackOwner o={0};
 assert(marvel_native_attack_owner_prepare(&o,a,g));assert(o.catalog.count==576&&o.list.count==576&&o.mounted_exact);
 size_t kinds[5]={0},slowed=0,hold=0,missing=0,wrong=0,longname=0;
 for(size_t i=0;i<o.catalog.count;i++){
  const MarvelCookedAttackOccurrence*r=&o.rows[i];const AttackStats*n=&o.list.attacks[i];
  if(r->row.name.size>=sizeof n->name){assert(!n->name[0]);longname++;}
  else assert(strlen(n->name)==r->row.name.size&&!memcmp(n->name,r->row.name.data,r->row.name.size));
  assert(n->damageType==INT32_MIN&&n->damage==r->row.damage&&n->damagePlayer==r->row.damage_player);
  MarvelAttackEmissionObservation p;
  assert(marvel_attack_lineage_verify_occurrence(&o.lineage,i,n,&p)==MARVEL_ATTACK_LINEAGE_OK&&p.source_ordinal==r->source_ordinal);
  ++kinds[r->row.kind];const MarvelCookedDamageType*d=NULL;
  for(size_t j=0;j<o.damage_count;j++)if(same(r->row.damage_type,o.damages[j].name))d=o.damages+j;
  if(!d){if(r->row.damage_type.size)missing++;continue;}
  if(d->slowed_fx.size)slowed++;
  if(d->cosmic_hold_fx.size)hold++;
  if(n->attackerEffect==INT32_MIN)wrong++;
 }
 printf("Actual retained native TATK identity mount: %d rows %zu bytes classes base/melee/enemy/player/projectile %zu/%zu/%zu/%zu/%zu\n",
 o.list.count,o.bytes,kinds[0],kinds[1],kinds[2],kinds[3],kinds[4]);
 printf("Actual typed GameSettings %zu damage, %zu knockdown; eager Init potential SlowedFX AddPool=%zu CosmicHoldFX=%zu missing nonempty type=%zu unsupported native armor=%zu\n",
 o.damage_count,o.knockdown_count,slowed,hold,missing,wrong);
 assert(slowed+hold==43&&o.fx_requirement_count==3);
 printf("Actual immutable live-proof closure deduplicates %zu source AddPool requirements to %zu exact key/size/persistent tuples; original Init still visits every source row.\n",slowed+hold,o.fx_requirement_count);
 assert(!marvel_native_attack_owner_still_live(&o));assert(!marvel_native_attack_owner_init(&o,NULL,0));
 printf("Unrepresentable native fixed names=%zu, exact full names retained in typed catalog; no truncation.\n",longname);
 printf("No actual pool/launch owner, Init/ref access unavailable. Combat fields sentinel; no stock behavior enabled.\n");
 marvel_native_attack_owner_release(&o);free((void*)a.data);free((void*)g.data);
 return 0;
}
