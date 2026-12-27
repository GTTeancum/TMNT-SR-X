#include "cooked_stage01_catalog.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>
typedef struct Trace { MarvelCookedSceneOps original; MarvelStage01TypedCatalog*c; const uint8_t*base; size_t row42,row50; } Trace;
static bool row(void*u,size_t i,const MarvelCookedObjectPrefix*p,MarvelCookedReader*r){
 Trace*t=u;size_t begin=r->at;bool ok=t->original.read_native_row(t->original.ctx,i,p,r);
 printf("row%zu reader %.*s name %.*s bounded=%zu offset=%zu %s\n",i,(int)p->reader_name.size,p->reader_name.data,(int)p->name.size,p->name.data,r->bytes.size,(size_t)(r->bytes.data-t->base),ok?"PASS":"FAIL");
 if(i==42){assert(ok&&r->at==r->bytes.size&&r->at>begin);const MarvelStage01TypedActor*a=t->c->objects+i;assert(a->type==MARVEL_COOKED_STAGE_BREAKABLE_SPAWNER);
 for(size_t j=0;j<a->field_count;++j){const MarvelCookedRoleField*f=t->c->fields+a->first_field+j;if(strcmp(f->owner,"BreakableSpawner")&&strcmp(f->name,"AnimationSet")&&strcmp(f->name,"PickupPath")&&strcmp(f->name,"PostDeathFXPath"))continue;
 printf("FIELD %s.%s ",f->owner,f->name);
 switch(f->kind){case MARVEL_ROLE_BOOL:printf("%d",f->value.flag);break;case MARVEL_ROLE_I32:printf("%d",f->value.intv[0]);break;case MARVEL_ROLE_F32:for(size_t k=0;k<f->width;k++)printf("%g ",f->value.floatv[k]);break;case MARVEL_ROLE_STRING:printf("%.*s",(int)f->value.text[0].size,f->value.text[0].data);break;default:break;}puts("");}
 ++t->row42;}
 if(i==50){assert(ok&&r->at==r->bytes.size&&r->at>begin);const MarvelStage01TypedActor*a=t->c->objects+i;
 assert(a->type==MARVEL_COOKED_STAGE_ENEMY_GRABBER);++t->row50;
 for(size_t j=0;j<a->field_count;++j){const MarvelCookedRoleField*f=t->c->fields+a->first_field+j;
 if(strcmp(f->name,"AnimationSet")&&strcmp(f->name,"GrabMultiHitAttack")&&strcmp(f->name,"ThrowAttack"))continue;
 printf("GRAB FIELD %s.%s ",f->owner,f->name);if(f->kind==MARVEL_ROLE_STRING)printf("%.*s",(int)f->value.text[0].size,f->value.text[0].data);else if(f->kind==MARVEL_ROLE_GUID)for(size_t k=0;k<16;k++)printf("%02x",f->value.guid[0].identity[k]);puts("");}}
 return ok;
}
static bool member(void*u,size_t i,MarvelCookedGuid d){Trace*t=u;return t->original.group_member(t->original.ctx,i,d);}
static bool group(void*u,size_t i,int32_t d,MarvelCookedBytes n,int32_t k){Trace*t=u;return t->original.group_complete(t->original.ctx,i,d,n,k);}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));MarvelStage01TypedCatalog c={.objects=calloc(1024,sizeof *c.objects),.object_capacity=1024,.fields=calloc(131072,sizeof *c.fields),.field_capacity=131072,.groups=calloc(1024,sizeof *c.groups),.group_capacity=1024,.members=calloc(16384,sizeof *c.members),.member_capacity=16384};assert(c.objects&&c.fields&&c.groups&&c.members);Trace t={.base=b,.c=&c};assert(marvel_stage01_typed_catalog_bind(&c,&t.original));MarvelCookedSceneOps ops={.ctx=&t,.read_native_row=row,.group_member=member,.group_complete=group};MarvelCookedSceneData s={0};bool ok=marvel_cooked_scene_read((MarvelCookedBytes){b,(size_t)n},&ops,&s);printf("strict Scene read=%d completed rows=%zu fields=%zu actual row42=%zu\n",ok,c.object_count,c.field_count,t.row42);assert(ok&&t.row42==1&&t.row50==1&&c.object_count==67&&c.field_count==9577);
 assert(marvel_stage01_typed_catalog_read(&c,(MarvelCookedBytes){b,(size_t)n},&s));
 assert(c.accepted_scene.data==b&&c.accepted_scene.size==(size_t)n&&c.object_count==67&&c.field_count==9577);
 printf("COMPLETE typed scene rows=%zu fields=%zu groups=%zu members=%zu base=%.*s playfield=%.*s hud=%.*s music=%.*s intro=%.*s\n",c.object_count,c.field_count,c.group_count,c.member_count,(int)s.base_scene.size,s.base_scene.data,(int)s.playfield.size,s.playfield.data,(int)s.hud.size,s.hud.data,(int)s.music.size,s.music.data,(int)s.music_intro.size,s.music_intro.data);
 size_t grabbers=0;for(size_t i=0;i<c.object_count;i++)if(c.objects[i].type==MARVEL_COOKED_STAGE_ENEMY_GRABBER)++grabbers;assert(grabbers==4);free(c.objects);free(c.fields);free(c.groups);free(c.members);free(b);return 0;}
