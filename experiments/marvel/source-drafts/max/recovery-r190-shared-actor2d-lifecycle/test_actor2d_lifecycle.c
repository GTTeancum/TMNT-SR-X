#include "marvel_original_actor2d_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[240];unsigned n,fail,body_reads;
    bool initialized,pool,body_null,wrong_visit,enabled;
} T;
static bool hit(T*t,char ch){assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
#define OSIG void*v,const MarvelOriginalGameObjectCall*c
#define OH(ch) (assert(c->object==90&&c->source_visit==91),hit(v,ch))
static bool actorown(OSIG,unsigned m)
{switch(m){case 9051:return OH('A');case 9060:return OH('B');case 9061:return OH('C');default:assert(0);return false;}}
static bool createbody(OSIG){return OH('c');}
static bool fsm(OSIG,MarvelOriginalAnimatorRef*out){*out=20;return OH('f');}
static bool fsminit(OSIG,MarvelOriginalAnimatorRef r){assert(r==20);return OH('F');}
static bool fsmuninit(OSIG,MarvelOriginalAnimatorRef r){assert(r==20);return OH('U');}
static bool initialized(OSIG,bool*out){T*t=v;*out=t->initialized;return OH('i');}
static bool addstates(OSIG){return OH('S');}
static bool timeoff(OSIG,float x){assert(!x);return OH('t');}
static bool face(OSIG,bool*out){*out=true;return OH('e');}
static bool flip(OSIG,bool x){assert(!x);return OH('h');}
static bool body(OSIG,MarvelOriginalAnimatorRef*out){T*t=v;t->body_reads++;*out=t->body_null?0:30;return OH('b');}
static bool destroy(OSIG,MarvelOriginalAnimatorRef r){assert(r==30);return OH('D');}
static bool setbody(OSIG,MarvelOriginalAnimatorRef r){assert(!r);return OH('B');}
static bool bodyreset(OSIG,MarvelOriginalAnimatorRef r){assert(r==30);return OH('R');}
static bool start(OSIG,bool*out){*out=true;return OH('s');}
static bool bodyenabled(OSIG,MarvelOriginalAnimatorRef r,bool x){assert(r==30&&x);return OH('E');}
static bool fall(OSIG,MarvelOriginalAnimatorRef r,bool x){assert(r==30&&!x);return OH('L');}
static bool pos(OSIG,MarvelOriginalAnimatedResetVec3*out){*out=(MarvelOriginalAnimatedResetVec3){1,2,3};return OH('p');}
static bool bodypos(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatedResetVec3 x){assert(r==30&&x.x==1&&x.y==2&&x.z==3);return OH('P');}
static bool disp(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatorRef*out){assert(r==30);*out=31;return OH('d');}
static bool dispenabled(OSIG,MarvelOriginalAnimatorRef r,bool x){assert(r==31&&x);return OH('Q');}
/* Base source ops, linked actual R189. */
static bool gameown(OSIG,unsigned m)
{
    const unsigned ms[]={9699,9700,9702,9727,9411,9448,9457,9480};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(m==ms[i])return OH((char)('1'+i));
    assert(0);return false;
}
static bool focus(OSIG,bool x){assert(x);return OH('H');}
static bool setinitialized(OSIG,bool x){T*t=v;if(!OH('J'))return false;t->initialized=x;return true;}
static bool pool(OSIG,bool*out){T*t=v;*out=t->pool;return OH('g');}
static bool addlinks(OSIG){return OH('+');}
static bool unlink(OSIG){return OH('-');}
static bool serialized(OSIG,MarvelOriginalAnimatorRef x){assert(!x);return OH('z');}
static bool disposed(OSIG,bool x){return OH(x?'N':'n');}
static bool creator(OSIG,MarvelOriginalAnimatorRef x){assert(!x);return OH('K');}
static bool visibility(OSIG,bool x){assert(!x);return OH('v');}
static bool manager(OSIG,MarvelOriginalAnimatorRef*out){*out=40;return OH('m');}
static bool editor(OSIG,MarvelOriginalAnimatorRef r,bool*out){assert(r==40);*out=false;return OH('k');}
static bool member(OSIG,bool*out){*out=false;return OH('M');}
static bool active(OSIG,bool x){assert(x);return OH('a');}
static bool sync(OSIG,bool x){assert(!x);return OH('Y');}
static bool link(OSIG,MarvelOriginalAnimatorRef*out){*out=0;return OH('l');}
static bool linktype(OSIG,int32_t x){assert(!x);return OH('y');}
static bool priority(OSIG,MarvelOriginalAnimatorRef*out){*out=41;return OH('q');}
static bool clearpriority(OSIG,MarvelOriginalAnimatorRef r){assert(r==41);return OH('w');}
static bool hits(OSIG,MarvelOriginalAnimatorRef*out){*out=42;return OH('x');}
static bool clearhits(OSIG,MarvelOriginalAnimatorRef r){assert(r==42);return OH('X');}
static bool handtime(OSIG,float x){assert(!x);return OH('T');}
static bool handreason(OSIG,int32_t x){assert(!x);return OH('Z');}
static bool setpos(OSIG,MarvelOriginalAnimatedResetVec3 x){assert(x.x==1&&x.y==2&&x.z==3);return OH('o');}
static bool scene(OSIG,MarvelOriginalAnimatorRef*out){*out=0;return OH('0');}
static MarvelOriginalGameObjectLifecycleOps gameops(T*t)
{
    return (MarvelOriginalGameObjectLifecycleOps){.ctx=t,.owns_body=gameown,.store_has_focus=focus,.set_initialized=setinitialized,
       .pool_object=pool,.add_message_links=addlinks,.unlink_all_messages=unlink,.store_serialized_data=serialized,.set_disposed=disposed,
       .set_creator=creator,.set_activate_by_screen_visibility=visibility,.context_manager=manager,.editor_mode=editor,
       .is_member_of_visibility_activation_group=member,.start_active=start,.set_active=active,.set_horizontal_flipped=flip,
       .set_force_network_sync=sync,.link_field=link,.set_link_type=linktype,.override_render_priority=priority,.clear_render_priority=clearpriority,
       .hits_processed=hits,.clear_hits_processed=clearhits,.store_handoff_timer=handtime,.store_handoff_reason=handreason,
       .initial_position=pos,.set_position=setpos,.active_scene=scene};
}
static bool base_init(OSIG){MarvelOriginalGameObjectLifecycleOps g=gameops(v);return marvel_original_game_object_init(&g,c);}
static bool base_reset(OSIG){MarvelOriginalGameObjectLifecycleOps g=gameops(v);return marvel_original_game_object_reset(&g,c);}
static bool base_uninit(OSIG){MarvelOriginalGameObjectLifecycleOps g=gameops(v);return marvel_original_game_object_uninit(&g,c);}
/* Actual R185/R188 description owners, not synthetic base call. */
static bool animatedown(OSIG,unsigned m)
{switch(m){case 17760:return OH('I');case 17764:return OH('J');case 17765:return OH('J');default:assert(0);return false;}}
static bool animator(OSIG,MarvelOriginalAnimatorRef*out){*out=10;return OH('A');}
static bool visit(OSIG,MarvelOriginalAnimatorRef r,unsigned m,MarvelOriginalAnimatorCall*out)
{T*t=v;assert(r==10);*out=(MarvelOriginalAnimatorCall){t->wrong_visit?11:10,12};switch(m){case 16898:return OH('I');case 16899:return OH('U');case 16900:return OH('R');case 16885:return OH('E');default:assert(0);return false;}}
static bool stringhandler(OSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef obj,unsigned m){assert(a==10&&obj==90&&m==17761);return OH('j');}
static bool customhandler(OSIG,MarvelOriginalAnimatorRef a,MarvelOriginalAnimatorRef obj,unsigned m){assert(a==10&&obj==90&&m==17762);return OH('k');}
static bool enable_on_start(OSIG,bool*out){*out=true;return OH('z');}
static bool master(OSIG,bool x){assert(x);return OH('M');}
static bool invisible(OSIG,bool x){assert(!x);return OH('N');}
static bool offset(OSIG,MarvelOriginalAnimatedResetVec3*out){*out=(MarvelOriginalAnimatedResetVec3){4,5,6};return OH('g');}
static bool setpos2(OSIG,MarvelOriginalAnimatorRef r,MarvelOriginalAnimatedResetVec2 x){assert(r==10&&x.x==5&&x.y==-2);return OH('G');}
static bool color(OSIG,MarvelOriginalAnimatorRef r){assert(r==10);return OH('W');}
#define ASIG void*v,const MarvelOriginalAnimatorCall*c
#define AH(ch) (assert(c->animator==10&&c->source_visit==12),hit(v,ch))
static bool aown(ASIG,unsigned m)
{switch(m){case 16898:return AH('i');case 16899:return AH('u');case 16900:return AH('r');case 16854:return AH('1');default:assert(0);return false;}}
static bool data(ASIG,MarvelOriginalAnimatorRef*out){*out=0;return AH('d');}
static bool visible(ASIG,bool x){assert(x);return AH('v');}
static bool blinktype(ASIG,int32_t x){assert(!x);return AH('t');}
static bool blinktex(ASIG,int32_t x){assert(!x);return AH('b');}
static bool blinkwhite(ASIG){return AH('w');}
static bool blinktime(ASIG,float x){assert(x==.1f);return AH('T');}
static bool reverse(ASIG,bool x){assert(!x);return AH('q');}
static bool audioflag(ASIG,bool x){assert(x);return AH('a');}
static bool path(ASIG,MarvelOriginalAnimatorRef*out){*out=60;return AH('p');}
static bool warn(ASIG,MarvelOriginalAnimatorRef x){assert(x==60);return AH('!');}
static bool enabled(ASIG,bool*out){T*t=v;*out=t->enabled;return AH('e');}
static bool setenabled(ASIG,bool x){T*t=v;if(!AH('E'))return false;t->enabled=x;return true;}
static bool id(ASIG,int32_t*out){*out=0;return AH('j');}
static bool setid(ASIG,int32_t x){assert(x==-1);return AH('J');}
static bool white(ASIG){return AH('W');}
static bool texmin(ASIG,int32_t*out){*out=4;return AH('m');}
static bool texset(ASIG,int32_t x){assert(x==4);return AH('M');}
static bool palmin(ASIG,int32_t*out){*out=5;return AH('n');}
static bool palset(ASIG,int32_t x){assert(x==5);return AH('N');}
static bool scale(ASIG,float x){assert(x==1.f);return AH('S');}
static bool aflip(ASIG,bool x){assert(!x);return AH('x');}
static bool vflip(ASIG,bool x){assert(!x);return AH('y');}
static bool rot(ASIG,float x){assert(!x);return AH('R');}
static bool speed(ASIG,float x){assert(x==1.f);return AH('P');}
static bool looped(ASIG,bool x){assert(!x);return AH('l');}
static bool sound(ASIG,MarvelOriginalAnimatorRef x){assert(!x);return AH('s');}
static bool run(T*t,int op)
{
    const MarvelOriginalGameObjectCall c={90,91};
    MarvelOriginalAnimatorQueryOps q={.ctx=t,.animation_data=data,.current_animation_id=id};
    MarvelOriginalAnimatorPlayOps p={.ctx=t,.query=&q,.set_visible=visible,.store_play_reversed=reverse,.set_play_speed=speed};
    MarvelOriginalAnimatorSetterOps s={.ctx=t,.play=&p,.owns_body=aown,.store_current_animation_id=setid,
        .store_looped_once=looped,.store_looping_sound=sound};
    MarvelOriginalAnimatorDataLifecycleOps l={.ctx=t,.setter=&s,.owns_body=aown,.enable_animation_messages=enabled,
        .set_enable_animation_messages=setenabled,.set_anim_color_white=white,.set_blink_color_white=blinkwhite,
        .animation_texture_id_min=texmin,.set_current_animation_texture_id=texset,.shader_palette_index_min=palmin,
        .set_current_shader_palette_index=palset,.set_blink_type=blinktype,.set_blink_texture=blinktex,.set_blink_time=blinktime,
        .set_scale=scale,.set_horizontal_flipped=aflip,.set_vertical_flipped=vflip,.set_rotation=rot};
    MarvelOriginalAnimatorInitOps ai={.ctx=t,.lifecycle=&l,.owns_body=aown,.set_audio_message_enabled=audioflag,
        .animation_set_path=path,.warn_unloaded_animation_data=warn};
    MarvelOriginalAnimatedObjectInitOps io={.ctx=t,.animator_init=&ai,.owns_body=animatedown,.base_game_object_init=base_init,
        .base_game_object_uninit=base_uninit,.animator=animator,.animator_visit=visit,.add_string_message_handler=stringhandler,
        .add_custom_message_handler=customhandler};
    MarvelOriginalAnimatedObjectResetOps ro={.ctx=t,.identity=&io,.animator=&l,.owns_body=animatedown,.base_game_object_reset=base_reset,
        .enable_animation_messages_on_start=enable_on_start,.set_master_visibility=master,.set_invisible_from_blinking=invisible,
        .face_right_on_start=face,.set_object_horizontal_flipped=flip,.position=pos,.animation_offset=offset,
        .set_animator_position2d=setpos2,.apply_retained_anim_color=color};
    MarvelOriginalActor2dLifecycleOps o={.ctx=t,.animated_init=&io,.animated_reset=&ro,.owns_body=actorown,
        .create_body=createbody,.fsm=fsm,.fsm_init=fsminit,.fsm_uninit=fsmuninit,.initialized=initialized,.add_states=addstates,
        .store_time_off_ground=timeoff,.face_right_on_start=face,.set_horizontal_flipped=flip,.body_component=body,
        .body_destroy=destroy,.set_body_component=setbody,.body_reset=bodyreset,.start_active=start,.set_body_enabled=bodyenabled,
        .set_fall_thru=fall,.position=pos,.set_body_position=bodypos,.body_displacement=disp,.set_displacement_enabled=dispenabled};
    if(op==0)return marvel_original_actor2d_init(&o,&c);
    if(op==1)return marvel_original_actor2d_uninit(&o,&c);
    return marvel_original_actor2d_reset(&o,&c);
}
int main(void)
{
    unsigned cases=0;T t={0};
    const char *inittrace="AcfFiSI61HJg+4nAIivtbwTqadp!AjAk";
    assert(run(&t,0));
    if(strcmp(t.trace,inittrace)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,inittrace);return 1;}assert(t.initialized);cases++;
    t=(T){.initialized=true,.pool=true};assert(run(&t,0)&&!strchr(t.trace,'S')&&!strchr(t.trace,'+'));cases++;
    t=(T){.wrong_visit=true};assert(!run(&t,0)&&t.trace[t.n-1]=='I');cases++;
    t=(T){.initialized=true};assert(run(&t,1));
    const char *uninittrace="BJAUu83-zJKN5llfUbbDB";
    assert(!strcmp(t.trace,uninittrace)&&!t.initialized&&t.body_reads==2);cases++;
    t=(T){.body_null=true};assert(run(&t,1)&&t.body_reads==1&&t.trace[t.n-1]=='b');cases++;
    t=(T){.pool=true};assert(run(&t,2));
    const char *resettrace="CJ72Hg+vmkMsavhY5llyqwxXTZpo0ARreEjJ1dEWmMnNtbwTSxyRPlszAEEMNehApgGAWtehb bRbsEbLbpPbdQ";
    char expected[220];unsigned j=0;for(unsigned i=0;i<strlen(resettrace);i++)if(resettrace[i]!=' ')expected[j++]=resettrace[i];expected[j]=0;
    if(strcmp(t.trace,expected)){fprintf(stderr,"actual %s\nexpect %s\n",t.trace,expected);return 1;}
    assert(t.body_reads==6&&t.enabled);cases++;
    for(unsigned n=1;n<=strlen(expected);n++){t=(T){.pool=true,.fail=n};assert(!run(&t,2)&&t.n==n&&!strncmp(t.trace,expected,n));cases++;}
    t=(T){.body_null=true};assert(run(&t,2)&&t.body_reads==1&&t.trace[t.n-1]=='b');cases++;
    printf("PASS %u original shared Actor2d lifecycle host cases\n",cases);
}
