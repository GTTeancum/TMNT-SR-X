#include "cooked_stage01_actions.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static bool ca(void*x,size_t i,const MarvelCookedCutsceneCast*c){(void)x;printf("cast%zu kind%d\n",i,c->kind);return true;}
static bool cs(void*x,size_t i,size_t n){(void)x;printf("chapter%zu actions%zu\n",i,n);return true;}
static bool ac(void*x,size_t i,size_t j,const MarvelCookedCutsceneAction*a){(void)x;printf(" action%zu/%zu kind%d blocking%d\n",i,j,a->kind,a->blocking);if(a->kind==MARVEL_COOKED_CUT_PLAY_SFX)printf(" sound ID %.*s\n",(int)a->u.sound.size,a->u.sound.data);return true;}
static bool vo(void*x,size_t i,size_t j,size_t k,const MarvelCookedVoice*v){(void)x;(void)i;(void)j;(void)k;(void)v;return true;}
static bool ce(void*x,size_t i,MarvelCookedBytes n){(void)x;printf("chapter end%zu name %.*s\n",i,(int)n.size,n.data);return true;}
static bool fi(void*x,bool b){(void)x;printf("typed finish %d\n",b);return true;}
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);unsigned char*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));MarvelCookedCutsceneOps o={.cast=ca,.chapter_start=cs,.action=ac,.voice=vo,.chapter_end=ce,.finish=fi};MarvelCookedActionIssue e={0};MarvelCookedActionResult r=marvel_cooked_cutscene_read((MarvelCookedBytes){b,(size_t)n},&o,&e);printf("strict existing result%d at%zu tag %.*s\n",r,e.at,(int)e.unsupported_tag.size,e.unsupported_tag.data);free(b);return r==0?0:1;}
