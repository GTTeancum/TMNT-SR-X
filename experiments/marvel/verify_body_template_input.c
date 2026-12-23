#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "marvel_stage01_body_template_input.h"
static MarvelCookedBytes key(const char *s) {return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static void line(FILE *f,char *s,size_t cap){assert(fgets(s,(int)cap,f)); s[strcspn(s,"\r\n")]=0;}
static void test(const char *name){
 char p[200],template_key[128],animator_key[128];
 snprintf(p,sizeof p,"%s.character-prefix-keys.txt",name);FILE*f=fopen(p,"rb");assert(f);line(f,template_key,sizeof template_key);line(f,animator_key,sizeof animator_key);fclose(f);
 snprintf(p,sizeof p,"%s.body.decoded",name);f=fopen(p,"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);assert(n>0);fseek(f,0,SEEK_SET);
 uint8_t*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n);fclose(f);
 MarvelCookedRoleField fields[256]={0};
 MarvelStage01BodySource src={.actor_template_key=key(template_key),.character_animator_key=key(animator_key),.payload={b,(size_t)n}};
 MarvelStage01BodyInput d={0};
 assert(marvel_stage01_body_input_decode(&src,fields,256,&d));
 assert(d.decoded&&d.source.payload.data==b&&d.field_count>0);
 printf("%s descriptor exact typed body %ld bytes fields=%zu, CollisionBox %d,%d,%d,%d\n",name,n,d.field_count,d.collision_box[0],d.collision_box[1],d.collision_box[2],d.collision_box[3]);
 for(size_t i=0;i<MARVEL_STAGE01_CHARACTER_INIT_CLIPS;++i)
  printf("%s clip[%zu]=%.*s\n",name,i,(int)d.character_clips[i].size,d.character_clips[i].data?(const char*)d.character_clips[i].data:"");
 printf("%s shadow type=%d, hasShadow=%d, movement %.5g/%.5g, webPull=%d\n",name,d.shadow_type,d.has_shadow,d.walk_speed,d.run_speed,d.web_pull_can_activate);
 MarvelStage01BodyLease l={0}; /* host has no real native ownership/resources */
 assert(!marvel_stage01_body_input_bind_lease(&d,NULL,0,&l));
 assert(!marvel_stage01_body_input_lease_matches(&l,&d,1,1,src.actor_template_key));
 MarvelStage01BodyInput refuse=d;
 MarvelStage01BodySource wrong=src;wrong.character_animator_key=key("not original");
 assert(!marvel_stage01_body_input_decode(&wrong,fields,256,&refuse));
 assert(refuse.source.payload.data==b&&refuse.decoded);
 assert(!marvel_stage01_body_input_decode(&src,fields,1,&refuse));
 printf("%s refused missing native owner/lease, wrong independent animator key, insufficient typed staging\n",name);
 free(b);
}
int main(void){test("Nova");test("Spiderman");return 0;}
