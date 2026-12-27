
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Actual camera target as source texture, full-image 1:1 PointClamp,
 * original #13228/#15563/#15564, premultiplied AlphaBlend and no depth.
 * No padded upload, no FrameEnd/present. Distinct actual native targets. */
bool tmnxRenderOriginalCameraCompositeState(const C3D_RenderTarget*t){
#ifdef TMNX_MARVEL_ORIGINAL_FORCED_SAMPLER
    if(sourceSamplerFault||sourceForcedSampler)return false;
#endif
    return active&&present&&frameOpen&&t&&target==t&&frameTarget==t&&
           t->depth&&t->frameBuf.colorBuf&&t->logicalW>0&&t->logicalH>0&&
           t->logicalW==t->frameBuf.width&&t->logicalH==t->frameBuf.height&&
           t!=top&&t!=bottom&&!customProjectionTarget&&!palArmed&&!palKey&&
           !s.depth&&!s.alpha&&s.zMask==GPU_WRITE_COLOR&&
           s.srcRgb==GPU_ONE&&s.dstRgb==GPU_ONE_MINUS_SRC_ALPHA&&
           s.srcA==GPU_ONE&&s.dstA==GPU_ONE_MINUS_SRC_ALPHA&&s.tint==C2D_TintSolid&&
           !s.env[4].rgbFunc&&!s.env[4].alphaFunc&&!s.env[5].rgbFunc&&!s.env[5].alphaFunc;
}
bool tmnxRenderOriginalCameraComposite(const C3D_RenderTarget*src,
        C3D_RenderTarget*dst,int x,int y,unsigned w,unsigned h){
    if(!tmnxRenderOriginalCameraCompositeState(dst)||!src||src==dst||src==top||src==bottom||
       !src->depth||!src->frameBuf.colorBuf||src->frameBuf.colorBuf==dst->frameBuf.colorBuf||
       !w||!h||w>1024||h>1024||src->logicalW!=(int)w||src->logicalH!=(int)h||
       src->frameBuf.width!=w||src->frameBuf.height!=h||
       x< -16777216||y< -16777216||x>16777216||y>16777216)return false;
    C2D_Flush();
    if(queued||!tmnxRenderOriginalCameraCompositeState(dst))return false;
    const int xl=x<0?0:x,yt=y<0?0:y;
    const int xe=x+(int)w,ye=y+(int)h;
    const int xr=xe>dst->logicalW?dst->logicalW:xe,yb=ye>dst->logicalH?dst->logicalH:ye;
    if(xl>=xr||yt>=yb)return true; /* actual native clipping, no visible pixels */
    const uint32_t*from=src->frameBuf.colorBuf;
    uint32_t*to=dst->frameBuf.colorBuf;
    const uint64_t begin=svcGetSystemTick();
    for(int dy=yt;dy<yb;++dy){
        const uint32_t*a=from+(size_t)(dy-y)*w+(xl-x);
        uint32_t*b=to+(size_t)dy*dst->logicalW+xl;
        for(int dx=xl;dx<xr;++dx,++a,++b)
            *b=blendAdvanced(*a,*b); /* ONE/INV_SRC_ALPHA, including alpha, same backend */
        tmnxAudioServiceDuringDraw();
    }
    rasterTicks+=svcGetSystemTick()-begin;
    return !queued&&tmnxRenderOriginalCameraCompositeState(dst);
}
#endif
