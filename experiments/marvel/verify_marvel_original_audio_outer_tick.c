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
typedef struct {uint8_t h[5][32];MarvelCookedBytes menu;MarvelOriginalAudioOuterTick*outer;uint64_t visit;unsigned release,bus,music_requests,music_before,music_after;bool active,game_active,request_stop;} Host;
static bool hash(MarvelCookedBytes b,const uint8_t*h){uint8_t d[32];marvel_product_sha256(b.data,b.size,d);return !memcmp(h,d,32);}
static bool cat(void*u,uint64_t g,MarvelCookedBytes b,MarvelCookedBytes s){return g==1&&s.data&&hash(b,((Host*)u)->h[0]);}
static bool scalar(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[1]);}
static bool layers(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[2]);}
static bool curves(void*u,uint64_t g,MarvelCookedBytes b){return g==1&&hash(b,((Host*)u)->h[3]);}
static bool logo_order(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){return c&&c->accepted&&hash(b,((Host*)u)->h[4]);}
static bool owns(void*u,uint64_t g){return g==1&&((Host*)u)->active;}
static bool menu_source(void*u,MarvelCookedBytes b,uint64_t g){Host*h=u;return owns(u,g)&&b.data==h->menu.data&&b.size==h->menu.size;}
static bool volumes(void*u,MarvelOriginalAudioVolumes*v){Host*h=u;if(!owns(u,1))return false;*v=(MarvelOriginalAudioVolumes){1,1,1,1,h->game_active};return true;}
static bool menu(void*u,const char*k,bool m,MarvelCookedBytes n)
{
    Host*h=u;unsigned at=h->music_requests++;
    return m&&((at==0&&!strcmp(k,"PressAnyButtonMusic")&&marvel_cooked_string_equals(n,"MUS/Menus/MainMenu"))||
        (at==1&&!strcmp(k,"HeroAndMapSelectionMusic")&&marvel_cooked_string_equals(n,"MUS/Menus/HeroMapSelection")));
}
static bool cinematic(void*u,MarvelCookedBytes n,bool m,bool l,bool r,int32_t player){(void)u;(void)n;(void)m;(void)l;(void)r;(void)player;return false;}
static bool logo(void*u,uint64_t ctx,const char*name,bool stop,int32_t player,bool fade,int32_t index){Host*h=u;return h->active&&ctx==7&&index==2&&player==-1&&!strcmp(name,"LogoScreen/DotemuLogoSFX")&&stop==h->request_stop&&fade==stop;}
static bool released(void*u,uint64_t ctx,uint64_t clock){Host*h=u;bool ok=marvel_original_audio_outer_reached_logo_release(h->outer,ctx,clock);if(ok)++h->release;return ok;}
static bool before(void*u,const MarvelOriginalAudioEvent*e,int32_t player){return ((Host*)u)->active&&e&&player==-1;}
static bool after(void*u,const MarvelOriginalAudioEvent*e,int32_t player,uint32_t duration){return ((Host*)u)->active&&e&&player==-1&&duration==248000;}
static bool replacement(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes n,float f)
{Host*h=u;return h->music_requests==2&&e&&marvel_cooked_string_equals(e->name,"MUS/Menus/MainMenu")&&marvel_cooked_string_equals(n,"MUS/Menus/HeroMapSelection")&&f==.2f;}
static bool replace_context(void*u,const MarvelOriginalAudioEvent*e,const MarvelOriginalAudioPlan*p,MarvelCookedBytes n,float f,uint64_t*ctx)
{if(!ctx||!p||p->source_flags!=0x1641u||!replacement(u,e,n,f))return false;*ctx=19;return true;}
static bool music_before(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes n){Host*h=u;return e&&marvel_cooked_string_equals(e->name,h->music_before++==0?"MUS/Menus/MainMenu":"MUS/Menus/HeroMapSelection")&&n.data;}
static bool music_after(void*u,const MarvelOriginalAudioEvent*e,MarvelCookedBytes n,uint32_t d){Host*h=u;++h->music_after;return e&&n.data&&d;}
static bool music_release(void*u,uint64_t ctx,uint64_t clock){Host*h=u;bool ok=marvel_original_audio_outer_reached_music_release(h->outer,ctx,clock);if(ok)++h->release;return ok;}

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
    static MarvelOriginalFrontendAudio a;MarvelOriginalFrontendAudioOps fo={.ctx=&h,.owns_audio_session=owns,.owns_menu_source=menu_source,.owns_native_endpoint=owns,.read_actual_source_volumes=volumes,.reached_menu_request=menu,.reached_cinematic_request=cinematic,.reached_logo_request=logo,.reached_logo_release_update=released,.before_source_sound=before,.after_source_sound=after,.qualify_music_replacement=replacement,.reached_music_replacement=replace_context,.before_source_music=music_before,.after_source_music=music_after,
        .reached_music_release_update=music_release};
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
    assert(h.release==1&&t.studio_updates==470);
    puts("Actual original Dotemu source PCM fixture: pending Stop origin retained, real scalar update clock239616, exact release end240640, one root Bus active-change and no false source event completion.");
    ++h.visit;assert(marvel_original_audio_outer_tick(&t,h.visit,0.f,true,false)&&h.bus==2);
    assert(a.music_file_count==4&&marvel_original_frontend_audio_menu_music(&a,"PressAnyButtonMusic"));
    const MarvelOriginalScopedMusic*initial=marvel_original_frontend_audio_current_music(&a);
    assert(initial==&a.music&&initial->channel==2&&initial->stream.file_lease&&initial->stream.file_lease->borrower[0]==&initial->stream);
    for(unsigned i=0;i<20;i++){render_stereo(pcm,512);++h.visit;assert(marvel_original_audio_outer_tick(&t,h.visit,.010666667f,true,true));}
    assert(marvel_original_frontend_audio_menu_music(&a,"HeroAndMapSelectionMusic"));
    const MarvelOriginalScopedMusic*new_music=marvel_original_frontend_audio_current_music(&a);
    assert(new_music==&a.music_alt&&new_music->channel>=3&&new_music->stream.file_lease&&a.retiring_music==initial&&
           initial->stream.file_lease->borrower[0]==&initial->stream&&h.music_before==2&&h.music_after==2);
    uint64_t clock=stats.frames;++h.visit;assert(marvel_original_audio_outer_tick(&t,h.visit,0.f,true,false)&&h.release==2);
    assert(t.last.music_live&&t.last.retiring_music_live&&initial->release.target==clock+1024&&new_music->stream.started);
    render_stereo(pcm,512);render_stereo(pcm,512);render_stereo(pcm,1);
    ++h.visit;assert(marvel_original_audio_outer_tick(&t,h.visit,.010666667f,true,true)&&!a.retiring_music&&t.last.music_live&&
        t.last.retiring_music.source_release_completed&&!initial->active&&!initial->stream.file_lease&&new_music->active&&stats.peak_voices>=2);
    puts("Actual original two music waveforms share native endpoint, old source release and new source start overlap, both preverified same opened file leases, old unread source canceled exactly.");
    assert(marvel_original_frontend_audio_retire(&a)&&h.release==2);

    return 0;
}
