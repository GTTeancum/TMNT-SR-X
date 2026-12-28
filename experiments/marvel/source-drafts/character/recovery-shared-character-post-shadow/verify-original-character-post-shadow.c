#include "marvel_original_character_post_shadow.h"
#define MARVEL_TINTED_FIXTURE_ENTRY prior_tinted_fixture_main
#include "verify-original-tinted-overlay-lifecycle.c"
#undef MARVEL_TINTED_FIXTURE_ENTRY
typedef struct PF{TF tint;bool editor,trail,have_flash,equipment,indexed,bad_base,grab_ok,paths[3],fresh_null;unsigned path_reads[3],adds;}PF;
static bool ps(PF*f,char c){return step(&f->tint.inner,c);}
static bool phase(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterPostShadowPhase m,unsigned entry,unsigned exit){PF*f=c;return a->object==1&&a->source_visit==10&&((m==5363&&entry==0x383&&exit==0x443)||(m==5364&&entry==0x6a&&exit==0x99))&&ps(f,'Q');}
static bool context(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=60;return ps(f,'M');}
static bool pm_editor(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,bool*b){PF*f=c;(void)a;*b=f->editor;return r==60&&ps(f,'e');}
static bool trail(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=f->trail?64:0;return ps(f,'T');}
static bool actor_animator(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=61;return ps(f,'a');}
static bool actor_animator_visit(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorCall*v){PF*f=c;(void)a;*v=(MarvelOriginalAnimatorCall){r,400};return r==61&&(m==16815||m==16899)&&ps(f,'v');}
static bool actor_query(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){PF*f=c;return a->animator==61&&a->source_visit==400&&m==16815&&ps(f,'q');}
static bool actor_data(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=62;return ps(f,'d');}
static bool actor_metadata(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef r,MarvelOriginalAnimationMetadataCall*v){PF*f=c;(void)a;*v=(MarvelOriginalAnimationMetadataCall){r,401};return r==62&&ps(f,'h');}
static bool actor_index_own(void*c,const MarvelOriginalAnimationMetadataCall*a){PF*f=c;return a->object==62&&a->source_visit==401&&ps(f,'g');}
static bool actor_index_field(void*c,const MarvelOriginalAnimationMetadataCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=f->indexed?63:0;return ps(f,'i');}
static bool trail_init(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,bool b){PF*f=c;(void)a;return r==64&&b==f->indexed&&ps(f,'I');}
static bool trail_setup(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef v){PF*f=c;(void)a;return r==64&&v==61&&ps(f,'S');}
static bool flash(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=f->have_flash?65:0;return ps(f,'F');}
static bool flash_lifecycle(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned m){PF*f=c;(void)a;return r==65&&m==(f->tint.inner.method==INIT?17932u:17933u)&&ps(f,'x');}
static bool equipment(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=f->equipment?COMPONENT:0;return ps(f,'E');}
static bool equipment_visit(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned slot,unsigned*m,MarvelOriginalComponentCall*v){PF*f=c;(void)a;*m=f->tint.inner.method==INIT?1273:1274;*v=(MarvelOriginalComponentCall){r,110};return r==COMPONENT&&slot==(f->tint.inner.method==INIT?1186u:1187u)&&ps(f,'j');}
static bool path_get(void*c,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;unsigned k=m==5061?0:m==5055?1:2;assert(m==5061||m==5055||m==5160);++f->path_reads[k];*r=f->paths[k]&&!(f->fresh_null&&f->path_reads[k]>1)?71+k:0;return ps(f,(char)('1'+k));}
static bool empty(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,bool*b){PF*f=c;(void)a;*b=!r;return ps(f,'s');}
static bool pool_mgr(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=74;return ps(f,'p');}
static bool add_pool(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef manager,MarvelOriginalAnimatorRef r,int32_t n,bool b){PF*f=c;(void)a;assert(manager==74&&n==5&&b&&(f->fresh_null?!r:r>=71&&r<=73));++f->adds;return ps(f,'A');}
static bool grab(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r){PF*f=c;(void)a;return !r&&ps(f,'G')&&f->grab_ok;}
static bool base_visit(void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalGameObjectCall*v){PF*f=c;*v=(MarvelOriginalGameObjectCall){f->bad_base?a->object+1:a->object,111};return ps(f,'B');}
static bool actor_own(void*c,const MarvelOriginalGameObjectCall*a,unsigned m){PF*f=c;return a->object==1&&a->source_visit==111&&m==9060&&ps(f,'o');}
static bool animated_own(void*c,const MarvelOriginalAnimatedObjectCall*a,unsigned m){PF*f=c;return a->object==1&&a->source_visit==111&&m==17764&&ps(f,'k');}
static bool actor_anim_uninit(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){PF*f=c;return a->animator==61&&m==16899&&ps(f,'u');}
static bool go_own(void*c,const MarvelOriginalGameObjectCall*a,unsigned m){PF*f=c;(void)a;return (m==9480||m==9702||m==9411)&&ps(f,m==9480?'O':m==9702?'P':'L');}
static bool go_unlink(void*c,const MarvelOriginalGameObjectCall*a){PF*f=c;(void)a;return ps(f,'-');}
static bool go_serialized(void*c,const MarvelOriginalGameObjectCall*a,MarvelOriginalAnimatorRef r){PF*f=c;(void)a;return !r&&ps(f,'z');}
static bool go_init(void*c,const MarvelOriginalGameObjectCall*a,bool b){PF*f=c;(void)a;return !b&&ps(f,'i');}
static bool go_creator(void*c,const MarvelOriginalGameObjectCall*a,MarvelOriginalAnimatorRef r){PF*f=c;(void)a;return !r&&ps(f,'K');}
static bool go_disposed(void*c,const MarvelOriginalGameObjectCall*a,bool b){PF*f=c;(void)a;return b&&ps(f,'D');}
static bool go_link(void*c,const MarvelOriginalGameObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=0;return ps(f,'l');}
static bool base_go_uninit(void*c,const MarvelOriginalAnimatedObjectCall*a){MarvelOriginalGameObjectLifecycleOps g={.ctx=c,.owns_body=go_own,.unlink_all_messages=go_unlink,.store_serialized_data=go_serialized,.set_initialized=go_init,.set_creator=go_creator,.set_disposed=go_disposed,.link_field=go_link};return marvel_original_game_object_uninit(&g,a);}
static bool actor_fsm(void*c,const MarvelOriginalGameObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=66;return ps(f,'f');}
static bool actor_fsm_uninit(void*c,const MarvelOriginalGameObjectCall*a,MarvelOriginalAnimatorRef r){PF*f=c;(void)a;return r==66&&ps(f,'U');}
static bool actor_body(void*c,const MarvelOriginalGameObjectCall*a,MarvelOriginalAnimatorRef*r){PF*f=c;(void)a;*r=0;return ps(f,'b');}
static PF pf_fresh(MarvelOverlayLifecycleMethod m){PF f={0};f.tint=tf_fresh(m);f.have_flash=true;f.grab_ok=true;return f;}
static MarvelCharacterPostShadowResult run(PF*f){Fixture*i=&f->tint.inner;
 MarvelOriginalAnimatorQueryOps tq={.ctx=i,.owns_body=tf_query,.animation_data=data,.current_animation_id=current_id};
 MarvelOriginalAnimatorPlayOps tp={.ctx=i,.query=&tq,.set_visible=visible,.set_paused=paused,.store_play_reversed=reversed,.set_play_speed=play_speed};
 MarvelOriginalAnimatorSetterOps ts={.ctx=i,.play=&tp,.owns_body=setter_own,.store_current_animation_id=store_id,.store_looped_once=looped,.store_looping_sound=looping};
 MarvelOriginalAnimatorDataLifecycleOps tl={.ctx=i,.setter=&ts,.owns_body=reset_own,.animation_texture_id_min=texture_min,.set_current_animation_texture_id=set_texture,.shader_palette_index_min=palette_min,.set_current_shader_palette_index=set_palette,.enable_animation_messages=enable_get,.set_enable_animation_messages=enable_set,.set_anim_color_white=anim_white,.set_blink_color_white=blink_white,.set_blink_type=blink_type,.set_blink_texture=blink_texture,.set_blink_time=blink_time,.set_scale=scale,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,.set_rotation=rotation};
 MarvelOriginalAnimationMetadataInitOps tm={.ctx=i,.owns_body=meta_own,.initialized=initialized};
 MarvelOriginalAnimatorInitOps ti={.ctx=i,.lifecycle=&tl,.metadata=&tm,.owns_body=init_own,.set_audio_message_enabled=audio_enabled,.animation_set_path=path,.warn_unloaded_animation_data=warning,.data_visit=data_visit};
 MarvelOverlayLifecycleOps ov={&ti,owns_overlay,animator_field,tf_anim_visit,stop_visit,resume,track,priority};
 MarvelTintedOverlayResetOps common={.overlay=&ov,.context_manager_singleton=tf_context,.editor_mode=tf_editor,.tinted_flash_field=tf_field};
 MarvelIndexedShaderQueryOps tidx={tf_indexed_own,tf_indexed_field};MarvelTintedOverlayLifecycleOps t={&common,&tidx,tf_own,tf_base,tf_data_visit,tf_game_context,tf_shader,tf_construct,tf_store,tf_lifecycle};
 MarvelOriginalAnimatorQueryOps q={.ctx=f,.owns_body=actor_query,.animation_data=actor_data};MarvelOriginalAnimatorPlayOps p={.ctx=f,.query=&q};MarvelOriginalAnimatorSetterOps s={.ctx=f,.play=&p};MarvelOriginalAnimatorDataLifecycleOps l={.ctx=f,.setter=&s};MarvelOriginalAnimatorInitOps ai={.ctx=f,.lifecycle=&l,.owns_body=actor_anim_uninit};
 MarvelOriginalAnimatedObjectInitOps ao={.ctx=f,.animator_init=&ai,.owns_body=animated_own,.base_game_object_uninit=base_go_uninit,.animator=actor_animator,.animator_visit=actor_animator_visit};
 MarvelOriginalActor2dLifecycleOps a2={.ctx=f,.animated_init=&ao,.owns_body=actor_own,.fsm=actor_fsm,.fsm_uninit=actor_fsm_uninit,.body_component=actor_body};
 MarvelIndexedShaderQueryOps idx={actor_index_own,actor_index_field};
 MarvelCharacterPostShadowOps o={&a2,&t,&idx,phase,context,pm_editor,trail,actor_metadata,trail_init,trail_setup,flash,flash_lifecycle,equipment,equipment_visit,path_get,empty,pool_mgr,add_pool,grab,base_visit};
 const MarvelOriginalAnimatedObjectCall a={1,10};return marvel_original_character_post_shadow(&o,f,&a,i->method==INIT?MARVEL_CHARACTER_POST_SHADOW_INIT:MARVEL_CHARACTER_POST_SHADOW_UNINIT);
}
#define READY MARVEL_POST_SHADOW_FOREACH_READY
#define RET MARVEL_POST_SHADOW_SOURCE_RETURN
#define FAIL MARVEL_POST_SHADOW_INCOMPLETE
#define IP "QMeTTFxE"
#define POOLS "1s2s3s"
#define BASE_UNINIT "GBokavuOP-ziKDLllfUb"
#define PCK(w,t) do{MarvelCharacterPostShadowResult r=run(&f);if(r!=(w)||strcmp(f.tint.inner.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.tint.inner.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.tint.inner.trace,(t)));++count;}while(0)
int main(void){unsigned count=0;PF f=pf_fresh(INIT);PCK(READY,IP POOLS);
 f=pf_fresh(INIT);f.editor=true;PCK(READY,"QMe");
 f=pf_fresh(INIT);f.trail=true;f.indexed=true;PCK(READY,"QMeTavqdhgiITaSFxE" POOLS);
 f=pf_fresh(INIT);f.paths[0]=f.paths[1]=f.paths[2]=true;PCK(READY,IP "1sp1A2sp2A3sp3A");assert(f.adds==3);
 f=pf_fresh(INIT);f.paths[0]=true;f.fresh_null=true;PCK(READY,IP "1sp1A2s3s");assert(f.adds==1);
 f=pf_fresh(INIT);f.have_flash=false;PCK(FAIL,"QMeTTF");
 f=pf_fresh(INIT);f.equipment=true;f.tint.indexed=true;PCK(READY,IP "j" INIT_PRE INIT_POST POOLS);
 f=pf_fresh(UNINIT);f.have_flash=false;PCK(RET,"QFE" BASE_UNINIT);
 f=pf_fresh(UNINIT);f.equipment=true;f.tint.fx=85;PCK(RET,"QFxEj" UNINIT_PRE "RLF" BASE_UNINIT);
 f=pf_fresh(UNINIT);f.grab_ok=false;PCK(FAIL,"QFxEG");
 f=pf_fresh(UNINIT);f.bad_base=true;PCK(FAIL,"QFxEGB");
 f=pf_fresh(INIT);f.paths[0]=true;f.tint.inner.fail=12;PCK(FAIL,IP "1sp1");
 printf("PASS %u original Character post-shadow checks\n",count);return 0;}
