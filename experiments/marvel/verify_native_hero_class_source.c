/* Actual independent original CharacterInfo / loose Actor2d typed join.
 * No runtime identities, selected player, native leases or physical bodies. */
#include "marvel_stage01_native_hero_class.h"
#include "cooked_stage01_character_info.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct CI {MarvelCookedBytes name,key,anim;unsigned seen;} CI;
static bool visit(void*u,const MarvelCookedRoleField*f){CI*c=u;MarvelCookedBytes*d=NULL;unsigned bit=0;if(f->depth)return true;
 if(!strcmp(f->name,"InternalName")){d=&c->name;bit=1;}else if(!strcmp(f->name,"ActorTemplate")){d=&c->key;bit=2;}else if(!strcmp(f->name,"AnimationSetPath")){d=&c->anim;bit=4;}
 if(d){if((c->seen&bit)||f->kind!=MARVEL_ROLE_STRING||f->width!=1||!f->value.text[0].size)return false;c->seen|=bit;*d=f->value.text[0];}return true;}
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};}
int main(int argc,char**argv){assert(argc==17);bool seen[MARVEL_BODY_TEMPLATE_CLASS_COUNT]={0};size_t total=0,web=0,states=0,bindings=0;
 for(int i=2;i<argc;i++){
  MarvelCookedBytes ci=file(argv[i]);CI c={0};assert(marvel_cooked_character_info_read(ci,visit,&c)&&c.seen==7);
  char p[512];int l=snprintf(p,sizeof p,"%s/%.*s.decoded",argv[1],(int)c.name.size,c.name.data);assert(l>0&&(size_t)l<sizeof p);
  MarvelCookedBytes payload=file(p);MarvelStage01BodySource src={.actor_template_key=c.key,.character_animator_key=c.anim,.payload=payload};
  MarvelCookedRoleField fields[512];MarvelStage01BodyInput b;
  assert(marvel_stage01_body_input_decode(&src,fields,512,&b)&&b.type<MARVEL_BODY_TEMPLATE_CLASS_COUNT&&!seen[b.type]&&b.decoded);seen[b.type]=true;total+=b.field_count;
  const MarvelNativeHeroClassSpec*spec=marvel_native_hero_class_spec(&b);assert(spec&&spec->state_count>=41&&spec->state_count<=46&&spec->action_buffers==(b.is_web_using?10u:8u));states+=spec->state_count;
  Player players[4]={0};MarvelNativeHeroStateBinding binds[4][MARVEL_NATIVE_HERO_MAX_STATES]={0};
  for(size_t j=0;j<4;j++){players[j].c.state=255;assert(marvel_native_hero_bind_states(spec,players+j,binds[j],MARVEL_NATIVE_HERO_MAX_STATES));
    assert(marvel_native_hero_owns_states(spec,players+j,binds[j],MARVEL_NATIVE_HERO_MAX_STATES));
    assert(!marvel_native_hero_owns_states(spec,players+(j+1)%4,binds[j],MARVEL_NATIVE_HERO_MAX_STATES));bindings+=spec->state_count;}
  printf(" type %s original state delegates %u action buffers %u ",spec->actual_type,spec->state_count,spec->action_buffers);

  if(b.has_web_rope){++web;printf(" rope %.*s active=%d",(int)b.web_rope_key.size,b.web_rope_key.data,b.web_pull_can_activate);}
  printf(" %.*s actual class=%d fields=%zu web_using=%d rope=%d collision=%d,%d,%d,%d\n",(int)c.name.size,c.name.data,b.type,b.field_count,b.is_web_using,b.has_web_rope,b.collision_box[0],b.collision_box[1],b.collision_box[2],b.collision_box[3]);
  MarvelStage01BodySource wrong=src;wrong.character_animator_key=(MarvelCookedBytes){(const uint8_t*)"Wrong",5};assert(!marvel_stage01_body_input_decode(&wrong,fields,512,&b));
  wrong=src;wrong.payload.size--;assert(!marvel_stage01_body_input_decode(&wrong,fields,512,&b));free((void*)payload.data);free((void*)ci.data);
 }
 assert(web==3);printf("Original source state inventory %zu / host four-owner binding checks %zu; no real detached Init or guest.\n",states,bindings);printf("All15 CharacterInfo/body independent original source joins, %zu typed fields, %zu source rope classes; no pool or allocation\n",total,web);}
