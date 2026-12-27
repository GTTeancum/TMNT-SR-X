#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Exact reached FNA SpriteBatch physical source V/I buffer objects in
   the native synchronous CPU renderer. Actual bytes allocated once,
   distinct from source managed arrays and static indexData. No arbitrary
   buffer shape or fake GPU/no-overwrite capability. */
typedef struct TmnxOriginalSpriteNativeBuffer {
 uint64_t device,source;
 unsigned kind,count,stride;
 size_t extent;
 void*bytes;
 bool indices_uploaded;
} TmnxOriginalSpriteNativeBuffer;
static TmnxOriginalSpriteNativeBuffer*originalSpriteBuffer[2];
static bool sprite_native_device(uint64_t id){
 int x,y,w,h;
 return active&&present&&id&&tmnxOriginalDeviceViewportRead(id,&x,&y,&w,&h)&&w>0&&h>0;
}
bool tmnxOriginalSpriteBufferCreate(uint64_t device,uint64_t source,unsigned kind,unsigned count,unsigned stride,
    const int32_t*elements,unsigned element_count,const void**out){
 if(!out||*out||!source||!sprite_native_device(device)||frameOpen||queued||kind<1||kind>2||originalSpriteBuffer[kind-1])return false;
 if(kind==1){
   static const int32_t expected[12]={0,2,0,0,12,4,1,0,16,1,2,0};
   if(count!=8192||stride!=24||!elements||element_count!=3||memcmp(elements,expected,sizeof expected))return false;
 }else if(count!=12288||stride!=2||elements||element_count)return false;
 if(originalSpriteBuffer[0]&&(!originalSpriteBuffer[0]->bytes||originalSpriteBuffer[0]->device!=device||originalSpriteBuffer[0]->source==source))return false;
 if(kind==2&&!originalSpriteBuffer[0])return false;
 TmnxOriginalSpriteNativeBuffer*b=malloc(sizeof *b);if(!b)return false;
 size_t n=(size_t)count*stride;void*data=malloc(n);if(!data){free(b);return false;}
 /* Original native dynamic VB/IB do not supply initial vertex data. */
 *b=(TmnxOriginalSpriteNativeBuffer){device,source,kind,count,stride,n,data,false};
 originalSpriteBuffer[kind-1]=b;*out=b;return true;
}
bool tmnxOriginalSpriteBufferOwns(uint64_t device,uint64_t source,unsigned kind,unsigned count,unsigned stride,const void*object){
 if(!object||kind<1||kind>2||!sprite_native_device(device)||object!=originalSpriteBuffer[kind-1])return false;
 const TmnxOriginalSpriteNativeBuffer*b=object;
 return b->device==device&&b->source==source&&b->kind==kind&&b->count==count&&b->stride==stride&&b->extent==(size_t)count*stride&&b->bytes;
}
static bool sprite_source_indices(const uint16_t*v,size_t n){
 if(!v||n!=12288)return false;
 for(unsigned i=0;i<2048;i++){
  unsigned j=6*i,k=4*i;unsigned expected[]={k,k+1,k+2,k+3,k+2,k+1};
  for(unsigned p=0;p<6;p++)if(v[j+p]!=expected[p])return false;
 }return true;
}
bool tmnxOriginalSpriteIndexUpload(uint64_t device,uint64_t source,const void*object,const uint16_t*data,size_t count){
 if(frameOpen||queued||!tmnxOriginalSpriteBufferOwns(device,source,2,12288,2,object)||!sprite_source_indices(data,count))return false;
 TmnxOriginalSpriteNativeBuffer*b=originalSpriteBuffer[1];
 if(b->indices_uploaded||b->extent!=count*sizeof *data||b->bytes==(const void*)data)return false;
 memcpy(b->bytes,data,b->extent);
 b->indices_uploaded=!memcmp(b->bytes,data,b->extent);return b->indices_uploaded;
}
bool tmnxOriginalSpriteIndexOwns(uint64_t device,uint64_t source,const void*object,const uint16_t*data,size_t count){
 return tmnxOriginalSpriteBufferOwns(device,source,2,12288,2,object)&&sprite_source_indices(data,count)&&
 originalSpriteBuffer[1]->indices_uploaded&&originalSpriteBuffer[1]->extent==count*sizeof *data&&
 !memcmp(originalSpriteBuffer[1]->bytes,data,originalSpriteBuffer[1]->extent);
}
bool tmnxOriginalSpriteSupportsNoOverwrite(uint64_t device,const void*vertex,const void*index,bool*out){
 if(!out||!originalSpriteBuffer[0]||!originalSpriteBuffer[1]||vertex!=originalSpriteBuffer[0]||index!=originalSpriteBuffer[1]||
    !tmnxOriginalSpriteBufferOwns(device,originalSpriteBuffer[0]->source,1,8192,24,vertex)||
    !tmnxOriginalSpriteBufferOwns(device,originalSpriteBuffer[1]->source,2,12288,2,index)||
    !originalSpriteBuffer[1]->indices_uploaded)return false;
 /* Current actual native CPU backend has no asynchronous/no-overwrite
    dynamic update path. Source queries native capability, not guessed PC
    hardware. The original fallback branch remains to be implemented. */
 *out=false;return true;
}
#endif
