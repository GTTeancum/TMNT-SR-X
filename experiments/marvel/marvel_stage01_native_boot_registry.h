#ifndef MARVEL_STAGE01_NATIVE_BOOT_REGISTRY_H
#define MARVEL_STAGE01_NATIVE_BOOT_REGISTRY_H
#include "marvel_stage01_native_boot_session.h"
#include "marvel_stage01_source_boot_context_manager.h"
/* Actual native ContextInfo registry for original pre-title source path.
 * Each registered context is joined to the real in-place source Logo/Video
 * object or actual full MainMenu owner (never readonly scoped art). */
typedef struct MarvelStage01NativeBootRegistryOps {
    void *ctx;
    bool (*owns_actual_global)(void*,const MarvelSourceBootFrontendFields*,MarvelCookedBytes,uint64_t);
    bool (*owns_actual_loader_worker)(void*,uint64_t,const MarvelBootContextRequest*);
    bool (*source_network_set_channel)(void*,unsigned source_channel);
    bool (*source_context_content_retired)(void*,MarvelSourceBootKind,uint64_t,const void*);
    /* MainMenu virtual Init/Reset/Load/RegainFocus + actual native
     * source tree, mutable PlayerManager and genuine source title state. */
    bool (*enter_actual_main)(void*,uint64_t,uint64_t,MarvelCookedBytes,const void*);
    bool (*owns_actual_main_ready)(void*,uint64_t,const void*);
    bool (*main_context_fade_in)(void*,uint64_t,const void*);
    /* Actual source Context.Render on actual current native frame. */
    bool (*draw_context_clear)(void*,uint64_t,const uint8_t[4]);
} MarvelStage01NativeBootRegistryOps;
typedef struct MarvelStage01NativeBootContextInfo {
    MarvelCookedBytes type;
    const void *actual_source_object;
    MarvelSourceBootKind kind;
    uint64_t id,ticket,worker;
    unsigned base_init,base_reset,base_uninit,base_tick,source_load,regain_focus,context_fade_in;
    bool registered,loaded,retired;
} MarvelStage01NativeBootContextInfo;
typedef struct MarvelStage01NativeBootRegistry {
    const MarvelStage01NativeBootRegistryOps *ops;
    MarvelBootContextManager *manager;
    MarvelStage01NativeBootSession *session;
    const MarvelSourceBootFrontendFields *fields;
    MarvelCookedBytes engine;
    uint64_t generation,*serial;
    MarvelStage01NativeBootContextInfo records[3];
    MarvelStage01NativeBootContextInfo *current;
    unsigned count;
    bool prepared,failed;
} MarvelStage01NativeBootRegistry;
bool marvel_stage01_native_boot_registry_prepare(MarvelStage01NativeBootRegistry *,
    const MarvelStage01NativeBootRegistryOps *,MarvelBootContextManager *,
    MarvelStage01NativeBootSession *,const MarvelSourceBootFrontendFields *,MarvelCookedBytes engine,
    uint64_t generation,uint64_t *durable_serial);
/* Source worker allocates/installs exact native ContextInfo BEFORE Init.
 * For Logo/Video the actual source object is specifically the session's
 * in-place source owner; for Main require actual external mutable owner. */
bool marvel_stage01_native_boot_registry_register(MarvelStage01NativeBootRegistry *,
    const MarvelBootContextRequest *,uint64_t worker,const void *actual_main_owner,uint64_t *actual_context);
/* Called after real subtype source Init/Reset. Executes original inherited
 * base Load/RegainFocus (empty for Logo/Video). Main actual provider
 * already executes its complete source lifecycle. */
bool marvel_stage01_native_boot_registry_finish_load(MarvelStage01NativeBootRegistry *,uint64_t);
/* Actual source Uninit and ContentManager retire prior to new source context. */
bool marvel_stage01_native_boot_registry_retire(MarvelStage01NativeBootRegistry *,uint64_t);
bool marvel_stage01_native_boot_registry_owns_registered(void *,MarvelSourceBootKind,uint64_t,uint64_t);
/* Worker completion adapter must use this stronger source lifecycle check,
 * not merely registration before Init. */
bool marvel_stage01_native_boot_registry_owns_loaded(void *,MarvelSourceBootKind,uint64_t,uint64_t);
bool marvel_stage01_native_boot_registry_owns_context(void *,MarvelSourceBootKind,uint64_t);
bool marvel_stage01_native_boot_registry_owns_global(void*,const MarvelSourceBootFrontendFields*,MarvelCookedBytes,uint64_t);
bool marvel_stage01_native_boot_registry_owns_fields(void*,const MarvelSourceBootFrontendFields*);
bool marvel_stage01_native_boot_registry_owns_initial(void*,uint64_t,uint64_t);
bool marvel_stage01_native_boot_registry_owns_transition(void*,MarvelSourceBootKind,uint64_t,MarvelSourceBootKind,uint64_t,uint64_t);
bool marvel_stage01_native_boot_registry_owns_tick(void*,uint64_t,uint64_t,float);
bool marvel_stage01_native_boot_registry_base_init(void*,uint64_t);
bool marvel_stage01_native_boot_registry_base_reset(void*,uint64_t);
bool marvel_stage01_native_boot_registry_base_tick(void*,uint64_t,float);
bool marvel_stage01_native_boot_registry_base_uninit(void*,uint64_t);
bool marvel_stage01_native_boot_registry_fade_in(void*,uint64_t);
bool marvel_stage01_native_boot_registry_enter_main(void*,uint64_t,uint64_t,MarvelCookedBytes);
bool marvel_stage01_native_boot_registry_draw_base(void*,uint64_t,const uint8_t[4]);
#endif
