#include "cooked_stage_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
typedef struct Proof {MarvelCookedStageRow rows[16];size_t count,children;} Proof;
static bool child(void*u,size_t stage,size_t ordinal,const MarvelCookedStageChallenge*c)
{Proof*p=u;(void)ordinal;if(stage!=p->count||!c)return false;++p->children;return true;}
static bool row(void*u,size_t i,const MarvelCookedStageRow*r)
{Proof*p=u;if(i!=p->count||i>=16)return false;p->rows[p->count++]=*r;return true;}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static bool token_list(const Proof*p,MarvelCookedBytes s,size_t*out)
{
 if(!s.size)return true;size_t start=0;
 for(size_t end=0;end<=s.size;++end)if(end==s.size||s.data[end]==','){
    MarvelCookedBytes t={s.data+start,end-start};size_t n=0;
    for(size_t i=0;i<p->count;++i)if(same(p->rows[i].name,t))++n;
    if(!t.size||n!=1)return false;
    ++*out;start=end+1;
 }
 return true;
}
int main(int argc,char**argv)
{
 if(argc!=2)return 2;FILE*f=fopen(argv[1],"rb");if(!f)return 2;
 if(fseek(f,0,SEEK_END))return 2;long n=ftell(f);if(n<=0||fseek(f,0,SEEK_SET))return 2;
 unsigned char*data=malloc((size_t)n);if(!data||fread(data,1,(size_t)n,f)!=(size_t)n||fgetc(f)!=EOF||fclose(f))return 2;
 Proof p={0};MarvelCookedStageListOps ops={.ctx=&p,.challenge=child,.stage=row};
 bool ok=marvel_cooked_stage_list_read((MarvelCookedBytes){data,(size_t)n},&ops,NULL)==MARVEL_STAGE_LIST_OK&&p.count==16&&p.children==45;
 size_t next=0,prereq=0,prologue=0,game=0,stage_names=0;
 for(size_t i=0;i<p.count&&ok;++i){
    MarvelCookedStageRow*r=p.rows+i;
    if(r->game_stage)++game;
    if(marvel_cooked_string_equals(r->name,"Prologue"))++prologue;
    else if(r->name.size==7&&!memcmp(r->name.data,"Stage",5)&&r->name.data[5]>='0'&&r->name.data[5]<='9'&&r->name.data[6]>='0'&&r->name.data[6]<='9')++stage_names;
    else ok=false;
    for(size_t j=0;j<i;++j)if(same(r->name,p.rows[j].name)||r->index==p.rows[j].index)ok=false;
    if(!token_list(&p,r->next_stages,&next)||!token_list(&p,r->prerequisites,&prereq))ok=false;
 }
 ok=ok&&prologue==1&&stage_names==15;
 printf("strict original typed source rows=%zu game=%zu stage names=%zu prologue=%zu child rows=%zu next tokens=%zu prerequisite tokens=%zu verified=%d\n",
   p.count,game,stage_names,prologue,p.children,next,prereq,ok);
 free(data);return ok?0:1;
}
