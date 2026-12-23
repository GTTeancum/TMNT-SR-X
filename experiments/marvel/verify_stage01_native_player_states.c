/* Unit-only original State0/1 branch and callback ordering; not gameplay.
 * Fixture native Player and source services never linked into product. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "marvel_stage01_native_player_states.h"
typedef struct { Player *p; Scene *s; bool auth,editor; MarvelSceneIdentity info;
    unsigned enable,game,rigid,requests,played,forced,detected,authority_reads; uint8_t requested; } H;
static bool live(void *ctx,const Player *p,const Scene *s){H*h=ctx;return h->p==p&&h->s==s;}
static bool auth(void *ctx,const Player*p,bool*out){H*h=ctx;assert(p==h->p);++h->authority_reads;*out=h->auth;return true;}
static bool info(void *ctx,const Player*p,MarvelSceneIdentity*out){H*h=ctx;assert(p==h->p);*out=h->info;return true;}
static bool editor(void *ctx,bool*out){*out=((H*)ctx)->editor;return true;}
static bool detect(void *ctx,Player*p){H*h=ctx;assert(p==h->p);++h->detected;return true;}
static bool enabled(void *ctx,Player*p,bool v){H*h=ctx;assert(p==h->p);++h->enable;p->c.bodyEnabled=v;return true;}
static bool game(void *ctx,Player*p){H*h=ctx;assert(p==h->p);++h->game;return true;}
static bool rigid(void *ctx,Player*p){H*h=ctx;assert(p==h->p);++h->rigid;return true;}
static bool idle(void *ctx,Player*p){H*h=ctx;assert(p==h->p);++h->played;return true;}
static bool force(void *ctx,Player*p,bool v){H*h=ctx;assert(p==h->p&&v);++h->forced;return true;}
static bool request(void *ctx,Player*p,uint8_t state){H*h=ctx;assert(p==h->p);h->requested=state;++h->requests;return true;}
int main(void)
{
    Player *p=calloc(1,sizeof *p);Scene *s=calloc(1,sizeof *s);assert(p&&s);
    H h={.p=p,.s=s,.auth=true};
    MarvelStage01NativePlayerStateOps o={.ctx=&h,.owns_live_body=live,.read_authority=auth,
        .read_player_info=info,.read_editor=editor,.detect_original_cutscene_lock=detect,
        .set_body_enabled=enabled,.invalidate_game_object=game,.invalidate_rigid_body=rigid,
        .play_original_idle=idle,.set_force_network_sync=force,.request_source_state=request};
    p->c.obj.kind=OBJ_PLAYER;p->c.scene=s;p->c.state=0;
    assert(marvel_stage01_native_player_wait_state(p,s,&o,STEP_CONSTRUCTOR,0));
    assert(h.enable==1&&!p->c.bodyEnabled&&!h.game&&!h.rigid);
    assert(marvel_stage01_native_player_wait_state(p,s,&o,STEP_TICK,.05f));
    assert(!h.requests&&!h.authority_reads);
    SceneObject intro={0};p->currentCutscene=&intro;h.info=9;
    assert(marvel_stage01_native_player_wait_state(p,s,&o,STEP_TICK,.05f));
    assert(h.requests==1&&h.requested==1);
    p->c.nextState=1;
    assert(marvel_stage01_native_player_wait_state(p,s,&o,STEP_DESTRUCTOR,0));
    assert(h.enable==1);
    p->c.state=1;p->cutsceneCollisionsEnabled=true;p->c.cls=&p->cls;
    p->cls.gravityAcceleration=800.f;p->cls.gravityMaxSpeed=-1800.f;
    assert(marvel_stage01_native_player_cutscene_state(p,s,&o,STEP_CONSTRUCTOR,0));
    assert(p->c.bodyEnabled&&!p->c.canBeHurt&&p->c.accel.z==800&&p->c.speed.z==-1800&&
           p->c.localTimer==.1f&&h.played==1&&h.forced==1&&!h.detected);
    assert(marvel_stage01_native_player_cutscene_state(p,s,&o,STEP_TICK,.25f));
    assert(p->c.localTimer==.1f&&h.requests==1);
    p->currentCutscene=NULL;
    assert(marvel_stage01_native_player_cutscene_state(p,s,&o,STEP_TICK,.11f));
    assert(h.requests==2&&h.requested==5);
    assert(marvel_stage01_native_cutscene_collisions(p,s,&o,false));
    assert(!p->c.bodyEnabled);
    unsigned enable=h.enable,game_count=h.game,rigid_count=h.rigid;
    p->c.nextState=5;
    assert(marvel_stage01_native_player_cutscene_state(p,s,&o,STEP_DESTRUCTOR,0));
    assert(h.enable==enable+2&&h.game==game_count+2&&h.rigid==rigid_count+2);
    assert(p->c.bodyEnabled&&p->c.canBeHurt&&!p->currentCutscene);
    free(p);free(s);
    puts("unit-only source Wait/Cutscene FSM branch, body-setter ordering, live timer and state5 request PASS");
}
