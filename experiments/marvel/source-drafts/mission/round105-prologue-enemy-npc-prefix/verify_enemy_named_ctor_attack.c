/* Actual cooked source and genuine native AttackList mounting, but
 * explicitly host-only source owner callbacks. No actual process
 * singleton, scene constructor, source pool or guest activation. */
#include "marvel_native_attack_owner.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {MarvelCookedBytes attacks,settings,name;MarvelNativeAttackOwner*owner;size_t visits;bool allow,wrong;} Fixture;
static MarvelCookedBytes read_file(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);
 void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};
}
static bool source_owns(void*u,MarvelCookedBytes a,MarvelCookedBytes s,uint64_t g){
 Fixture*f=u;return a.data==f->attacks.data&&a.size==f->attacks.size&&s.data==f->settings.data&&s.size==f->settings.size&&g==17;
}
static bool no_pool(void*u,MarvelCookedBytes p,int32_t n,bool persist){
 (void)u;(void)p;(void)n;(void)persist;assert(!"Normal named row must not invent pool request");return false;
}
static bool owns_name(void*u,const MarvelNativeAttackOwner*o,MarvelCookedBytes name){
 Fixture*f=u;return f->allow&&o==f->owner&&name.data==f->name.data&&name.size==f->name.size;
}
static bool predicate(void*u,const MarvelCookedAttackOccurrence*a,bool*out){
 Fixture*f=u;assert(a==f->owner->rows+f->visits&&a->source_ordinal==f->visits);++f->visits;
 *out=f->wrong||(a->row.name.size==f->name.size&&!memcmp(a->row.name.data,f->name.data,f->name.size));return true;
}
int main(int argc,char**argv){
 assert(argc==3);MarvelNativeAttackOwner o={0};Fixture f={.attacks=read_file(argv[1]),.settings=read_file(argv[2]),.owner=&o};
 assert(marvel_native_attack_owner_prepare(&o,f.attacks,f.settings)&&o.catalog.count==576&&o.list.count==576);
 MarvelNativeAttackOwnerOps own={.ctx=&f,.owns_original_globals=source_owns,.add_original_fx_pool=no_pool,.owns_registered_fx_pool=no_pool};
 assert(marvel_native_attack_owner_publish_source(&o,&own,17)&&!o.init_complete);
 static const uint8_t target[]="BurningEnemyDetonation";
 f.name=(MarvelCookedBytes){target,sizeof target-1};
 MarvelOriginalAttackGetterOps reached={.ctx=&f,.owns_reached_name=owns_name};
 const AttackStats*row=NULL;size_t n=SIZE_MAX;
 assert(!marvel_native_attack_owner_read_named_predicate_reached(&o,f.name,&reached,predicate,&f,&n,&row)&&!f.visits);
 f.allow=true;f.wrong=true;
 assert(!marvel_native_attack_owner_read_named_predicate_reached(&o,f.name,&reached,predicate,&f,&n,&row)&&f.visits==1);
 f.visits=0;f.wrong=false;
 assert(marvel_native_attack_owner_read_named_predicate_reached(&o,f.name,&reached,predicate,&f,&n,&row));
 static const uint8_t id[]={0x85,0x40,0x4e,0x4c,0x7a,0xcf,0x49,0x90,0x88,0xad,0x13,0x1f,0xbf,0x01,0xa3,0x16};
 assert(n==574&&row==&o.list.attacks[n]&&f.visits==575&&o.rows[n].row.kind==MARVEL_ATTACK_MELEE&&
 !memcmp(o.rows[n].row.id.identity,id,sizeof id)&&marvel_cooked_string_equals(o.rows[n].row.damage_type,"Normal"));
 MarvelAttackEmissionObservation edge;assert(marvel_attack_lineage_verify_occurrence(&o.lineage,n,row,&edge)==MARVEL_ATTACK_LINEAGE_OK&&edge.source_ordinal==574);
 static const uint8_t absent[]="nonmatching fixture name";f.name=(MarvelCookedBytes){absent,sizeof absent-1};f.visits=0;
 assert(marvel_native_attack_owner_read_named_predicate_reached(&o,f.name,&reached,predicate,&f,&n,&row)&&f.visits==576&&n==SIZE_MAX&&!row);
 assert(!o.init_complete&&!o.setup_loaded);
 marvel_native_attack_owner_release(&o);free((void*)f.attacks.data);free((void*)f.settings.data);
 puts("actual typed 576/native lineage, exact named source Find 575 predicate rows then actual row574 Normal Init path (no pool), wrong/unauthorized predicate refused, missing fixture Find576 returns null; host source owner only, no actual process singleton or gameplay");
}
