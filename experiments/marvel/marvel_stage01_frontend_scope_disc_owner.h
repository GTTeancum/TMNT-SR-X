#ifndef MARVEL_STAGE01_FRONTEND_SCOPE_DISC_OWNER_H
#define MARVEL_STAGE01_FRONTEND_SCOPE_DISC_OWNER_H
#include "marvel_stage01_frontend_scope_data_owner.h"
#include "marvel_original_localization.h"
/* Actual private native front-art manifest and retained cooked DVD data.
 * This is a scoped display owner, not global ContextManager or Loc.Init.
 * No eager source body textures; native paging occurs only before actual
 * reached draw. Never accepts the EULA or populates a selected PlayerInfo. */
typedef struct MarvelFrontendScopeDiscFile {
    char key[160];
    MarvelCookedBytes bytes;
    uint8_t sha256[32];
} MarvelFrontendScopeDiscFile;
typedef struct MarvelFrontendScopeDiscOwner {
    uint64_t generation;
    MarvelFrontendScopeDiscFile files[128];
    size_t count,loaded_animations,loaded_localizations;
    uint8_t window[4096];
    char path[512];
    MarvelRetainedAnimOwner animation_masters;
    MarvelFrontendRetainedAnimOwner animations;
    MarvelOriginalLocOwner locale;
    MarvelFrontendScopeDataOps data;
    uint32_t native_language,phase;
    int source_language;
    bool ready,failed;
} MarvelFrontendScopeDiscOwner;
bool marvel_frontend_scope_disc_prepare(MarvelFrontendScopeDiscOwner *,uint64_t *serial,
    const char *native_manifest_key,const char *approved_sha256);
bool marvel_frontend_scope_disc_read(void *,MarvelCookedBytes,size_t,MarvelCookedBytes *);
bool marvel_frontend_scope_disc_owns(void *,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
bool marvel_frontend_scope_disc_owns_cstr(void *,const char *,MarvelCookedBytes,uint64_t);
bool marvel_frontend_scope_disc_language(void *,const MarvelOriginalLocOwner *,int *);
#endif
