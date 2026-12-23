#ifndef MARVEL_STAGE01_BASIC_SHELL_PREFLIGHT_H
#define MARVEL_STAGE01_BASIC_SHELL_PREFLIGHT_H
#include "marvel_level01_visual_package.h"
#include "marvel_stage01_native_resource_preflight.h"
typedef struct {
    uint32_t step,rows,material_keys,physical_shells,identities,exact_views,retired,source_inits;
    bool accepted;
} MarvelStage01BasicShellPreflight;
/* Actual original BasicAnimation native class physical admission and exact
 * current variant/palette clip residency. No source Init/Reset/messages
 * before real original Scene2d context/owner. Uses retained actual native
 * assets, exact original typed catalog+paired metadata readback. */
bool marvel_stage01_basic_shell_preflight(MarvelStage01BasicShellPreflight *,
    const MarvelLevel01VisualPackage *,const MarvelStage01NativeResourcePreflightProof *,
    const void *exact_level,size_t exact_extent);
#endif
