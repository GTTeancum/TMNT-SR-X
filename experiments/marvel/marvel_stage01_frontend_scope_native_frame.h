#ifndef MARVEL_STAGE01_FRONTEND_SCOPE_NATIVE_FRAME_H
#define MARVEL_STAGE01_FRONTEND_SCOPE_NATIVE_FRAME_H
#include "marvel_stage01_frontend_scope_disc_owner.h"
#include "marvel_frontend_display_content_owner.h"
/* Actual native scoped visual proof over exact original content. No live
 * ContextManager entry, accepted EULA, joined player or normal navigation.
 * Caller owns current native graphics setup and all source resource owners. */
typedef struct MarvelFrontendScopeNativeFrame {
    MarvelFrontendScopeDiscOwner *disc;
    MarvelFrontendScopeDataOwner *source;
    MarvelFrontendFontStreamOwner *fonts;
    MarvelFrontendDisplayContentOwner content;
    MarvelFrontendDisplayContentOps content_ops;
    MarvelFrontendScopeDisplay display;
    C3D_RenderTarget *target;
    uint32_t phase,logical_width,logical_height,nonclear_pixels,rgba_checksum;
    bool in_frame,ready,failed,completed;
} MarvelFrontendScopeNativeFrame;
bool marvel_frontend_scope_native_frame_prepare(MarvelFrontendScopeNativeFrame *,
    MarvelFrontendScopeDiscOwner *,MarvelFrontendScopeDataOwner *,MarvelFrontendFontStreamOwner *,
    MarvelFrontendRawContentOwner *,MarvelNativeMenuTextureOwner *,const MarvelNativeControllerOwner *,uint64_t *serial);
bool marvel_frontend_scope_native_frame_draw(MarvelFrontendScopeNativeFrame *,float source_dt);
bool marvel_frontend_scope_native_frame_release(MarvelFrontendScopeNativeFrame *);
#endif
