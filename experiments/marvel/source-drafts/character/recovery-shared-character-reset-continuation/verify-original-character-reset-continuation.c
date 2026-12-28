#include "marvel_original_character_reset_continuation.h"
#define main original_overlay_fixture_main
#include "verify-original-overlay-lifecycle.c"
#undef main
struct MarvelOriginalStatusList {int tag;};
typedef struct RF{Fixture inner;struct MarvelOriginalStatusList list;bool qualified,initialized,editor,wrong_method,bad_base;MarvelOriginalAnimatorRef trail,overlay,equipment,fx;unsigned stops;}RF;
static bool cr_phase(void*c,const MarvelOriginalAnimatedObjectCall*a){RF*f=c;return a->object==1&&a->source_visit==10&&f->qualified&&step(&f->inner,'B');}
static bool cr_clear(void*c,const MarvelOriginalAnimatedObjectCall*a){RF*f=c;(void)a;return step(&f->inner,'K');}
static bool cr_status(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalStatusList**l){RF*f=c;(void)a;*l=&f->list;return step(&f->inner,'S');}
static bool cr_status_own(void*c,MarvelOriginalStatusList*l,MarvelStatusListMethod m){RF*f=c;return l==&f->list&&m==MARVEL_STATUS_LIST_RESET&&step(&f->inner,'q');}
static bool cr_status_clear(void*c,MarvelOriginalStatusList*l){RF*f=c;return l==&f->list&&step(&f->inner,'X');}
static bool cr_trail(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){RF*f=c;(void)a;*r=f->trail;return step(&f->inner,'T');}
static bool cr_trail_reset(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){RF*f=c;(void)a;return r==f->trail&&r&&step(&f->inner,'t');}
static bool cr_initialized(void*c,const MarvelOriginalAnimatedObjectCall*a,bool*b){RF*f=c;(void)a;*b=f->initialized;return step(&f->inner,'I');}
static bool cr_overlay(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){RF*f=c;(void)a;*r=f->overlay;return step(&f->inner,'O');}
static bool cr_equipment(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){RF*f=c;(void)a;*r=f->equipment;return step(&f->inner,'E');}
static bool cr_visit(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned slot,unsigned*m,MarvelOriginalComponentCall*v){RF*f=c;(void)a;if(slot==1268){*m=1268;*v=(MarvelOriginalComponentCall){r,101+f->stops++};return step(&f->inner,'v');}assert(slot==1188);*m=f->wrong_method?1248:1275;*v=(MarvelOriginalComponentCall){r,110};return step(&f->inner,'r');}
static bool cr_tinted_own(void*c,const MarvelOriginalComponentCall*a){RF*f=c;return a->component==COMPONENT&&a->source_visit==110&&step(&f->inner,'J');}
static bool cr_base(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalComponentCall*v){RF*f=c;*v=(MarvelOriginalComponentCall){a->component,f->bad_base?a->source_visit:100};return step(&f->inner,'b');}
static bool cr_context(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*r){RF*f=c;(void)a;*r=90;return step(&f->inner,'M');}
static bool cr_editor(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r,bool*b){RF*f=c;(void)a;*b=f->editor;return r==90&&step(&f->inner,'e');}
static bool cr_fx(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*r){RF*f=c;(void)a;*r=f->fx;return step(&f->inner,'F');}
static bool cr_fx_reset(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r){RF*f=c;(void)a;return r==f->fx&&r&&step(&f->inner,'f');}
static bool cr_vulnerable(void*c,const MarvelOriginalAnimatedObjectCall*a,bool b){RF*f=c;(void)a;return b&&step(&f->inner,'Y');}
static bool cr_freeze(void*c,const MarvelOriginalAnimatedObjectCall*a,bool b){RF*f=c;(void)a;return b&&step(&f->inner,'Z');}
static bool cr_owns_overlay(void*c,const MarvelOriginalComponentCall*a,MarvelOverlayLifecycleMethod m){RF*f=c;Fixture*i=&f->inner;if(m==STOP&&(a->source_visit==101||a->source_visit==102)){i->method=STOP;return a->component==COMPONENT&&step(i,'Q');}if(m==RESET&&a->source_visit==100)i->method=RESET;return owns_overlay(i,a,m);}
static RF cr_fresh(void){RF f={0};f.inner=fresh(RESET);f.qualified=true;return f;}
static MarvelCharacterResetContinuationResult cr_run(RF*f){
 Fixture*i=&f->inner;
 MarvelOriginalAnimatorQueryOps q={.ctx=i,.animation_data=data,.current_animation_id=current_id};
 MarvelOriginalAnimatorPlayOps p={.ctx=i,.query=&q,.set_visible=visible,.set_paused=paused,.store_play_reversed=reversed,.set_play_speed=play_speed};
 MarvelOriginalAnimatorSetterOps s={.ctx=i,.play=&p,.owns_body=setter_own,.store_current_animation_id=store_id,.store_looped_once=looped,.store_looping_sound=looping};
 MarvelOriginalAnimatorDataLifecycleOps l={.ctx=i,.setter=&s,.owns_body=reset_own,.animation_texture_id_min=texture_min,.set_current_animation_texture_id=set_texture,.shader_palette_index_min=palette_min,.set_current_shader_palette_index=set_palette,.enable_animation_messages=enable_get,.set_enable_animation_messages=enable_set,.set_anim_color_white=anim_white,.set_blink_color_white=blink_white,.set_blink_type=blink_type,.set_blink_texture=blink_texture,.set_blink_time=blink_time,.set_scale=scale,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,.set_rotation=rotation};
 MarvelOriginalAnimatorInitOps init={.ctx=i,.lifecycle=&l};
 MarvelOverlayLifecycleOps o={&init,cr_owns_overlay,animator_field,animator_visit,stop_visit,resume,track,priority};
 MarvelTintedOverlayResetOps t={&o,cr_tinted_own,cr_base,cr_context,cr_editor,cr_fx,cr_fx_reset};
 MarvelStatusListOps st={.qualify=cr_status_own,.clear_storage=cr_status_clear};
 MarvelCharacterResetContinuationOps c={&st,&t,cr_phase,cr_clear,cr_status,cr_trail,cr_trail_reset,cr_initialized,cr_overlay,cr_equipment,cr_visit,cr_vulnerable,cr_freeze};
 const MarvelOriginalAnimatedObjectCall a={1,10};return marvel_original_character_reset_continuation(&c,f,&a);
}
#define RNS MARVEL_CHAR_RESET_NOT_STARTED
#define RINC MARVEL_CHAR_RESET_INCOMPLETE
#define RRET MARVEL_CHAR_RESET_SOURCE_RETURN
#define RTAIL MARVEL_CHAR_RESET_TAIL_READY
#define ROOT_STOP "vQAVTvp"
#define TINTED "rJb" RESET_TRACE "Me"
#define CCK(want,t) do{MarvelCharacterResetContinuationResult r=cr_run(&f);if(r!=(want)||strcmp(f.inner.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.inner.trace,(int)r,(t),(int)(want));assert(r==(want)&&!strcmp(f.inner.trace,(t)));++count;}while(0)
int main(void){unsigned count=0;RF f=cr_fresh();CCK(RRET,"BKSqXTI");
 f=cr_fresh();f.qualified=false;CCK(RNS,"");
 f=cr_fresh();f.trail=31;CCK(RRET,"BKSqXTtI");
 f=cr_fresh();f.initialized=true;CCK(RTAIL,"BKSqXTIOEYZ");
 f=cr_fresh();f.initialized=true;f.overlay=COMPONENT;CCK(RTAIL,"BKSqXTIOO" ROOT_STOP "EYZ");
 f=cr_fresh();f.initialized=true;f.equipment=COMPONENT;CCK(RTAIL,"BKSqXTIOEE" TINTED "FE" ROOT_STOP "YZ");
 f=cr_fresh();f.initialized=true;f.equipment=COMPONENT;f.editor=true;CCK(RTAIL,"BKSqXTIOEE" TINTED "E" ROOT_STOP "YZ");
 f=cr_fresh();f.initialized=true;f.equipment=COMPONENT;f.fx=33;CCK(RTAIL,"BKSqXTIOEE" TINTED "FfE" ROOT_STOP "YZ");
 f=cr_fresh();f.initialized=true;f.equipment=COMPONENT;f.wrong_method=true;CCK(RINC,"BKSqXTIOEEr");
 f=cr_fresh();f.initialized=true;f.equipment=COMPONENT;f.bad_base=true;CCK(RINC,"BKSqXTIOEErJb");
 f=cr_fresh();f.inner.fail=5;CCK(RINC,"BKSqX");
 f=cr_fresh();f.initialized=true;f.trail=31;f.overlay=COMPONENT;f.equipment=COMPONENT;f.fx=33;CCK(RTAIL,"BKSqXTtIOO" ROOT_STOP "EE" TINTED "FfE" ROOT_STOP "YZ");
 printf("PASS %u original Character.Reset continuation checks\n",count);return 0;}
