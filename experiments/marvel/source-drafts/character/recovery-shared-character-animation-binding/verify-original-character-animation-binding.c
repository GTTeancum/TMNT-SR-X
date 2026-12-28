#include "marvel_original_character_animation_binding.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalComponentCall C;typedef MarvelOriginalAnimationIDCall ID;
#define D MARVEL_COMPONENT_COMPLETE
#define I MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
static const unsigned expected[]={5077,5079,5081,5087,5089,5085,5097,5099,5101,5103,5107,5109,5111,5113,5115,5117};
typedef struct F{bool ready,equipment,bad_id_visit,bad_equip_visit,custom_fail,late_equipment_null,null_equipment_animator;int null_id_at,null_anim_at,fail_raise_at;unsigned got,anim_get,visits,cur,stores,data_stores,removed,added,raises,finished,equip_reads,equip_visits,equip_anim_reads,string_adds,custom_adds;R src[16],data[16];int32_t index[16];}F;
static F fresh(void){F f={0};unsigned i;f.ready=true;f.null_id_at=f.null_anim_at=f.fail_raise_at=-1;for(i=0;i<16;++i){f.src[i]=700+i;f.data[i]=800+i;f.index[i]=9;}return f;}
static bool phase(void*c,const A*a,unsigned first,unsigned last){F*f=c;return f->ready&&a->object==1&&a->source_visit==10&&first==0x194&&last==0x2e4;}
static bool collection(void*c,const A*a,unsigned method,bool virtual_dispatch,R*r){F*f=c;(void)a;assert(f->got<16&&f->got==f->finished&&f->got==f->anim_get&&expected[f->got]==method&&virtual_dispatch==(f->got==0));f->cur=f->got++;*r=(int)f->cur==f->null_id_at?0:100+f->cur;return true;}
static bool animator(void*c,const A*a,R*r){F*f=c;assert(a->object==1&&f->got==f->anim_get+1);++f->anim_get;*r=(int)f->cur==f->null_anim_at?0:1000+f->cur;return true;}
static bool id_visit(void*c,const A*a,R r,unsigned method,ID*v){F*f=c;assert(a->object==1&&method==16780&&r==100+f->cur&&f->got==f->anim_get);++f->visits;*v=(ID){f->bad_id_visit?r+1:r,300+f->cur};return true;}
static bool id_ok(F*f,const ID*a){return a->id==100+f->cur&&a->source_visit==300+f->cur;}
static bool id_own(void*c,const ID*a,unsigned m){F*f=c;return id_ok(f,a)&&(m==16780||m==16786||m==17052);}
static bool source(void*c,const ID*a,R*r){F*f=c;assert(id_ok(f,a));*r=f->src[f->cur];return true;}
static bool store_source(void*c,const ID*a,R r){F*f=c;assert(id_ok(f,a));f->src[f->cur]=r;++f->stores;return true;}
static bool remove_old(void*c,const ID*a,R r){F*f=c;assert(id_ok(f,a)&&r==f->src[f->cur]&&r);++f->removed;return true;}
static bool add_new(void*c,const ID*a,R r){F*f=c;assert(id_ok(f,a)&&r==f->src[f->cur]&&r);++f->added;return true;}
static bool prop(void*c,const ID*a,MarvelOriginalAnimationIDProperty p){F*f=c;assert(id_ok(f,a)&&p==MARVEL_ANIMATION_ID_SOURCE);++f->raises;return (int)f->cur!=f->fail_raise_at;}
static bool animator_data(void*c,const ID*a,R r,R*d){F*f=c;assert(id_ok(f,a)&&r==1000+f->cur);*d=r+100;return true;}
static bool store_data(void*c,const ID*a,R r){F*f=c;assert(id_ok(f,a));f->data[f->cur]=r;++f->data_stores;return true;}
static bool resolve(void*c,const ID*a,unsigned*m){F*f=c;assert(id_ok(f,a));*m=17052;return true;}
static bool trigger(void*c,const ID*a){F*f=c;return id_ok(f,a);}
static bool invalidate(void*c,const ID*a,int32_t v){F*f=c;assert(id_ok(f,a)&&v==-1);f->index[f->cur]=v;++f->finished;return true;}
static bool equip(void*c,const A*a,R*r){F*f=c;(void)a;assert(f->finished==16);++f->equip_reads;*r=!f->equipment||(f->late_equipment_null&&f->equip_reads>1)?0:200+f->equip_reads;return true;}
static bool equip_visit(void*c,const A*a,R r,C*v){F*f=c;(void)a;assert(r==200+f->equip_reads);++f->equip_visits;*v=(C){f->bad_equip_visit?r+1:r,400+f->equip_reads};return true;}
static bool equip_anim(void*c,const C*a,R*r){F*f=c;assert(a->component==200+f->equip_reads&&a->source_visit==400+f->equip_reads);++f->equip_anim_reads;*r=f->null_equipment_animator?0:a->component+100;return true;}
static bool string_handler(void*c,const A*a,R r,R target,unsigned method){F*f=c;assert(a->object==1&&target==1&&method==5403&&f->equip_reads==2);++f->string_adds;return r==302;}
static bool custom_handler(void*c,const A*a,R r,R target,unsigned method){F*f=c;assert(a->object==1&&target==1&&method==5404&&f->equip_reads==3);++f->custom_adds;return r==303&&!f->custom_fail;}
static MarvelComponentStatus run(F*f){
 MarvelOriginalAnimationIDOps id={.ctx=f,.owns_body=id_own,.source=source,.store_source=store_source,.store_source_data=store_data,.remove_data_changed=remove_old,.add_data_changed=add_new,.raise_property_changed=prop,.animation_data=animator_data,.resolve_invalidate_cache=resolve,.trigger_update_list_event=trigger,.store_anim_index=invalidate};
 MarvelOriginalAnimatedObjectInitOps animated={.ctx=f,.id=&id,.animator=animator,.id_visit=id_visit,.add_string_message_handler=string_handler,.add_custom_message_handler=custom_handler};
 MarvelCharacterAnimationBindingOps o={&animated,phase,collection,equip,equip_visit,equip_anim};const A a={1,10};return marvel_original_character_animation_binding(&o,f,&a);
}
static void all(const F*f){unsigned i;assert(f->got==16&&f->anim_get==16&&f->visits==16&&f->stores==16&&f->removed==16&&f->raises==16&&f->data_stores==16&&f->finished==16);for(i=0;i<16;++i){R src=(int)i==f->null_anim_at?0:1000+i;assert(f->src[i]==src&&f->data[i]==(src?src+100:0)&&f->index[i]==-1);}}
#define CK(p) do{assert(p);++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(run(&f)==D&&f.equip_reads==1&&f.added==16);all(&f);
 f=fresh();f.equipment=true;CK(run(&f)==D&&f.equip_reads==3&&f.equip_visits==2&&f.equip_anim_reads==2&&f.string_adds==1&&f.custom_adds==1);all(&f);
 f=fresh();f.null_anim_at=7;CK(run(&f)==D&&f.added==15);all(&f);
 f=fresh();f.null_id_at=5;CK(run(&f)==I&&f.got==6&&f.anim_get==6&&f.visits==5&&f.finished==5&&!f.equip_reads);
 f=fresh();f.bad_id_visit=true;CK(run(&f)==I&&f.got==1&&f.visits==1&&!f.stores);
 f=fresh();f.fail_raise_at=3;CK(run(&f)==I&&f.got==4&&f.stores==4&&f.finished==3&&f.src[3]==1003&&f.data[3]==803&&f.index[3]==9);
 f=fresh();f.equipment=true;f.late_equipment_null=true;CK(run(&f)==I&&f.equip_reads==2&&!f.equip_visits&&!f.string_adds);all(&f);
 f=fresh();f.equipment=true;f.bad_equip_visit=true;CK(run(&f)==I&&f.equip_visits==1&&!f.equip_anim_reads&&!f.string_adds);
 f=fresh();f.equipment=true;f.custom_fail=true;CK(run(&f)==I&&f.string_adds==1&&f.custom_adds==1&&f.equip_reads==3);
 f=fresh();f.equipment=true;f.null_equipment_animator=true;CK(run(&f)==I&&f.equip_reads==2&&f.string_adds==1&&!f.custom_adds);
 f=fresh();f.ready=false;CK(run(&f)==NS&&!f.got);
 f=fresh();f.null_id_at=0;CK(run(&f)==I&&f.got==1&&f.anim_get==1&&!f.visits&&!f.stores);
 printf("PASS %u original Character animation binding checks\n",count);return 0;}
