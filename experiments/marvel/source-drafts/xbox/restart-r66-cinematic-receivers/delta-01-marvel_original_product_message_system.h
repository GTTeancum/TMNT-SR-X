#ifndef MARVEL_ORIGINAL_PRODUCT_MESSAGE_SYSTEM_H
#define MARVEL_ORIGINAL_PRODUCT_MESSAGE_SYSTEM_H
#include "marvel_original_product_audio_app.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_achievement_owner.h"
typedef struct MarvelProductInitialSaveOwner MarvelProductInitialSaveOwner;
typedef enum {MARVEL_SOURCE_MSG_INITIAL_SAVE,MARVEL_SOURCE_MSG_PLAYER_SAVE,MARVEL_SOURCE_MSG_BOOT_DONE,MARVEL_SOURCE_MSG_LANGUAGE,MARVEL_SOURCE_MSG_AUDIO,MARVEL_SOURCE_MSG_PLAYER_ADDED,MARVEL_SOURCE_MSG_PLAYER_REMOVED,MARVEL_SOURCE_MSG_TITLE_PLAYER_ADDED,MARVEL_SOURCE_MSG_HERO_ENERGY39
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 ,MARVEL_SOURCE_MSG_ROOM_CINEMATIC
#endif
} MarvelOriginalGlobalMessageOrigin;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueTutorial01 MarvelPrologueTutorial01;
typedef struct SceneObject SceneObject;
#endif
typedef struct {
 unsigned id;
 MarvelOriginalGlobalMessageOrigin origin;
 const void *actual_origin;uint64_t origin_identity;
 /* Original initial Save9 and Context14 sender/data null, network false.
  * Audio25/29 are typed original source payloads; actual sender null. */
 const MarvelOriginalAudioSourceMessage *audio;
 /* Original source PlayerMessageExtraInfo.PlayerInfo for synchronous ID3. */
 const MarvelSourcePlayer *player_info;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 const SceneObject *room_cinematic_sender;
 bool room_cinematic_has_int;int32_t room_cinematic_int;
#endif
} MarvelOriginalGlobalMessage;
typedef struct MarvelOriginalProductMessageSystem MarvelOriginalProductMessageSystem;
typedef struct {
 void*ctx;
 bool (*owns_application)(void*,const MarvelProductGlobalServices*,uint64_t);
 /* Original per-source current ParisObject.LinkMessage/Unlink. Never
  * authorize source children merely because an arbitrary ID exists. */
 bool (*owns_link_occurrence)(void*,const MarvelOriginalGlobalAudioLink*,bool);
 bool (*read_listener_state)(void*,const MarvelOriginalGlobalAudioLink*,bool*,bool*);
 bool (*should_process_listener)(void*,const MarvelOriginalGlobalAudioLink*,const MarvelOriginalGlobalMessage*,bool*);
 bool (*process_listener)(void*,const MarvelOriginalGlobalAudioLink*,const MarvelOriginalGlobalMessage*);
 /* ContextManager static getter existing-or-null, GameInfoBase static
  * getter existing-or-null, actual AchievementManager lazy getter always.
  * Read/execute exact source current virtual tails, in original order.
  * Early Save9 has actual constructed GameContextManager but no current
  * Context/MultiDash; no fake loaded context. */
 bool (*context_tail)(void*,const MarvelOriginalGlobalMessage*,bool*actual_present);
 bool (*gameinfo_tail)(void*,const MarvelOriginalGlobalMessage*,bool*actual_present);
 /* Independent actual source automatic initial controller AddPlayer
  * in-flight occurrence, real list append and original payload. */
 bool (*owns_actual_player_added3)(void*,const MarvelSourcePlayer*);
 /* Actual source MainMenu.StateTitleScreen real fresh input. Original
  * RemoveAllPlayers -> RemovePlayer message5 before actual list removal;
  * subsequent actual AddPlayer message3 after real list append. */
 bool (*owns_actual_title_player_removed5)(void*,const MarvelSourcePlayer*);
 bool (*owns_actual_title_player_added3)(void*,const MarvelSourcePlayer*);
 /* Actual #110 energy setter crossing a source integer bar within
    real HeroInfo.StartLevel. Existing focused HUD listeners and global
    Context/GameInfo tails must still be visited by the actual dispatcher. */
 bool (*owns_actual_hero_energy39)(void*,const MarvelSourcePlayer*);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 bool (*owns_actual_room_cinematic)(void*,const MarvelPrologueTutorial01*,unsigned,uint64_t);
#endif

} MarvelOriginalProductMessageSystemOps;
enum {MARVEL_PRODUCT_MESSAGE_ID_CAP=256,MARVEL_PRODUCT_MESSAGE_LINK_CAP=512};
struct MarvelOriginalProductMessageSystem {
 MarvelProductGlobalServices *globals;
 MarvelOriginalProductAudioApp *audio;
 const MarvelStage01NativeBootRuntime *boot;
 const MarvelOriginalProductMessageSystemOps *ops;
 SDL_mutex *native_transport_lock; /* native synchronization; not an authored source field */
 MarvelOriginalGlobalAudioLink links[MARVEL_PRODUCT_MESSAGE_LINK_CAP];
 size_t list_count,link_count,delayed_count;
 uint64_t generation,identity,achievement_identity;
 SDL_mutex *achievement_ctor_lock;
 MarvelProductAchievementOwner *achievement_owner;
 bool achievement_ctor_can_unlock;
 uint64_t sends,saves9,player_saves9,done14,source_audio25,source_audio29,language0,last_language_selection,saving_hud_language_visits,context_tail_visits,gameinfo_tail_visits,achievement_tail_visits;
 uint64_t link_visits,unlink_visits,deliveries,player_added3,last_added_visit,player_removed5,last_removed_visit,title_player_added3;
 uint64_t last_added_player,last_added_controller,last_added_save;
 const MarvelOriginalGlobalMessage *title_notice_inflight;
 const MarvelOriginalGlobalMessage *energy39_inflight;
 uint64_t energy39_visits;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 const MarvelOriginalGlobalMessage *room_cinematic_inflight;
 const MarvelOriginalGlobalAudioLink *room_cinematic_receiver;
 uint64_t room_cinematic_visits;
#endif
 bool last_added_initial;
 const MarvelBootOverlayTree *saving_hud;
 const MarvelSourcePlayerManager *players;uint64_t players_identity;
 unsigned send_depth;
 bool prepared,constructed,failed;
};
/* Configure storage before actual Paris constructor; source MessageSystem
 * singleton is allocated lazily by an authentic Send or Link, not prepare. */
bool marvel_original_product_messages_prepare(MarvelOriginalProductMessageSystem*,MarvelProductGlobalServices*,const MarvelOriginalProductMessageSystemOps*);
bool marvel_original_product_messages_bind_audio(MarvelOriginalProductMessageSystem*,MarvelOriginalProductAudioApp*,const MarvelStage01NativeBootRuntime*);
/* Actual early AchievementManagerBase.GetSingleton source ctor, called
 * only by real source MessageSystem.Send. Adopt same logical owner and
 * real lock for later source AchievementManager.Init. */
bool marvel_original_product_messages_achievement_ctor(const MarvelOriginalProductMessageSystem*,uint64_t*,SDL_mutex**);
bool marvel_original_product_messages_owns_achievement_ctor(void*,uint64_t,SDL_mutex*);
bool marvel_original_product_messages_bind_achievement(MarvelOriginalProductMessageSystem*,MarvelProductAchievementOwner*);
bool marvel_original_product_messages_link(MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalAudioLink*);
bool marvel_original_product_messages_unlink(MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalAudioLink*);
/* Actual ParisObject.UnlinkAllMessages #9718 -> MessageSystem.UnlinkAll
 * #13797, ascending all current source channel lists. Exact live native
 * source object/allocation proof independent of any existing link. */
bool marvel_original_product_messages_unlink_all(MarvelOriginalProductMessageSystem*,const void*,uint64_t,bool,
 void*,bool(*owns_original_subject)(void*,const void*,uint64_t));

bool marvel_original_product_messages_owns_link(const MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalAudioLink*,size_t count);
/* Original direct GameHUD/PlayerManager source LinkMessage callbacks,
 * after real ParisObject base Init writes and before their source tails. */
bool marvel_original_product_messages_saving_hud0(void*,const MarvelProductBootOverlays*,const MarvelBootOverlayTree*);
bool marvel_original_product_messages_owns_saving_hud0(void*,const MarvelProductBootOverlays*,const MarvelBootOverlayTree*);
bool marvel_original_product_messages_player_2_1(void*,const MarvelProductPlayerSaveRegistry*,const MarvelSourcePlayerManager*,uint64_t);
bool marvel_original_product_messages_owns_player_2_1(void*,const MarvelProductPlayerSaveRegistry*,const MarvelSourcePlayerManager*,uint64_t);
/* Exact source wrappers; caller forwards its actual source ctx. */
bool marvel_original_product_messages_initial_save_done9(void*,const MarvelProductInitialSaveOwner*,uint64_t);
bool marvel_original_product_messages_player_save_done9(void*,const MarvelProductPlayerSaveRegistry*,const MarvelSourceSaveGame*);
bool marvel_original_product_messages_boot_done14(void*);
bool marvel_original_product_messages_language_changed0(void*);
bool marvel_original_product_messages_audio(void*,const MarvelOriginalAudioSourceMessage*);
bool marvel_original_product_messages_player_added3(void*,const MarvelSourcePlayer*);
bool marvel_original_product_messages_player_removed5(void*,const MarvelSourcePlayer*);
/* Native one-local source title notice history; pure invariant helper,
 * not authorization to send or synthesize an actual source message. */
bool marvel_original_title_notice_history_valid(uint64_t added,uint64_t removed,uint64_t title_added,
 uint64_t last_added,uint64_t last_removed,bool last_initial);
bool marvel_original_product_messages_can_remove_title_player(MarvelOriginalProductMessageSystem*,const MarvelSourcePlayer*);
bool marvel_original_product_messages_owns_title_player_notice(const MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalMessage*);
bool marvel_original_product_messages_hero_energy39(void*,const MarvelSourcePlayer*);
bool marvel_original_product_messages_owns_hero_energy39(const MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalMessage*);
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_original_product_messages_room_cinematic(MarvelOriginalProductMessageSystem*,const MarvelPrologueTutorial01*,unsigned,SceneObject*,bool,int32_t);
bool marvel_original_product_messages_owns_room_cinematic(const MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalMessage*);
/* Current actual reverse-list listener after original focus/disposed and
   ShouldProcessMessage; this stack borrow is valid only in its callback. */
bool marvel_original_product_messages_owns_room_delivery(const MarvelOriginalProductMessageSystem*,const MarvelOriginalGlobalMessage*,const MarvelOriginalGlobalAudioLink*);
#endif
#endif
