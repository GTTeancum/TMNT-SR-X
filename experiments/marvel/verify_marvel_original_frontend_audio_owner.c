/* Isolated host native shared-source PCM integration test. Does not
 * impersonate actual source frontend input, legal acceptance or guest. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_frontend_audio_owner.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdlib.h>
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
static void digest(const char*s,uint8_t*d){assert(strlen(s)==64);for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(s+i*2,"%2x",&b)==1);d[i]=(uint8_t)b;}}
static bool hashed(MarvelCookedBytes b,const uint8_t*h){uint8_t x[32];marvel_product_sha256(b.data,b.size,x);return !memcmp(x,h,32);}
typedef struct {uint8_t h[4][32];MarvelCookedBytes menu;unsigned source_occurrence,before,after,music_before,music_after;bool active;} Host;
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hashed(b,((Host*)u)->h[0]);}
static bool scalar(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hashed(b,((Host*)u)->h[1]);}
static bool layer(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hashed(b,((Host*)u)->h[2]);}
static bool voice_authority(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hashed(b,((Host*)u)->h[3]);}
static bool owns(void*u,uint64_t g){return g==1&&((Host*)u)->active;}
static bool menu_source(void*u,MarvelCookedBytes b,uint64_t g){Host*h=u;return owns(u,g)&&b.data==h->menu.data&&b.size==h->menu.size;}
static bool volumes(void*u,MarvelOriginalAudioVolumes*out){if(!owns(u,1))return false;*out=(MarvelOriginalAudioVolumes){1,1,1,1,true};return true;}
static bool menu(void*u,const char*k,bool music,MarvelCookedBytes n){Host*h=u;unsigned at=h->source_occurrence++;
    if(at==0)return music&&!strcmp(k,"PressAnyButtonMusic")&&marvel_cooked_string_equals(n,"MUS/Menus/MainMenu");
    if(at==1)return !music&&!strcmp(k,"PressAnyButtonSound")&&marvel_cooked_string_equals(n,"SFX/UI/PressAnyButton");
    if(at==2)return music&&!strcmp(k,"MainMenuMusic")&&marvel_cooked_string_equals(n,"MUS/Menus/MainMenu");return false;}
static bool cinematic(void*u,MarvelCookedBytes n,bool m,bool l,bool r,int32_t player){Host*h=u;return h->source_occurrence++==3&&!m&&!l&&!r&&player==-1&&marvel_cooked_string_equals(n,"VO/Bosses/Beetle/01_PerfectCover");}
static bool before(void*u,const MarvelOriginalAudioEvent*e,int32_t player){Host*h=u;h->before++;return e&&player==-1;}
static bool after(void*u,const MarvelOriginalAudioEvent*e,int32_t player,uint32_t duration){Host*h=u;h->after++;return e&&player==-1&&(duration==145500||duration==126513);}
static bool music_before(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes name){Host*h=u;h->music_before++;return e&&(e->kind&1)&&marvel_cooked_string_equals(name,"MUS/Menus/MainMenu");}
static bool music_after(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes name,uint32_t duration){Host*h=u;h->music_after++;return e&&(e->kind&1)&&duration&&marvel_cooked_string_equals(name,"MUS/Menus/MainMenu");}
static bool replacement(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes n,float f){(void)u;(void)e;(void)n;(void)f;return false;}
int main(int argc,char**argv)
{
 assert(argc==12);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]),mly=load(argv[5]),mcv=load(argv[6]);Host h={.menu=load(argv[7]),.active=true};for(unsigned i=0;i<4;i++)digest(argv[8+i],h.h[i]);
 static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalAudioScalarMix m={0};MarvelOriginalLayerCatalog l={0};MarvelOriginalVoiceCurves v={0};
 assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&h)&&marvel_original_audio_scalar_admit(&m,&c,mvca,scalar,&h)&&marvel_original_layer_catalog_admit(&l,&c,mly,layer,&h)&&marvel_original_voice_curves_admit(&v,&c,mcv,voice_authority,&h));
 static MarvelOriginalFrontendAudio a;MarvelOriginalFrontendAudioOps o={.ctx=&h,.owns_audio_session=owns,.owns_menu_source=menu_source,.owns_native_endpoint=owns,.read_actual_source_volumes=volumes,.reached_menu_request=menu,.reached_cinematic_request=cinematic,.before_source_sound=before,.after_source_sound=after,.qualify_music_replacement=replacement,.before_source_music=music_before,.after_source_music=music_after};
 assert(marvel_original_frontend_audio_prepare(&a,&c,&m,&l,&v,h.menu,&o)&&marvel_original_frontend_audio_menu_music(&a,"PressAnyButtonMusic"));
 assert(a.layer_sample_count==10&&a.layer_sample_bytes<4u*1024*1024);
 static int16_t output[512*2];MarvelOriginalFrontendAudioRecord rec;for(unsigned i=0;i<10;i++){render_stereo(output,512);assert(marvel_original_frontend_audio_tick(&a,&rec));}
 uint64_t source_music=rec.completed_music_frames;assert(source_music>=4096&&rec.music_live&&rec.music.shared_backend);
 assert(marvel_original_frontend_audio_menu_sound(&a,"PressAnyButtonSound"));size_t cached_voices=0;for(size_t s=0;s<MARVEL_FRONTEND_AUDIO_SLOTS;s++)if(a.sounds[s].layer)
   for(size_t i=0;i<a.sounds[s].layer->count;i++){const MarvelOriginalPcmStream*st=&a.sounds[s].layer->voices[i].stream;assert(!st->file&&st->resident&&marvel_original_pcm_source_live(st));++cached_voices;}
 assert(cached_voices==4);uint64_t before_resume=a.music.stream.submitted_serial;
 assert(marvel_original_frontend_audio_menu_music(&a,"MainMenuMusic")&&a.music.stream.submitted_serial==before_resume);
 unsigned ticks=0;do{render_stereo(output,512);assert(marvel_original_frontend_audio_tick(&a,&rec)&&rec.music_live);assert(++ticks<500);}while(rec.live_sound_events);
 assert(stats.peak_voices==5&&rec.completed_music_frames>source_music+100000&&h.before==1&&h.after==1&&h.music_before==1&&h.music_after==1);
 printf("Actual shared host native source Title PCM+PressAnyButton, 5 simultaneous voices, 10 authenticated cached source samples, sound dispatch no file reads, music continued %llu source frames, same event resumed without restart.\n",(unsigned long long)rec.completed_music_frames);
 MarvelCookedBytes beep={(const uint8_t*)"VO/Bosses/Beetle/01_PerfectCover",strlen("VO/Bosses/Beetle/01_PerfectCover")};
 assert(marvel_original_frontend_audio_cinematic_sound(&a,beep,-1));int32_t handle;bool playing;
 assert(marvel_original_frontend_audio_sound_index(&a,beep,&handle)&&handle>0&&marvel_original_frontend_audio_index_playing(&a,handle,&playing)&&playing);
 assert(marvel_original_frontend_audio_retire(&a)&&!logical_live&&!a.voice_mask&&h.before==2&&h.after==2);
 printf("Actual shared source VO start/opaque handle query with current music and exact native group lease teardown. No source game/guest occurrence claimed.\n");
 free((void*)h.menu.data);free((void*)maud.data);free((void*)settings.data);free((void*)mvca.data);free((void*)mly.data);free((void*)mcv.data);return 0;
}
