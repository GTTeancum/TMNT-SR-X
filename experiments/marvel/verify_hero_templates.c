#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "cooked_stage01_roles.h"
typedef bool (*readhero)(MarvelCookedBytes,MarvelCookedObjectPrefix *,MarvelCookedRoleFieldFn,void *);
typedef struct Stats{size_t total,nova,web,spider,attack_refs;size_t list_count;bool duration,expected_attack,anim;} Stats;
static bool collect(void *ctx,const MarvelCookedRoleField*f){
 Stats *s=ctx;s->total++;
 if(!strcmp(f->owner,"Nova")){
  s->nova++;
  if(!strcmp(f->name,"NovaForceAttacks")&&f->kind==MARVEL_ROLE_LIST_COUNT)s->list_count=f->value.count;
  if(!strcmp(f->name,"NovaForceDuration")&&f->kind==MARVEL_ROLE_F32)s->duration=true;
 } else if(!strcmp(f->owner,"CharacterAttackInfo") && f->depth==1 && !strcmp(f->list[0],"NovaForceAttacks")){
  assert(f->kind==MARVEL_ROLE_GUID&&f->width==2);s->attack_refs++;
 } else if(!strcmp(f->owner,"WebUsingPlayer")){
  s->web++;
  if(!strcmp(f->name,"WebPullRopeTipGrazedAnimation")){
   assert(f->kind==MARVEL_ROLE_STRING&&marvel_cooked_string_equals(f->wire_type,"ParisSerializer.AnimationIDReadWriter"));s->anim=true;
  }
 } else if(!strcmp(f->owner,"Spiderman")){
  s->spider++;
  if(!strcmp(f->name,"WebPullDeliveredAttack")){
   assert(f->kind==MARVEL_ROLE_GUID&&f->width==2);s->expected_attack=true;
  }
 }
 return true;
}
static bool refuse(void *ctx,const MarvelCookedRoleField*f){(void)ctx;(void)f;return false;}
static void test_hero(const char* name,readhero fn,readhero wrong){
 char p[128];snprintf(p,sizeof p,"%s.body.decoded",name);FILE*f=fopen(p,"rb");assert(f);
 fseek(f,0,SEEK_END);long n=ftell(f);assert(n>0);fseek(f,0,SEEK_SET);uint8_t*b=malloc(n+1);assert(b);
 assert(fread(b,1,n,f)==(size_t)n);fclose(f);Stats s={0};MarvelCookedObjectPrefix pref={0}, original={.starts_active=true,.x=123.0f};
 assert(fn((MarvelCookedBytes){b,(size_t)n},&pref,collect,&s));
 if(!strcmp(name,"Nova"))assert(s.nova==2&&s.attack_refs==s.list_count&&s.duration);
 else assert(s.web==55&&s.spider==3&&s.expected_attack&&s.anim);
 printf("%s: full typed EOF %ld bytes, total visitor events=%zu, Nova_fields=%zu attacks=%zu WebUsingPlayer_fields=%zu Spiderman_fields=%zu\n",name,n,s.total,s.nova,s.attack_refs,s.web,s.spider);
 /* Fail closed on wrong type / trailing / truncated / rejected visitor; prefix commits only on success. */
 pref=original;s=(Stats){0};assert(!wrong((MarvelCookedBytes){b,(size_t)n},&pref,collect,&s));assert(pref.x==original.x&&pref.starts_active==original.starts_active&&s.total==0);
 pref=original;b[n]=0;assert(!fn((MarvelCookedBytes){b,(size_t)n+1},&pref,collect,&s));assert(pref.x==original.x&&pref.starts_active==original.starts_active);
 pref=original;assert(!fn((MarvelCookedBytes){b,(size_t)n-1},&pref,collect,&s));assert(pref.x==original.x&&pref.starts_active==original.starts_active);
 pref=original;assert(!fn((MarvelCookedBytes){b,(size_t)n},&pref,refuse,&s));assert(pref.x==original.x&&pref.starts_active==original.starts_active);
 puts("  wrong outer type/trailing/truncation/visitor refusal rejected; uncommitted prefix retained");
 free(b);
}
int main(void){test_hero("Nova",marvel_cooked_nova_template_read,marvel_cooked_spiderman_template_read);test_hero("Spiderman",marvel_cooked_spiderman_template_read,marvel_cooked_nova_template_read);return 0;}
