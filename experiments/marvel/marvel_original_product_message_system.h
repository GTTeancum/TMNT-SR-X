#ifndef MARVEL_ORIGINAL_PRODUCT_MESSAGE_SYSTEM_H
#define MARVEL_ORIGINAL_PRODUCT_MESSAGE_SYSTEM_H
#include "marvel_original_product_audio_app.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_product_player_save_registry.h"
#include "marvel_product_achievement_owner.h"
typedef struct MarvelProductInitialSaveOwner MarvelProductInitialSaveOwner;
typedef enum {MARVEL_SOURCE_MSG_INITIAL_SAVE,MARVEL_SOURCE_MSG_PLAYER_SAVE,MARVEL_SOURCE_MSG_BOOT_DONE,MARVEL_SOURCE_MSG_LANGUAGE,MARVEL_SOURCE_MSG_AUDIO} MarvelOriginalGlobalMessageOrigin;
typedef struct {
 unsigned id;
 MarvelOriginalGlobalMessageOrigin origin;
 const void *actual_origin;uint64_t origin_identity;
 /* Original initial Save9 and Context14 sender/data null, network false.
  * Audio25/29 are typed original source payloads; actual sender null. */
 const MarvelOriginalAudioSourceMessage *audio;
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
 uint64_t link_visits,unlink_visits,deliveries;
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
#endif
