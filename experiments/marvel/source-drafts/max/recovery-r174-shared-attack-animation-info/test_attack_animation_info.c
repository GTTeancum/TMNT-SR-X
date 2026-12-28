#include "marvel_original_attack_animation_info.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[200]; unsigned n,fail,cases;
    int32_t flags,setting,anim_index,repeat;
    MarvelOriginalCharacterStartRef animator,source,data;
    bool empty[6][3];
    unsigned groups[6],ids[6][3],dur_group;
    MarvelOriginalCharacterStartRef source_writes[2],data_write;
    unsigned source_n,data_n;
} T;
#define SIG void*v,const MarvelOriginalCharacterStartCall*c
static bool hit(T*t,const MarvelOriginalCharacterStartCall*c,char id)
{
    assert(c->actor==71 && c->source_visit==72);assert(t->n<sizeof(t->trace)-1);
    t->trace[t->n++]=id;return t->n!=t->fail;
}
static bool owns(SIG,MarvelOriginalCharacterStartRef a,MarvelOriginalCharacterStartRef r,int32_t f)
{T*t=v;assert(a==t->animator && r==40 && f==t->flags);return hit(t,c,'O');}
static bool typed(SIG,MarvelOriginalCharacterStartRef r){assert(r==40);return hit(v,c,'T');}
static bool owns_loop(SIG,MarvelOriginalCharacterStartRef g,MarvelOriginalCharacterStartRef a)
{T*t=v;assert(g>=100 && g<106 && a==t->animator);t->dur_group=(unsigned)(g-100);return hit(t,c,'L');}
static bool group(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalAttackAnimationGroupProperty p,MarvelOriginalCharacterStartRef*out)
{T*t=v;assert(r==40 && p<6);t->groups[p]++;*out=100+p;return hit(t,c,'G');}
static bool id(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalAttackAnimationIDProperty p,MarvelOriginalCharacterStartRef*out)
{T*t=v;assert(r>=100 && r<106 && p<3);unsigned g=(unsigned)(r-100);t->ids[g][p]++;*out=200+g*3+p;return hit(t,c,'I');}
static bool str(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out)
{assert(r>=200 && r<218);*out=1000+r-200;return hit(v,c,'S');}
static bool empty(SIG,MarvelOriginalCharacterStartRef r,bool*out)
{T*t=v;assert(r>=1000 && r<1018);*out=t->empty[(r-1000)/3][(r-1000)%3];return hit(t,c,'E');}
static bool setting(SIG,MarvelOriginalCharacterStartRef r,int32_t*out)
{T*t=v;assert(r==100+t->dur_group);*out=t->setting;return hit(t,c,'K');}
static bool source(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out)
{T*t=v;assert(r==201+t->dur_group*3);*out=t->source;return hit(t,c,'s');}
static bool data(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*out)
{T*t=v;assert(r==201+t->dur_group*3);*out=t->data;return hit(t,c,'d');}
static bool setsource(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef val)
{T*t=v;assert(r==201+t->dur_group*3);assert(t->source_n<2);t->source_writes[t->source_n++]=val;return hit(t,c,'w');}
static bool setdata(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef val)
{T*t=v;assert(r==201+t->dur_group*3);t->data_write=val;t->data_n++;return hit(t,c,'x');}
static bool getanim(SIG,MarvelOriginalCharacterStartRef r,int32_t*out)
{T*t=v;assert(r==201+t->dur_group*3);*out=t->anim_index;return hit(t,c,'N');}
static bool duration(SIG,MarvelOriginalCharacterStartRef a,int32_t i,float*out)
{T*t=v;assert(a==t->animator && i==t->anim_index);*out=1.25f;return hit(t,c,'D');}
static bool repeat(SIG,MarvelOriginalCharacterStartRef g,int32_t*out)
{T*t=v;assert(g==100+t->dur_group);*out=t->repeat;return hit(t,c,'R');}
static bool fixed(SIG,MarvelOriginalCharacterStartRef g,float*out)
{T*t=v;assert(g==100+t->dur_group);*out=-0.f;return hit(t,c,'F');}
static bool run(T*t,MarvelOriginalAttackAnimationInfo*out)
{
    const MarvelOriginalCharacterStartCall c={71,72};
    MarvelOriginalCharacterStartAttackOps s={.ctx=t,.owns_typed_melee_attack=typed,.string_is_null_or_empty=empty};
    MarvelOriginalAttackAnimationInfoOps o={.ctx=t,.shared=&s,.owns_animation_info_body=owns,.owns_loop_duration_body=owns_loop,
        .group=group,.animation_id=id,.id_string=str,.loop_setting=setting,.id_source=source,.id_source_data=data,
        .set_id_source=setsource,.set_id_source_data=setdata,.get_anim_id=getanim,.animation_duration=duration,
        .loop_repeat_count=repeat,.loop_duration=fixed};
    return marvel_original_character_get_attack_animation_info(&o,&c,t->animator,40,t->flags,out);
}
int main(void)
{
    unsigned cases=0;
    T t={0};MarvelOriginalAttackAnimationInfo out;
    assert(run(&t,&out));assert(!strcmp(t.trace,"OTGISGISGLKGIS"));
    assert(out.attack_anim==1000 && out.attack_anim_loop==1001 && out.attack_anim_recovery==1002 && !out.loop_duration.present);cases++;
    t=(T){.flags=4,.setting=2};assert(run(&t,&out));assert(!t.groups[2]&&!t.groups[3]);assert(out.loop_duration.present&&signbit(out.loop_duration.value));cases++;
    /* Each phase chooses independently; alternate aerial empty on start,
     * aerial primary empty on loop, normal alternate empty on recovery. */
    t=(T){.flags=3,.setting=2};
    t.empty[5][0]=true;t.empty[4][1]=true;t.empty[4][2]=true;t.empty[1][2]=true;
    assert(run(&t,&out));
    assert(out.attack_anim==1012 && out.attack_anim_loop==1004 && out.attack_anim_recovery==1002 && t.dur_group==1);
    assert(t.ids[4][1]==2 && t.ids[1][1]==3 && t.ids[5][0]==1 && t.ids[4][0]==2);cases++;
    const T base={.flags=3,.setting=1,.animator=99,.source=77,.data=88,.anim_index=8,.repeat=3};
    t=base;assert(run(&t,&out));const char*trace="OTGISEGISEGISGISEGISEGISGISEGISEGLKIsIdIwINIwDRGISEGISEGIS";
    assert(!strcmp(t.trace,trace));assert(out.attack_anim==1015&&out.attack_anim_loop==1016&&out.attack_anim_recovery==1017&&out.loop_duration.present&&out.loop_duration.value==3.75f);
    assert(t.source_n==2&&t.source_writes[0]==99&&t.source_writes[1]==77&&!t.data_n);cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=base;t.fail=n;assert(!run(&t,&out));assert(t.n==n&&!strncmp(t.trace,trace,n));assert(!out.attack_anim&&!out.loop_duration.present);cases++;}
    t=base;t.source=0;assert(run(&t,&out));assert(t.source_n==1&&t.data_n==1&&t.data_write==88);cases++;
    t=base;t.source=t.data=0;assert(run(&t,&out));assert(t.source_n==1&&!t.data_n);cases++;
    t=base;t.animator=0;assert(run(&t,&out));assert(t.source_n==2&&t.source_writes[0]==0&&!out.loop_duration.present);cases++;
    t=base;t.anim_index=-1;assert(run(&t,&out));assert(t.source_n==2&&!out.loop_duration.present);cases++;
    t=base;t.setting=99;assert(run(&t,&out));assert(!t.source_n&&!out.loop_duration.present);cases++;
    t=base;t.repeat=-2;assert(run(&t,&out));assert(out.loop_duration.present&&out.loop_duration.value==-2.5f);cases++;
    assert(!marvel_original_character_get_attack_animation_info(NULL,NULL,0,0,0,&out));cases++;
    printf("PASS %u original shared attack animation info host cases\n",cases);
}
