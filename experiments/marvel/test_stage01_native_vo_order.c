/* Actual decoded source asset stdin; only explicit test receiver rows and
 * source-ID/index test mapping. Not live audio or selected roster. */
#include "marvel_stage01_native_vo.h"
#include <stdio.h>
#include <string.h>
static uint8_t payload[65536];
static MarvelNYCutCast casts[128];static MarvelNYCutChapter chapters[32];
static MarvelNYCutAction actions[256];static MarvelCookedVoice voices[128];
static const MarvelCookedVoice *list;static size_t count,requested;
static bool alive_mode;
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.size==b.size&&(!a.size||!memcmp(a.data,b.data,a.size));}
static bool rows(void *ctx,bool alive,MarvelStage01VOCharacter *out,size_t cap,size_t *n)
{
    (void)ctx;if(alive!=alive_mode||cap<count)return false;
    for(size_t i=0;i<count;++i)out[i]=(MarvelStage01VOCharacter){.character_info=i+1,.active=true,.ko=i==0};
    *n=count;return true;
}
static bool character(void *ctx,MarvelCookedBytes key,MarvelStage01Id *out)
{
    (void)ctx;
    for(size_t i=0;i<count;++i)if(same(key,list[i].character)){*out=i+1;return true;}
    return false;
}
static bool sound(void *ctx,MarvelCookedBytes key,int32_t *out)
{
    (void)ctx;
    for(size_t i=0;i<count;++i)if(same(key,list[i].sound)){*out=(int32_t)(100+i);return true;}
    return false;
}
static bool choose(void *ctx,int32_t min,int32_t max,int32_t *out)
{
    (void)ctx;
    if(min!=0||max<0||requested>(size_t)max)return false;
    *out=(int32_t)requested;return true;
}
int main(void)
{
    size_t n=fread(payload,1,sizeof payload,stdin);MarvelNYCutProgram p={0};MarvelCookedActionIssue issue;
    MarvelNYCutBuffers b={casts,chapters,actions,128,32,256};
    if(!n||!feof(stdin)||!marvel_ny_cut_program_read_complete((MarvelCookedBytes){payload,n},&b,voices,128,&p,&issue))return 1;
    MarvelStage01VOOps o={NULL,rows,character,sound,choose};
    MarvelStage01VOCharacter available[128];int32_t scratch[128],want[128],actual;
    for(size_t i=0;i<p.action_count;++i)if(p.actions[i].authored.kind==MARVEL_COOKED_CUT_VO_FROM_LIST) {
        list=p.voices+p.actions[i].first_voice;count=p.actions[i].authored.u.voices.count;
        for(unsigned mode=0;mode<2;++mode) {
            alive_mode=mode!=0;size_t eligible=0;
            for(size_t j=0;j<count;++j) {
                MarvelStage01Id id;int32_t index;
                if(!character(NULL,list[j].character,&id)||!sound(NULL,list[j].sound,&index))return 2;
                if(!alive_mode||id!=1)want[eligible++]=index;
            }
            for(requested=0;requested<(eligible?eligible:1);++requested) {
                if(!marvel_stage01_vo_choose(&o,list,count,alive_mode,available,128,scratch,128,&actual)||
                    actual!=(eligible?want[requested]:-1))return 3;
            }
        }
        printf("actual source VO order (%zu entries); selected vs alive filtering, inclusive candidates and no-eligible -1 checked\n",count);
    }
    return 0;
}
