#include "marvel_original_overlay_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#define COMPONENT UINT64_C(10)
#define ANIMATOR UINT64_C(20)
#define DATA UINT64_C(30)
#define PATH UINT64_C(40)
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
#define INIT MARVEL_OVERLAY_INIT
#define UNINIT MARVEL_OVERLAY_UNINIT
#define RESET MARVEL_OVERLAY_RESET
#define STOP MARVEL_OVERLAY_STOP
static unsigned cases;
typedef struct Fixture{MarvelOverlayLifecycleMethod method;bool clear_resume,data_present,bad_anim,bad_stop,same_anim_visit,same_stop_visit;unsigned null_anim_at,n,fail,animator_gets,current_anim_method,enable_writes;uint64_t next,anim_visit,stop_visit,data_visit;char trace[96];}Fixture;
static Fixture fresh(MarvelOverlayLifecycleMethod m){Fixture f={0};f.method=m;f.next=200;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static void ac(Fixture*f,const MarvelOriginalAnimatorCall*a){assert(a->animator==ANIMATOR&&a->source_visit==f->anim_visit);}
static bool owns_overlay(void*c,const MarvelOriginalComponentCall*a,MarvelOverlayLifecycleMethod m){Fixture*f=c;assert(a->component==COMPONENT);if(m==STOP&&f->method==RESET)assert(a->source_visit==f->stop_visit);else assert(m==f->method&&a->source_visit==100);return step(f,'Q');}
static bool animator_field(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->component==COMPONENT);if(!step(f,'A'))return false;++f->animator_gets;*v=f->animator_gets==f->null_anim_at?0:ANIMATOR;return true;}
static bool animator_visit(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorCall*v){Fixture*f=c;assert(a->component==COMPONENT&&r==ANIMATOR&&(m==16898||m==16899||m==16900||m==16912));if(!step(f,'V'))return false;f->current_anim_method=m;f->anim_visit=++f->next;*v=(MarvelOriginalAnimatorCall){f->bad_anim?ANIMATOR+1:ANIMATOR,f->same_anim_visit?a->source_visit:f->anim_visit};return true;}
static bool stop_visit(void*c,const MarvelOriginalComponentCall*a,MarvelOriginalComponentCall*v){Fixture*f=c;assert(a->component==COMPONENT&&a->source_visit==100&&f->method==RESET);if(!step(f,'C'))return false;f->stop_visit=++f->next;*v=(MarvelOriginalComponentCall){f->bad_stop?COMPONENT+1:COMPONENT,f->same_stop_visit?a->source_visit:f->stop_visit};return true;}
static bool resume(void*c,const MarvelOriginalComponentCall*a,bool v){Fixture*f=c;assert(a->component==COMPONENT&&!v);return step(f,'c');}
static bool track(void*c,const MarvelOriginalComponentCall*a,bool v){Fixture*f=c;assert(a->component==COMPONENT&&a->source_visit==100&&v);return step(f,'t');}
static bool priority(void*c,const MarvelOriginalComponentCall*a,float v){Fixture*f=c;assert(a->component==COMPONENT&&a->source_visit==100&&v==-0.0001f);return step(f,'P');}
static bool init_own(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;ac(f,a);assert(m==f->current_anim_method&&(m==16898||m==16899));return step(f,m==16898?'I':'U');}
static bool reset_own(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;ac(f,a);assert(m==16900&&m==f->current_anim_method);return step(f,'R');}
static bool setter_own(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;ac(f,a);assert((m==16854&&f->current_anim_method==16900)||(m==16912&&f->current_anim_method==16912));return step(f,m==16854?'S':'T');}
static bool data(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;ac(f,a);if(!step(f,'d'))return false;*v=f->data_present?DATA:0;return true;}
static bool visible(void*c,const MarvelOriginalAnimatorCall*a,bool v){Fixture*f=c;ac(f,a);assert(v==(f->current_anim_method==16898));return step(f,'v');}
#define BOOL_SET(name,expected,ch) static bool name(void*c,const MarvelOriginalAnimatorCall*a,bool v){Fixture*f=c;ac(f,a);assert(v==expected);return step(f,ch);}
BOOL_SET(paused,true,'p') BOOL_SET(reversed,false,'r') BOOL_SET(audio_enabled,true,'e') BOOL_SET(hflip,false,'f') BOOL_SET(vflip,false,'F') BOOL_SET(looped,false,'l')
#define INT_SET(name,expected,ch) static bool name(void*c,const MarvelOriginalAnimatorCall*a,int32_t v){Fixture*f=c;ac(f,a);assert(v==expected);return step(f,ch);}
INT_SET(blink_type,0,'b') INT_SET(blink_texture,0,'x') INT_SET(store_id,-1,'j') INT_SET(set_texture,2,'U') INT_SET(set_palette,3,'G')
#define FLOAT_SET(name,expected,ch) static bool name(void*c,const MarvelOriginalAnimatorCall*a,float v){Fixture*f=c;ac(f,a);assert(v==expected);return step(f,ch);}
FLOAT_SET(blink_time,0.1f,'h') FLOAT_SET(scale,1.0f,'s') FLOAT_SET(rotation,0.0f,'o') FLOAT_SET(play_speed,1.0f,'y')
#define ZERO(name,ch) static bool name(void*c,const MarvelOriginalAnimatorCall*a){Fixture*f=c;ac(f,a);return step(f,ch);}
ZERO(blink_white,'w') ZERO(anim_white,'a')
static bool looping(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef v){Fixture*f=c;ac(f,a);assert(!v);return step(f,'L');}
static bool enable_get(void*c,const MarvelOriginalAnimatorCall*a,bool*v){Fixture*f=c;ac(f,a);if(!step(f,'m'))return false;*v=true;return true;}
static bool enable_set(void*c,const MarvelOriginalAnimatorCall*a,bool v){Fixture*f=c;ac(f,a);assert(v==(f->enable_writes!=0));if(!step(f,'n'))return false;++f->enable_writes;return true;}
static bool current_id(void*c,const MarvelOriginalAnimatorCall*a,int32_t*v){Fixture*f=c;ac(f,a);if(!step(f,'i'))return false;*v=1;return true;}
static bool texture_min(void*c,const MarvelOriginalAnimatorCall*a,int32_t*v){Fixture*f=c;ac(f,a);if(!step(f,'u'))return false;*v=2;return true;}
static bool palette_min(void*c,const MarvelOriginalAnimatorCall*a,int32_t*v){Fixture*f=c;ac(f,a);if(!step(f,'g'))return false;*v=3;return true;}
static bool path(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;ac(f,a);if(!step(f,'k'))return false;*v=PATH;return true;}
static bool warning(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef v){Fixture*f=c;ac(f,a);assert(v==PATH);return step(f,'!');}
static bool data_visit(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef d,MarvelOriginalAnimationMetadataCall*v){Fixture*f=c;ac(f,a);assert(d==DATA);if(!step(f,'D'))return false;f->data_visit=++f->next;*v=(MarvelOriginalAnimationMetadataCall){d,f->data_visit};return true;}
static bool meta_own(void*c,const MarvelOriginalAnimationMetadataCall*a,unsigned m){Fixture*f=c;assert(a->object==DATA&&a->source_visit==f->data_visit&&m==16988);return step(f,'M');}
static bool initialized(void*c,const MarvelOriginalAnimationMetadataCall*a,bool*v){Fixture*f=c;assert(a->object==DATA&&a->source_visit==f->data_visit);if(!step(f,'z'))return false;*v=true;return true;}
static void check(Fixture*f,const char*t,MarvelComponentStatus want){
 MarvelOriginalAnimatorQueryOps q={.ctx=f,.animation_data=data,.current_animation_id=current_id};
 MarvelOriginalAnimatorPlayOps p={.ctx=f,.query=&q,.set_visible=visible,.set_paused=paused,.store_play_reversed=reversed,.set_play_speed=play_speed};
 MarvelOriginalAnimatorSetterOps s={.ctx=f,.play=&p,.owns_body=setter_own,.store_current_animation_id=store_id,.store_looped_once=looped,.store_looping_sound=looping};
 MarvelOriginalAnimatorDataLifecycleOps l={.ctx=f,.setter=&s,.owns_body=reset_own,.animation_texture_id_min=texture_min,.set_current_animation_texture_id=set_texture,.shader_palette_index_min=palette_min,.set_current_shader_palette_index=set_palette,.enable_animation_messages=enable_get,.set_enable_animation_messages=enable_set,.set_anim_color_white=anim_white,.set_blink_color_white=blink_white,.set_blink_type=blink_type,.set_blink_texture=blink_texture,.set_blink_time=blink_time,.set_scale=scale,.set_horizontal_flipped=hflip,.set_vertical_flipped=vflip,.set_rotation=rotation};
 MarvelOriginalAnimationMetadataInitOps m={.ctx=f,.owns_body=meta_own,.initialized=initialized};
 MarvelOriginalAnimatorInitOps init={.ctx=f,.lifecycle=&l,.metadata=&m,.owns_body=init_own,.set_audio_message_enabled=audio_enabled,.animation_set_path=path,.warn_unloaded_animation_data=warning,.data_visit=data_visit};
 MarvelOverlayLifecycleOps o={&init,owns_overlay,animator_field,animator_visit,stop_visit,resume,track,priority};
 const MarvelOriginalComponentCall a={COMPONENT,100};MarvelComponentStatus r=marvel_original_overlay_lifecycle(&o,f,&a,f->method,f->clear_resume);
 if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);
 assert(r==want&&!strcmp(t,f->trace));++cases;
}
#define CHECK(t,r) check(&f,t,r)
#define RESET_TRACE "QAVRmnijSdnauUgGbxwhsfFoylLCQcAVTvptP"
int main(void){Fixture f=fresh(INIT);CHECK("QAVIvbxwhredk!",DONE);f=fresh(INIT);f.data_present=true;CHECK("QAVIvbxwhreddDMz",DONE);f=fresh(UNINIT);CHECK("QAVU",DONE);f=fresh(STOP);CHECK("QAVTvp",DONE);f=fresh(STOP);f.clear_resume=true;CHECK("QcAVTvp",DONE);f=fresh(RESET);CHECK(RESET_TRACE,DONE);assert(f.animator_gets==2&&f.enable_writes==2);
 f=fresh(INIT);f.bad_anim=true;CHECK("QAV",INC);f=fresh(INIT);f.same_anim_visit=true;CHECK("QAV",INC);f=fresh(STOP);f.null_anim_at=1;CHECK("QA",INC);f=fresh(RESET);f.bad_stop=true;CHECK("QAVRmnijSdnauUgGbxwhsfFoylLC",INC);f=fresh(RESET);f.same_stop_visit=true;CHECK("QAVRmnijSdnauUgGbxwhsfFoylLC",INC);f=fresh(RESET);f.null_anim_at=2;CHECK("QAVRmnijSdnauUgGbxwhsfFoylLCQcA",INC);
 {const char*t=RESET_TRACE;char pre[96];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(pre,t,i);pre[i]=0;f=fresh(RESET);f.fail=i;CHECK(pre,i==1?NS:INC);}}
 printf("PASS %u original Overlay lifecycle composition cases\n",cases);return 0;}
