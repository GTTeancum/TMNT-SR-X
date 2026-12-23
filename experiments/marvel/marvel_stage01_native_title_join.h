#ifndef MARVEL_STAGE01_NATIVE_TITLE_JOIN_H
#define MARVEL_STAGE01_NATIVE_TITLE_JOIN_H
#include "marvel_stage01_source_frontend_flow.h"
#include "marvel_stage01_source_frontend_visual.h"
#include "marvel_stage01_source_save_owner.h"
#include "marvel_stage01_source_controller_owner.h"
#include "cooked_boot_settings.h"
/* Original #12068(false,false): face buttons, Start, Back only.
 * Platform exposes four real Xbox controller ports; original PC scan's
 * unrepresented ports4/5 are not invented. No dpad/trigger/axis/hold. */
bool marvel_source_title_press_from_scan(const TmnxOriginalPadSample [4],uint64_t visit,MarvelFrontendTitlePress *);
typedef struct MarvelNativeTitleJoinOps {
    void *ctx;
    const MarvelSourceControllerOwnerOps *controller;
    /* Real active original MainMenu (not title visual-only projection),
     * exact source context current visit and source DisableInput operand. */
    bool (*owns_title_visit)(void *,uint64_t context,uint64_t visit,bool *disabled);
    /* Original RemoveAllPlayers, source available local ID from actual
     * PlayerManager/NetworkManager. First source local account only. */
    bool (*remove_all_players)(void *,MarvelSourcePlayerManager *);
    bool (*read_available_local_id)(void *,unsigned *);
    /* Exact GamePlayerController source type/Reset and retained typed
     * Player input actions, same native controller ID for later gameplay. */
    bool (*register_player_controller)(void *,MarvelSourceControllerOwner *,int32_t input_type,uint64_t input_uid);
    bool (*owns_registered_controller)(void *,const MarvelSourceControllerOwner *);
    /* Source PlayerInfo.SetReady(current stripped Context name) before
     * MarkSaveUsed. Actual context readiness, not assumed local true. */
    bool (*set_player_context_ready)(void *,MarvelSourcePlayer *,uint64_t context);
    bool (*set_context_controller)(void *,uint64_t context,const MarvelSourcePlayer *,MarvelSourceControllerOwner *);
    bool (*context_ready)(void *,uint64_t context,bool *);
    /* Actual registered Popup owner. Do not create a synthetic source
     * popup from an unrelated loaded tree. All #1875 arguments retained. */
    bool (*show_eula_popup)(void *,uint64_t context,uint64_t controller,const char*,const char*,const char*,const char*,uint64_t *);
    bool (*popup_read_cursor)(void *,uint64_t popup,unsigned *);
    bool (*popup_move)(void *,uint64_t popup,float x,float y);
} MarvelNativeTitleJoinOps;
typedef struct MarvelNativeTitleJoin {
    const MarvelNativeTitleJoinOps *ops;
    MarvelSourcePlayerManager *players;
    MarvelSourceSaveOwner *save;
    const MarvelSourceMenuCatalog *menu;
    const MarvelCookedBootEngineSettings *engine;
    MarvelSourceFrontendTitle *title;
    MarvelSourceControllerOwner controller;
    uint64_t *serial,context,last_scan,scan_epoch,visit,participant,popup;
    MarvelFrontendTitlePress press;
    bool ready,prepared,joined,failed;
} MarvelNativeTitleJoin;
bool marvel_native_title_join_init(MarvelNativeTitleJoin *,const MarvelNativeTitleJoinOps *,uint64_t *serial,
    uint64_t context,MarvelSourcePlayerManager *,MarvelSourceSaveOwner *,const MarvelSourceMenuCatalog *,
    const MarvelCookedBootEngineSettings *,MarvelSourceFrontendTitle *);
/* Functions below match actual source frontend flow ops (product can route
 * its own compound ctx to this concrete source owner). */
bool marvel_native_title_read_press(void *,uint64_t context,uint64_t visit,MarvelFrontendTitlePress *);
bool marvel_native_title_prepare_join(void *,const MarvelFrontendTitlePress *,unsigned *player_id,uint64_t *controller,uint64_t *save);
bool marvel_native_title_add_player(void *,uint64_t visit,unsigned player_id,uint64_t controller,uint64_t save,MarvelSourcePlayer **);
bool marvel_native_title_set_controller(void *,uint64_t context,const MarvelSourcePlayer *);
bool marvel_native_title_controller_ready(void *,uint64_t controller,uint64_t save,bool *loaded,bool *accepted);
bool marvel_native_title_show_eula(void *,uint64_t context,uint64_t controller,const char*,const char*,const char*,const char*,uint64_t *);
bool marvel_native_title_popup_cursor(void *,uint64_t popup,unsigned *);
bool marvel_native_title_popup_move(void *,uint64_t popup,float x,float y);
bool marvel_native_title_menu_direction(void *,uint64_t controller,uint64_t visit,float *x,float *y);
/* Beginning actual source controller visit at native Menu/Popup tick
 * after real hardware scan. Source action-domain Tick ordering is owned
 * by actual InputManager/Controller; no duplicate blanket Tick here. */
bool marvel_native_title_controller_begin(MarvelNativeTitleJoin *,uint64_t context,uint64_t visit);
void marvel_native_title_controller_end(MarvelNativeTitleJoin *);
#endif
