/* Host source-owned scalar Logo waveform + outer tick fixture. Not an
 * actual original title/boot occurrence, no media output. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_audio_outer_tick.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
static const char*root;
void dataPath(const char*k,char*out,size_t n){int r=snprintf(out,n,"%s/%s",root,k);assert(r>0&&(size_t)r<n);}
static MarvelCookedBytes load(const char*n){FILE*f=fopen(n,"rb");assert(f&&!fseek(f,0,SEEK_END));long z=ftell(f);assert(z>0&&!fseek(f,0,SEEK_SET));uint8_t*b=malloc(z);assert(b&&fread(b,1,z,f)==(size_t)z);fclose(f);return(MarvelCookedBytes){b,(size_t)z};}
typedef struct {uint8_t h[5][32];MarvelCookedBytes menu;MarvelOriginalAudioOuterTick*outer;uint64_t visit;unsigned release,bus;bool active,game_active,request_stop;} Host;
static bool hash(MarvelCookedBytes b,const uint8_t*h){uint8_t d[32];marvel_product_sha256(b.data,b.size,d);return !memcmp(h,d,32);}
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hash(b,((Host*)u)->h[0]);}
static bool scalar(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[1]);}
static bool layers(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[2]);}
static bool curves(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[3]);}
static bool logo_order(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){return c&&c->accepted&&hash(b,((Host*)u)->h[4]);}
static bool owns(void*u,uint64_t g){return g==1&&((Host*)u)->active;}
static bool menu_source(void*u,MarvelCookedBytes b,uint64_t g){Host*h=u;return owns(u,g)&&b.data==h->menu.data&&b.size==h->menu.size;}
static bool volumes(void*u,MarvelOriginalAudioVolumes*v){Host*h=u;if(!owns(u,1))return false;*v=(MarvelOriginalAudioVolumes){1,1,1,1,h->game_active};return true;}
static bool menu(void*u,const char*k,bool m,MarvelCookedBytes n){(void)u;(void)k;(void)m;(void)n;return false;}
static bool cinematic(void*u,MarvelCookedBytes n,bool m,bool l,bool r,int32_t player){(void)u;(void)n;(void)m;(void)l;(void)r;(void)player;return false;}
static bool logo(void*u,uint64_t ctx,const char*name,bool stop,int32_t player,bool fade,int32_t index){Host*h=u;return h->active&&ctx==7&&index==2&&player==-1&&!strcmp(name,"LogoScreen/DotemuLogoSFX")&&stop==h->request_stop&&fade==stop;}
static bool released(void*u,uint64_t ctx,uint64_t clock){Host*h=u;bool ok=marvel_original_audio_outer_reached_logo_release(h->outer,ctx,clock);if(ok)++h->release;return ok;}
static bool before(void*u,const MarvelOriginalAudioEvent*e,int32_t player){return ((Host*)u)->active&&e&&player==-1;}
static bool after(void*u,const MarvelOriginalAudioEvent*e,int32_t player,uint32_t duration){return ((Host*)u)->active&&e&&player==-1&&duration==248000;}
static bool replacement(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes n,float f){(void)u;(void)e;(void)n;(void)f;return false;}
static bool manager(void*u,bool*i,bool*a){Host*h=u;*i=h->active;*a=h->game_active;return true;}
static bool game(void*u,bool a){Host*h=u;h->game_active=a;return true;}
static bool rootvol(void*u,float x){Host*h=u;if(x!=(h->game_active?1.f:0.f))return false;++h->bus;ndspSetMasterVol(x);return true;}
static bool outer_visit(void*u,uint64_t outer,float dt,bool active,bool changed){Host*h=u;(void)active;(void)changed;return outer==h->visit&&dt>=0&&dt<=.05f;}
static bool studio(void*u,uint64_t outer){return outer==((Host*)u)->visit;}
int main(int argc,char**argv)
{
    assert(argc==14);root=argv[1];MarvelCookedBytes maud=load(argv[2]),settings=load(argv[3]),mvca=load(argv[4]),mly=load(argv[5]),mcv=load(argv[6]),mlgo=load(argv[7]);Host h={.menu=load(argv[8]),.active=true,.game_active=true};
    for(unsigned a=0;a<5;a++)for(unsigned i=0;i<32;i++){unsigned b;assert(sscanf(argv[9+a]+2*i,"%2x",&b)==1);h.h[a][i]=(uint8_t)b;}
    static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};MarvelOriginalAudioScalarMix m={0};MarvelOriginalLayerCatalog l={0};MarvelOriginalVoiceCurves v={0};MarvelOriginalLogoOrder order={0};
    assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat,&h)&&marvel_original_audio_scalar_admit(&m,&c,mvca,scalar,&h)&&marvel_original_layer_catalog_admit(&l,&c,mly,layers,&h)&&marvel_original_voice_curves_admit(&v,&c,mcv,curves,&h)&&marvel_original_logo_order_admit(&order,&c,mlgo,&h,logo_order));
    static MarvelOriginalFrontendAudio a;MarvelOriginalFrontendAudioOps fo={.ctx=&h,.owns_audio_session=owns,.owns_menu_source=menu_source,.owns_native_endpoint=owns,.read_actual_source_volumes=volumes,.reached_menu_request=menu,.reached_cinematic_request=cinematic,.reached_logo_request=logo,.reached_logo_release_update=released,.before_source_sound=before,.after_source_sound=after,.qualify_music_replacement=replacement};
    assert(marvel_original_frontend_audio_prepare(&a,&c,&m,&l,&v,h.menu,&fo));
    MarvelOriginalAudioOuterTick t={0};h.outer=&t;MarvelOriginalAudioOuterOps oo={&h,outer_visit,manager,game,rootvol,studio};
    assert(marvel_original_audio_outer_prepare(&t,&a,NULL,&oo)&&marvel_original_frontend_audio_logo_play(&a,&order,7,"LogoScreen/DotemuLogoSFX",-1));
    static int16_t pcm[1024];for(unsigned i=0;i<468;i++){render_stereo(pcm,512);++h.visit;assert(marvel_original_audio_outer_tick(&t,h.visit,.010666667f,true,i%2));}
    assert(stats.frames==239616);
    h.request_stop=true;assert(marvel_original_frontend_audio_logo_stop(&a,&order,7,"LogoScreen/DotemuLogoSFX",true));
    uint64_t ctx=0;bool pending=false;assert(marvel_original_frontend_audio_pending_logo_context(&a,&ctx,&pending)&&pending&&ctx==7&&!h.release);
    ++h.visit;assert(marvel_original_audio_outer_tick(&t,h.visit,0.f,true,false)&&h.release==1);
    TmnxSourcePCMRelease r={0};MarvelOriginalScopedSfx*s=NULL;
    for(size_t i=0;i<MARVEL_FRONTEND_AUDIO_SLOTS;i++)if(a.sounds[i].simple)s=a.sounds[i].simple;
    assert(s&&s->logo_release_scheduled&&tmnxAudioReadSourcePCMRelease(s->channel,&r)&&r.target==240640&&r.begin==240576);
    render_stereo(pcm,512);render_stereo(pcm,512);render_stereo(pcm,1);
    assert(tmnxAudioReadSourcePCMRelease(s->channel,&r)&&r.released&&r.rendered_source_frames==240640);
    ++h.visit;assert(marvel_original_audio_outer_tick(&t,h.visit,.010666667f,false,true)&&h.bus==1&&t.last.live_sound_events==0);
    assert(marvel_original_frontend_audio_retire(&a)&&h.release==1&&t.studio_updates==470);
    puts("Actual original Dotemu source PCM fixture: pending Stop origin retained, real scalar update clock239616, exact release end240640, one root Bus active-change and no false source event completion.");
    return 0;
}
