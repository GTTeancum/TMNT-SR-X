#ifndef MARVEL_STAGE01_TITLE_NATIVE_DRAW_H
#define MARVEL_STAGE01_TITLE_NATIVE_DRAW_H
#include "marvel_stage01_title_content_owner.h"
#include "marvel_stage01_source_frontend_visual.h"
#include "marvel_stage01_native_frontend_presenter.h"
typedef struct MarvelTitleNativeDraw {
    MarvelTitleContentOwner *content;
    MarvelNativeMenuTree tree;
    MarvelSourceFrontendTitle title;
    MarvelFrontendPresenter presenter;
    MarvelFrontendPresenterOps ops;
    C3D_RenderTarget *target;
    uint64_t serial;
    uint32_t step,drawn_animation_controls,drawn_text_controls,drawn_lines,
        logical_width,logical_height,nonclear_pixels,rgba_checksum,visible_controls,scope_depth;
    bool accepted,failed;
} MarvelTitleNativeDraw;
/* Explicit original source title visual scope, not interactive complete
 * MainMenu/ContextManager.Init, user EULA, save or player ownership. */
bool marvel_stage01_title_native_draw(MarvelTitleNativeDraw *,MarvelTitleContentOwner *,
    MarvelCookedBytes actual_assembly_version);
#endif
