
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Read-only actual native camera subpass evidence. Source renderer owns the
 * Begin, target, clear and blend/depth stores; query never changes them. */
bool tmnxRenderOriginalCameraOpaqueState(const C3D_RenderTarget*t){
#ifdef TMNX_MARVEL_ORIGINAL_FORCED_SAMPLER
    if(sourceSamplerFault||sourceForcedSampler)return false;
#endif
    return active&&present&&frameOpen&&t&&target==t&&frameTarget==t&&
           t->depth&&t->frameBuf.colorBuf&&t->logicalW==t->frameBuf.width&&t->logicalH==t->frameBuf.height&&
           t!=top&&t!=bottom&&!customProjectionTarget&&!palArmed&&!palKey&&
           s.depth&&!s.alpha&&s.zFunc==GPU_GEQUAL&&s.zMask==GPU_WRITE_ALL&&
           s.srcRgb==GPU_ONE&&s.dstRgb==GPU_ONE_MINUS_SRC_ALPHA&&
           s.srcA==GPU_ONE&&s.dstA==GPU_ONE_MINUS_SRC_ALPHA&&s.tint==C2D_TintSolid&&
           !s.env[4].rgbFunc&&!s.env[4].alphaFunc&&!s.env[5].rgbFunc&&!s.env[5].alphaFunc;
}
#endif
