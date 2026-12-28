#include "marvel_original_room_exit_step_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int step=1;
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
typedef struct F{char t[16];unsigned n,fail,writes;bool deny,keep;int32_t values[5],written;}F;
static bool V(F*f,char c){f->t[f->n++]=c;return f->n!=f->fail;}
static bool owns(void*v,MarvelOriginalRepresentativeRef x){F*f=v;return !f->deny&&x.object==&step&&x.lifetime==1;}
static bool read_int(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalRoomExitStepField k,int32_t*out){F*f=v;assert(owns(v,x)&&k>=MARVEL_ORIGINAL_EXIT_STEP_ACTION&&k<=MARVEL_ORIGINAL_EXIT_STEP_HEIGHT);unsigned i=k-MARVEL_ORIGINAL_EXIT_STEP_ACTION;if(!V(f,"AXYWH"[i]))return false;*out=f->values[i];return true;}
static bool keep(void*v,MarvelOriginalRepresentativeRef x,bool*out){F*f=v;assert(owns(v,x));if(!V(f,'K'))return false;*out=f->keep;return true;}
static bool action(void*v,MarvelOriginalRepresentativeRef x,int32_t value){F*f=v;assert(owns(v,x)&&value==1);if(!V(f,'a'))return false;f->written=value;++f->writes;return true;}
static bool object_ctor(void*v,MarvelOriginalRepresentativeRef x){F*f=v;assert(owns(v,x)&&f->written==1);return V(f,'O');}
static bool rect(void*v,int32_t x,int32_t y,int32_t w,int32_t h,MarvelOriginalRectangle*out){F*f=v;assert(x==f->values[1]&&y==f->values[2]&&w==f->values[3]&&h==f->values[4]);if(!V(f,'R'))return false;*out=(MarvelOriginalRectangle){x,y,w,h};return true;}
static const MarvelOriginalGeometryOps geometry={.source_rectangle_ctor=rect};
static MarvelOriginalRoomExitStepOps ops(F*f){return(MarvelOriginalRoomExitStepOps){.ctx=f,.owns_step=owns,.read_int=read_int,.read_keep_previous_y=keep,.write_action=action,.base_object_ctor=object_ctor,.geometry=&geometry};}
static unsigned checks;
static void zone_case(F f,const char*t,MarvelOriginalRepresentativeResult status){MarvelOriginalRoomExitStepOps o=ops(&f);MarvelOriginalRectangle r={91,92,93,94};assert(marvel_original_room_exit_step_get_zone(R(&step),&o,&r)==status&&!strcmp(f.t,t));if(status==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED)assert(r.x==f.values[1]&&r.y==f.values[2]&&r.width==f.values[3]&&r.height==f.values[4]);else assert(r.x==91&&r.y==92&&r.width==93&&r.height==94);++checks;}
int main(void){const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,u=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;F f={.values={2,-4,7,-9,0}};zone_case(f,"XYWHR",yes);for(unsigned i=1;i<=5;i++){char t[8]={0};memcpy(t,"XYWHR",i);F q=f;q.fail=i;zone_case(q,t,no);}zone_case((F){.deny=true},"",u);MarvelOriginalRoomExitStepOps o=ops(&f);for(unsigned i=0;i<5;i++){f.n=0;f.t[0]=0;int32_t out=99;assert(marvel_original_room_exit_step_get_int(R(&step),&o,(MarvelOriginalRoomExitStepField)(MARVEL_ORIGINAL_EXIT_STEP_ACTION+i),&out)==yes&&out==f.values[i]&&f.n==1&&f.t[0]=="AXYWH"[i]);++checks;}f=(F){.keep=true};bool b=false;assert(marvel_original_room_exit_step_get_keep_y(R(&step),&o,&b)==yes&&b&&!strcmp(f.t,"K"));++checks;f=(F){0};assert(marvel_original_room_exit_step_ctor(R(&step),&o)==yes&&f.writes==1&&!strcmp(f.t,"aO"));++checks;for(unsigned j=1;j<=2;j++){f=(F){.fail=j};assert(marvel_original_room_exit_step_ctor(R(&step),&o)==no&&f.writes==(j==2)&&f.n==j&&!strncmp(f.t,"aO",j));++checks;}printf("PASS %u shared RoomExitStep metadata checks\n",checks);}
