#include "marvel_original_button_display_constructor_icons.h"
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wreturn-type"
#define main original_r186_fixture_main
#include "../recovery-r186-shared-animation-constructors/test_animation_constructors.c"
#undef main
#pragma GCC diagnostic pop
typedef struct Fixture {T inner;char trace[48];unsigned n,fail;bool badchild,badvisit,badsetter,badsettervisit,deny_child;MarvelOriginalAnimatorRef icons;MarvelOriginalButtonStyleVec2 origin;} Fixture;
static bool step(Fixture*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
#define A void*v,const MarvelOriginalAnimatedObjectCall*a
#define H(c) (assert(a->object==90&&a->source_visit==91),step(v,c))
#define S(c) (assert(a->object==90&&a->source_visit==92),step(v,c))
static bool own(A,unsigned m){assert(m==14581);return H('O');}
static bool prior(A){return H('P');}
static bool new_icons(A,MarvelOriginalAnimatorCall*out){Fixture*f=v;*out=(MarvelOriginalAnimatorCall){f->badchild?90:10,f->badvisit?91:11};return H('n');}
static bool child_own(A,const MarvelOriginalAnimatorCall*c,const MarvelOriginalAnimatorConstructorOps*o){Fixture*f=v;assert(c->animator==10&&c->source_visit==11&&o);return H('Q')&&!f->deny_child;}
static bool store_icons(A,MarvelOriginalAnimatorRef x){Fixture*f=v;assert(x==10);if(!H('I'))return false;f->icons=x;return true;}
static bool base(A){return H('B');}
static bool setter(A,MarvelOriginalAnimatedObjectCall*out){Fixture*f=v;*out=(MarvelOriginalAnimatedObjectCall){f->badsetter?99:90,f->badsettervisit?91:92};return H('s');}
static bool origin_own(A,unsigned m){assert(m==14574);return S('q');}
static bool store_origin(A,MarvelOriginalButtonStyleVec2 x){Fixture*f=v;if(!S('W'))return false;f->origin=x;return true;}
static bool run_icons(Fixture*f,MarvelOriginalButtonStyleVec2 x){
    T*t=&f->inner;
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.interned_empty_string=empty};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_play_speed=speed,.set_visible=visible,.set_has_just_changed_frame=changed,.set_delay=delay,.set_finished=finished};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,.set_anim_color_white=animcolor,.store_animation_data=null_data,.set_scale=scale};
    MarvelOriginalAnimatorPathOps pathops={.ctx=t,.store_animation_set_path=path};
    MarvelOriginalAnimatorConstructorOps a={.ctx=t,.lifecycle=&l,.path=&pathops,.owns_body=aown,.store_blink_original_color_white=white,.store_enable_animation_messages=messages,.system_object_ctor=objctor,.set_position2d_zero=position,.set_is_blinking=blink,.set_visible_on_screen=screenvisible,.set_audible_on_screen=screenaudible,.set_align_screen=align,.set_override_texture=null_tex};
    MarvelOriginalButtonDisplayOriginOps origin={f,origin_own,store_origin};
    MarvelOriginalButtonDisplayCtorIconsOps o={f,&a,&origin,own,prior,new_icons,child_own,store_icons,base,setter};
    return marvel_original_button_display_constructor_icons(&o,&(MarvelOriginalAnimatedObjectCall){90,91},x);
}
int main(void){
    unsigned n=0;Fixture f={0};MarvelOriginalButtonStyleVec2 p={-5,17.25f};
    const char*outer="OPnQIBsqW",*inner="AwepmOsvzhfgdjbcVUDaTk";
    assert(run_icons(&f,p)&&!strcmp(f.trace,outer)&&!strcmp(f.inner.trace,inner)&&f.icons==10&&f.origin.x==p.x&&f.origin.y==p.y);++n;
    for(unsigned i=1;i<=strlen(outer);++i){f=(Fixture){.fail=i};assert(!run_icons(&f,p)&&f.n==i&&!strncmp(f.trace,outer,i));++n;}
    for(unsigned i=1;i<=strlen(inner);++i){f=(Fixture){0};f.inner.fail=i;assert(!run_icons(&f,p)&&!strcmp(f.trace,"OPnQ")&&f.inner.n==i&&!strncmp(f.inner.trace,inner,i)&&!f.icons);++n;}
    f=(Fixture){.badchild=true};assert(!run_icons(&f,p)&&!strcmp(f.trace,"OPn"));++n;
    f=(Fixture){.badvisit=true};assert(!run_icons(&f,p)&&!strcmp(f.trace,"OPn"));++n;
    f=(Fixture){.deny_child=true};assert(!run_icons(&f,p)&&!strcmp(f.trace,"OPnQ"));++n;
    f=(Fixture){.badsetter=true};assert(!run_icons(&f,p)&&!strcmp(f.trace,"OPnQIBs")&&f.icons==10);++n;
    f=(Fixture){.badsettervisit=true};assert(!run_icons(&f,p)&&!strcmp(f.trace,"OPnQIBs")&&f.icons==10);++n;
    f=(Fixture){0};MarvelOriginalButtonDisplayOriginOps o={&f,origin_own,store_origin};assert(marvel_original_button_display_set_origin(&o,&(MarvelOriginalAnimatedObjectCall){90,92},p)&&!strcmp(f.trace,"qW")&&!f.icons&&f.origin.x==p.x);++n;
    printf("PASS %u original ButtonDisplay logical Icons constructor cases\n",n);
}
