#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Actual partial source Texture2D render-target native color object,
   followed by actual original Depth24 software depth renderbuffer. No
   draw/clear/presentation of partial source object; exact byte accounting. */
typedef struct {
 uint64_t device,source;
 C3D_RenderTarget*target;
 bool depth_ready;
} TmnxOriginalContextTarget;
static TmnxOriginalContextTarget sourceContextTargets[2];
static bool sourceContextTargetFault;
static bool sourceContextTargetPartial(const C3D_RenderTarget*t){
 for(unsigned i=0;i<2;i++)if(t&&sourceContextTargets[i].target==t)return !sourceContextTargets[i].depth_ready;
 return false;
}
static size_t sourceContextTargetDeleteBytes(C3D_RenderTarget*t,size_t ordinary){
 for(unsigned i=0;i<2;i++)if(sourceContextTargets[i].target==t){
  size_t n=(size_t)t->logicalW*t->logicalH;
  size_t bytes=sizeof(*t)+n*4+(sourceContextTargets[i].depth_ready?n*4:0);
  sourceContextTargets[i]=(TmnxOriginalContextTarget){0};return bytes;
 }
 return ordinary;
}
static bool contextNativeDevice(uint64_t id){
 int x,y,w,h;
 return active&&present&&id&&!sourceContextTargetFault&&tmnxOriginalDeviceViewportRead(id,&x,&y,&w,&h)&&w>0&&h>0;
}
bool tmnxOriginalContextColorCreate(uint64_t device,uint64_t source,unsigned slot,int w,int h,int format,int levels,bool rt,const C3D_RenderTarget**out,const void**color){
 if(!out||*out||!color||*color||!source||slot>=2||!contextNativeDevice(device)||frameOpen||queued||
  w!=480||h!=270||format!=0||levels!=1||!rt||sourceContextTargets[slot].target||
  (slot==1&&(!sourceContextTargets[0].target||!sourceContextTargets[0].depth_ready||
    sourceContextTargets[0].device!=device||sourceContextTargets[0].source==source)))return false;
 C3D_RenderTarget*t=malloc(sizeof *t);if(!t)return false;
 size_t n=(size_t)w*h;void*c=calloc(n,sizeof(uint32_t));if(!c){free(t);return false;}
 *t=(C3D_RenderTarget){.frameBuf={(uint16_t)w,(uint16_t)h,c},.logicalW=w,.logicalH=h,.depth=NULL};
 boundInvalidate(t);framebufferBytes+=sizeof *t+n*4;
 sourceContextTargets[slot]=(TmnxOriginalContextTarget){device,source,t,false};
 *out=t;*color=c;return true;
}
bool tmnxOriginalContextNativeTargetOwns(uint64_t device,uint64_t source,unsigned slot,const C3D_RenderTarget*t,const void*color,const void*depth,bool complete){
 if(!t||!color||slot>=2||!source||!contextNativeDevice(device))return false;
 const TmnxOriginalContextTarget*r=sourceContextTargets+slot;
 if(r->target!=t||r->device!=device||r->source!=source||t->logicalW!=480||t->logicalH!=270||
  t->frameBuf.width!=480||t->frameBuf.height!=270||t->frameBuf.colorBuf!=color||r->depth_ready!=complete)return false;
 return complete?(depth&&t->depth==depth&&depth!=color):(!depth&&!t->depth);
}
bool tmnxOriginalContextMSAAQuery(uint64_t device,uint64_t source,unsigned slot,const C3D_RenderTarget*t,const void*color,int format,int request,int*out){
 if(!out||format!=0||request!=0||!tmnxOriginalContextNativeTargetOwns(device,source,slot,t,color,NULL,false))return false;
 /* Actual software backend is single-sample. Original request and actual
    native supported result are both 0, not guessed device features. */
 *out=0;return true;
}
bool tmnxOriginalContextDepthCreate(uint64_t device,uint64_t source,unsigned slot,const C3D_RenderTarget*target,const void*color,int depth_format,int samples,int usage,const void**depth){
 if(!depth||*depth||frameOpen||queued||depth_format!=2||samples!=0||usage!=1||
    !tmnxOriginalContextNativeTargetOwns(device,source,slot,target,color,NULL,false))return false;
 C3D_RenderTarget*t=sourceContextTargets[slot].target;size_t n=(size_t)t->logicalW*t->logicalH;
 /* Existing native depthValue() is 0..0xffffff logical Depth24 in
    uint32_t storage; no stencil, no separate MSAA color buffer. */
 void*z=calloc(n,sizeof(uint32_t));if(!z)return false;
 if(z==color){free(z);return false;}t->depth=z;framebufferBytes+=n*4;
 boundInvalidate(t);sourceContextTargets[slot].depth_ready=true;*depth=z;return true;
}
#endif
