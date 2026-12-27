#include "marvel_product_prologue_tutorial01.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
#include <math.h>
static bool fail(MarvelPrologueTutorial01*t){if(t){t->failed=true;t->program.failed=true;if(t->actor){t->actor->failed=true;t->actor->native.authoredDriverFailed=true;}}return false;}
#define O(fn,...) t->ops->fn(t->ops->ctx,t, ##__VA_ARGS__)
#define DO(expr) do{if(!(expr))return fail(t);}while(0)
static bool live(const MarvelPrologueTutorial01*t){return t&&t->prepared&&!t->failed&&!t->retired&&t->layer&&t->typed&&t->ops&&(!t->actor||(!t->actor->failed&&t->actor->layer==t->layer&&t->actor->typed==t->typed));}
static bool owns(const MarvelPrologueTutorial01*t,MarvelTutorialVisit v){return live(t)&&O(owns_visit,v);}
static bool exact_path(MarvelCookedBytes k){return marvel_cooked_string_equals(k,"Cutscenes\\Prologue\\Prologue_Tutorial01");}
static bool empty_guid(MarvelCookedGuid g){for(unsigned i=0;i<16;i++)if(g.identity[i])return false;return true;}
static bool exact_program(const MarvelPrologueTutorial01*t){
 const MarvelNYCutProgram*p=&t->program;const MarvelNYCutAction*a=&t->action;
 return p->prepared&&p->accepted_payload.data&&p->accepted_payload.size&&p->casts==&t->empty_cast_storage&&!p->cast_count&&p->chapters==&t->chapter&&p->chapter_count==1&&t->chapter.first==0&&t->chapter.count==1&&marvel_cooked_string_equals(t->chapter.name,"1")&&p->actions==a&&p->action_count==1&&!p->voice_count&&!p->required_spawn_marker&&!p->class_reset_only&&p->stored_wait&&a->authored.kind==MARVEL_COOKED_CUT_PLAY_SFX&&!a->authored.blocking&&empty_guid(a->authored.base_cast)&&marvel_cooked_string_equals(a->authored.u.sound,"VO/NPCs/Watcher/XX_DoubleTapLeftRight");
}
static bool subject(const MarvelPrologueTutorial01*t){
 if(!live(t)||!t->actor||!t->read||!t->linked||!exact_program(t)||!t->actor->appended||t->actor->source_cutscene!=&t->program||t->actor->source_fsm!=&t->fsm||t->actor->source_fade!=&t->fade||!t->actor->incarnation||!t->actor->member||!O(owns_content,t->content,t->content_identity,t->program.accepted_payload))return false;
 Scene*s=t->layer->scene;SceneObject*b=&t->actor->native.proxy.obj;
 return s&&t->actor->native.scene==s&&b->index>=0&&b->index<s->objectCount&&s->objects[b->index]==b&&O(owns_registered_actor,s,b,t->actor->incarnation);
}
static bool scene_current(const MarvelPrologueTutorial01*t,Scene**out){Scene*s=NULL;return subject(t)&&O(read_actual_active,&s)&&s==t->layer->scene&&(*out=s);}
static bool spawners_valid(Scene*s){return s&&s->spawnDisablerCount>=0&&s->spawnDisablerCount<=SCENE_MAX_SPAWN_DISABLERS&&isfinite(s->delayEnableSpawn);}
static int contains(Scene*s,SceneObject*b){int n=0;for(int i=0;i<s->spawnDisablerCount;i++)n+=s->spawnDisablers[i]==b;return n;}
static bool request(MarvelPrologueTutorial01*t,Scene*s){
 Scene*actual=NULL;SceneObject*b=&t->actor->native.proxy.obj;
 if(!scene_current(t,&actual)||s!=actual||!spawners_valid(s))return false;
 int before=contains(s,b),count=s->spawnDisablerCount;if(before>1||(!before&&count==SCENE_MAX_SPAWN_DISABLERS))return false;
 sceneRequestSpawnerDisabled(s,b);return s->spawnDisablerCount==count+!before&&contains(s,b)==1;
}
bool marvel_prologue_tutorial01_prepare(MarvelPrologueTutorial01*t,MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const MarvelPrologueTutorial01Ops*o){
 if(!t||t->prepared||!l||!a||!o||!o->owns_visit||!o->owns_content||!o->read_actual_active||!o->owns_registered_actor||!o->read_authority||!o->read_editor||!o->read_audio_initialized||!o->read_source_start_log||!o->write_force_network_sync||!o->send_actual_message||!o->owns_audio_action||!o->sound_is_looped||!o->sound_index||!o->sound_play||!o->sound_playing||!o->sound_stop||!o->base_render||!o->render_fade||!o->base_uninit||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||l->constructing_row!=a)return false;
 MarvelPrologueCutsceneFields f;if(!marvel_prologue_room_cutscene_fields(l->catalog,a,&f)||!exact_path(f.path)||!f.block||!f.lock||!f.host_end||!f.takeover||f.fade_music||f.hide_bodies||f.boss_intro||f.pause_ko||f.overlay)return false;
 *t=(MarvelPrologueTutorial01){.ops=o,.layer=l,.typed=a,.prepared=true,.can_unlock=true,.can_lock=true};return owns(t,MPT_CONSTRUCT);
}
bool marvel_prologue_tutorial01_construct_fsm(MarvelPrologueTutorial01*t,MarvelPrologueRoomCutscene*p,const void**out){
 if(!owns(t,MPT_CONSTRUCT)||!p||!out||t->actor||p->layer!=t->layer||p->typed!=t->typed||t->fsm.constructed)return fail(t);
 t->actor=p;t->fsm=(MarvelTutorialFSM){.previous=255,.next=255,.constructed=true};*out=&t->fsm;return true;
}
bool marvel_prologue_tutorial01_construct_fade(MarvelPrologueTutorial01*t,MarvelPrologueRoomCutscene*p,float priority,uint32_t black,const void**out){
 if(!owns(t,MPT_CONSTRUCT)||p!=t->actor||!out||!t->fsm.constructed||p->source_fsm!=&t->fsm||p->source_fade||priority!=0||black!=0xff000000u)return fail(t);
 marvel_ny_cut_fade_reset(&t->fade);t->fade_priority=priority;t->background=black;*out=&t->fade;return true;
}
bool marvel_prologue_tutorial01_read(MarvelPrologueTutorial01*t,MarvelPrologueRoomCutscene*p,const void*content,uint64_t id,MarvelCookedBytes decoded,const void**out){
 if(!owns(t,MPT_CONTENT_READ)||p!=t->actor||!out||!content||!id||t->read||p->source_fade!=&t->fade||!exact_path(p->authored.path)||p->source_cutscene||!O(owns_content,content,id,decoded))return fail(t);
 const MarvelNYCutBuffers b={&t->empty_cast_storage,&t->chapter,&t->action,0,1,1};MarvelCookedActionIssue issue={0};
 DO(marvel_ny_cut_program_read(decoded,&b,&t->program,&issue)&&exact_program(t));t->content=content;t->content_identity=id;t->read=true;*out=&t->program;return true;
}
bool marvel_prologue_tutorial01_set_player(MarvelPrologueTutorial01*t,MarvelPrologueRoomCutscene*p,const void*program){
 if(!owns(t,MPT_SET_PLAYER)||p!=t->actor||!t->read||t->linked||program!=&t->program||p->source_cutscene!=program)return fail(t);
 /* #18803 actual CutscenePlayer link. Zero casts and sole PlaySFX has no
    INeedCutscenePlayer override; #18801 separately writes Action.Cutscene. */
 t->program.owner=p->member;t->linked=true;return !!t->program.owner||fail(t);
}
/* Existing native public Start/IsPlaying/IsDone dispatch uses a real
   source driver rather than falling into a stock LvlCutscene iterator.
   Separate wrapper VT owns Init/Reset/Tick; stock Resolve/Reset/Tick
   are not a second route. */
static bool driver_matches(const MarvelPrologueTutorial01*t,const CutscenePlayer*c){
 return t&&t->actor&&c==&t->actor->native&&c->authoredOwner==t;
}
static bool driver_resolve(void*u,CutscenePlayer*c){MarvelPrologueTutorial01*t=u;(void)c;return fail(t);}
static bool driver_reset(void*u,CutscenePlayer*c,Scene*s){(void)c;(void)s;return fail(u);}
static bool driver_tick(void*u,CutscenePlayer*c,Scene*s,float dt){(void)c;(void)s;(void)dt;return fail(u);}
static bool driver_start(void*u,CutscenePlayer*c){MarvelPrologueTutorial01*t=u;return driver_matches(t,c)&&marvel_prologue_tutorial01_start(t)||fail(t);}
static bool driver_playing(void*u,const CutscenePlayer*c){MarvelPrologueTutorial01*t=u;bool result=false;if(!driver_matches(t,c)||!marvel_prologue_tutorial01_is_playing(t,&result))return fail(t);return result;}
static bool driver_done(void*u,const CutscenePlayer*c){MarvelPrologueTutorial01*t=u;bool result=false;if(!driver_matches(t,c)||!marvel_prologue_tutorial01_is_done(t,&result))return fail(t);return result;}
static void driver_retire(void*u,CutscenePlayer*c){MarvelPrologueTutorial01*t=u;if(!driver_matches(t,c)||!t->retired||t->initialized)fail(t);}
static const CutscenePlayerDriver driver={.resolve=driver_resolve,.reset=driver_reset,.tick=driver_tick,.start=driver_start,.isPlaying=driver_playing,.isDone=driver_done,.retire=driver_retire};
bool marvel_prologue_tutorial01_bind_native_driver(MarvelPrologueTutorial01*t){
 if(!owns(t,MPT_CONSTRUCT)||!t->linked||!t->actor||!t->actor->constructed||t->actor->appended||t->actor->source_cutscene!=&t->program)return fail(t);
 return marvel_prologue_room_cutscene_install_driver(t->actor,&driver,t)||fail(t);
}
bool marvel_prologue_tutorial01_fsm_init(MarvelPrologueTutorial01*t){
 if(!owns(t,MPT_INIT)||!subject(t)||!t->fsm.constructed||t->fsm.initialized||t->fsm.state_count)return fail(t);
 t->fsm.initialized=true;return true;
}
bool marvel_prologue_tutorial01_add_state(MarvelPrologueTutorial01*t,unsigned i,const char*name){
 static const char*names[]={"Idle","Playing","Finished"};
 if(!owns(t,MPT_INIT)||!subject(t)||!t->fsm.initialized||i!=t->fsm.state_count||i>=3||!name||strcmp(name,names[i]))return fail(t);
 ++t->fsm.state_count;return true;
}
static void stop_local(MarvelPrologueTutorial01*t){
 /* #18806 actual null enumerator/wait/step/loop list. A nonblocking
    started one-shot sound is not stopped here. */
 t->actor->native.running=false;t->actor->native.current=-1;t->actor->native.loopingCount=0;t->step_playing=false;t->action.loop_sound=false;t->program.waiting=false;t->program.exhausted=true;
}
static bool reset_program(MarvelPrologueTutorial01*t){
 if(!subject(t)||!t->initialized||t->program.reset_count==UINT32_MAX)return fail(t);
 t->render_offset[0]=t->render_offset[1]=0;t->action.started=false;
 stop_local(t);t->lock_owner=NULL;t->lock_scene=NULL;t->actor->native.lockOwner=false;
 t->program.cursor=0;t->program.begun=false;t->program.exhausted=false;++t->program.reset_count;return true;
}
bool marvel_prologue_tutorial01_init(MarvelPrologueTutorial01*t){
 if(!owns(t,MPT_INIT)||!subject(t)||t->initialized||t->fsm.state_count!=3||t->program.initialized)return fail(t);
 /* #18801 ForcePaused=false, empty casting and pool dictionaries, actual
    sole action SetCutscene and inherited #18856 literal Init. No pool. */
 t->force_paused=false;t->action_cutscene=&t->program;t->program.initialized=true;t->initialized=true;
 return reset_program(t);
}
bool marvel_prologue_tutorial01_lock_flag(MarvelPrologueTutorial01*t,bool b){
 if(!owns(t,MPT_RESET)||!subject(t)||!t->initialized||b!=t->actor->authored.lock)return fail(t);t->can_lock=t->actor->native.canSendCutsceneLock=t->program.can_send_lock=b;return true;
}
bool marvel_prologue_tutorial01_reset(MarvelPrologueTutorial01*t){return owns(t,MPT_RESET)&&reset_program(t)||fail(t);}
bool marvel_prologue_tutorial01_level_start_lock(MarvelPrologueTutorial01*t,Scene*s){
 if(!owns(t,MPT_LEVEL_START_LOCK)||!subject(t)||!t->initialized||!t->actor->authored.lock)return fail(t);
 /* Actual #19776 caller proved Editor/Active/StartActive/ForcedSpawnPos;
    this source request shares the actual Scene list with #18804, but does
    NOT assign the Cutscene._cutsceneLockOwner. */
 return request(t,s)||fail(t);
}
bool marvel_prologue_tutorial01_fade_reset(MarvelPrologueTutorial01*t){if(!owns(t,MPT_RESET)||!subject(t))return fail(t);marvel_ny_cut_fade_reset(&t->fade);return true;}
static bool emit(MarvelPrologueTutorial01*t,unsigned id,SceneObject*sender,bool has,int32_t value){
 MarvelTutorialVisit v=id==15?MPT_LOCK15:MPT_UNLOCK16;if(t->message_id||t->message_occurrence==UINT64_MAX||!owns(t,v))return fail(t);
 t->message_id=id;++t->message_occurrence;t->phase=v;bool ok=O(send_actual_message,id,sender,has,value);t->message_id=0;t->phase=MPT_STATE;return ok||fail(t);
}
bool marvel_prologue_tutorial01_owns_message(const MarvelPrologueTutorial01*t,unsigned id,SceneObject*sender,bool has,int32_t value,uint64_t visit){
 if(!subject(t)||!t->initialized||!visit||visit!=t->message_occurrence||id!=t->message_id||value!=0)return false;
 if(id==15)return t->phase==MPT_LOCK15&&owns(t,MPT_LOCK15)&&sender==&t->actor->native.proxy.obj&&has&&t->program.begun&&!t->program.exhausted&&t->actor->native.running&&t->lock_owner==sender&&t->lock_scene==t->layer->scene&&contains(t->lock_scene,sender)==1;
 if(id==16)return t->phase==MPT_UNLOCK16&&owns(t,MPT_UNLOCK16)&&!sender&&!has&&t->program.exhausted&&!t->actor->native.running&&!t->lock_owner&&!t->actor->native.lockOwner;
 return false;
}
bool marvel_prologue_tutorial01_owns_action(const MarvelPrologueTutorial01*t,const MarvelNYCutAction*a,MarvelTutorialVisit v,uint64_t visit){
 if(!subject(t)||!a||a!=&t->action||!visit||t->action_occurrence!=visit||!t->action_live||t->phase!=v||!owns(t,v))return false;
 if(v==MPT_ACTION_START)return t->program.cursor==1&&t->action.started&&t->action_cutscene==&t->program&&t->actor->native.running&&!t->program.exhausted;
 if(v==MPT_ACTION_UNINIT)return !t->action_cutscene;
 return false;
}
static bool finish_program(MarvelPrologueTutorial01*t){
 stop_local(t);
 if(t->can_lock){
  Scene*s=NULL;DO(scene_current(t,&s));
  if(t->lock_owner){DO(t->lock_scene==s&&t->lock_owner==&t->actor->native.proxy.obj&&spawners_valid(s));int n=s->spawnDisablerCount,found=contains(s,t->lock_owner);DO(found<=1);sceneStopRequestSpawnerDisabled(s,t->lock_owner);DO(!contains(s,t->lock_owner)&&s->spawnDisablerCount==n-found&&(s->spawnDisablerCount||s->delayEnableSpawn==.1f));t->lock_owner=NULL;t->lock_scene=NULL;t->actor->native.lockOwner=false;}
  if(t->can_unlock)DO(emit(t,16,NULL,false,0));
 }
 return true;
}
static bool begin(MarvelPrologueTutorial01*t){
 if(!subject(t)||!t->initialized||t->step_playing)return false;
 DO(owns(t,MPT_START));DO(O(read_source_start_log));DO(!t->program.begun&&!t->actor->native.running&&!t->fade_music);
 t->program.begun=true;t->program.exhausted=false;t->program.waiting=t->wait_override_present?t->wait_override:t->program.stored_wait;t->actor->native.running=true;t->program.cursor=0;
 if(t->can_lock){Scene*s=NULL;DO(scene_current(t,&s));t->lock_owner=&t->actor->native.proxy.obj;t->lock_scene=s;t->actor->native.lockOwner=true;DO(request(t,s));DO(emit(t,15,t->lock_owner,true,0));}
 /* #18816 exact first successful MoveNext, null cast lookup, actual
    base #18859 Start publishes Started and null CastInstance. */
 t->program.cursor=1;t->actor->native.current=0;t->action.started=true;t->action.caster=0;
 DO(!t->action_live&&t->action_occurrence!=UINT64_MAX);t->action_live=true;++t->action_occurrence;t->phase=MPT_ACTION_START;
 const MarvelCookedBytes key=t->action.authored.u.sound;bool loop=false;bool ok=marvel_prologue_tutorial01_owns_action(t,&t->action,MPT_ACTION_START,t->action_occurrence)&&O(owns_audio_action,&t->action,MPT_ACTION_START)&&O(sound_is_looped,key,&loop);
 if(ok){if(loop){int32_t index=-1;ok=O(sound_index,key,&index)&&index>=0;if(ok){t->action.loop_sound=true;t->action.sound_index=index;t->actor->native.loopingSounds[t->actor->native.loopingCount++]=index;}}else ok=O(sound_play,key,-1);}
 t->action_live=false;t->phase=MPT_STATE;DO(ok);
 /* Sole authored action is nonblocking; the next MoveNext fails and
    #18806 Stop(true) runs synchronously. No wait or fake PCM completion. */
 return finish_program(t);
}
static bool enter(MarvelPrologueTutorial01*t,unsigned state){
 bool authority=false;if(state==0){DO(O(read_authority,&authority));if(!authority&&!t->actor->native.sourceCanStartWithoutAuthority)t->actor->client_timer=5;return true;}
 if(state==1){bool editor;DO(O(read_editor,&editor));if(!editor)DO(begin(t));t->background=0xff000000u;t->actor->native.time=0;return true;}
 if(state==2&&t->fsm.previous!=2){DO(O(read_authority,&authority));bool sync=authority&&t->actor->network_sync&&t->actor->host_end;DO(O(write_force_network_sync,sync));t->force_network_sync=sync;}
 return state==2;
}
static bool switch_state(MarvelPrologueTutorial01*t,unsigned state,bool reset){
 if(!subject(t)||!t->initialized||!t->fsm.initialized||t->fsm.state_count!=3||state>=3)return fail(t);
 CutscenePlayer*c=&t->actor->native;if(reset)t->fsm.previous=255;else{t->fsm.next=state;t->fsm.previous=(unsigned)c->state;/* all three original Exit branches literal ret */}
 c->state=(int)state;c->proxy.blocking=t->actor->block&&state!=2;
 DO(enter(t,state));t->fsm.changed=true;t->fsm.next=255;return true;
}
bool marvel_prologue_tutorial01_set_state(MarvelPrologueTutorial01*t,unsigned state){
 if(!owns(t,MPT_RESET)||state!=0)return fail(t);return switch_state(t,state,true);
}
bool marvel_prologue_tutorial01_start(MarvelPrologueTutorial01*t){
 if(!owns(t,MPT_START)||!subject(t)||!t->initialized||t->actor->native.state!=0)return fail(t);
 bool authority;DO(O(read_authority,&authority));bool sync=authority&&t->actor->network_sync;DO(O(write_force_network_sync,sync));t->force_network_sync=sync;
 return switch_state(t,1,false);
}
bool marvel_prologue_tutorial01_tick(MarvelPrologueTutorial01*t,float dt){
 if(!owns(t,MPT_STATE)||!subject(t)||!t->initialized||!isfinite(dt)||dt<0)return fail(t);
 CutscenePlayer*c=&t->actor->native;
 if(c->state==0){bool audio,authority;DO(O(read_audio_initialized,&audio));DO(O(read_authority,&authority));if(!audio)return true;
  if(!authority&&!c->sourceCanStartWithoutAuthority){if(t->actor->client_timer<=0)return true;t->actor->client_timer-=dt;if(t->actor->client_timer>0)return true;}
  c->time=0;return marvel_prologue_tutorial01_start(t);}
 if(c->state==1){/* #18781 IsDone iff no iterator and not StepPlaying; no WAV-duration substitute. */
  if(!c->running&&!t->step_playing)return switch_state(t,2,false);
  /* Tutorial01 sole nonblocking action exhausted synchronously; an active
     iterator here cannot be this original path. Do not synthesize a Tick. */
  return fail(t);}
 return c->state==2||fail(t);
}
bool marvel_prologue_tutorial01_fade_tick(MarvelPrologueTutorial01*t,float dt){return owns(t,MPT_STATE)&&subject(t)&&marvel_ny_cut_fade_tick(&t->fade,dt)||fail(t);}
bool marvel_prologue_tutorial01_render(MarvelPrologueTutorial01*t){
 if(!owns(t,MPT_RENDER)||!subject(t)||!t->initialized||!t->actor->ignore_scene_camera)return fail(t);
 /* #19781 base + actual FSM Render. StageContext is not CutsceneContext;
    #18814 zero casts and sole inherited literal action.Render. Then actual
    renderer FadeFX origin zero (IgnoreSceneCamera from ctor). */
 DO(O(base_render));return O(render_fade,&t->fade,0,0)||fail(t);
}
bool marvel_prologue_tutorial01_uninit(MarvelPrologueTutorial01*t){
 if(!owns(t,MPT_UNINIT)||!subject(t)||!t->initialized||t->action_live||t->message_id)return fail(t);
 DO(O(base_uninit));t->fsm.initialized=false;t->fsm.state_count=0;
 /* #19775 -> #18802 -> #18982 base action refs clear then actual sound query
    and StopSound(true) only if actually playing. */
 t->action.caster=0;t->action_cutscene=NULL;DO(t->action_occurrence!=UINT64_MAX);
 t->phase=MPT_ACTION_UNINIT;t->action_live=true;++t->action_occurrence;bool playing=false;
 const MarvelCookedBytes key=t->action.authored.u.sound;bool ok=marvel_prologue_tutorial01_owns_action(t,&t->action,MPT_ACTION_UNINIT,t->action_occurrence)&&O(owns_audio_action,&t->action,MPT_ACTION_UNINIT)&&O(sound_playing,key,&playing)&&(!playing||O(sound_stop,key,true));
 t->action_live=false;t->phase=0;DO(ok);DO(!t->actor->native.loopingCount);t->lock_owner=NULL;t->lock_scene=NULL;t->initialized=false;t->retired=true;return true;
}
bool marvel_prologue_tutorial01_can_start_without_authority(MarvelPrologueTutorial01*t,Scene*s){
 Scene*actual=NULL;if(!owns(t,MPT_CAMERA_GROUP_SET)||!scene_current(t,&actual)||s!=actual||!t->initialized)return fail(t);t->actor->native.sourceCanStartWithoutAuthority=true;return true;
}
bool marvel_prologue_tutorial01_is_playing(const MarvelPrologueTutorial01*t,bool*out){if(!out||!subject(t)||!t->initialized||!owns(t,MPT_QUERY))return false;*out=t->actor->native.state==1&&(t->actor->native.running||t->step_playing);return true;}
bool marvel_prologue_tutorial01_is_done(const MarvelPrologueTutorial01*t,bool*out){if(!out||!subject(t)||!t->initialized||!owns(t,MPT_QUERY))return false;*out=t->actor->native.state==2;return true;}
#undef O
#undef DO
#endif
