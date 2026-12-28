#include "marvel_fmod_logo_source_file.h"
#include "marvel_dotemu_logical_tick.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static bool newid(void*u,uint64_t*out){*out=++*(uint64_t*)u;return true;}
static bool changed(void*u){++*(unsigned*)u;return true;}
static void read_exact(const char*p,uint8_t*b,size_t n){FILE*f=fopen(p,"rb");assert(f&&fread(b,1,n,f)==n&&fgetc(f)==EOF);fclose(f);}
int main(int argc,char**argv){
 assert(argc==3);uint8_t raw[16971];uint8_t*d=malloc(975654);assert(d);
 read_exact(argv[1],raw,sizeof raw);MarvelCookedBytes b={0};assert(marvel_fmod_logo_source_file_decode((MarvelCookedBytes){raw,sizeof raw},d,975654,&b));
 for(size_t i=0;i<sizeof raw;i+=113){MarvelCookedBytes z={0};assert(!marvel_fmod_logo_source_file_decode((MarvelCookedBytes){raw,i},d,975654,&z));}
 MarvelCookedBytes z={0};assert(!marvel_fmod_logo_source_file_decode((MarvelCookedBytes){raw,sizeof raw},d,975653,&z));raw[101]^=1;assert(!marvel_fmod_logo_source_file_decode((MarvelCookedBytes){raw,sizeof raw},d,975654,&z));free(d);
 uint8_t db[5673];read_exact(argv[2],db,sizeof db);MarvelDotemuSourceAnimator source={0};uint64_t ids=0;assert(marvel_dotemu_source_animator_read_fields(&source,(MarvelCookedBytes){db,sizeof db},&ids,newid));
 MarvelOriginalLogoAnimatorState a={.dotemu_data=&source,.speed=1,.cycle_last=true,.visible=true};unsigned gates=0;
 assert(marvel_dotemu_logical_tick(&a,&source,0,&gates,changed)&&a.frame==1&&a.changed&&gates==1);
 a.visible=false; /* Third static source hides SAME logical Animator */
 for(int i=2;i<=120;i++)assert(marvel_dotemu_logical_tick(&a,&source,100,&gates,changed)&&a.frame==i&&a.changed&&!a.visible);
 assert(marvel_dotemu_logical_tick(&a,&source,100,&gates,changed)&&a.finished&&!a.changed&&a.frame==120&&!a.visible);
 assert(marvel_dotemu_logical_tick(&a,&source,100,&gates,changed)&&a.frame==0&&a.changed&&!a.visible&&a.looped_once&&gates==121&&a.time==0&&!source.initialized);
 assert(!marvel_dotemu_logical_tick(&a,&source,-1,&gates,changed));a.paused=true;assert(!marvel_dotemu_logical_tick(&a,&source,1,&gates,changed));a.paused=false;source.initialized=true;assert(!marvel_dotemu_logical_tick(&a,&source,1,&gates,changed));
 puts("PASS exact original static fmod-logo raw/decoded RGBA8/EOF/pixels, 121-source-frame Dotemu logical Tick continues while hidden, same timeline; host source only");return 0;
}
