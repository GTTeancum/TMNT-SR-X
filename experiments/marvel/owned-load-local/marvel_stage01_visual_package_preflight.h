#ifndef MARVEL_STAGE01_VISUAL_PACKAGE_PREFLIGHT_H
#define MARVEL_STAGE01_VISUAL_PACKAGE_PREFLIGHT_H
#include "marvel_level01_visual_package.h"
#include "marvel_stage01_native_stage_preflight.h"
#ifdef MARVEL_BASIC_SHELL_GATE_BUILD
#include "marvel_stage01_basic_shell_preflight.h"
#endif
typedef struct {
    uint32_t step,materials,appends,joins,basics,static_sheets;
    uint64_t generation;
    bool accepted;
    /* Optional synchronous source visitor while real package and candidate bytes are live. */
    void *retained_ctx;
    bool (*visit_retained)(void*,const MarvelLevel01VisualPackage*,const void*,size_t);
#ifdef MARVEL_BASIC_SHELL_GATE_BUILD
    MarvelStage01BasicShellPreflight *basic_shell;
    const MarvelStage01NativeResourcePreflightProof *native_resources;
#endif
} MarvelStage01VisualPackagePreflight;
/* Actual pre-factory native metadata/Stage/manifest/visual owner. Private
 * independently approved converter SHA-256 manifest receipt supplied by
 * the authorized build, not guessed adjacent file or live actor proof. */
bool marvel_stage01_visual_package_preflight(MarvelStage01VisualPackagePreflight *,
    const MarvelStage01NativeStagePreflight *,const MarvelStage01TypedCatalog *,
    MarvelCookedBytes priorities,const void *actual_level,size_t bytes,
    uint64_t *source_serial,const char *approved_visual_sha256,const char *approved_art_sha256);
#endif
