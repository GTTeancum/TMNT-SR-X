#include "marvel_level01_source_class_rng.h"
#include <limits.h>
#include <string.h>
#ifdef TMNX_XBOX
#include <windows.h>
#else
#include <time.h>
#endif
static bool tick(uint32_t*out){
#ifdef TMNX_XBOX
    *out=(uint32_t)GetTickCount();return true;
#else
    struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))return false;*out=(uint32_t)((uint64_t)t.tv_sec*1000+t.tv_nsec/1000000);return true;
#endif
}
/* Legacy System.Random subtractive generator, original game's Framework
 * v4.7 RandomSeed.MasterRng constructor default Environment.TickCount.
 * Reference: Microsoft .NET Framework reference source random.cs (MIT).
 * Explicit wrapping arithmetic models CLR unchecked Int32 operations. */
static int32_t sub32(int32_t a,int32_t b){return (int32_t)((uint32_t)a-(uint32_t)b);}
static int32_t nonnegative(int32_t v){return v<0?(int32_t)((uint32_t)v+INT32_MAX):v;}
static uint32_t master_next_bytes(uint32_t bits)
{
    int32_t seed=(int32_t)bits;int32_t abs_seed=seed==INT32_MIN?INT32_MAX:seed<0?-seed:seed;
    int32_t a[56]={0},prev=sub32(161803398,abs_seed),next=1;a[55]=prev;
    for(int i=1;i<55;i++){int slot=(21*i)%55;a[slot]=next;next=nonnegative(sub32(prev,next));prev=a[slot];}
    for(int p=0;p<4;p++)for(int i=1;i<56;i++)a[i]=nonnegative(sub32(a[i],a[1+(i+30)%55]));
    uint32_t result=0;for(int j=0;j<4;j++){int v=sub32(a[1+j],a[22+j]);if(v==INT32_MAX)--v;v=nonnegative(v);a[1+j]=v;result|=((uint32_t)v&255u)<<(j*8);}return result;
}
static uint32_t source_guid_hash(MarvelCookedGuid g)
{
    /* MarvelCookedGuid textual order, actual default Guid.ToString D
     * canonical lower hex and dashes; source ParisMath hash IL. */
    static const char hex[]="0123456789abcdef";char t[36];size_t n=0;
    for(unsigned i=0;i<16;i++){if(i==4||i==6||i==8||i==10)t[n++]='-';t[n++]=hex[g.identity[i]>>4];t[n++]=hex[g.identity[i]&15];}
    uint32_t h[2]={352654597u,352654597u};for(unsigned i=0;i<n;i++)h[i&1]=h[i&1]*33u^(uint8_t)t[i];
    uint32_t result=h[0]+h[1]*1566083941u;return result?result:1;
}
static uint32_t draw(void*u,const char*site)
{
    MarvelLevel01SourceClassRng*r=u;
    if(!r||!r->attached||r->failed||!site||!r->owns_actual_class_scene(r->ctx,r->scene)||r->draws==UINT64_MAX){if(r)r->failed=true;return 0;}
    r->draws++;if(!strcmp(site,"BasicAnimatedGameObject.Reset"))r->basic_reset_draws++;
    return randomU32(&r->source_random);
}
bool marvel_level01_source_class_rng_prepare(MarvelLevel01SourceClassRng*r,Scene*s,MarvelSourceNewGuidOwner*g,void*ctx,bool(*owns)(void*,const Scene*))
{
    if(!r||r->attached||!s||s->randomOverride||s->randomUnrecorded||s->randomCtx||!g||!owns||!owns(ctx,s))return false;
    uint32_t m,t;MarvelCookedGuid guid;if(!tick(&m))return false;
    uint32_t bytes=master_next_bytes(m);if(!tick(&t)||!marvel_source_new_guid(g,&guid))return false;
    uint32_t hash=source_guid_hash(guid),seed=bytes^t^hash;
    memset(r,0,sizeof *r);r->scene=s;r->guid=g;r->ctx=ctx;r->owns_actual_class_scene=owns;
    r->master_tick=m;r->robust_tick=t;r->master_bytes=bytes;r->guid_hash=hash;r->seed=seed;randomSeed(&r->source_random,(int32_t)seed);
    r->attached=true;s->randomCtx=r;s->randomOverride=draw;return true;
}
bool marvel_level01_source_class_rng_owns(void*u,const Scene*s)
{
    MarvelLevel01SourceClassRng*r=u;return r&&r->attached&&!r->failed&&s==r->scene&&s->randomCtx==r&&s->randomOverride==draw&&!s->randomUnrecorded&&r->owns_actual_class_scene(r->ctx,s);
}
bool marvel_level01_source_class_rng_retire(MarvelLevel01SourceClassRng*r)
{
    if(!r||!r->attached||!r->scene||r->scene->randomCtx!=r||r->scene->randomOverride!=draw)return false;
    r->scene->randomCtx=NULL;r->scene->randomOverride=NULL;r->attached=false;return !r->failed;
}
