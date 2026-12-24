/* Actual exact original detached FallenHero source schema, no native
 * Actor2d class materialization or pool readiness. */
#include "cooked_stage01_roles.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Sink {size_t all;bool palette,anim,collision;int32_t palette_value;MarvelCookedBytes animation;int32_t box[4];} Sink;
static bool field(void*u,const MarvelCookedRoleField*f){Sink*s=u;++s->all;
 printf("%s.%s",f->owner,f->name);
 if(f->kind==MARVEL_ROLE_I32)for(size_t i=0;i<f->width;i++)printf(" %d",f->value.intv[i]);
 else if(f->kind==MARVEL_ROLE_BOOL)printf(" %d",f->value.flag);
 else if(f->kind==MARVEL_ROLE_RGBA)printf(" %u %u %u %u",f->value.rgba[0],f->value.rgba[1],f->value.rgba[2],f->value.rgba[3]);
 else if(f->kind==MARVEL_ROLE_STRING)printf(" %.*s",(int)f->value.text[0].size,f->value.text[0].data?(const char*)f->value.text[0].data:"");
 putchar('\n');
 if(!strcmp(f->owner,"FallenHero")&&!strcmp(f->name,"ShaderPaletteIndex")){if(s->palette||f->depth||f->kind!=MARVEL_ROLE_I32||f->width!=1)return false;s->palette=true;s->palette_value=f->value.intv[0];}
 if(!strcmp(f->owner,"AnimatedGameObject")&&!strcmp(f->name,"AnimationSet")){if(s->anim||f->depth||f->kind!=MARVEL_ROLE_STRING||f->width!=1)return false;s->anim=true;s->animation=f->value.text[0];}
 if(!strcmp(f->owner,"Actor2d")&&!strcmp(f->name,"CollisionBox")){if(s->collision||f->depth||f->kind!=MARVEL_ROLE_I32||f->width!=4)return false;s->collision=true;memcpy(s->box,f->value.intv,sizeof s->box);}
 return true;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
 Sink s={0};MarvelCookedObjectPrefix p;
 assert(marvel_cooked_fallen_hero_template_read((MarvelCookedBytes){b,(size_t)n},&p,field,&s)&&s.palette&&s.anim&&s.collision);
 printf("FallenHero strict source EOF %ld fields=%zu Animator=%.*s palette=%d collision=(%d,%d,%d,%d)\n",n,s.all,(int)s.animation.size,s.animation.data,s.palette_value,s.box[0],s.box[1],s.box[2],s.box[3]);
 printf("prefix properties=%.*s name=%.*s priority=%.*s initial=(%g,%g,%g) active=%d\n",(int)p.instance_properties.size,p.instance_properties.data,(int)p.name.size,p.name.data,(int)p.render_priority.size,p.render_priority.data,p.x,p.y,p.z,p.starts_active);
 s=(Sink){0};assert(!marvel_cooked_fallen_hero_template_read((MarvelCookedBytes){b,(size_t)n-1},&p,field,&s));free(b);return 0;}
