#ifndef MARVEL_LEVEL01_CLASS_RENDERER_LEASE_H
#define MARVEL_LEVEL01_CLASS_RENDERER_LEASE_H
#include "marvel_stage01_class_local_scope.h"
#include <citro3d.h>
/* Actual source logical 480x270 offscreen renderer, separate from the
 * existing native 400x240 raw Stage diagnostic capture. This provides
 * real Renderer.ScreenSize ownership to Camera.Reset; not a source
 * gameplay frame or a cleared original black fader. */
typedef struct {
    const MarvelStage01ClassLocalScope*scope;
    const MarvelCookedBootEngineSettings*engine;
    C3D_RenderTarget*target;
    uint64_t source_generation;
    bool initialized;
} MarvelLevel01ClassRendererLease;
bool marvel_level01_class_renderer_prepare(MarvelLevel01ClassRendererLease*,const MarvelStage01ClassLocalScope*);
bool marvel_level01_class_renderer_owns(void*,const Scene*,const MarvelCookedBootEngineSettings*);
#endif
