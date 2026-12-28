#include "marvel_original_geometry.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalContextManager,cm);O(MarvelOriginalScene2d,scene);O(MarvelOriginalWaypointSequence,seq);O(MarvelOriginalGameObject2d,obj);
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalWaveContent{int token;};static MarvelOriginalWaveContent post={1};
struct MarvelOriginalSourceFSM{int token;};static MarvelOriginalSourceFSM fsm={1};
typedef struct F{char trace[64];size_t n,fail;bool editor,serializing,auto_present,auto_value,intro_played,active;unsigned post_clears,duplicate_visits,state_writes,contexts,scene_reads;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool base(void*v,MarvelOriginalCamBlock*s){F*f=v;assert(s==&self);return visit(f,'B');}
static bool context(void*v,const MarvelOriginalContextManager**out){F*f=v;if(!visit(f,'C'))return false;++f->contexts;*out=&cm;return true;}
static bool editor(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm&&f->contexts==1);if(!visit(f,'E'))return false;*out=f->editor;return true;}
static bool serial(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm&&f->contexts==2);if(!visit(f,'S'))return false;*out=f->serializing;return true;}
static bool active(void*v,const MarvelOriginalScene2d**out){F*f=v;if(!visit(f,'a'))return false;++f->scene_reads;*out=f->active?&scene:NULL;return true;}
static bool auto_objects(void*v,const MarvelOriginalScene2d*p,const MarvelOriginalGameObjectSequence**out){F*f=v;assert(p==&scene&&f->scene_reads==1);if(!visit(f,'g'))return false;*out=&seq;return true;}
static bool first(void*v,const MarvelOriginalWaypointSequence*p,const MarvelOriginalGameObject2d**out){F*f=v;assert(p==&seq);if(!visit(f,'f'))return false;*out=f->auto_present?&obj:NULL;return true;}
static bool auto_write(void*v,MarvelOriginalCamBlock*s,bool x){F*f=v;assert(s==&self&&x==f->auto_present);if(!visit(f,'A'))return false;f->auto_value=x;return true;}
static bool intro(void*v,MarvelOriginalCamBlock*s,bool x){F*f=v;assert(s==&self&&!x);if(!visit(f,'I'))return false;f->intro_played=x;return true;}
static bool get_post(void*v,MarvelOriginalCamBlock*s,MarvelOriginalWaveContent**out){F*f=v;assert(s==&self&&!f->intro_played);if(!visit(f,'p'))return false;*out=&post;return true;}
static bool clear(void*v,MarvelOriginalWaveContent*p){F*f=v;assert(p==&post);if(!visit(f,'Z'))return false;++f->post_clears;return true;}
static bool get_waypoint(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaypointContainer**out){F*f=v;assert(s==&self);if(!visit(f,'w'))return false;*out=NULL;return true;}
static bool duplicates(void*v,MarvelOriginalCamBlock*s){F*f=v;assert(s==&self&&f->contexts==2&&f->post_clears==1);if(!visit(f,'D'))return false;++f->duplicate_visits;return true;}
static bool get_fsm(void*v,MarvelOriginalCamBlock*s,MarvelOriginalSourceFSM**out){F*f=v;assert(s==&self&&f->duplicate_visits==1);if(!visit(f,'F'))return false;*out=&fsm;return true;}
static bool set_state(void*v,MarvelOriginalSourceFSM*p,int32_t state){F*f=v;assert(p==&fsm&&state==0);if(!visit(f,'T'))return false;++f->state_writes;return true;}
static const MarvelOriginalCamBlockResetOps ops={.path={.limits={.get_waypoint_container=get_waypoint},.get_context_manager=context,.get_serializing=serial,.get_active_scene=active,.first_or_default=first},.base_game_object_reset=base,.get_editor_mode=editor,.get_auto_scroll_objects=auto_objects,.write_is_auto_scroll_level=auto_write,.write_intro_played=intro,.get_post_reset_list=get_post,.clear_object_list=clear,.handle_multiple_instance_of_groups=duplicates,.get_fsm=get_fsm,.fsm_set_state=set_state};
static unsigned checks;
static void expect(F f,const char*trace,bool ok,bool auto_value){assert(marvel_original_camblock_reset(&ops,&f,&self)==ok);assert(!strcmp(f.trace,trace)&&f.auto_value==auto_value);if(ok)assert(!f.intro_played&&f.post_clears==1&&f.duplicate_visits==1&&f.state_writes==1);else assert(f.state_writes==0);++checks;}
int main(void){
    F f={.serializing=true,.active=true,.auto_present=true,.intro_played=true};const char*full="BCEagfAIpZCSDFT";
    expect(f,full,true,true);
    f.auto_present=false;f.auto_value=true;expect(f,full,true,false);
    expect((F){.editor=true,.serializing=true,.auto_value=true,.intro_played=true},"BCEIpZCSDFT",true,true);
    expect((F){.editor=true,.auto_value=true,.intro_played=true},"BCEIpZCSwawDFT",true,true);
    expect((F){.intro_played=true},"BCEa",false,false);
    f=(F){.serializing=true,.active=true,.auto_present=true,.intro_played=true};
    for(size_t i=1;i<=strlen(full);++i){char p[64]={0};memcpy(p,full,i);f.fail=i;expect(f,p,false,i>7);}
    MarvelOriginalCamBlockResetOps missing=ops;missing.handle_multiple_instance_of_groups=NULL;f=(F){.serializing=true,.active=true,.auto_present=true,.intro_played=true};assert(!marvel_original_camblock_reset(&missing,&f,&self));assert(!strcmp(f.trace,"BCEagfAIpZCS")&&f.state_writes==0&&f.post_clears==1);++checks;
    printf("PASS %u shared camera-block reset checks\n",checks);return 0;
}
