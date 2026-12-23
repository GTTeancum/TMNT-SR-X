/* Explicit host fixture of source message transport order only.
 * Not genuine native Stage01 runtime, source context, selected hero or HUD. */
#include "marvel_stage01_cinematic_message_bus.h"
#include <stdio.h>
#include <string.h>
static Scene scene;
static StageCamera physical;
static CameraObject camera;
static CutscenePlayer controller;
static MarvelStage01RoomOwner room;
static MarvelStage01RoomPlan plan;
static MarvelStage01ActorJoin join;
static MarvelStage01ActorReceipt receipt;
static MarvelStage01NativeBodyOwner bodies;
static MarvelStage01CinematicBus bus;
static LvlCutscenePlayer cp_data={.takeoverCamera=1};
static int events[16],n;
static bool playing(void *ctx,const CutscenePlayer *cp){(void)ctx;return cp==&controller;}
static const CutscenePlayerDriver driver={.isPlaying=playing};
bool cutscenePlayerIsPlaying(const CutscenePlayer *cp){return cp->authoredDriver&&cp->authoredDriver->isPlaying(NULL,cp);}
bool marvel_scene_identity_resolve(const MarvelSceneIdentityOwner *o,MarvelSceneIdentity id,SceneObject **out)
{
    if(o!=&room.identities||!out)return false;
    if(id==11)*out=&camera.obj;else if(id==12)*out=&controller.proxy.obj;else return false;
    return true;
}
bool marvel_stage01_native_materialized_body(MarvelStage01NativeBodyOwner *o,const Player *p,MarvelStage01DetachedBody **out)
{(void)o;(void)p;(void)out;return false;} /* no actual or fixture player registered */
static bool active(void *ctx,MarvelStage01Id *out){(void)ctx;*out=1;return true;}
static bool focus(void *ctx,const MarvelStage01CinematicLink *l,bool *out){(void)ctx;(void)l;*out=true;return true;}
static bool should(void *ctx,const MarvelStage01CinematicLink*l,const MarvelStage01CinematicMessageValue*m,bool*out)
{(void)ctx;(void)l;(void)m;*out=true;return true;}
static bool pflag(void *ctx,MarvelStage01DetachedBody *b,bool *out){(void)ctx;(void)b;(void)out;return false;}
static bool pset(void *ctx,MarvelStage01DetachedBody *b,bool v){(void)ctx;(void)b;(void)v;return false;}
static bool owns_hud(void *ctx,MarvelStage01Id id,void *p){(void)ctx;return id==13&&p==&n;}
static bool hud(void *ctx,MarvelStage01Id id,void*p,const MarvelStage01CinematicMessageValue*m)
{(void)ctx;if(!owns_hud(NULL,id,p))return false;
 /* Camera registered before HUD, so HEAD of reached reverse dispatch
  * observes the pre-message camera state. */
 if(m->kind==MARVEL_SOURCE_CINEMATIC_UNLOCK?camera.cutscene==NULL:camera.cutscene!=NULL)return false;
 events[n++]=1;return true;}
static bool context(void *ctx,const MarvelStage01CinematicMessageValue*m)
{(void)ctx;if(m->kind==MARVEL_SOURCE_CINEMATIC_UNLOCK?camera.cutscene!=NULL:camera.cutscene!=&controller.proxy.obj)return false;events[n++]=2;return true;}
static bool info(void *ctx,const MarvelStage01CinematicMessageValue*m){(void)ctx;(void)m;events[n++]=3;return true;}
static bool achievement(void *ctx,const MarvelStage01CinematicMessageValue*m){(void)ctx;(void)m;events[n++]=4;return true;}
static bool network(void *ctx,bool *out){(void)ctx;*out=false;return true;}
int main(void)
{
    static MarvelStage01RoomOps roomops={.read_active_scene=active};
    static MarvelStage01CinematicLink links[6];
    static MarvelStage01CinematicBusOps ops={.read_receiver_focus=focus,.should_process=should,
        .player_authority=pflag,.player_dead=pflag,.player_visible=pflag,.set_player_visible=pset,
        .owns_hud=owns_hud,.visit_hud=hud,.visit_context=context,.visit_game_info=info,
        .visit_achievement=achievement,.read_network_connected=network};
    scene.camera=&physical;
    camera.obj.kind=OBJ_CAMERA;
    controller.proxy.obj.kind=OBJ_CUTSCENE;controller.data=&cp_data;controller.authoredDriver=&driver;
    join.native_kind=OBJ_CUTSCENE;receipt.actor_id=12;plan.joins=&join;plan.join_count=1;
    room.plan=&plan;room.ops=&roomops;room.scene=&scene;room.scene_id=1;room.camera=&camera;room.camera_id=11;
    room.storage.receipts=&receipt;room.storage.receipt_capacity=1;
    bus=(MarvelStage01CinematicBus){.room=&room,.bodies=&bodies,.ops=&ops,.links=links,.capacity=6};
    if(!marvel_stage01_cinematic_bus_arm(&bus)||!marvel_stage01_cinematic_link_camera(&bus,&camera)||
        !marvel_stage01_cinematic_link_hud(&bus,13,&n)||!marvel_stage01_cinematic_bus_ready(&bus))return 1;
    if(!marvel_stage01_cinematic_bus_send_lock(&bus,&scene,&controller.proxy.obj,false,false)||
        !scene.cameraInCutscene||!physical.takenOver||
        !marvel_stage01_cinematic_bus_send_unlock(&bus,&scene)||scene.cameraInCutscene||physical.takenOver||
        !marvel_stage01_cinematic_bus_send_lock(&bus,&scene,&controller.proxy.obj,true,true)||
        !scene.cameraInCutscene||!physical.takenOver)return 2;
    for(int i=0;i<n;++i)if(events[i]!=i%4+1)return 3;
    if(n!=12||!marvel_stage01_cinematic_unlink_receiver(&bus,&n)||marvel_stage01_cinematic_bus_ready(&bus))return 4;
    puts("isolated host receiver order: HUD -> actual native camera semantic mutation -> context/game/achievement; boss/normal/unlock; missing HUD refused");
    return 0;
}
