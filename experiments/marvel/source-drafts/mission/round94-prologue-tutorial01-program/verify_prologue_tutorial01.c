/* Host fixture only: actual typed decoded source, native SceneObject and
   source list operations; root receiver/audio/ContentManager gates are
   explicitly test callbacks, never real message/audio guest evidence. */
#include "marvel_product_prologue_tutorial01.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct {
 MarvelPrologueTutorial01 owner;
 MarvelCookedBytes decoded;
 Scene*scene;
 unsigned receipts[32],count;
 bool audio_playing,fail_audio;
} Fixture;
static MarvelCookedBytes bytes(const char*p){FILE*f=fopen(p,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);void*b=malloc(n);assert(b&&fread(b,1,n,f)==(size_t)n&&!fclose(f));return (MarvelCookedBytes){b,(size_t)n};}
static void logv(Fixture*f,unsigned x){assert(f->count<32);f->receipts[f->count++]=x;}
static bool owns(void*u,const MarvelPrologueTutorial01*t,MarvelTutorialVisit v){Fixture*f=u;return t==&f->owner&&v>0;}
static bool content(void*u,const MarvelPrologueTutorial01*t,const void*o,uint64_t id,MarvelCookedBytes b){Fixture*f=u;return t==&f->owner&&o==f->decoded.data&&id==1&&b.data==f->decoded.data&&b.size==f->decoded.size;}
static bool active(void*u,const MarvelPrologueTutorial01*t,Scene**s){Fixture*f=u;assert(t==&f->owner);*s=f->scene;return true;}
static bool registered(void*u,const MarvelPrologueTutorial01*t,Scene*s,const SceneObject*b,uint64_t id){Fixture*f=u;return t==&f->owner&&s==f->scene&&b==&t->actor->native.proxy.obj&&id==7&&s->objectCount==1&&s->objects[0]==b;}
static bool yes(void*u,const MarvelPrologueTutorial01*t,bool*out){assert(t==&((Fixture*)u)->owner);*out=true;return true;}
static bool no(void*u,const MarvelPrologueTutorial01*t,bool*out){assert(t==&((Fixture*)u)->owner);*out=false;return true;}
static bool source_log(void*u,const MarvelPrologueTutorial01*t){assert(t==&((Fixture*)u)->owner);return true;}
static bool sync(void*u,MarvelPrologueTutorial01*t,bool b){assert(t==&((Fixture*)u)->owner&&b);return true;}
static bool send_msg(void*u,const MarvelPrologueTutorial01*t,unsigned id,SceneObject*sender,bool has,int32_t value){
 Fixture*f=u;assert(marvel_prologue_tutorial01_owns_message(t,id,sender,has,value,t->message_occurrence));
 assert(!marvel_prologue_tutorial01_owns_message(t,id,sender,has,1,t->message_occurrence));
 assert(!marvel_prologue_tutorial01_owns_message(t,id,sender,has,value,t->message_occurrence+1));
 assert(!marvel_prologue_tutorial01_owns_message(t,id,sender,!has,value,t->message_occurrence));
 bool playing;assert(marvel_prologue_tutorial01_is_playing(t,&playing));
 if(id==15){assert(cutscenePlayerIsPlaying(&t->actor->native)==playing);assert(playing&&t->actor->native.running&&!t->action.started&&f->scene->spawnDisablerCount==1);assert(!marvel_prologue_tutorial01_owns_message(t,id,NULL,has,value,t->message_occurrence));}
 else {assert(cutscenePlayerIsPlaying(&t->actor->native)==playing);assert(id==16&&!playing&&t->action.started&&t->actor->native.state==1&&f->scene->spawnDisablerCount==0&&f->scene->delayEnableSpawn==.1f);}
 logv(f,id);return true;
}
static bool audio_owns(void*u,const MarvelPrologueTutorial01*t,const MarvelNYCutAction*a,MarvelTutorialVisit v){
 Fixture*f=u;assert(t==&f->owner&&marvel_prologue_tutorial01_owns_action(t,a,v,t->action_occurrence));
 assert(!marvel_prologue_tutorial01_owns_action(t,a,v,t->action_occurrence+1));return !f->fail_audio;
}
static bool sid(MarvelCookedBytes b){return marvel_cooked_string_equals(b,"VO/NPCs/Watcher/XX_DoubleTapLeftRight");}
static bool loop(void*u,const MarvelPrologueTutorial01*t,MarvelCookedBytes b,bool*out){Fixture*f=u;assert(sid(b)&&t==&f->owner&&t->phase==MPT_ACTION_START);*out=false;logv(f,101);return true;}
static bool index_ref(void*u,const MarvelPrologueTutorial01*t,MarvelCookedBytes b,int32_t*out){(void)u;(void)t;(void)b;(void)out;assert(!"nonlooping source must not read index");return false;}
static bool play(void*u,const MarvelPrologueTutorial01*t,MarvelCookedBytes b,int i){Fixture*f=u;assert(t==&f->owner&&sid(b)&&i==-1&&t->actor->native.running);f->audio_playing=true;logv(f,102);return true;}
static bool playing(void*u,const MarvelPrologueTutorial01*t,MarvelCookedBytes b,bool*out){Fixture*f=u;assert(t==&f->owner&&sid(b)&&t->phase==MPT_ACTION_UNINIT);*out=f->audio_playing;logv(f,103);return true;}
static bool stop(void*u,const MarvelPrologueTutorial01*t,MarvelCookedBytes b,bool force){Fixture*f=u;assert(t==&f->owner&&sid(b)&&force);f->audio_playing=false;logv(f,104);return true;}
static bool render(void*u,MarvelPrologueTutorial01*t){assert(t==&((Fixture*)u)->owner);return true;}
static bool fade_render(void*u,MarvelPrologueTutorial01*t,const MarvelNYCutFadeFX*f,float x,float y){assert(t==&((Fixture*)u)->owner&&f==&t->fade&&x==0&&y==0);return true;}

#define T (&((Fixture*)u)->owner)
static bool cp_gate(void*u,const MarvelPrologueRoomCutscene*p,MarvelPrologueCutsceneVisit v){(void)p;return u&&v>0;}
static bool cp_ctor(void*u,MarvelPrologueRoomCutscene*p){return T->actor==p;}
static bool cp_read(void*u,MarvelPrologueRoomCutscene*p,const MarvelCookedObjectPrefix*a){return T->actor==p&&a==&p->typed->common;}
static bool cp_fsm(void*u,MarvelPrologueRoomCutscene*p,const void**o){return marvel_prologue_tutorial01_construct_fsm(T,p,o);}
static bool cp_fade(void*u,MarvelPrologueRoomCutscene*p,float pri,uint32_t black,const void**o){return marvel_prologue_tutorial01_construct_fade(T,p,pri,black,o);}
static bool cp_load(void*u,MarvelPrologueRoomCutscene*p,MarvelCookedBytes key,bool g,bool f,const void**out){Fixture*x=u;assert(!g&&f&&marvel_cooked_string_equals(key,"Cutscenes\\Prologue\\Prologue_Tutorial01"));return marvel_prologue_tutorial01_read(T,p,x->decoded.data,1,x->decoded,out);}
static bool cp_link(void*u,MarvelPrologueRoomCutscene*p,const void*c){return marvel_prologue_tutorial01_set_player(T,p,c);}
static bool cp_visit(void*u,MarvelPrologueRoomCutscene*p,MarvelPrologueCutsceneVisit v,float dt,SceneObject*sender,int msg,const void*d){(void)u;(void)dt;(void)sender;(void)msg;(void)d;if(v==PRCP_INIT)p->native.proxy.obj.initialized=true;return true;}
static bool cp_initfsm(void*u,MarvelPrologueRoomCutscene*p){assert(T->actor==p);return marvel_prologue_tutorial01_fsm_init(T);}
static bool cp_state(void*u,MarvelPrologueRoomCutscene*p,unsigned i,const char*n){assert(T->actor==p);return marvel_prologue_tutorial01_add_state(T,i,n);}
static bool cp_init(void*u,MarvelPrologueRoomCutscene*p){assert(T->actor==p);return marvel_prologue_tutorial01_init(T);}
static bool cp_lock(void*u,MarvelPrologueRoomCutscene*p,bool b){assert(T->actor==p);return marvel_prologue_tutorial01_lock_flag(T,b);}
static bool cp_reset(void*u,MarvelPrologueRoomCutscene*p){assert(T->actor==p);return marvel_prologue_tutorial01_reset(T);}
static bool cp_fade_reset(void*u,MarvelPrologueRoomCutscene*p){assert(T->actor==p);return marvel_prologue_tutorial01_fade_reset(T);}
static bool cp_no(void*u,MarvelPrologueRoomCutscene*p,bool*out){assert(T->actor==p);*out=false;return true;}
static bool cp_yes(void*u,MarvelPrologueRoomCutscene*p,bool*out){assert(T->actor==p);*out=true;return true;}
static bool cp_active(void*u,MarvelPrologueRoomCutscene*p,Scene**out){assert(T->actor==p);*out=((Fixture*)u)->scene;return true;}
static bool cp_forced(void*u,MarvelPrologueRoomCutscene*p,Vec3*out){assert(T->actor==p);*out=(Vec3){0};return true;}
static bool cp_spawner(void*u,MarvelPrologueRoomCutscene*p,Scene*s){assert(T->actor==p);return marvel_prologue_tutorial01_level_start_lock(T,s);}
static bool cp_setactive(void*u,MarvelPrologueRoomCutscene*p,bool b){assert(T->actor==p);p->native.proxy.obj.active=b;return true;}
static bool cp_start(void*u,MarvelPrologueRoomCutscene*p){assert(T->actor==p);return marvel_prologue_tutorial01_start(T);}
static bool cp_setstate(void*u,MarvelPrologueRoomCutscene*p,unsigned state){assert(T->actor==p);return marvel_prologue_tutorial01_set_state(T,state);}
static bool cp_tick(void*u,MarvelPrologueRoomCutscene*p,float dt){assert(T->actor==p);return marvel_prologue_tutorial01_tick(T,dt);}
static bool cp_fade_tick(void*u,MarvelPrologueRoomCutscene*p,float dt){assert(T->actor==p);return marvel_prologue_tutorial01_fade_tick(T,dt);}
static bool cp_render(void*u,MarvelPrologueRoomCutscene*p){assert(T->actor==p);return marvel_prologue_tutorial01_render(T);}
static bool cp_uninit(void*u,MarvelPrologueRoomCutscene*p){assert(T->actor==p);return marvel_prologue_tutorial01_uninit(T);}
#undef T
int main(int argc,char**argv){
 assert(argc==3);MarvelCookedBytes sb=bytes(argv[1]),decoded=bytes(argv[2]);
 MarvelStage01TypedCatalog c={.objects=calloc(80,sizeof *c.objects),.object_capacity=80,.fields=calloc(10000,sizeof *c.fields),.field_capacity=10000,.groups=calloc(80,sizeof *c.groups),.group_capacity=80,.members=calloc(80,sizeof *c.members),.member_capacity=80};MarvelCookedSceneData source={0};assert(marvel_stage01_typed_catalog_read(&c,sb,&source)&&c.object_count==67);
 for(unsigned scenario=0;scenario<3;scenario++){
 Fixture f={.decoded=decoded,.scene=calloc(1,sizeof(Scene)),.fail_audio=scenario==2};MarvelProductPrologueLayer l={.catalog=&c,.scene=f.scene,.prepared=true,.phase=MARVEL_PROLOGUE_LAYER_EMIT,.constructing_row=c.objects+24};
 MarvelPrologueTutorial01Ops o={.ctx=&f,.owns_visit=owns,.owns_content=content,.read_actual_active=active,.owns_registered_actor=registered,.read_authority=yes,.read_editor=no,.read_audio_initialized=yes,.read_source_start_log=source_log,.write_force_network_sync=sync,.send_actual_message=send_msg,.owns_audio_action=audio_owns,.sound_is_looped=loop,.sound_index=index_ref,.sound_play=play,.sound_playing=playing,.sound_stop=stop,.base_render=render,.render_fade=fade_render,.base_uninit=render};
 MarvelPrologueRoomCutsceneOps co={.ctx=&f,.owns=cp_gate,.read_base=cp_read,.base_ctor=cp_ctor,.construct_fsm=cp_fsm,.construct_fade=cp_fade,.construct_error_delegate=cp_ctor,.load_cutscene=cp_load,.set_cutscene_player=cp_link,.base_visit=cp_visit,.fsm_init=cp_initfsm,.add_state=cp_state,.cutscene_init=cp_init,.cutscene_lock=cp_lock,.cutscene_reset=cp_reset,.fade_reset=cp_fade_reset,.editor=cp_no,.active_scene=cp_active,.forced_position=cp_forced,.request_spawner_disabled=cp_spawner,.debug_disable_start=cp_no,.set_active=cp_setactive,.authority=cp_yes,.start=cp_start,.set_state=cp_setstate,.fsm_tick=cp_tick,.fade_tick=cp_fade_tick,.render=cp_render,.uninit=cp_uninit};
 assert(!marvel_prologue_tutorial01_prepare(&f.owner,&l,c.objects+26,&o));assert(marvel_prologue_tutorial01_prepare(&f.owner,&l,c.objects+24,&o));
 MarvelPrologueLayerItem item={0};assert(marvel_prologue_room_cutscene_read(&l,c.objects+24,c.objects+24,25,7,&co,&item));
 MarvelPrologueRoomCutscene*p=(void*)item.body;assert(p==f.owner.actor&&marvel_prologue_tutorial01_bind_native_driver(&f.owner)&&marvel_prologue_room_cutscene_append(p));
 l.phase=MARVEL_PROLOGUE_LAYER_INIT;assert(marvel_prologue_room_cutscene_init(p)&&f.owner.program.reset_count==1&&f.scene->spawnDisablerCount==0);
 l.phase=MARVEL_PROLOGUE_LAYER_RESET;assert(marvel_prologue_room_cutscene_reset(p)&&marvel_prologue_room_cutscene_reset(p)&&f.owner.program.reset_count==3&&f.scene->spawnDisablerCount==1&&!f.count);
 assert(!marvel_prologue_tutorial01_owns_message(&f.owner,15,item.body,true,0,1));
 /* Native VT tick invokes real source start then exact synchronous Stop.
    Fixture callbacks deliberately prove order only, not actual audio. */
 item.body->vt->tick(item.body,f.scene,1.f/60);
 if(scenario==2){assert(p->failed&&f.owner.failed&&f.owner.action.started&&f.owner.program.begun&&!f.owner.program.exhausted&&f.count==1&&f.receipts[0]==15&&f.scene->spawnDisablerCount==1&&!f.audio_playing);assert(!marvel_prologue_tutorial01_is_done(&f.owner,&(bool){false}));puts("missing actual audio owner refuses after reached source lock; no invented play/stop/unlock/Done");free(p->name);free(p);free(f.scene);continue;}
 assert(!p->failed&&p->native.state==1&&f.owner.program.begun&&f.owner.program.exhausted&&!p->native.running&&f.audio_playing&&f.count==4);
 assert(f.receipts[0]==15&&f.receipts[1]==101&&f.receipts[2]==102&&f.receipts[3]==16);
 bool done;assert(marvel_prologue_tutorial01_is_done(&f.owner,&done)&&!done&&p->native.proxy.blocking);
 item.body->vt->tick(item.body,f.scene,1.f/60);
 if(scenario==2){assert(p->failed&&f.owner.failed&&f.owner.action.started&&f.owner.program.begun&&!f.owner.program.exhausted&&f.count==1&&f.receipts[0]==15&&f.scene->spawnDisablerCount==1&&!f.audio_playing);assert(!marvel_prologue_tutorial01_is_done(&f.owner,&(bool){false}));puts("missing actual audio owner refuses after reached source lock; no invented play/stop/unlock/Done");free(p->name);free(p);free(f.scene);continue;}
 assert(!p->failed&&p->native.state==2&&!p->native.proxy.blocking&&f.audio_playing&&f.count==4);
 if(scenario==1)f.audio_playing=false; /* independent fixture models actual observed stopped SFX */
 assert(marvel_prologue_room_cutscene_render(p)&&marvel_prologue_room_cutscene_uninit(p)&&f.count==(scenario==1?5:6)&&f.receipts[4]==103&&!f.audio_playing);
 if(!scenario)assert(f.receipts[5]==104);
 if(scenario==1)puts("original Uninit when actual sound not playing: query only, no Stop");
 puts("actual source Tutorial01, native Scene and CP allocation/append, 1+2 inner resets, actual list dedup + lock/unlock, host fixture message/audio order 15/loop/play/16/query/stop PASS");
 free(p->name);free(p);free(f.scene);}
 free(c.objects);free(c.fields);free(c.groups);free(c.members);free((void*)sb.data);free((void*)decoded.data);
}
