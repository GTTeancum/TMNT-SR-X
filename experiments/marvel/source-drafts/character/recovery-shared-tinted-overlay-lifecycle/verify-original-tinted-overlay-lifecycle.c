#include "marvel_original_tinted_overlay_lifecycle.h"
#define main original_overlay_fixture_main
#include "verify-original-overlay-lifecycle.c"
#undef main
typedef struct TF{Fixture inner;bool editor,indexed,bad_base,bad_data,fail_fx,shader_null;MarvelOriginalAnimatorRef fx;unsigned last_ctor,last_get,last_slot;}TF;
static bool tf_own(void*c,const MarvelOriginalComponentCall*a,MarvelTintedOverlayMethod m){TF*f=c;return a->component==COMPONENT&&a->source_visit==110&&m==(f->inner.method==INIT?1273:1274)&&step(&f->inner,'J');}
static bool tf_base(void*c,const MarvelOriginalComponentCall*a,MarvelOverlayLifecycleMethod m,MarvelOriginalComponentCall*v){TF*f=c;*v=(MarvelOriginalComponentCall){a->component,f->bad_base?a->source_visit:100};return m==f->inner.method&&step(&f->inner,'B');}
static bool tf_context(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*v){TF*f=c;*v=81;return a->source_visit==110&&step(&f->inner,'M');}
static bool tf_editor(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r,bool*v){TF*f=c;(void)a;*v=f->editor;return r==81&&step(&f->inner,'e');}
static bool tf_anim_visit(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorCall*v){TF*f=c;if(m!=16815)return animator_visit(&f->inner,a,r,m,v);if(!step(&f->inner,'V'))return false;f->inner.current_anim_method=m;f->inner.anim_visit=++f->inner.next;*v=(MarvelOriginalAnimatorCall){r,f->inner.anim_visit};return a->source_visit==110&&r==ANIMATOR;}
static bool tf_query(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;ac(f,a);return m==16815&&step(f,'g');}
static bool tf_data_visit(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef r,MarvelOriginalAnimationMetadataCall*v){TF*f=c;ac(&f->inner,a);*v=(MarvelOriginalAnimationMetadataCall){f->bad_data?r+1:r,300};return r==DATA&&step(&f->inner,'h');}
static bool tf_indexed_own(void*c,const MarvelOriginalAnimationMetadataCall*a){TF*f=c;return a->object==DATA&&a->source_visit==300&&step(&f->inner,'G');}
static bool tf_indexed_field(void*c,const MarvelOriginalAnimationMetadataCall*a,MarvelOriginalAnimatorRef*r){TF*f=c;(void)a;*r=f->indexed?82:0;return step(&f->inner,'i');}
static bool tf_game_context(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*r){TF*f=c;(void)a;*r=83;return step(&f->inner,'C');}
static bool tf_shader(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorRef*v){TF*f=c;(void)a;f->last_get=m;*v=f->shader_null?0:84;return r==83&&m==(f->indexed?139u:138u)&&step(&f->inner,'S');}
static bool tf_construct(void*c,const MarvelOriginalComponentCall*a,unsigned m,MarvelOriginalAnimatorRef shader,MarvelOriginalAnimatorRef*r){TF*f=c;(void)a;f->last_ctor=m;*r=85;return shader==(f->shader_null?0u:84u)&&m==(f->indexed?17903u:17943u)&&step(&f->inner,'N');}
static bool tf_store(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r){TF*f=c;(void)a;if(!step(&f->inner,'F'))return false;f->fx=r;return true;}
static bool tf_field(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*r){TF*f=c;(void)a;*r=f->fx;return step(&f->inner,'R');}
static bool tf_lifecycle(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r,unsigned m){TF*f=c;(void)a;f->last_slot=m;return r==f->fx&&r&&m==(f->inner.method==INIT?17932u:17933u)&&step(&f->inner,'L')&&!f->fail_fx;}
static TF tf_fresh(MarvelOverlayLifecycleMethod m){TF f={0};f.inner=fresh(m);f.inner.data_present=true;return f;}
static MarvelComponentStatus tf_run(TF*f){Fixture*i=&f->inner;
 MarvelOriginalAnimatorQueryOps q={.ctx=i,.owns_body=tf_query,.animation_data=data,.current_animation_id=current_id};
 MarvelOriginalAnimatorPlayOps p={.ctx=i,.query=&q,.set_visible=visible,.set_paused=paused,.store_play_reversed=reversed,.set_play_speed=play_speed};
 MarvelOriginalAnimatorSetterOps s={.ctx=i,.play=&p,.owns_body=setter_own,.store_current_animation_id=store_id,.store_looped_once=looped,.store_looping_sound=looping};
 MarvelOriginalAnimatorDataLifecycleOps l={.ctx=i,.setter=&s,.owns_body=reset_own,.animation_texture_id_min=texture_min,.set_current_animation_texture_id=set_texture,.shader_palette_index_min=palette_min,.set_current_shader_palette_index=set_palette,.enable_animation_messages=enable_get,.set_enable_animation_messages=enable_set,.set_anim_color_white=anim_white,.set_blink_color_white=blink_white,.set_blink_type=blink_type,.set_blink_texture=blink_texture,.set_blink_time=blink_time,.set_scale=scale,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,.set_rotation=rotation};
 MarvelOriginalAnimationMetadataInitOps m={.ctx=i,.owns_body=meta_own,.initialized=initialized};
 MarvelOriginalAnimatorInitOps init={.ctx=i,.lifecycle=&l,.metadata=&m,.owns_body=init_own,.set_audio_message_enabled=audio_enabled,.animation_set_path=path,.warn_unloaded_animation_data=warning,.data_visit=data_visit};
 MarvelOverlayLifecycleOps overlay={&init,owns_overlay,animator_field,tf_anim_visit,stop_visit,resume,track,priority};
 MarvelTintedOverlayResetOps common={.overlay=&overlay,.context_manager_singleton=tf_context,.editor_mode=tf_editor,.tinted_flash_field=tf_field};
 MarvelIndexedShaderQueryOps indexed={tf_indexed_own,tf_indexed_field};
 MarvelTintedOverlayLifecycleOps o={&common,&indexed,tf_own,tf_base,tf_data_visit,tf_game_context,tf_shader,tf_construct,tf_store,tf_lifecycle};
 const MarvelOriginalComponentCall a={COMPONENT,110};return marvel_original_tinted_overlay_lifecycle(&o,f,&a,i->method==INIT?MARVEL_TINTED_OVERLAY_INIT:MARVEL_TINTED_OVERLAY_UNINIT);
}
#define INIT_PRE "JBQAVIvbxwhreddDMzMe"
#define INIT_POST "AVgdhGiCSNFRL"
#define UNINIT_PRE "JBQAVU"
#define TCK(w,t) do{MarvelComponentStatus r=tf_run(&f);if(r!=(w)||strcmp(f.inner.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.inner.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.inner.trace,(t)));++count;}while(0)
#ifndef MARVEL_TINTED_FIXTURE_ENTRY
#define MARVEL_TINTED_FIXTURE_ENTRY main
#endif
int MARVEL_TINTED_FIXTURE_ENTRY(void){unsigned count=0;TF f=tf_fresh(INIT);TCK(DONE,INIT_PRE INIT_POST);assert(f.fx==85&&f.last_ctor==17943&&f.last_get==138&&f.last_slot==17932);
 f=tf_fresh(INIT);f.indexed=true;TCK(DONE,INIT_PRE INIT_POST);assert(f.last_ctor==17903&&f.last_get==139);
 f=tf_fresh(INIT);f.shader_null=true;TCK(DONE,INIT_PRE INIT_POST);
 f=tf_fresh(INIT);f.editor=true;f.fx=86;TCK(DONE,INIT_PRE);assert(f.fx==86&&!f.last_ctor);
 f=tf_fresh(INIT);f.inner.data_present=false;TCK(INC,"JBQAVIvbxwhredk!MeAVgd");
 f=tf_fresh(INIT);f.bad_base=true;TCK(INC,"JB");
 f=tf_fresh(INIT);f.bad_data=true;TCK(INC,INIT_PRE "AVgdh");
 f=tf_fresh(INIT);f.fail_fx=true;TCK(INC,INIT_PRE INIT_POST);assert(f.fx==85);
 f=tf_fresh(UNINIT);TCK(DONE,UNINIT_PRE "RF");assert(!f.fx&&!f.last_slot);
 f=tf_fresh(UNINIT);f.fx=85;TCK(DONE,UNINIT_PRE "RLF");assert(!f.fx&&f.last_slot==17933);
 f=tf_fresh(UNINIT);f.fx=85;f.fail_fx=true;TCK(INC,UNINIT_PRE "RL");assert(f.fx==85);
 {MarvelIndexedShaderQueryOps o={tf_indexed_own,tf_indexed_field};const MarvelOriginalAnimationMetadataCall a={DATA,300};bool yes=true;f=tf_fresh(INIT);assert(marvel_original_animator_data_has_indexed_shader(&o,&f,&a,&yes)&&!yes);++count;f=tf_fresh(INIT);f.indexed=true;assert(marvel_original_animator_data_has_indexed_shader(&o,&f,&a,&yes)&&yes);++count;}
 printf("PASS %u original TintedOverlay lifecycle checks\n",count);return 0;}
