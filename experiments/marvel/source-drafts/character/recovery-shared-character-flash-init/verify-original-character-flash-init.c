#include "marvel_original_character_flash_init.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelOriginalAnimatedObjectCall A;typedef MarvelOriginalAnimatorCall N;typedef MarvelOriginalAnimationMetadataCall D;typedef MarvelStatusVisualColor Color;
#define DONE MARVEL_COMPONENT_COMPLETE
#define INC MARVEL_COMPONENT_INCOMPLETE
#define NS MARVEL_COMPONENT_NOT_STARTED
typedef struct F{char trace[256];unsigned n,anim_reads,instants,data_reads,custom_mask,custom_reads[3],settings_reads,row,ctor,shader_get,pulses;bool ready,first_null,second_null,indexed,shader_null,bad_index_visit;int fail_pulse;R fx,retained[3];}F;
static bool st(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return true;}
static F fresh(void){F f={0};f.ready=true;f.fail_pulse=-1;return f;}
static bool phase(void*c,const A*a,unsigned first,unsigned last){F*f=c;return f->ready&&a->object==1&&a->source_visit==10&&first==0x41&&last==0x194&&st(f,'Q');}
static bool animator(void*c,const A*a,R*r){F*f=c;(void)a;*r=20+ ++f->anim_reads;return st(f,'a');}
static bool visit(void*c,const A*a,R r,unsigned m,N*v){F*f=c;(void)a;assert(r==20+f->anim_reads&&m==16815);*v=(N){r,100+ ++f->instants};return st(f,'V');}
static bool own_query(void*c,const N*a,unsigned m){F*f=c;return a->animator==20+f->anim_reads&&a->source_visit==100+f->instants&&m==16815&&st(f,'g');}
static bool data_field(void*c,const N*a,R*r){F*f=c;(void)a;++f->data_reads;*r=(f->data_reads==1&&f->first_null)||(f->data_reads==2&&f->second_null)?0:40+f->data_reads;return st(f,'d');}
static bool data_visit(void*c,const N*a,R r,D*v){F*f=c;assert(a->source_visit==102&&r==42);*v=(D){f->bad_index_visit?r+1:r,200};return st(f,'h');}
static bool index_own(void*c,const D*a){F*f=c;return a->object==42&&a->source_visit==200&&st(f,'G');}
static bool index_field(void*c,const D*a,R*r){F*f=c;(void)a;*r=f->indexed?43:0;return st(f,'i');}
static bool context(void*c,const A*a,R*r){F*f=c;(void)a;*r=50;return st(f,'M');}
static bool shader(void*c,const A*a,R r,unsigned m,R*v){F*f=c;(void)a;bool ix=!f->first_null&&f->indexed;assert(r==50&&m==(ix?139u:138u));f->shader_get=m;*v=f->shader_null?0:51;return st(f,'s');}
static bool construct(void*c,const A*a,unsigned m,R shader,R*r){F*f=c;(void)a;bool ix=!f->first_null&&f->indexed;assert(m==(ix?17903u:17943u)&&shader==(f->shader_null?0u:51u));f->ctor=m;*r=52;return st(f,'n');}
static bool store_flash(void*c,const A*a,R r){F*f=c;(void)a;f->fx=r;return st(f,'f');}
static const Color transparent={0,0,0,0};
static Color custom_result(unsigned row,bool fresh_visit){return (Color){(uint8_t)(row+(fresh_visit?6u:1u)),2,3,4};}
static Color default_result(unsigned row){return (Color){(uint8_t)(row+10u),11,12,13};}
static bool color_equal(Color a,Color b){return a.r==b.r&&a.g==b.g&&a.b==b.b&&a.a==b.a;}
static bool custom(void*c,const A*a,unsigned m,Color*r){F*f=c;(void)a;assert(m==5065+2*f->row&&f->row<3);++f->custom_reads[f->row];*r=(f->custom_mask&(1u<<f->row))?custom_result(f->row,f->custom_reads[f->row]>1):transparent;return st(f,'c');}
static bool trans(void*c,const A*a,Color*r){F*f=c;(void)a;*r=transparent;return st(f,'t');}
static bool unequal(void*c,const A*a,Color x,Color y,bool*b){F*f=c;(void)a;*b=!color_equal(x,y);return st(f,'q');}
static bool settings(void*c,const A*a,R*r){F*f=c;(void)a;*r=60+ ++f->settings_reads;return st(f,'S');}
static bool settings_color(void*c,const A*a,R manager,unsigned m,Color*r){F*f=c;(void)a;assert(manager==60+f->settings_reads&&m==3382+8*f->row);*r=default_result(f->row);return st(f,'C');}
static float fin(unsigned i){return -0.25f+(float)i;}
static float fout(unsigned i){return 0.5f+(float)i;}
static bool duration(void*c,const A*a,R manager,unsigned m,float*r){F*f=c;(void)a;assert(manager==60+f->settings_reads&&(m==3384+8*f->row||m==3386+8*f->row));*r=m==3384+8*f->row?fin(f->row):fout(f->row);return st(f,'d');}
static bool steps(void*c,const A*a,R manager,unsigned m,int32_t*r){F*f=c;(void)a;assert(manager==60+f->settings_reads&&m==3388+8*f->row);*r=(int32_t)f->row-1;return st(f,'N');}
static bool pulse(void*c,const A*a,int32_t mode,Color x,float in,float wait,float out,float hold,int32_t n,R*r){F*f=c;(void)a;Color expected=(f->custom_mask&(1u<<f->row))?custom_result(f->row,true):default_result(f->row);assert(mode==0&&color_equal(x,expected)&&in==fin(f->row)&&wait==0&&out==fout(f->row)&&hold==0&&n==(int32_t)f->row-1);++f->pulses;*r=80+f->row;return st(f,'P')&&(int)f->row!=f->fail_pulse;}
static bool store_pulse(void*c,const A*a,MarvelCharacterPulseField m,R r){F*f=c;(void)a;assert((unsigned)m==f->row&&r==80+f->row);f->retained[f->row++]=r;return st(f,'W');}
static MarvelComponentStatus run(F*f){
 MarvelOriginalAnimatorQueryOps q={.ctx=f,.owns_body=own_query,.animation_data=data_field};MarvelOriginalAnimatorPlayOps p={.ctx=f,.query=&q};MarvelOriginalAnimatorSetterOps s={.ctx=f,.play=&p};MarvelOriginalAnimatorDataLifecycleOps l={.ctx=f,.setter=&s};MarvelOriginalAnimatorInitOps ai={.ctx=f,.lifecycle=&l};
 MarvelOriginalAnimatedObjectInitOps animated={.ctx=f,.animator_init=&ai,.animator=animator,.animator_visit=visit};MarvelIndexedShaderQueryOps index={index_own,index_field};
 MarvelCharacterFlashInitOps o={&animated,&index,phase,data_visit,context,shader,construct,store_flash,custom,trans,unequal,settings,settings_color,duration,steps,pulse,store_pulse};const A a={1,10};return marvel_original_character_flash_init(&o,f,&a);
}
#define PRE "QaVgdaVgdhGiMsnf"
#define NULL_PRE "QaVgdMsnf"
#define DEF "ctqSCSdSdSNPW"
#define CUSTOM "ctqcSdSdSNPW"
#define CK(w,t) do{MarvelComponentStatus r=run(&f);if(r!=(w)||strcmp(f.trace,(t)))fprintf(stderr,"actual %s %d expected %s %d\n",f.trace,(int)r,(t),(int)(w));assert(r==(w)&&!strcmp(f.trace,(t)));++count;}while(0)
int main(void){unsigned count=0;F f=fresh();CK(DONE,PRE DEF DEF DEF);assert(f.ctor==17943&&f.shader_get==138&&f.settings_reads==12&&f.row==3);
 f=fresh();f.indexed=true;CK(DONE,PRE DEF DEF DEF);assert(f.ctor==17903&&f.shader_get==139);
 f=fresh();f.first_null=true;f.indexed=true;CK(DONE,NULL_PRE DEF DEF DEF);assert(f.data_reads==1&&f.ctor==17943);
 f=fresh();f.second_null=true;CK(INC,"QaVgdaVgd");assert(!f.ctor&&!f.fx);
 f=fresh();f.bad_index_visit=true;CK(INC,"QaVgdaVgdh");
 f=fresh();f.custom_mask=5;CK(DONE,PRE CUSTOM DEF CUSTOM);assert(f.settings_reads==10&&f.custom_reads[0]==2&&f.custom_reads[1]==1&&f.custom_reads[2]==2);
 f=fresh();f.custom_mask=7;CK(DONE,PRE CUSTOM CUSTOM CUSTOM);assert(f.settings_reads==9);
 f=fresh();f.shader_null=true;CK(DONE,PRE DEF DEF DEF);
 f=fresh();f.fail_pulse=1;CK(INC,PRE DEF "ctqSCSdSdSNP");assert(f.fx==52&&f.retained[0]==80&&!f.retained[1]&&f.pulses==2);
 f=fresh();f.fail_pulse=0;CK(INC,PRE "ctqSCSdSdSNP");assert(f.fx==52&&!f.row&&f.pulses==1);
 f=fresh();f.ready=false;CK(NS,"");
 {f=fresh();MarvelOriginalAnimatorQueryOps q={.ctx=&f,.owns_body=own_query,.animation_data=data_field};N a={21,101};R r=99;f.anim_reads=1;f.instants=1;f.first_null=true;assert(marvel_original_animator_get_animation_data(&q,&a,&r)&&!r&&!strcmp(f.trace,"gd"));++count;}
 printf("PASS %u original Character flash init checks\n",count);return 0;}
