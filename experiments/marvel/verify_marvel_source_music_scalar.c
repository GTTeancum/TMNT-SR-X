/* Host-only actual original source music scalar and native queue boundary
 * test. No frontend context, no guest/production DSP claim. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_audio_scoped_music.h"
#include "marvel_stage01_product_level_format.h"
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes readfile(const char*name)
{
    FILE*f=fopen(name,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);
    assert(n>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    return (MarvelCookedBytes){b,(size_t)n};
}
typedef struct {uint8_t catalog[32],mix[32];MarvelOriginalAudioVolumes volumes;} HostSource;
static bool authority(void*ctx,uint64_t gen,MarvelCookedBytes got,MarvelCookedBytes settings)
{
    uint8_t sha[32];marvel_product_sha256(got.data,got.size,sha);
    return gen==1&&settings.data&&settings.size&&!memcmp(sha,((HostSource*)ctx)->catalog,32);
}
static bool mix_authority(void*ctx,uint64_t gen,MarvelCookedBytes raw)
{
    uint8_t sha[32];marvel_product_sha256(raw.data,raw.size,sha);
    return gen==1&&!memcmp(sha,((HostSource*)ctx)->mix,32);
}
static bool owns(void*ctx,uint64_t gen){return ctx&&gen==1;} /* isolated host mixer test only */
static bool readvol(void*ctx,MarvelOriginalAudioVolumes*out){*out=((HostSource*)ctx)->volumes;return true;}
static void digest(const char*s,uint8_t*d){assert(strlen(s)==64);for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(s+i*2,"%2x",&b)==1);d[i]=(uint8_t)b;}}
int main(int argc,char**argv)
{
    assert(argc==8);root=argv[1];MarvelCookedBytes b=readfile(argv[2]),settings=readfile(argv[3]),mix=readfile(argv[4]);
    HostSource source={.volumes={1,1,1,1,true}};digest(argv[5],source.catalog);digest(argv[6],source.mix);
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog cat={0};MarvelOriginalAudioScalarMix scalar={0};
    assert(marvel_original_audio_catalog_admit(&cat,b,settings,1,offsets,65536,authority,&source)&&
           marvel_original_audio_scalar_admit(&scalar,&cat,mix,mix_authority,&source));
    MarvelCookedBytes name={(const uint8_t*)argv[7],strlen(argv[7])};int32_t h;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan p;
    MarvelOriginalAudioVariant v;MarvelOriginalAudioScalarProjection projection;
    assert(marvel_original_audio_find_event(&cat,name,true,&h)&&h>0&&marvel_original_audio_event_by_handle(&cat,h,&e)&&
        marvel_original_audio_read_plan(&cat,&e,&p)&&marvel_original_audio_read_variant(&cat,&e,&p,0,&v)&&
        marvel_original_audio_scalar_project(&scalar,&e,&p,&source.volumes,&projection));
    assert(projection.vca_db==0&&projection.scalar_only&&p.loop_kind==2&&v.pcm.channels==2);
    static MarvelOriginalScopedMusic scope;
    MarvelOriginalScopedMusicOps ops={.ctx=&source,.owns_exclusive_native_audio=owns,.read_actual_source_volumes=readvol};
    assert(marvel_original_scoped_music_boundary(&scope,&cat,&scalar,&ops,name));
    char path[256];dataPath(v.key,path,sizeof path);FILE*f=fopen(path,"rb");assert(f);int16_t output[512*2];uint8_t original[512*4];
    uint32_t event_end=v.first+p.timeline_end,cursor=event_end-MARVEL_PCM_BLOCK_FRAMES;unsigned total=0;int qgain=(int)(projection.scalar_gain*GAIN_ONE);
    while(total<MARVEL_PCM_BLOCK_FRAMES*3u){
        assert(marvel_original_scoped_music_tick(&scope));if(cursor==event_end)cursor=p.loop_first;
        bool tail=cursor>=v.end;unsigned remain=(tail?event_end:v.end)-cursor;
        unsigned n=remain<512?remain:512;
        if(tail)memset(original,0,n*4);else assert(!fseek(f,(long)(scope.stream.data_offset+cursor*4u),SEEK_SET)&&fread(original,4,n,f)==n);
        render_stereo(output,n);
        for(unsigned i=0;i<n*2;i++){
            int16_t sample=(int16_t)((uint16_t)original[i*2]|((uint16_t)original[i*2+1]<<8));
            assert(output[i]==clamp16((sample*qgain)>>12));
        }
        cursor+=n;total+=n;
    }
    assert(marvel_original_scoped_music_tick(&scope));
    MarvelOriginalScopedMusicRecord record;
    assert(marvel_original_scoped_music_query(&scope,&record)&&record.actual_native_playing&&record.completed_wraps>=1&&
        record.completed_source_frames>=2*MARVEL_PCM_BLOCK_FRAMES&&record.completed_tail_frames==(event_end-v.end)&&record.diagnostic_boundary&&!record.actual_source_occurrence);
    printf("Actual source %s PCM static/VCA projection %.6f, loop endpoint %u -> %u; host native callback completed %llu frames and %llu source wrap(s), %llu exact empty timeline-tail frame(s), exact sample readback.\n",
        argv[7],projection.scalar_gain,p.timeline_end,p.loop_first,(unsigned long long)record.completed_source_frames,(unsigned long long)record.completed_wraps,(unsigned long long)record.completed_tail_frames);
    assert(marvel_original_scoped_music_close(&scope));fclose(f);
    free((void*)b.data);free((void*)settings.data);free((void*)mix.data);
}
