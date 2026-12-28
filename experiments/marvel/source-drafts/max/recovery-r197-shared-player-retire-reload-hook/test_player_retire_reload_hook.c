#include "marvel_original_player_retire_reload_hook.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[90];unsigned n,fail,animators,uninit_count;
    bool parent_complete,hud,camera,scene,wrong_visit,rope,match;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define OSIG void*v,const MarvelOriginalAnimatedObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool own(OSIG,unsigned m)
{switch(m){case 9593:return OH('P');case 9594:return OH('R');case 9967:return OH('W');case 894:return OH('A');default:assert(0);return false;}}
static bool parent(OSIG){T*t=v;return OH('C')&&t->parent_complete;}
static bool damage(OSIG,MarvelOriginalAnimatorRef*out){*out=20;return OH('d');}
static bool health(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef x){assert(r==20&&!x);return OH('h');}
static bool animator(OSIG,MarvelOriginalPlayerAnimatorField field,MarvelOriginalAnimatorRef*out)
{T*t=v;assert((unsigned)field==t->animators++&&field<=MARVEL_WEB_PULL_TIP_ANIMATOR);*out=100+field;return OH('a');}
static bool visit(OSIG,MarvelOriginalAnimatorRef a,unsigned m,MarvelOriginalAnimatorCall*out)
{T*t=v;assert(a>=100&&a<=104&&m==16899);*out=(MarvelOriginalAnimatorCall){t->wrong_visit?a+1:a,a+1000};return OH('v');}
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
static bool aown(ASIG,unsigned m)
{
    T*t=v;assert(m==16899&&c->animator==100+t->uninit_count&&c->source_visit==c->animator+1000);
    if(!hit(t,'U'))return false;
    t->uninit_count++;return true;
}
static bool hud(OSIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->hud?30:0;return OH('g');}
static bool menu(OSIG,MarvelOriginalAnimatorRef r){assert(r==30);return OH('M');}
static bool storehud(OSIG,MarvelOriginalAnimatorRef x){T*t=v;assert(!x);if(!OH('H'))return false;t->hud=false;return true;}
static bool scene(OSIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->scene?40:0;return OH('s');}
static bool camera(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){T*t=v;assert(r==40);*out=t->camera?41:0;return OH('k');}
static bool remove_target(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef target){assert(r==41&&target==90);return OH('T');}
static bool rope(OSIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->rope?50:0;return OH('p');}
static bool remove_component(OSIG,MarvelOriginalAnimatorRef r){T*t=v;assert(r==(t->rope?50u:0u));return OH('X');}
static bool attack_type(OSIG,MarvelOriginalAnimatorRef*out){*out=60;return OH('t');}
static bool equal(OSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef b,bool*out){T*t=v;assert(b==60);*out=t->match&&a==60;return OH('e');}
static bool setup(OSIG){return OH('S');}
static bool run(T*t,int op,MarvelOriginalAnimatorRef type)
{
    const MarvelOriginalAnimatedObjectCall c={90,91};
    MarvelOriginalAnimatorInitOps a={.ctx=t,.owns_body=aown};
    MarvelOriginalPlayerRetireOps o={.ctx=t,.animator=&a,.owns_method=own,.character_uninit=parent,.damage_taker=damage,
        .set_damage_taker_health_stat=health,.player_animator_field=animator,.animator_visit=visit,.grab_reaction_hud=hud,
        .menu_uninit=menu,.store_grab_reaction_hud=storehud,.active_scene=scene,.current_camera=camera,.remove_camera_target=remove_target,
        .web_pull_rope_component=rope,.remove_character_component=remove_component,.attack_list_type=attack_type,.type_equality=equal,
        .setup_attacks_virtual=setup};
    if(op==0)return marvel_original_player_uninit(&o,&c);
    if(op==1)return marvel_original_web_player_uninit(&o,&c);
    if(op==2)return marvel_original_player_on_asset_reloaded(&o,&c,type);
    return marvel_original_attack_list_remove_reloadable_asset_user(&o,&c);
}
int main(void)
{
    unsigned cases=0;
    const T base={.parent_complete=true,.scene=true,.camera=true,.hud=true,.rope=true,.match=true};
    T t=base;const char *trace="PCdhavUavUavUavUggMHskTA";
    assert(run(&t,0,0)&&!strcmp(t.trace,trace)&&t.animators==4&&t.uninit_count==4&&!t.hud);cases++;
    t=base;t.hud=t.camera=false;assert(run(&t,0,0)&&!strcmp(t.trace,"PCdhavUavUavUavUgskA"));cases++;
    t=base;t.scene=false;assert(!run(&t,0,0)&&!strcmp(t.trace,"PCdhavUavUavUavUggMHs"));cases++;
    t=base;t.parent_complete=false;assert(!run(&t,0,0)&&!strcmp(t.trace,"PC")&&!t.animators);cases++;
    t=base;t.wrong_visit=true;assert(!run(&t,0,0)&&!strcmp(t.trace,"PCdhav")&&!t.uninit_count);cases++;
    t=base;const char *webtrace="WPCdhavUavUavUavUggMHskTAavUpX";
    assert(run(&t,1,0)&&!strcmp(t.trace,webtrace)&&t.animators==5&&t.uninit_count==5);cases++;
    for(unsigned n=1;n<=strlen(webtrace);n++){t=base;t.fail=n;assert(!run(&t,1,0)&&t.n==n&&!strncmp(t.trace,webtrace,n));cases++;}
    t=base;t.rope=false;assert(run(&t,1,0)&&!strcmp(t.trace,webtrace));cases++;
    t=base;assert(run(&t,2,60)&&!strcmp(t.trace,"RteS"));cases++;
    t=base;assert(run(&t,2,61)&&!strcmp(t.trace,"Rte"));cases++;
    t=base;assert(run(&t,2,0)&&!strcmp(t.trace,"Rte"));cases++;
    t=base;assert(run(&t,3,0)&&!strcmp(t.trace,"A"));cases++;
    printf("PASS %u original shared Player retirement/reload hook host cases\n",cases);
}
