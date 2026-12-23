#include "marvel_original_audio_smart_random.h"
#include <string.h>
#include <stdio.h>
#ifdef TMNX_XBOX
#include <windows.h>
#endif
static bool entropy(uint32_t*out)
{
#ifdef TMNX_XBOX
    /* Original independent nondeterministic source AUDIO selection does not
     * consume ParisMath._random. Xbox has no host /dev/urandom; use actual
     * high-resolution performance and wall clock values for variation. */
    LARGE_INTEGER q;FILETIME t;if(!QueryPerformanceCounter(&q))return false;
    GetSystemTimeAsFileTime(&t);uint32_t v=(uint32_t)q.QuadPart^(uint32_t)(q.QuadPart>>32)^t.dwLowDateTime^t.dwHighDateTime^GetTickCount();
    v^=v>>16;v*=0x7feb352du;v^=v>>15;v*=0x846ca68bu;v^=v>>16;*out=v;return true;
#else
    FILE*f=fopen("/dev/urandom","rb");if(!f)return false;bool ok=fread(out,sizeof *out,1,f)==1;fclose(f);return ok;
#endif
}
bool marvel_original_audio_smart_random_prepare(MarvelOriginalSmartRandom*r,const MarvelOriginalLayerCatalog*c,MarvelCookedBytes name)
{
    if(!r||r->prepared||!c||!c->accepted)return false;
    MarvelOriginalLayerPlan p;if(!marvel_original_layer_find(c,name,&p)||p.alternatives!=4)return false;
    uint32_t seed;if(!entropy(&seed))return false;
    for(unsigned j=0;j<p.alternatives;j++){MarvelOriginalLayerRow a;if(!marvel_original_layer_read_row(c,&p,p.direct+j,&a)||a.weight!=25.f)return false;}
    memset(r,0,sizeof *r);r->catalog=c;r->generation=c->catalog->generation;r->count=p.alternatives;r->last=-1;
    memcpy(r->event,p.event.guid,16);memcpy(r->playlist,p.playlist,16);randomSeed(&r->independent,(int32_t)seed);r->prepared=true;return true;
}
bool marvel_original_audio_smart_random_choose(MarvelOriginalSmartRandom*r,const MarvelOriginalLayerPlan*p,unsigned*out)
{
    if(!r||!r->prepared||!r->catalog||!r->catalog->accepted||r->generation!=r->catalog->catalog->generation||!p||!out||
       p->alternatives!=r->count||memcmp(p->event.guid,r->event,16)||memcmp(p->playlist,r->playlist,16)||r->visits==UINT64_MAX)return false;
    uint32_t all=(1u<<r->count)-1,eligible=all&~r->used;
    if(!eligible){r->used=0;eligible=all;if(r->last>=0)eligible&=~(1u<<r->last);}
    unsigned count=0;for(unsigned j=0;j<r->count;j++)if(eligible&(1u<<j))count++;if(!count)return false;
    /* Independent real audio uniform integer via rejection, no modulo bias.
     * Source shuffle semantics, not exact proprietary PRNG sequence. */
    uint64_t limit=(UINT64_C(0x100000000)/count)*count;uint32_t v;do{v=randomU32(&r->independent);}while((uint64_t)v>=limit);
    unsigned pick=v%count;
    for(unsigned j=0;j<r->count;j++)if(eligible&(1u<<j)){if(!pick){*out=j;r->used|=1u<<j;r->last=(int)j;r->visits++;return true;}pick--;}
    return false;
}
