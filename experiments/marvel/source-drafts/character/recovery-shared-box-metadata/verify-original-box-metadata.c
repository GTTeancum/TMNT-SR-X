#include "marvel_original_box_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelArmorCharacter{int opaque;};static MarvelArmorCharacter actor;static unsigned cases;
#define BASE UINT64_C(10)
#define OVR UINT64_C(20)
#define OVERLAY UINT64_C(30)
#define FRAME(a) ((a)+1000u)
#define LIST(a) ((a)+2000u)
#define HIT(a) ((a)+3000u)
#define NAME(a) ((a)+4000u)
#define AB MARVEL_FRAME_ATTACK_BOX
#define VB MARVEL_FRAME_VULNERABILITY_BOX
#define NS MARVEL_DAMAGE_RECORD_NOT_STARTED
#define INC MARVEL_DAMAGE_RECORD_INCOMPLETE
#define DONE MARVEL_DAMAGE_RECORD_COMPLETE
#define AAC MARVEL_BOX_ANIM_ATTACK_COUNT
#define AVC MARVEL_BOX_ANIM_VULN_COUNT
#define AAI MARVEL_BOX_ANIM_ATTACK_INFO
#define AVI MARVEL_BOX_ANIM_VULN_INFO
#define AAN MARVEL_BOX_ANIM_ATTACK_NAME
#define AVN MARVEL_BOX_ANIM_VULN_NAME
#define CAC MARVEL_BOX_CHAR_ATTACK_COUNT
#define CVC MARVEL_BOX_CHAR_VULN_COUNT
#define CAI MARVEL_BOX_CHAR_ATTACK_INFO
#define CVI MARVEL_BOX_CHAR_VULN_INFO
#define CAN MARVEL_BOX_CHAR_ATTACK_NAME
#define CVN MARVEL_BOX_CHAR_VULN_NAME
typedef struct Fixture{MarvelBoxMetadataMethod method;int32_t index,expected_item,base_counts[4],overlay_count;bool has_overlay,visible,vulnerable,no_data,null_item,null_name,bad_anim_visit,bad_meta_visit,in_frame;unsigned n,fail,frame_reads,boxes_reads,overlay_reads,base_count_reads,null_frame_at,null_boxes_at,null_overlay_at,nested_data_reads;uint64_t next_visit,last_anim_visit,last_meta_visit;MarvelOriginalAnimatorRef last_anim,last_meta;unsigned last_method,last_getter;char trace[128];}Fixture;
static Fixture fresh(MarvelBoxMetadataMethod m){Fixture f={0};f.method=m;f.index=f.expected_item=1;f.base_counts[0]=f.base_counts[1]=f.base_counts[2]=f.base_counts[3]=2;f.overlay_count=3;f.visible=f.vulnerable=true;f.next_visit=100;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static MarvelOriginalFrameMetadataKind kind(Fixture*f){switch(f->method){case AVC:case AVI:case AVN:case CVC:case CVI:case CVN:return VB;default:return AB;}}
static bool qual_char(void*c,MarvelArmorCharacter*a,MarvelBoxMetadataMethod m,int32_t i){Fixture*f=c;assert(a==&actor&&m==f->method&&i==f->index);return step(f,'Q');}
static bool own_anim(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;if(f->method>=16934){assert(a->animator==BASE&&a->source_visit==1&&m==(unsigned)f->method);}else assert(a->animator==f->last_anim&&a->source_visit==f->last_anim_visit&&m==f->last_method);return step(f,'A');}
static bool char_anim(void*c,MarvelArmorCharacter*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a==&actor);if(!step(f,'C'))return false;*v=BASE;return true;}
static bool overlay_field(void*c,MarvelArmorCharacter*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a==&actor);if(!step(f,'L'))return false;++f->overlay_reads;*v=f->has_overlay&&f->overlay_reads!=f->null_overlay_at?OVERLAY:0;return true;}
static bool visible(void*c,MarvelOriginalAnimatorRef a,bool*v){Fixture*f=c;assert(a==OVERLAY);if(!step(f,'V'))return false;*v=f->visible;return true;}
static bool vulnerable(void*c,MarvelArmorCharacter*a,bool*v){Fixture*f=c;assert(a==&actor);if(!step(f,'U'))return false;*v=f->vulnerable;return true;}
static bool overlay_anim(void*c,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a==OVERLAY);if(!step(f,'O'))return false;*v=OVR;return true;}
static bool anim_visit(void*c,MarvelArmorCharacter*a,MarvelOriginalAnimatorRef over,MarvelOriginalAnimatorRef anim,unsigned wrapper,unsigned method,MarvelOriginalAnimatorCall*v){Fixture*f=c;assert(a==&actor&&anim==(over?OVR:BASE));unsigned expected=0;switch(method){case AAC:expected=over?1254:17778;break;case AVC:expected=over?1258:17781;break;case AAI:expected=over?1257:17779;break;case AVI:expected=over?1260:17780;break;case AAN:expected=over?1256:17784;break;case AVN:expected=over?1261:17787;break;}assert(wrapper==expected);if(!step(f,'J'))return false;f->last_anim=anim;f->last_method=method;f->last_anim_visit=++f->next_visit;*v=(MarvelOriginalAnimatorCall){f->bad_anim_visit?anim+1:anim,f->last_anim_visit};return true;}
static void actual_call(const MarvelOriginalAnimatorCall*a){assert(a->animator==BASE||a->animator==OVR);assert(a->source_visit);}
static bool own_setter(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;actual_call(a);assert(m==16873&&!f->in_frame);if(!step(f,'F'))return false;++f->frame_reads;f->in_frame=true;return true;}
static bool own_query(void*c,const MarvelOriginalAnimatorCall*a,unsigned m){Fixture*f=c;actual_call(a);assert(m==16855&&f->in_frame);return true;}
static bool anim_data(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;actual_call(a);if(f->in_frame)++f->nested_data_reads;else if(!step(f,'D'))return false;*v=f->no_data?0:a->animator+100u;if(f->no_data)f->in_frame=false;return true;}
static bool animations(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef d,MarvelOriginalAnimatorRef*v){Fixture*f=c;actual_call(a);assert(f->in_frame&&d==a->animator+100u);*v=a->animator+200u;return true;}
static bool current_anim_id(void*c,const MarvelOriginalAnimatorCall*a,int32_t*v){Fixture*f=c;actual_call(a);assert(f->in_frame);*v=0;return true;}
static bool animation_at(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef l,int32_t i,MarvelOriginalAnimatorRef*v){Fixture*f=c;actual_call(a);assert(f->in_frame&&l==a->animator+200u&&i==0);*v=a->animator+300u;return true;}
static bool frame_id(void*c,const MarvelOriginalAnimatorCall*a,int32_t*v){Fixture*f=c;actual_call(a);assert(f->in_frame);*v=f->frame_reads==f->null_frame_at?-1:0;if(*v<0)f->in_frame=false;return true;}
static bool frames(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef clip,MarvelOriginalAnimatorRef*v){Fixture*f=c;actual_call(a);assert(f->in_frame&&clip==a->animator+300u);*v=a->animator+400u;return true;}
static bool frame_count(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef l,int32_t*v){Fixture*f=c;actual_call(a);assert(f->in_frame&&l==a->animator+400u);*v=1;return true;}
static bool frame_at(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef l,int32_t i,MarvelOriginalAnimatorRef*v){Fixture*f=c;actual_call(a);assert(f->in_frame&&l==a->animator+400u&&i==0);*v=FRAME(a->animator);f->in_frame=false;return true;}
static bool literal_empty(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;actual_call(a);if(!step(f,'E'))return false;*v=9001;return true;}
static bool meta_visit(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef ref,unsigned getter,MarvelOriginalAnimationMetadataCall*v){Fixture*f=c;actual_call(a);assert((getter==16998&&ref==HIT(a->animator))||(getter==(kind(f)==AB?17013u:17015u)&&ref==FRAME(a->animator)));if(!step(f,'G'))return false;f->last_meta=ref;f->last_getter=getter;f->last_meta_visit=++f->next_visit;*v=(MarvelOriginalAnimationMetadataCall){f->bad_meta_visit?ref+1:ref,f->last_meta_visit};return true;}
static bool meta_own(void*c,const MarvelOriginalAnimationMetadataCall*a,unsigned method){Fixture*f=c;assert(a->object==f->last_meta&&a->source_visit==f->last_meta_visit&&method==f->last_getter);return step(f,'P');}
static bool metadata_list(void*c,const MarvelOriginalAnimationMetadataCall*a,MarvelOriginalFrameMetadataKind k,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->object==f->last_meta&&a->source_visit==f->last_meta_visit&&k==kind(f)&&(a->object==FRAME(BASE)||a->object==FRAME(OVR)));if(!step(f,'B'))return false;++f->boxes_reads;*v=f->boxes_reads==f->null_boxes_at?0:LIST(a->object==FRAME(BASE)?BASE:OVR);return true;}
static bool count(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef l,int32_t*v){Fixture*f=c;actual_call(a);assert(l==LIST(a->animator));if(!step(f,'N'))return false;if(a->animator==OVR)*v=f->overlay_count;else{assert(f->base_count_reads<4);*v=f->base_counts[f->base_count_reads++];}return true;}
static bool item(void*c,const MarvelOriginalAnimatorCall*a,MarvelOriginalAnimatorRef l,int32_t i,MarvelOriginalAnimatorRef*v){Fixture*f=c;actual_call(a);assert(l==LIST(a->animator)&&i==f->expected_item);if(!step(f,'I'))return false;*v=f->null_item?0:HIT(a->animator);return true;}
static bool meta_name(void*c,const MarvelOriginalAnimationMetadataCall*a,MarvelOriginalFrameMetadataKind k,MarvelOriginalAnimatorRef ref,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a->object==ref&&ref==f->last_meta&&a->source_visit==f->last_meta_visit&&k==kind(f));if(!step(f,'M'))return false;*v=f->null_name?0:NAME(ref==HIT(BASE)?BASE:OVR);return true;}
static bool static_empty(void*c,MarvelArmorCharacter*a,MarvelOriginalAnimatorRef*v){Fixture*f=c;assert(a==&actor);if(!step(f,'e'))return false;*v=9002;return true;}
static void check(Fixture*f,const char*t,MarvelDamageRecordStatus want,int32_t n,MarvelOriginalAnimatorRef box,MarvelOriginalAnimatorRef name){
 MarvelOriginalAnimatorQueryOps q={.ctx=f,.owns_body=own_query,.animation_data=anim_data,.animations=animations,.current_animation_id=current_anim_id,.animation_at=animation_at,.interned_empty_string=literal_empty,.frames=frames,.frame_count=frame_count,.frame_at=frame_at};
 MarvelOriginalAnimatorPlayOps p={.ctx=f,.query=&q,.current_frame_id=frame_id};MarvelOriginalAnimatorSetterOps s={.ctx=f,.play=&p,.owns_body=own_setter};
 MarvelOriginalAnimationMetadataInitOps m={.ctx=f,.owns_body=meta_own,.frame_metadata_list=metadata_list,.metadata_name=meta_name};
 MarvelBoxMetadataOps ops={&s,&m,qual_char,own_anim,char_anim,overlay_field,visible,vulnerable,overlay_anim,anim_visit,meta_visit,count,item,static_empty};
 MarvelBoxMetadataResult v={123,777,888};MarvelOriginalAnimatorCall a={BASE,1};MarvelDamageRecordStatus r=f->method>=16934?marvel_original_animator_box_metadata(&ops,f,&a,f->method,f->index,&v):marvel_original_character_box_metadata(&ops,f,&actor,f->method,f->index,&v);
 if(r!=want||strcmp(t,f->trace))fprintf(stderr,"actual %s %d expected %s %d\n",f->trace,(int)r,t,(int)want);
 assert(r==want&&!strcmp(t,f->trace));if(want==DONE)assert(v.count==n&&v.box==box&&v.name==name);else assert(v.count==123&&v.box==777&&v.name==888);++cases;
}
#define CHECK(t,r,n,b,s) check(&f,t,r,n,b,s)
#define OVINFO "QCJAFGPBNLLCJAFGPBNOJADFGPBNGPBI"
int main(void){Fixture f=fresh(AAC);CHECK("AFGPBN",DONE,2,0,0);assert(f.nested_data_reads==6);f=fresh(AAC);f.null_frame_at=1;CHECK("AF",DONE,0,0,0);assert(f.nested_data_reads==2);f=fresh(AAC);f.null_boxes_at=1;CHECK("AFGPB",INC,0,0,0);
 f=fresh(AVC);CHECK("ADFFGPBFGPBN",DONE,2,0,0);assert(f.frame_reads==3&&f.nested_data_reads==18);f=fresh(AVC);f.no_data=true;CHECK("AD",DONE,0,0,0);f=fresh(AVC);f.null_frame_at=2;CHECK("ADFF",INC,0,0,0);f=fresh(AVC);f.null_boxes_at=1;CHECK("ADFFGPB",DONE,0,0,0);
 f=fresh(AAI);CHECK("ADFGPBNGPBI",DONE,0,HIT(BASE),0);f=fresh(AVI);CHECK("ADFGPBNGPBI",DONE,0,HIT(BASE),0);f=fresh(AAN);CHECK("ADFGPBNGPBIGPM",DONE,0,0,NAME(BASE));f=fresh(AVN);CHECK("ADFGPBNGPBIGPM",DONE,0,0,NAME(BASE));f=fresh(AAN);f.index=-1;f.null_frame_at=1;CHECK("ADFE",DONE,0,0,9001);f=fresh(AAI);f.index=3;CHECK("ADFGPBN",DONE,0,0,0);f=fresh(AAI);f.null_frame_at=1;CHECK("ADF",INC,0,0,0);f=fresh(AAI);f.bad_meta_visit=true;CHECK("ADFG",INC,0,0,0);
 f=fresh(CAC);CHECK("QCJAFGPBNL",DONE,2,0,0);f=fresh(CAC);f.has_overlay=true;CHECK("QCJAFGPBNLLVLOJAFGPBN",DONE,5,0,0);f=fresh(CAC);f.has_overlay=true;f.visible=false;CHECK("QCJAFGPBNLLV",DONE,2,0,0);f=fresh(CVC);f.has_overlay=true;f.vulnerable=false;CHECK("QCJADFFGPBFGPBNLLVU",DONE,2,0,0);
 f=fresh(CAI);CHECK("QCJAFGPBNCJADFGPBNGPBI",DONE,0,HIT(BASE),0);f=fresh(CAN);f.index=3;CHECK("QCJAFGPBNLe",DONE,0,0,9002);f=fresh(CAI);f.index=3;f.has_overlay=true;f.visible=false;f.base_counts[1]=1;f.expected_item=2;CHECK(OVINFO,DONE,0,HIT(OVR),0);assert(f.frame_reads==3&&f.nested_data_reads==18);f=fresh(CAI);f.index=3;f.has_overlay=true;f.null_overlay_at=2;CHECK("QCJAFGPBNLLCJAFGPBN",INC,0,0,0);f=fresh(CAI);f.bad_anim_visit=true;CHECK("QCJ",INC,0,0,0);
 {const char*t=OVINFO;char pre[128];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(pre,t,i);pre[i]=0;f=fresh(CAI);f.index=3;f.has_overlay=true;f.base_counts[1]=1;f.expected_item=2;f.fail=i;CHECK(pre,i==1?NS:INC,0,0,0);}}
 printf("PASS %u canonical original box metadata cases\n",cases);return 0;}
