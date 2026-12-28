#include "cooked_stage01_actions.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static size_t casts,actions,chapters,voices;
static MarvelCookedCutsceneCast cast_rows[32];
static int lookup(MarvelCookedGuid id){for(size_t i=0;i<casts;i++)if(!memcmp(id.identity,cast_rows[i].id.identity,16))return (int)i;return -1;}
static bool cast(void *u,size_t i,const MarvelCookedCutsceneCast*c){(void)u;assert(i==casts++&&i<32);cast_rows[i]=*c;printf("cast %zu kind %d name %.*s object %.*s playerid %u\n",i,c->kind,(int)c->name.size,c->name.data,(int)c->game_object_name.size,c->game_object_name.data,c->player_id);return true;}
static bool chapter(void*u,size_t i,size_t n){(void)u;assert(i==chapters++);printf("chapter %zu n %zu\n",i,n);return true;}
static bool action(void*u,size_t i,size_t j,const MarvelCookedCutsceneAction*a){(void)u;++actions;printf("action %zu/%zu kind %d blocking %d cast %d",i,j,a->kind,a->blocking,lookup(a->kind==MARVEL_COOKED_CUT_PLAY_ANIMATION?a->u.animation.animation_cast:a->base_cast));if(a->kind==MARVEL_COOKED_CUT_SET_ACTIVE)printf(" active=%d",a->u.flag);if(a->kind==MARVEL_COOKED_CUT_TRANSLATE)printf(" duration=%g target=%d",a->u.translation.duration,lookup(a->u.translation.target_cast));if(a->kind==MARVEL_COOKED_CUT_WAIT)printf(" duration=%g",a->u.duration);puts("");return true;}
static bool voice(void*u,size_t i,size_t j,size_t k,const MarvelCookedVoice*v){(void)u;(void)i;(void)j;(void)k;(void)v;++voices;return true;}
static bool end(void*u,size_t i,MarvelCookedBytes b){(void)u;(void)i;(void)b;return true;}
static bool finish(void*u,bool wait){(void)u;printf("finish casts=%zu actions=%zu chapters=%zu voice_entries=%zu wait=%d\n",casts,actions,chapters,voices,wait);return true;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&n<1024*1024);assert(!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF);assert(!fclose(f));MarvelCookedActionIssue issue={0};MarvelCookedCutsceneOps ops={.cast=cast,.chapter_start=chapter,.action=action,.voice=voice,.chapter_end=end,.finish=finish};assert(marvel_cooked_cutscene_read((MarvelCookedBytes){b,(size_t)n},&ops,&issue)==MARVEL_COOKED_ACTION_OK);free(b);return 0;}
