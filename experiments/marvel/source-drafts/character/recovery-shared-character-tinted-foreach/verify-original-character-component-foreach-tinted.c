#include "marvel_original_character_component_foreach.h"
#define MARVEL_TINTED_FIXTURE_ENTRY prior_tinted_fixture_main
#include "verify-original-tinted-overlay-lifecycle.c"
#undef MARVEL_TINTED_FIXTURE_ENTRY
typedef struct CF{TF tint;bool missing,parallel,bad_identity;unsigned actual,at,dispose_count;}CF;
static bool cf_phase(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterComponentForeachMethod m,unsigned entry,unsigned cont){CF*f=c;bool good=(m==5363&&entry==0x443&&cont==0x476&&f->tint.inner.method==INIT)||(m==5364&&entry==0&&cont==0x33&&f->tint.inner.method==UNINIT)||(m==5379&&entry==6&&cont==0x39&&f->tint.inner.method==RESET);return a->object==1&&a->source_visit==10&&good&&step(&f->tint.inner,'q');}
static bool cf_list(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){CF*f=c;(void)a;*r=91;return step(&f->tint.inner,'l');}
static bool cf_enum(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*v){CF*f=c;(void)a;*v=92;return r==91&&step(&f->tint.inner,'e');}
static bool cf_move(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,bool*b){CF*f=c;(void)a;*b=f->at++==0;return r==92&&step(&f->tint.inner,'n');}
static bool cf_current(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*v){CF*f=c;(void)a;*v=COMPONENT;return r==92&&f->at==1&&step(&f->tint.inner,'c');}
static bool cf_dispose(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){CF*f=c;(void)a;++f->dispose_count;return r==92&&f->dispose_count==1&&step(&f->tint.inner,'d');}
static bool cf_resolve(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelComponentMethod slot,unsigned*m,MarvelOriginalComponentCall*v){CF*f=c;(void)a;unsigned want=f->tint.inner.method==INIT?1186u:f->tint.inner.method==UNINIT?1187u:1188u;*m=f->actual;*v=(MarvelOriginalComponentCall){f->bad_identity?r+1:r,110};return r==COMPONENT&&(unsigned)slot==want&&step(&f->tint.inner,'v');}
static bool cf_reset_own(void*c,const MarvelOriginalComponentCall*a){CF*f=c;return a->component==COMPONENT&&a->source_visit==110&&step(&f->tint.inner,'J');}
static bool cf_reset_base(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalComponentCall*v){return tf_base(c,a,RESET,v);}
static bool cf_flash_reset(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r){CF*f=c;(void)a;return r==f->tint.fx&&r&&step(&f->tint.inner,'f')&&!f->tint.fail_fx;}
static CF cf_fresh(MarvelOverlayLifecycleMethod m){CF f={0};f.tint=tf_fresh(m);f.tint.editor=true;f.actual=m==INIT?1273u:m==UNINIT?1274u:1275u;if(m==RESET)f.tint.inner.data_present=false;return f;}
static MarvelComponentStatus cf_run(CF*f){Fixture*i=&f->tint.inner;
 MarvelOriginalAnimatorQueryOps q={.ctx=i,.owns_body=tf_query,.animation_data=data,.current_animation_id=current_id};
 MarvelOriginalAnimatorPlayOps p={.ctx=i,.query=&q,.set_visible=visible,.set_paused=paused,.store_play_reversed=reversed,.set_play_speed=play_speed};
 MarvelOriginalAnimatorSetterOps s={.ctx=i,.play=&p,.owns_body=setter_own,.store_current_animation_id=store_id,.store_looped_once=looped,.store_looping_sound=looping};
 MarvelOriginalAnimatorDataLifecycleOps l={.ctx=i,.setter=&s,.owns_body=reset_own,.animation_texture_id_min=texture_min,.set_current_animation_texture_id=set_texture,.shader_palette_index_min=palette_min,.set_current_shader_palette_index=set_palette,.enable_animation_messages=enable_get,.set_enable_animation_messages=enable_set,.set_anim_color_white=anim_white,.set_blink_color_white=blink_white,.set_blink_type=blink_type,.set_blink_texture=blink_texture,.set_blink_time=blink_time,.set_scale=scale,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,.set_rotation=rotation};
 MarvelOriginalAnimationMetadataInitOps m={.ctx=i,.owns_body=meta_own,.initialized=initialized};
 MarvelOriginalAnimatorInitOps init={.ctx=i,.lifecycle=&l,.metadata=&m,.owns_body=init_own,.set_audio_message_enabled=audio_enabled,.animation_set_path=path,.warn_unloaded_animation_data=warning,.data_visit=data_visit};
 MarvelOverlayLifecycleOps overlay={&init,owns_overlay,animator_field,tf_anim_visit,stop_visit,resume,track,priority},other=overlay;
 MarvelTintedOverlayResetOps common={.overlay=f->parallel?&other:&overlay,.owns_body=cf_reset_own,.base_reset_visit=cf_reset_base,.context_manager_singleton=tf_context,.editor_mode=tf_editor,.tinted_flash_field=tf_field,.virtual_flash_reset=cf_flash_reset};
 MarvelIndexedShaderQueryOps indexed={tf_indexed_own,tf_indexed_field};
 MarvelTintedOverlayLifecycleOps t={&common,&indexed,tf_own,tf_base,tf_data_visit,tf_game_context,tf_shader,tf_construct,tf_store,tf_lifecycle};
 MarvelComponentLifecycleOps component={.components_field=cf_list};
 MarvelCharacterComponentForeachOps o={&component,&overlay,cf_phase,cf_enum,cf_move,cf_current,cf_dispose,cf_resolve,f->missing?0:&t};
 const MarvelOriginalAnimatedObjectCall a={1,10};return marvel_original_character_component_foreach(&o,f,&a,i->method==INIT?MARVEL_CHAR_INIT_FOREACH:i->method==UNINIT?MARVEL_CHAR_UNINIT_FOREACH:MARVEL_CHAR_RESET_FOREACH);
}
#define FE "qlencv"
#define FCK(w,t) do{MarvelComponentStatus r=cf_run(&f);if(r!=(w)||strcmp(f.tint.inner.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.tint.inner.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.tint.inner.trace,(t))&&f.dispose_count==1);++count;}while(0)
int main(void){unsigned count=0;CF f=cf_fresh(INIT);FCK(DONE,FE INIT_PRE "nd");
 f=cf_fresh(INIT);f.tint.editor=false;f.tint.indexed=true;FCK(DONE,FE INIT_PRE INIT_POST "nd");assert(f.tint.fx==85);
 f=cf_fresh(UNINIT);f.tint.fx=85;FCK(DONE,FE UNINIT_PRE "RLFnd");assert(!f.tint.fx);
 f=cf_fresh(RESET);FCK(DONE,FE "JB" RESET_TRACE "Mend");
 f=cf_fresh(RESET);f.tint.editor=false;f.tint.fx=85;FCK(DONE,FE "JB" RESET_TRACE "MeRfnd");
 f=cf_fresh(RESET);f.tint.editor=false;f.tint.fx=85;f.tint.fail_fx=true;FCK(INC,FE "JB" RESET_TRACE "MeRfd");
 f=cf_fresh(UNINIT);f.actual=1273;FCK(INC,FE "d");
 f=cf_fresh(UNINIT);f.missing=true;FCK(INC,FE "d");
 f=cf_fresh(INIT);f.parallel=true;FCK(INC,FE "d");
 f=cf_fresh(INIT);f.bad_identity=true;FCK(INC,FE "d");
 printf("PASS %u actual TintedOverlay foreach composition checks\n",count);return 0;}
