#include "marvel_original_character_attack_vertical_movement.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[80]; unsigned n,fail,body_count,disp_count,settings_count,factor_count;
    bool null_row,wrong_disp,null_body,null_settings,nan_factor;
    MarvelOriginalCharacterStartVec3 fields[3];
} T;
#define SIG void*v,const MarvelOriginalCharacterStartCall*c
static bool hit(T*t,const MarvelOriginalCharacterStartCall*c,char id)
{
    assert(c->actor==32 && c->source_visit==73);
    assert(t->n<sizeof(t->trace)-1);
    t->trace[t->n++]=id;return t->n!=t->fail;
}
static bool owns(SIG){return hit(v,c,'O');}
static bool row(SIG,MarvelOriginalCharacterStartRef*r){T*t=v;*r=t->null_row?0:101;return hit(t,c,'R');}
static bool typed(SIG,MarvelOriginalCharacterStartRef r){assert(r==101);return hit(v,c,'T');}
static bool body(SIG,MarvelOriginalCharacterStartRef*r){T*t=v;t->body_count++;*r=t->null_body?0:42;return hit(t,c,'B');}
static bool disp(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartRef*d){
    T*t=v;assert(r==42);t->disp_count++;*d=t->wrong_disp && t->disp_count==2?54:53;return hit(t,c,'D');
}
#define GETV(name,id,idx) static bool name(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3*out){T*t=v;assert(r==53);*out=t->fields[idx];return hit(t,c,id);}
#define SETV(name,id,idx) static bool name(SIG,MarvelOriginalCharacterStartRef r,MarvelOriginalCharacterStartVec3 val){T*t=v;assert(r==53);assert(!memcmp(&val.x,&t->fields[idx].x,sizeof(float)));assert(!memcmp(&val.y,&t->fields[idx].y,sizeof(float)));if(!hit(t,c,id))return false;t->fields[idx]=val;return true;}
GETV(speed,'S',0) GETV(acc,'A',1) GETV(maxspeed,'M',2)
SETV(setspeed,'s',0) SETV(setacc,'a',1) SETV(setmax,'m',2)
static bool z(SIG,MarvelOriginalCharacterStartRef r,float*out){assert(r==101);*out=-7.25f;return hit(v,c,'Z');}
static bool settings(SIG,MarvelOriginalCharacterStartRef*r){
    T*t=v;t->settings_count++;*r=t->null_settings?0:200+t->settings_count;return hit(t,c,'G');
}
static bool gravityacc(SIG,MarvelOriginalCharacterStartRef r,float*out){T*t=v;assert(r==201);*out=-12.f;return hit(t,c,'C');}
static bool gravitymax(SIG,MarvelOriginalCharacterStartRef r,float*out){T*t=v;assert(r==202);*out=20.f;return hit(t,c,'X');}
static bool factor(SIG,MarvelOriginalCharacterStartRef r,float*out){
    T*t=v;assert(r==101);t->factor_count++;*out=t->nan_factor?NAN:(t->factor_count==1?.5f:2.f);
    return hit(t,c,'F');
}
static bool run(T*t)
{
    const MarvelOriginalCharacterStartCall c={32,73};
    MarvelOriginalCharacterStartAttackOps s={.ctx=t,.owns_typed_melee_attack=typed,
        .body_component=body,.displacement=disp,.speed=speed,.set_speed=setspeed,.max_speed=maxspeed,.set_max_speed=setmax};
    MarvelOriginalCharacterUpdateAttackOps u={.ctx=t,.shared=&s,.current_attack=row};
    MarvelOriginalAttackVerticalMovementOps o={.ctx=t,.update=&u,.owns_vertical_movement_body=owns,
        .vertical_speed_z=z,.acceleration=acc,.set_acceleration=setacc,.game_settings=settings,
        .gravity_acceleration=gravityacc,.gravity_max_speed=gravitymax,.vertical_gravity_factor=factor};
    return marvel_original_character_apply_attack_vertical_movement(&o,&c);
}
int main(void)
{
    unsigned cases=0;
    T t={.null_row=true};assert(run(&t));assert(!strcmp(t.trace,"OR"));cases++;
    const T base={.fields={{-0.f,2,3},{4,-0.f,6},{7,8,9}}};
    const char *trace="ORTBDBDSZsBDBDAGCFaBDBDMGXFm";
    t=base;assert(run(&t));assert(!strcmp(t.trace,trace));
    assert(t.fields[0].z==-7.25f && t.fields[1].z==-6.f && t.fields[2].z==40.f);
    assert(t.body_count==6 && t.disp_count==6 && t.settings_count==2 && t.factor_count==2);cases++;
    t=base;t.nan_factor=true;assert(run(&t));assert(isnan(t.fields[1].z)&&isnan(t.fields[2].z));cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=base;t.fail=n;assert(!run(&t));assert(t.n==n && !strncmp(t.trace,trace,n));cases++;}
    t=base;t.wrong_disp=true;assert(!run(&t));assert(!strcmp(t.trace,"ORTBDBD"));cases++;
    t=base;t.null_body=true;assert(!run(&t));assert(!strcmp(t.trace,"ORTB"));cases++;
    t=base;t.null_settings=true;assert(!run(&t));assert(!strcmp(t.trace,"ORTBDBDSZsBDBDAG"));cases++;
    assert(!marvel_original_character_apply_attack_vertical_movement(NULL,NULL));cases++;
    printf("PASS %u original shared attack vertical movement host cases\n",cases);
}
