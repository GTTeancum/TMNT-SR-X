/* HOST source-control-flow UNIT regression only. Test callbacks below are
 * explicit fixtures, not native source context/audio/video/EOF ownership.
 * No user input or legal consent is simulated. Native production cannot
 * link these callbacks. Actual typed GameSettings bytes are fixture input. */
#include "marvel_stage01_source_boot_frontend.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Test {
    const MarvelSourceBootFrontendFields*f;
    MarvelSourceBootKind kind;
    uint64_t context;
    unsigned fades,fade,loading_reads,loads,plays,stops,anim_ticks,input_queries;
    unsigned video_state,video_plays,video_stops,video_volume,video_switch,main_switch;
    float timer,volume;
    bool shader,save_loading,muted;
} Test;
static bool fields(void*u,const MarvelSourceBootFrontendFields*f){return ((Test*)u)->f==f;}
static bool owns(void*u,MarvelSourceBootKind k,uint64_t id){Test*t=u;return t->kind==k&&t->context==id;}
static bool base(void*u,uint64_t id){return ((Test*)u)->context==id;}
static bool tick(void*u,uint64_t id,float dt){return dt>=0&&base(u,id);}
static bool shader(void*u,uint64_t id,bool b){Test*t=u;assert(base(u,id));t->shader=b;return true;}
static bool load(void*u,uint64_t id,const MarvelSourceLogoInfo*l,int anim){
    Test*t=u;assert(base(u,id)&&t->loads<3&&l==marvel_source_original_logos+t->loads);
    assert(anim==(l->animated?0:-1));++t->loads;return true;
}
static bool anim(void*u,uint64_t id,float dt){Test*t=u;assert(tick(u,id,dt));++t->anim_ticks;return true;}
static bool play(void*u,uint64_t id,const char*key,int32_t n){Test*t=u;assert(base(u,id)&&n==-1&&!strcmp(key,marvel_source_original_logos[t->plays].sound));++t->plays;return true;}
static bool stop(void*u,uint64_t id,const char*key,bool fade){Test*t=u;assert(base(u,id)&&fade&&!strcmp(key,marvel_source_original_logos[t->stops].sound));++t->stops;return true;}
static bool fade(void*u,uint64_t id,unsigned*out){Test*t=u;assert(base(u,id));*out=t->fade;return true;}
static bool fade_in(void*u,uint64_t id,float d){Test*t=u;assert(base(u,id)&&(d==1.f||d==.5f));t->fade=2;return true;}
static bool fade_out(void*u,uint64_t id,float d,const uint8_t rgba[4],bool flag){
    Test*t=u;assert(base(u,id)&&d==.5f&&flag&&rgba[0]==255&&rgba[3]==255);++t->fades;t->fade=3;return true;
}
static bool saving(void*u,bool*out){Test*t=u;++t->loading_reads;*out=t->save_loading;return true;}
static bool input(void*u,uint64_t id,bool a,bool b,bool*out){Test*t=u;assert(base(u,id)&&a&&!b);++t->input_queries;*out=false;return true;}
static bool to_video(void*u,uint64_t id,MarvelCookedBytes path,MarvelCookedBytes after,float d,const uint8_t rgba[4],bool flag,bool music){
    Test*t=u;assert(base(u,id)&&path.data==t->f->opening_video.data&&after.data==t->f->main_menu.data&&d==.5f&&!flag&&music&&!rgba[0]&&rgba[3]==255);
    ++t->video_switch;return true;
}
static bool to_main(void*u,uint64_t id,MarvelCookedBytes path,float d,const uint8_t rgba[4],bool flag,bool music){
    Test*t=u;assert(base(u,id)&&path.data==t->f->main_menu.data&&d==0&&!flag&&music&&!rgba[0]&&rgba[3]==255);++t->main_switch;return true;
}
static bool video_create(void*u,uint64_t id,MarvelCookedBytes key){Test*t=u;return base(u,id)&&key.data==t->f->opening_video.data;}
static bool sampler(void*u,uint64_t id,bool b){(void)b;return base(u,id);}
static bool vplay(void*u,uint64_t id){Test*t=u;assert(base(u,id));++t->video_plays;t->video_state=1;return true;}
static bool vstop(void*u,uint64_t id){Test*t=u;assert(base(u,id));++t->video_stops;t->video_state=0;return true;}
static bool vstate(void*u,uint64_t id,unsigned*out){Test*t=u;assert(base(u,id));*out=t->video_state;return true;}
static bool volume(void*u,uint64_t id,float x){Test*t=u;assert(base(u,id));++t->video_volume;t->volume=x;return true;}
static bool muted(void*u,uint64_t id,bool b){Test*t=u;assert(base(u,id));t->muted=b;return true;}
static bool mix(void*u,bool*mute,float*m,float*f,float*a){(void)u;*mute=false;*m=.5f;*f=.25f;*a=.5f;return true;}
static bool no_skip(void*u,uint64_t id,bool*out){assert(base(u,id));*out=false;return true;}
static bool vfstart(void*u,uint64_t id,float d){assert(d==.5f);return base(u,id);}
static bool vfread(void*u,uint64_t id,unsigned*state,float*intensity){assert(base(u,id));*state=0;*intensity=0;return true;}
int main(int argc,char**argv){
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
    uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
    MarvelSourceBootFrontendFields a={0};assert(marvel_source_boot_frontend_fields_read((MarvelCookedBytes){b,(size_t)n},&a));
    Test t={.f=&a,.kind=MARVEL_BOOT_LOGO,.context=1};
    MarvelSourceBootFrontendOps ops={.ctx=&t,.owns_fields=fields,.owns_context=owns,.context_init=base,.context_reset=base,.context_tick=tick,.context_uninit=base,
        .display_shader=shader,.clear_current_logo=base,.load_logo=load,.logo_animator_tick=anim,.logo_sound_play=play,.logo_sound_stop=stop,.read_context_fade=fade,
        .fade_in=fade_in,.fade_out=fade_out,.save_loading=saving,.someone_pressed=input,.switch_to_video=to_video,.switch_to_main=to_main,
        .video_create=video_create,.video_dispose=base,.video_sampler=sampler,.video_play=vplay,.video_stop=vstop,.video_state=vstate,
        .video_volume=volume,.video_muted=muted,.video_mix=mix,.video_a_or_start=no_skip,.video_fade_reset=base,.video_fade_tick=tick,
        .video_fade_start=vfstart,.video_fade_read=vfread};
    MarvelSourceLogoOwner logo={0};
    assert(marvel_source_logo_enter(&logo,&a,&ops,1)&&!t.shader&&t.loads==1);
    assert(marvel_source_logo_tick(&logo,10)&&!t.plays&&logo.remaining==5); /* fade transition, timer untouched */
    t.fade=0;assert(marvel_source_logo_tick(&logo,1)&&t.plays==1&&t.stops==0&&logo.remaining==4);
    assert(marvel_source_logo_tick(&logo,4)&&t.stops==1&&t.fades==1&&logo.remaining==0);
    t.fade=1;assert(marvel_source_logo_tick(&logo,1)&&t.loads==2&&logo.remaining==5);
    t.fade=0;assert(marvel_source_logo_tick(&logo,5)&&t.plays==2&&t.stops==2&&t.fades==2);
    t.fade=1;assert(marvel_source_logo_tick(&logo,1)&&t.loads==3&&logo.remaining==2);
    t.fade=0;unsigned prior=t.input_queries;
    assert(marvel_source_logo_tick(&logo,2)&&t.plays==3&&t.stops==3&&t.video_switch==1&&t.input_queries==prior);
    assert(logo.transition_requested&&marvel_source_logo_retire(&logo)&&t.shader);
    t.kind=MARVEL_BOOT_VIDEO;t.context=2;MarvelSourceOpeningVideoOwner video={0};
    assert(marvel_source_opening_video_enter(&video,&a,&ops,2)&&!t.shader&&!t.video_plays);
    assert(marvel_source_opening_video_tick(&video,.01f)&&t.video_plays==1&&t.volume==.0625f&&!t.main_switch);
    assert(marvel_source_opening_video_tick(&video,1000.f)&&!t.main_switch); /* elapsed time cannot imply EOF */
    t.video_state=0; /* unit-only explicit source backend stopped observation */
    assert(marvel_source_opening_video_tick(&video,0)&&t.main_switch==1&&t.video_stops==1&&video.transition_requested);
    assert(marvel_source_opening_video_retire(&video)&&t.shader);free(b);
    puts("HOST source Logo/Video control-flow unit regression PASS; actual native playback/context not asserted");
}
