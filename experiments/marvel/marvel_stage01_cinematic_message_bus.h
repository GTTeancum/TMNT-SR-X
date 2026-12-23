#ifndef MARVEL_STAGE01_CINEMATIC_MESSAGE_BUS_H
#define MARVEL_STAGE01_CINEMATIC_MESSAGE_BUS_H
#include "marvel_stage01_room_owner.h"
#include "marvel_stage01_native_body_materializer.h"

typedef enum MarvelStage01CinematicMessage {
    MARVEL_SOURCE_CINEMATIC_LOCK, MARVEL_SOURCE_CINEMATIC_UNLOCK, MARVEL_SOURCE_CINEMATIC_BOSS_LOCK
} MarvelStage01CinematicMessage;
typedef enum MarvelStage01CinematicReceiverKind {
    MARVEL_CINEMATIC_RECEIVER_CAMERA, MARVEL_CINEMATIC_RECEIVER_PLAYER, MARVEL_CINEMATIC_RECEIVER_HUD
} MarvelStage01CinematicReceiverKind;
typedef struct MarvelStage01CinematicMessageValue {
    MarvelStage01CinematicMessage kind;
    SceneObject *sender; /* actual ICutsceneController on lock; null for unlock */
    bool has_int;
    int32_t int_value;
} MarvelStage01CinematicMessageValue;
typedef struct MarvelStage01CinematicLink {
    MarvelStage01CinematicReceiverKind kind;
    MarvelStage01CinematicMessage message;
    MarvelStage01Id receiver; /* source camera ID / real HUD identity / actual allocation generation */
    void *object; /* real CameraObject, retained native Player, or actual MainHUD */
} MarvelStage01CinematicLink;
typedef struct MarvelStage01CinematicBusOps {
    void *ctx;
    /* Original retained ParisObject.HasFocus and ShouldProcessMessage:
     * read on the actual source receiver at the reached visit. */
    bool (*read_receiver_focus)(void *,const MarvelStage01CinematicLink *,bool *);
    bool (*should_process)(void *,const MarvelStage01CinematicLink *,const MarvelStage01CinematicMessageValue *,bool *);
    /* Actual source local authority, DamageTaker.IsDead, Visible virtual
     * getter/setter. High's true native body is independently resolved. */
    bool (*player_authority)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*player_dead)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*player_visible)(void *,MarvelStage01DetachedBody *,bool *);
    bool (*set_player_visible)(void *,MarvelStage01DetachedBody *,bool);
    /* Original MainHUD receiver (base GameHUD, actual selection container
     * and DialogBubble, then source MainHUD flags/FSM branch). */
    bool (*owns_hud)(void *,MarvelStage01Id,void *);
    bool (*visit_hud)(void *,MarvelStage01Id,void *,const MarvelStage01CinematicMessageValue *);
    /* Original MessageSystem.SendMessage #13792 tail: actual ContextManager,
     * GameInfo, AchievementManager in order, even if no linked receiver.
     * These providers run the reached source branches on real owners. */
    bool (*visit_context)(void *,const MarvelStage01CinematicMessageValue *);
    bool (*visit_game_info)(void *,const MarvelStage01CinematicMessageValue *);
    bool (*visit_achievement)(void *,const MarvelStage01CinematicMessageValue *);
    bool (*read_network_connected)(void *,bool *);
} MarvelStage01CinematicBusOps;
typedef struct MarvelStage01CinematicBus {
    MarvelStage01RoomOwner *room;
    MarvelStage01NativeBodyOwner *bodies;
    const MarvelStage01CinematicBusOps *ops;
    MarvelStage01CinematicLink *links;
    size_t capacity,count;
    bool bound,failed;
} MarvelStage01CinematicBus;
/* Native registered actual source receiver; call at reached original AddMessageLinks,
 * in original order. Source MessageSystem.Link appends each invocation. No
 * scene-wide broadcast of stock integer aliases. Retain until original unlink. */
bool marvel_stage01_cinematic_bus_arm(MarvelStage01CinematicBus *);
bool marvel_stage01_cinematic_link_camera(MarvelStage01CinematicBus *,CameraObject *);
bool marvel_stage01_cinematic_link_player(MarvelStage01CinematicBus *,Player *);
/* Exact one original MessageSystem.Link visit for source IDs15/16/30. */
bool marvel_stage01_cinematic_link_player_message(MarvelStage01CinematicBus *,Player *,int32_t source_message);
bool marvel_stage01_cinematic_link_hud(MarvelStage01CinematicBus *,MarvelStage01Id,void *);
bool marvel_stage01_cinematic_unlink_receiver(MarvelStage01CinematicBus *,const void *);
bool marvel_stage01_cinematic_bus_ready(const MarvelStage01CinematicBus *);
bool marvel_stage01_product_detect_player_lock(MarvelStage01CinematicBus *,MarvelStage01DetachedBody *);
bool marvel_stage01_cinematic_bus_send_lock(void *,Scene *,SceneObject *,bool boss,bool hide_bodies);
bool marvel_stage01_cinematic_bus_send_unlock(void *,Scene *);
#endif
