/* Host actual original source files: one CharacterInfo, exact named Animator
 * decoded original pair. No native draw texture or live game selection. */
#include "cooked_stage01_character_info.h"
#include "marvel_cooked_animator_palette_source.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {MarvelCookedBytes animator,name;} Info;
static bool field(void*u,const MarvelCookedRoleField*f){
 Info*t=u;if(f->depth||strcmp(f->owner,"CharacterInfo")||f->kind!=MARVEL_ROLE_STRING)return true;
 if(!strcmp(f->name,"AnimationSetPath")){if(t->animator.data)return false;t->animator=f->value.text[0];}
 if(!strcmp(f->name,"InternalName")){if(t->name.data)return false;t->name=f->value.text[0];}
 return true;
}
static MarvelCookedBytes readfile(const char*p){
 FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);rewind(f);
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);return (MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv){
 assert(argc==4);MarvelCookedBytes ci=readfile(argv[1]),anim=readfile(argv[3]);Info i={0};
 assert(marvel_cooked_character_info_read(ci,field,&i)&&i.animator.data&&i.name.data);
 assert(i.animator.size==strlen(argv[2]));for(size_t j=0;j<i.animator.size;j++)assert((i.animator.data[j]=='\\'?'/':i.animator.data[j])==(uint8_t)argv[2][j]);
 MarvelCookedAnimatorPaletteSource s={0};assert(marvel_cooked_animator_palette_source_read(anim,&s)&&s.palette_count&&s.clip_count&&s.frame_count);
 printf("%.*s %.*s decoded=%zu clips=%zu frames=%zu messages=%zu palettes=%zu textureCount=%zu base=%zu\n",
   (int)i.name.size,i.name.data,(int)i.animator.size,i.animator.data,anim.size,s.clip_count,s.frame_count,s.message_count,s.palette_count,s.texture_count,s.base_texture_count);
 for(size_t k=0;k<s.palette_count;k++)printf("  %zu %.*s\n",k,(int)s.palette_names[k].size,s.palette_names[k].data);
 marvel_cooked_animator_palette_source_release(&s);
 assert(!marvel_cooked_animator_palette_source_read((MarvelCookedBytes){anim.data,anim.size-1},&s)&&!s.source.data);
 free((void*)ci.data);free((void*)anim.data);return 0;
}
