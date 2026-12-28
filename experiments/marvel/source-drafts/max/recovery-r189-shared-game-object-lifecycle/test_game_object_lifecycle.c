#include "marvel_original_game_object_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[120];unsigned n,fail;
    bool pool,editor,member,start,active,visibility,disposed,initialized,focus,scene;
    MarvelOriginalAnimatorRef link,parent_link;
} T;
#define SIG void*v,const MarvelOriginalGameObjectCall*c
static bool hit(T*t,const MarvelOriginalGameObjectCall*c,char ch)
{assert(c->object==10&&c->source_visit==11);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={9699,9700,9702,9727,9411,9448,9457,9480};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(ms[i]==m)return hit(v,c,(char)('A'+i));
    assert(0);return false;
}
#define GET(name,type,ch,f) static bool name(SIG,type*out){T*t=v;*out=t->f;return hit(t,c,ch);}
#define SET(name,type,ch,f) static bool name(SIG,type x){T*t=v;if(!hit(t,c,ch))return false;t->f=x;return true;}
GET(pool,bool,'p',pool) SET(focus,bool,'f',focus) SET(initialized,bool,'i',initialized)
SET(disposed,bool,'d',disposed) SET(active,bool,'a',active) SET(visibility,bool,'v',visibility)
GET(member,bool,'g',member) GET(start,bool,'s',start) GET(link,MarvelOriginalAnimatorRef,'l',link)
SET(storelink,MarvelOriginalAnimatorRef,'L',link)
static bool addlinks(SIG){return hit(v,c,'+');}
static bool unlink(SIG){return hit(v,c,'-');}
static bool store_serialized(SIG,MarvelOriginalAnimatorRef x){assert(!x);return hit(v,c,'z');}
static bool creator(SIG,MarvelOriginalAnimatorRef x){assert(!x);return hit(v,c,'c');}
static bool manager(SIG,MarvelOriginalAnimatorRef*out){*out=20;return hit(v,c,'m');}
static bool editor(SIG,MarvelOriginalAnimatorRef r,bool*out){T*t=v;assert(r==20);*out=t->editor;return hit(t,c,'e');}
static bool hflip(SIG,bool x){assert(!x);return hit(v,c,'h');}
static bool sync(SIG,bool x){assert(!x);return hit(v,c,'n');}
static bool linktype(SIG,int32_t x){assert(!x);return hit(v,c,'t');}
static bool priority(SIG,MarvelOriginalAnimatorRef*out){*out=30;return hit(v,c,'r');}
static bool clearpriority(SIG,MarvelOriginalAnimatorRef x){assert(x==30);return hit(v,c,'R');}
static bool hits(SIG,MarvelOriginalAnimatorRef*out){*out=31;return hit(v,c,'k');}
static bool clearhits(SIG,MarvelOriginalAnimatorRef x){assert(x==31);return hit(v,c,'K');}
static bool handofftimer(SIG,float x){assert(!x);return hit(v,c,'b');}
static bool handoffreason(SIG,int32_t x){assert(!x);return hit(v,c,'q');}
static bool pos(SIG,MarvelOriginalAnimatedResetVec3*out){*out=(MarvelOriginalAnimatedResetVec3){1,2,3};return hit(v,c,'o');}
static bool setpos(SIG,MarvelOriginalAnimatedResetVec3 x){assert(x.x==1&&x.y==2&&x.z==3);return hit(v,c,'O');}
static bool scene(SIG,MarvelOriginalAnimatorRef*out){T*t=v;*out=t->scene?40:0;return hit(t,c,'w');}
static bool collision(SIG,MarvelOriginalAnimatorRef s,MarvelOriginalAnimatorRef*out){assert(s==40);*out=41;return hit(v,c,'y');}
static bool invalidate(SIG,MarvelOriginalAnimatorRef x,MarvelOriginalAnimatorRef r){assert(x==41&&r==10);return hit(v,c,'Y');}
static bool children(SIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef*out){assert(a);*out=a+100;return hit(v,c,'j');}
static bool removechild(SIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef r,bool*out){assert(a>=150&&r==10);*out=false;return hit(v,c,'x');}
static bool addchild(SIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef r){assert(a>=150&&r==10);return hit(v,c,'X');}
static bool linkedlink(SIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef*out){T*t=v;assert(a==t->link);*out=t->parent_link;return hit(t,c,'u');}
static bool assertion(SIG,bool yes){return hit(v,c,'!')&&yes;}
static bool resetlink(SIG){return hit(v,c,'Z');}
static bool run(T*t,int op,MarvelOriginalAnimatorRef value)
{
    const MarvelOriginalGameObjectCall c={10,11};
    MarvelOriginalGameObjectLifecycleOps o={.ctx=t,.owns_body=own,.store_has_focus=focus,.set_initialized=initialized,.pool_object=pool,
        .add_message_links=addlinks,.unlink_all_messages=unlink,.store_serialized_data=store_serialized,.set_disposed=disposed,
        .set_creator=creator,.set_activate_by_screen_visibility=visibility,.context_manager=manager,.editor_mode=editor,
        .is_member_of_visibility_activation_group=member,.start_active=start,.set_active=active,.set_horizontal_flipped=hflip,
        .set_force_network_sync=sync,.set_link_type=linktype,.override_render_priority=priority,.clear_render_priority=clearpriority,
        .hits_processed=hits,.clear_hits_processed=clearhits,.store_handoff_timer=handofftimer,.store_handoff_reason=handoffreason,
        .initial_position=pos,.set_position=setpos,.active_scene=scene,.collision_manager=collision,.invalidate_game_object=invalidate,
        .link_field=link,.store_link=storelink,.linked_children=children,.remove_child=removechild,.add_child=addchild,
        .linked_link=linkedlink,.assert_not_circular_link=assertion,.reset_link_position=resetlink};
    switch(op){
        case 0:return marvel_original_game_object_init(&o,&c);
        case 1:return marvel_original_game_object_reset(&o,&c);
        case 2:return marvel_original_game_object_uninit(&o,&c);
        case 3:return marvel_original_game_object_set_link(&o,&c,value);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;T t={0};
    assert(run(&t,0,0)&&t.initialized&&t.focus&&!t.disposed&&!strcmp(t.trace,"FAfip+Dd"));cases++;
    t=(T){.pool=true};assert(run(&t,0,0)&&!strcmp(t.trace,"FAfipDd"));cases++;
    const T base={.pool=true,.member=false,.start=true,.link=50,.scene=true};
    const char*trace="GBfp+vmegsavhnEllljxLltrRkKbqoOwwyY";
    t=base;assert(run(&t,1,0)&&t.active&&!t.visibility&&!t.link&&t.focus);
    if(strcmp(t.trace,trace)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,trace);return 1;}cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=base;t.fail=n;assert(!run(&t,1,0)&&t.n==n&&!strncmp(t.trace,trace,n));cases++;}
    t=base;t.member=true;assert(run(&t,1,0)&&!t.active&&t.visibility&&!strstr(t.trace,"gs"));cases++;
    t=base;t.editor=true;t.member=true;assert(run(&t,1,0)&&t.active&&!t.visibility&&!strstr(t.trace,"eg"));cases++;
    t=(T){.start=false};assert(run(&t,1,0)&&!t.active&&!t.visibility&&!strcmp(t.trace,"GBfpvmegsavhnElltrRkKbqoOw"));cases++;
    t=base;assert(run(&t,2,0)&&t.disposed&&!t.initialized&&!t.link&&!strcmp(t.trace,"HC-zicdEllljxLl"));cases++;
    t=base;assert(run(&t,3,51)&&t.link==51&&!strcmp(t.trace,"EllljxLljXlllu!Z"));cases++;
    t=base;assert(run(&t,3,50)&&t.link==50&&!strcmp(t.trace,"Ellllu!Z"));cases++;
    t=base;t.parent_link=50;assert(!run(&t,3,50)&&!strcmp(t.trace,"Ellllu!"));cases++;
    t=(T){0};assert(run(&t,3,51)&&t.link==51&&!strcmp(t.trace,"EllLljXlllu!Z"));cases++;
    printf("PASS %u original shared GameObject lifecycle host cases\n",cases);
}
