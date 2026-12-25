#ifndef MARVEL_PRODUCT_INITIAL_SAVE_OWNER_H
#define MARVEL_PRODUCT_INITIAL_SAVE_OWNER_H
#include "marvel_stage01_product_global_services.h"
#include <SDL_thread.h>
/* Original Paris ctor SaveSystem.Init, UGC and Settings AddSave, and
 * BlockUntilPendingLoadComplete. Product readonly fresh source route only:
 * existing native save, unavailable storage, or Steam cloud stops. */
typedef enum MarvelInitialSaveKind {MARVEL_INITIAL_SAVE_UGC,MARVEL_INITIAL_SAVE_SETTINGS} MarvelInitialSaveKind;
typedef struct MarvelProductInitialSaveRow {
 uint64_t identity;
 unsigned version;
 int32_t player_index;
 bool local,used,loaded,request_load,network_save,cloud_save,done_loading;
 const char *filename;
} MarvelProductInitialSaveRow;
typedef struct MarvelProductInitialSaveOwner MarvelProductInitialSaveOwner;
typedef struct MarvelProductInitialSaveOps {
 void *ctx;
 bool (*owns_actual_ctor)(void*,const MarvelProductInitialSaveOwner*,MarvelProductCtorStep);
 bool (*owns_actual_native_storage)(void*,uint64_t,uint64_t);
 bool (*read_actual_steam_initialized)(void*,bool*);
 bool (*read_actual_threaded_save_system)(void*,bool*);
 bool (*enter_actual_save_thread_type4)(void*,const MarvelProductInitialSaveOwner*,SDL_threadID);
 bool (*owns_actual_save_thread_type4)(void*,const MarvelProductInitialSaveOwner*,SDL_threadID);
 bool (*send_initial_done_loading9)(void*,const MarvelProductInitialSaveOwner*,uint64_t);
 /* Actual lazy source UGCManager ctor + ImportUGCSave on its real empty
  * AllUGCBlobs list. Not external content fetch. */
 bool (*import_empty_original_ugc)(void*,const MarvelProductInitialSaveOwner*,uint64_t,uint64_t*);
 bool (*owns_ugc_import)(void*,uint64_t,uint64_t);
 /* Actual Settings.DoneLoading tail (including source Force mode handling).
  * A fresh empty language does not choose language before original Loc.Init.
  * Original caller must execute real local network login invocation, EPC
  * unavailable status is retained, no remote credentials or invented result. */
 bool (*read_actual_startup_display)(void*,bool*,int*,float*,bool*);
 bool (*apply_actual_initial_display_filter)(void*,const MarvelProductInitialSaveOwner*,unsigned);
 bool (*set_actual_initial_language)(void*,const MarvelProductInitialSaveOwner*,const char*);
 bool (*login_actual_initial_network)(void*,const MarvelProductInitialSaveOwner*,bool);
 bool (*owns_initial_settings_tail)(void*,const MarvelProductInitialSaveOwner*);
} MarvelProductInitialSaveOps;
struct MarvelProductInitialSaveOwner {
 const MarvelProductInitialSaveOps *ops;
 MarvelProductGlobalServices *globals;
 SDL_mutex *lock;
 SDL_Thread *load_thread;
 SDL_threadID main_thread,load_thread_id;
 MarvelProductInitialSaveRow rows[2];
 const MarvelSourceSaveGame *player_rows[4];
 uint64_t player_receipts[4],identity,ugc_import,load_receipt;
 const char *company_name,*game_name;
 unsigned count,player_count,completed,block_checks;
 int current;
 int settings_display_mode;
 float settings_renderer_scale;
 bool prepared,failed,initialized,loading,joined,loaded,settings_tail,force_mode,settings_vsync;
};
bool marvel_product_initial_save_prepare(MarvelProductInitialSaveOwner*,const MarvelProductInitialSaveOps*,MarvelProductGlobalServices*);
bool marvel_product_initial_save_supports(MarvelProductCtorStep);
bool marvel_product_initial_save_visit(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
bool marvel_product_initial_save_owns(void*,MarvelProductCtorStep,uint64_t);
bool marvel_product_initial_save_read_settings(void*,uint64_t*);
bool marvel_product_initial_save_owns_fresh_settings(void*,uint64_t,uint64_t);
bool marvel_product_initial_save_owns_done9(const MarvelProductInitialSaveOwner*,uint64_t);
/* Actual same SaveSystem.AddSave list, four later original PlayerManager
 * SaveGame objects. Never allocate a diagnostic duplicate. */
bool marvel_product_initial_save_register_player(void*,unsigned,MarvelSourceSaveGame*,uint64_t*);
bool marvel_product_initial_save_owns_player(void*,unsigned,const MarvelSourceSaveGame*,uint64_t);
#endif
