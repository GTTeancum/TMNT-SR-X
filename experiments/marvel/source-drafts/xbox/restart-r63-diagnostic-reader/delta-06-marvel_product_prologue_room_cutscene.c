#include "marvel_product_prologue_room_cutscene.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelPrologueRoomCutscene,native)==0&&offsetof(CutscenePlayer,proxy)==0&&offsetof(WaveProxy,obj)==0,"native source identity");
#define B(key,out) do{const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"CutscenePlayer",key);if(!f||f->kind!=MARVEL_ROLE_BOOL||f->width!=1)return false;s.out=f->value.flag;}while(0)
bool marvel_prologue_room_cutscene_fields(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a,MarvelPrologueCutsceneFields*out){
 if(!c||!a||!out||a->type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER)return false;MarvelPrologueCutsceneFields s={0};
 B("BlockWaveCompletion",block);B("CanSendCutsceneLock",lock);B("FadeOutMusicOnStart",fade_music);B("HideTheBodies",hide_bodies);B("HostSendCutsceneEnd",host_end);B("IsBossIntroCutscene",boss_intro);B("IsPausingPlayerKO",pause_ko);B("RenderedAsOverlay",overlay);B("TakeoverCamera",takeover);
 const MarvelCookedRoleField*f=marvel_stage01_typed_scalar(c,a,"CutscenePlayer","CutscenePath");
 if(!f||f->kind!=MARVEL_ROLE_STRING||f->width!=1||!f->value.text[0].size)return false;s.path=f->value.text[0];*out=s;return true;
}
#undef B
#define O(fn,...) p->ops->fn(p->ops->ctx,p, ##__VA_ARGS__)
static bool fail(MarvelPrologueRoomCutscene*p){if(p){p->failed=true;p->native.authoredDriverFailed=true;}return false;}
#define DO(expr) do{if(!(expr))return fail(p);}while(0)
static bool live(MarvelPrologueRoomCutscene*p,MarvelPrologueCutsceneVisit v){return p&&!p->failed&&p->layer&&p->typed&&p->ops&&O(owns,v)&&(!p->appended||(p->native.scene==p->layer->scene&&p->native.proxy.obj.index>=0&&p->native.proxy.obj.index<p->layer->scene->objectCount&&p->layer->scene->objects[p->native.proxy.obj.index]==&p->native.proxy.obj));}
static bool zero(Vec3 v){return v.x==0&&v.y==0&&v.z==0;}
static void wave(MarvelPrologueRoomCutscene*p){p->native.proxy.blocking=p->block&&p->native.state!=2;}
bool marvel_prologue_room_cutscene_init(MarvelPrologueRoomCutscene*p){
 if(!live(p,PRCP_INIT)||!p->appended||p->initialized)return fail(p);
 DO(O(base_visit,PRCP_INIT,0,NULL,0,NULL)&&p->native.proxy.obj.initialized);DO(O(fsm_init));DO(O(add_state,0,"Idle"));DO(O(add_state,1,"Playing"));DO(O(add_state,2,"Finished"));
 DO(O(cutscene_init));p->native.time=0;p->initialized=true;wave(p);return true;
}
bool marvel_prologue_room_cutscene_reset(MarvelPrologueRoomCutscene*p){
 if(!live(p,PRCP_RESET)||!p->initialized)return fail(p);
 bool editor;DO(O(editor,&editor));if(!editor){Scene*s=NULL;DO(O(active_scene,&s));if(s&&p->native.proxy.obj.startActive){Vec3 v;DO(O(forced_position,&v));if(zero(v)&&p->authored.lock)DO(O(request_spawner_disabled,s));}}
 p->client_timer=0;DO(O(base_visit,PRCP_RESET,0,NULL,0,NULL));DO(O(fade_reset));DO(O(cutscene_lock,p->authored.lock));DO(O(cutscene_reset));p->native.time=0;
 Vec3 v;bool disabled=false;DO(O(forced_position,&v));if(!zero(v)&&p->forced_skip)disabled=true;else DO(O(debug_disable_start,&disabled));
 if(disabled){p->native.proxy.obj.startActive=false;DO(O(set_active,false));}
 if(p->native_properties.startOnReset){bool authority;DO(O(authority,&authority));if((authority||p->native.sourceCanStartWithoutAuthority)&&p->native.proxy.obj.startActive){DO(O(start));++p->reset_count;wave(p);return true;}}
 DO(O(set_state,0)&&p->native.state==0);++p->reset_count;wave(p);return true;
}
static void reset(SceneObject*b,Scene*s){MarvelPrologueRoomCutscene*p=(void*)b;if(p->native.scene!=s||!marvel_prologue_room_cutscene_reset(p))fail(p);}
static void post(SceneObject*b,Scene*s){MarvelPrologueRoomCutscene*p=(void*)b;if(p->native.scene!=s||!live(p,PRCP_POSTRESET)||!O(base_visit,PRCP_POSTRESET,0,NULL,0,NULL))fail(p);}
static void tick(SceneObject*b,Scene*s,float dt){MarvelPrologueRoomCutscene*p=(void*)b;if(p->native.scene!=s||!live(p,PRCP_TICK)||!O(base_visit,PRCP_TICK,dt,NULL,0,NULL)||!O(fsm_tick,dt)||!O(fade_tick,dt)){fail(p);return;}wave(p);}
static void message(SceneObject*b,Scene*s,SceneObject*sender,int id,const void*d){MarvelPrologueRoomCutscene*p=(void*)b;if(p->native.scene!=s||!live(p,PRCP_MESSAGE)||!O(base_visit,PRCP_MESSAGE,0,sender,id,d)||(id==11&&!O(set_active,true)))fail(p);}
static const ObjectVT vt={.reset=reset,.postReset=post,.tick=tick,.message=message};
bool marvel_prologue_room_cutscene_read(MarvelProductPrologueLayer*l,const MarvelStage01TypedActor*a,const void*d,uint64_t m,uint64_t gen,const MarvelPrologueRoomCutsceneOps*ops,MarvelPrologueLayerItem*out){
 if(!l||!a||!d||!m||!gen||!out||!ops||!ops->owns||!ops->read_base||!ops->base_ctor||!ops->construct_fsm||!ops->construct_fade||!ops->construct_error_delegate||!ops->load_cutscene||!ops->set_cutscene_player||!ops->base_visit||!ops->fsm_init||!ops->add_state||!ops->cutscene_init||!ops->cutscene_lock||!ops->cutscene_reset||!ops->fade_reset||!ops->editor||!ops->active_scene||!ops->forced_position||!ops->request_spawner_disabled||!ops->debug_disable_start||!ops->set_active||!ops->authority||!ops->start||!ops->set_state||!ops->fsm_tick||!ops->fade_tick||!ops->render||!ops->uninit||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||l->constructing_row!=a)return false;
 MarvelPrologueCutsceneFields src;if(!marvel_prologue_room_cutscene_fields(l->catalog,a,&src))return false;
 MarvelPrologueRoomCutscene*p=sceneObjectsAlloc(1,sizeof *p);if(!p)return false;
 p->ops=ops;p->layer=l;p->typed=a;p->data=d;p->member=m;p->incarnation=gen;p->host_end=p->block=p->network_sync=p->ignore_scene_camera=true;
 DO(live(p,PRCP_READ));DO(O(construct_fsm,&p->source_fsm)&&p->source_fsm);DO(O(base_ctor));DO(O(construct_fade,0,0xff000000u,&p->source_fade)&&p->source_fade);DO(O(construct_error_delegate));
 p->name=malloc(a->common.name.size+1);DO(p->name);memcpy(p->name,a->common.name.data,a->common.name.size);p->name[a->common.name.size]=0;
 p->native.proxy.obj=(SceneObject){.vt=&vt,.kind=OBJ_CUTSCENE,.name=p->name,.index=-1,.startActive=a->common.starts_active,.active=a->common.starts_active,.pos={a->common.x,a->common.y,a->common.z},.initialPos={a->common.x,a->common.y,a->common.z}};
 DO(O(read_base,&a->common));
 p->native.sourceClassShell=true; /* stock Resolve/Start refuses without source driver */
 p->native.proxy.isWaveObject=true;p->native.state=255;p->native.current=-1;p->native.scene=l->scene;p->native.data=&p->native_properties;
 p->block=src.block;p->authored.lock=src.lock;p->authored.path=src.path;
 DO(O(load_cutscene,src.path,false,true,&p->source_cutscene)&&p->source_cutscene);DO(O(set_cutscene_player,p->source_cutscene));
 p->authored=src;p->host_end=src.host_end;p->native_properties=(LvlCutscenePlayer){.cutscene=-1,.canSendCutsceneLock=src.lock,.renderedAsOverlay=src.overlay,.isPausingPlayerKO=src.pause_ko,.takeoverCamera=src.takeover};
 p->constructed=true;wave(p);*out=(MarvelPrologueLayerItem){.data=d,.body=&p->native.proxy.obj,.typed=a,.member=m,.incarnation=gen,.saveable=true};return true;
}
bool marvel_prologue_room_cutscene_install_driver(MarvelPrologueRoomCutscene*p,const CutscenePlayerDriver*d,void*owner){
 if(!live(p,PRCP_READ)||!p->constructed||p->appended||p->initialized||p->native.proxy.obj.vt!=&vt||!p->native.sourceClassShell||
    !p->source_cutscene||p->native.authoredDriver||p->native.authoredOwner||p->native.authoredLifecycleStarted||
    !d||!owner||!d->resolve||!d->reset||!d->tick||!d->start||!d->isPlaying||!d->isDone||!d->retire)return fail(p);
 p->native.authoredDriver=d;p->native.authoredOwner=owner;return true;
}
bool marvel_prologue_room_cutscene_append(MarvelPrologueRoomCutscene*p){
 if(!live(p,PRCP_APPEND)||!p->constructed||p->appended)return fail(p);Scene*s=p->layer->scene;int n=s->objectCount,k=s->levelCount;
 if(n>=SCENE_MAX_OBJECTS||k>=SCENE_MAX_OBJECTS||s->started)return fail(p);sceneAdd(s,&p->native.proxy.obj);DO(s->objectCount==n+1&&s->levelCount==k+1&&s->objects[n]==&p->native.proxy.obj&&s->level[k]==&p->native.proxy.obj);p->appended=true;return live(p,PRCP_APPEND);
}
bool marvel_prologue_room_cutscene_render(MarvelPrologueRoomCutscene*p){return live(p,PRCP_RENDER)&&p->initialized&&O(render)||fail(p);}
bool marvel_prologue_room_cutscene_uninit(MarvelPrologueRoomCutscene*p){if(!live(p,PRCP_UNINIT)||!p->initialized)return fail(p);DO(O(uninit));p->initialized=false;return true;}
#endif
