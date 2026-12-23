/* HOST ONLY real original CharacterInfo payloads and actual native
 * HeroGrid art set data, no selected hero, native texture draw or EULA. */
#include "marvel_stage01_character_info.h"
#include "animdata.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes file(const char*p){FILE*f=fopen(p,"rb");assert(f);fseek(f,0,2);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(fread(b,1,n,f)==(size_t)n);fclose(f);return(MarvelCookedBytes){b,n};}
int main(int argc,char**argv)
{
 assert(argc==17);MarvelCookedBytes a=file(argv[1]);AnimSet set={0};assert(animDataParse(&set,(void*)a.data,a.size));
 assert(set.hdr->animCount==18&&set.hdr->paletteRows==0);
 const int bg=animFind(&set,"DropShadow"),rec=animFind(&set,"RecommendedShadow"),locked=animFind(&set,"Locked");
 assert(bg>=0&&rec>=0&&locked>=0);
 size_t lock_count=0;
 for(int i=2;i<argc;++i){
    MarvelCookedBytes bytes=file(argv[i]);MarvelStage01CharacterInfo c={0};MarvelCookedRoleField*fields=calloc(512,sizeof*fields);assert(fields);
    assert(marvel_stage01_character_info_decode(bytes,(uint64_t)i,100,fields,512,&c));
    char name[128];assert(c.internal_name.size<sizeof name&&c.internal_name.size);memcpy(name,c.internal_name.data,c.internal_name.size);name[c.internal_name.size]=0;
    int ix=animFind(&set,name);assert(ix>=0);
    const MarvelCookedRoleField*u=marvel_stage01_character_info_field(&c,"UnlockCondition");assert(u&&u->kind==MARVEL_ROLE_STRING);
    bool source_locked=u->value.text[0].size!=0; /* HOST fresh source constructor condition, no loaded user save */
    Animator anim;animatorInit(&anim,&set);assert(animatorRequireMarvelClip(&anim,(unsigned)ix));animatorSetAnim(&anim,ix);
    if(source_locked){assert(animatorRequireMarvelClip(&anim,(unsigned)locked));animatorSetAnim(&anim,locked);++lock_count;}
    assert(anim.anim==(source_locked?locked:ix)&&!animatorMarvelMessageFault(&anim));
    free(fields);free((void*)bytes.data);
 }
 assert(lock_count==4);
 puts("HOST actual HeroGrid native data 18 source clips: all 15 actual CharacterInfo.InternalName matched, original DropShadow/RecommendedShadow/Locked, four fresh-constructor lock paths; no guessed portrait or selection/context/consent.");
 animDataFree(&set);return 0;
}
