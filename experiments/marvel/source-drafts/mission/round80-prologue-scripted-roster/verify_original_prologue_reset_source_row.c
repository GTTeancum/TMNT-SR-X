#include "cooked_stage_list.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
typedef struct Receipt { size_t count,found,ordinal; MarvelCookedStageRow row; } Receipt;
static bool stage(void*u,size_t n,const MarvelCookedStageRow*d){
 Receipt*r=u;assert(n==r->count);++r->count;
 if(marvel_cooked_string_equals(d->name,"Prologue")){r->ordinal=n;r->row=*d;++r->found;}
 return true;
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 assert(!fseek(f,0,SEEK_END));long size=ftell(f);assert(size>0&&!fseek(f,0,SEEK_SET));
 uint8_t*p=malloc((size_t)size);assert(p&&fread(p,1,(size_t)size,f)==(size_t)size&&!fclose(f));
 MarvelCookedBytes source={p,(size_t)size};Receipt r={0};MarvelCookedStageListIssue i={0};
 MarvelCookedStageListOps o={.ctx=&r,.stage=stage};
 assert(marvel_cooked_stage_list_read(source,&o,&i)==MARVEL_STAGE_LIST_OK);
 assert(r.count==16&&r.found==1&&r.ordinal==15);
 assert(r.row.game_stage&&r.row.challenge_count==0&&r.row.index==0&&r.row.skip_generic_intro_vo);
 assert(marvel_cooked_string_equals(r.row.intro,"Cutscenes\\PrologueIllustration\\Intro"));
 MarvelCookedBytes room={0};assert(r.row.room_count==1&&marvel_cooked_stage_room_at(&r.row,0,&room));
 assert(marvel_cooked_string_equals(room,"Level\\Scene2d\\LevelPrologue\\LevelPrologue"));
 printf("actual typed StageList rows=%zu Prologue source ordinal=%zu nonempty Intro; Prologue game_stage true, challenge_count0, Stage index0, skipGenericIntroVO true and actual room key verified\n",r.count,r.ordinal);
 free(p);return 0;
}
