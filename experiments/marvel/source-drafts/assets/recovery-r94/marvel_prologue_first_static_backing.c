#include "marvel_prologue_first_static_backing.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <string.h>
#include <stdlib.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Exact named original R87 geometry, source receipt and physical artifact
 * identity only. Palette bytes remain private and are SHA-qualified at load. */
static const char sheet_key[]="stage/Level/Scene2d/LevelPrologue/FirstTextureObjects_0.t3x";
static const char receipt_sha[]="d8cb73dd485b7b8278f749866ff1c9c182ad196f8c6130097d21e29cc983169f";
static const char palette_sha[]="64597f071e49c32286f6a92999bb4a50f1f6b3fe2c2dc77b089f61fa5b6e8af3";
static const char sheet_sha[]="7e079a1c73177058a6f49b9df0aaf64db920a8153abc0852168c01da718904fb";
static const TanmPiece pieces[]={
 {0,1,1,1022,288,0,0,0},{0,1,290,1022,288,1022,0,0},{0,1,579,521,288,2044,0,0},
 {0,523,579,407,288,0,0,0}
};
typedef struct {const char*key,*sha;unsigned bytes,w,h,first,count;} Row;
static const Row rows[]={
 {"BG\\Prologue\\Main01","9c63d77b84f1c52b68d23159c571c865c88c86515e24bd2fffe393045edcc715",35625,2565,288,0,3},
 {"BG\\Prologue\\Main00","50e5f0785596aba9c71108e38681ad44b068f924b466bbee198006ea3408c386",5805,407,288,3,1}
};
static bool digest(MarvelCookedBytes b,const char*h){
 if(!b.data||!b.size||strlen(h)!=64)return false;
 uint8_t x[32];static const char hex[]="0123456789abcdef";marvel_source_sha256(b.data,b.size,x);
 for(size_t i=0;i<32;i++)if(h[2*i]!=hex[x[i]>>4]||h[2*i+1]!=hex[x[i]&15])return false;
 return true;
}
static MarvelCookedBytes key(const Row*r){return(MarvelCookedBytes){(const uint8_t*)r->key,strlen(r->key)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size==b.size;}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool geometry(void){
 for(unsigned i=0;i<2;i++){
  const Row*r=rows+i;size_t area=0;
  for(unsigned j=0;j<r->count;j++){
   const TanmPiece*p=pieces+r->first+j;
   if(p->sheet||!p->w||!p->h||p->offX<0||p->offY<0||p->x+p->w>1024||p->y+p->h>1024||
      (unsigned)p->offX+p->w>r->w||(unsigned)p->offY+p->h>r->h)return false;
   area+=(size_t)p->w*p->h;
   for(unsigned k=0;k<j;k++){
    const TanmPiece*q=pieces+r->first+k;
    if(p->offX<q->offX+q->w&&q->offX<p->offX+p->w&&p->offY<q->offY+q->h&&q->offY<p->offY+p->h)return false;
   }
  }
  if(area!=(size_t)r->w*r->h)return false;
 }
 for(unsigned j=0;j<4;j++)for(unsigned k=0;k<j;k++){
  const TanmPiece*p=pieces+j,*q=pieces+k;
  if(p->x<q->x+q->w&&q->x<p->x+p->w&&p->y<q->y+q->h&&q->y<p->y+p->h)return false;
 }
 return true;
}
bool marvel_prologue_first_static_metadata(MarvelCookedBytes receipt,MarvelCookedBytes palette){
 if(!geometry()||!digest(receipt,receipt_sha)||palette.size!=1024||!digest(palette,palette_sha))return false;
 for(size_t i=0;i<4;i++)if(palette.data[i])return false;
 for(size_t i=194*4;i<1024;i++)if(palette.data[i])return false;
 return true;
}
const char* marvel_prologue_first_static_key(unsigned row){return row<2?rows[row].key:NULL;}
bool marvel_prologue_first_static_source(MarvelCookedBytes k,MarvelCookedBytes raw,unsigned*out){
 if(!out)return false;
 for(unsigned i=0;i<2;i++)if(equal(k,key(rows+i))){
  if(raw.size!=rows[i].bytes||!digest(raw,rows[i].sha))return false;
  *out=i;return true;
 }
 return false;
}
static bool retained_meta(const MarvelPrologueFirstStaticBacking*o){
 return o&&o->prepared&&!o->closed&&o->generation&&o->ops&&
 o->ops->owns_metadata(o->ops->ctx,o,o->receipt,o->palette_source,o->generation)&&
 marvel_prologue_first_static_metadata(o->receipt,o->palette_source)&&!memcmp(o->palette,o->palette_source.data,1024);
}
static bool meta(const MarvelPrologueFirstStaticBacking*o){return retained_meta(o)&&!o->failed;}
static bool physical(const MarvelPrologueFirstStaticBacking*o){
 return o&&o->sheet_live&&o->sheet_lease&&o->sheet.data&&o->sheet.width==1024&&o->sheet.height==1024&&
 o->sheet.fmt==GPU_L8&&o->sheet.size==1048576&&o->ops->owns_sheet(o->ops->ctx,o,&o->sheet,o->sheet_lease);
}
bool marvel_prologue_first_static_prepare(MarvelPrologueFirstStaticBacking*o,const MarvelPrologueFirstStaticOps*ops,MarvelCookedBytes receipt,MarvelCookedBytes palette,uint64_t generation){
 if(!o||o->prepared||o->closed||o->failed||o->sheet.data||!generation||!ops||
    !ops->owns_metadata||!ops->owns_load||!ops->owns_raw||!ops->owns_native_file||!ops->register_sheet||!ops->owns_sheet||
    !ops->register_logical||!ops->owns_logical||!ops->owns_dispose||!ops->owns_completed_frame||!ops->retire_logical||!ops->retire_sheet||
    !marvel_prologue_first_static_metadata(receipt,palette)||!ops->owns_metadata(ops->ctx,o,receipt,palette,generation))return false;
 o->ops=ops;o->receipt=receipt;o->palette_source=palette;o->generation=generation;o->prepared=true;
 memcpy(o->palette,palette.data,1024);return meta(o);
}
static bool native_file(const MarvelPrologueFirstStaticBacking*o){
 size_t n=0;void*b=dataReadFile(sheet_key,&n);MarvelCookedBytes v={b,n};
 bool ok=b&&n==81569&&digest(v,sheet_sha)&&o->ops->owns_native_file(o->ops->ctx,o,sheet_key,v,o->generation);
 free(b);return ok;
}
static bool load_sheet(MarvelPrologueFirstStaticBacking*o){
 if(o->sheet_live)return physical(o);
 if(o->sheet.data||o->sheet_lease||!native_file(o))return false;
 /* Real loader; immutable approved private source disc authority above.
  * Re-read actual same file after native decode (not a fabricated host texture).
  * The root owns immutability during this synchronous load. */
 uint8_t top=255;
 if(!dataLoadTextureTop(sheet_key,&o->sheet,&top))return false;
 dataDecodeFinish();
 if(!o->sheet.data||o->sheet.width!=1024||o->sheet.height!=1024||o->sheet.fmt!=GPU_L8||o->sheet.size!=1048576||top!=193||!native_file(o)){
  if(o->sheet.data)C3D_TexDelete(&o->sheet);
  memset(&o->sheet,0,sizeof o->sheet);return false;
 }
 uint64_t lease=0;
 if(!o->ops->register_sheet(o->ops->ctx,o,&o->sheet,o->generation,&lease)||!lease){
  C3D_TexDelete(&o->sheet);memset(&o->sheet,0,sizeof o->sheet);return false;
 }
 o->sheet_lease=lease;o->sheet_live=true;
 return physical(o);
}
bool marvel_prologue_first_static_owns(const MarvelPrologueFirstStaticBacking*o,const MarvelPrologueFirstStaticLogical*l){
 if(!meta(o)||!l||!physical(o))return false;
 unsigned i=0;while(i<2&&l!=o->logical+i)i++;if(i==2)return false;
 const Row*r=rows+i;unsigned row=2;
 return l->owner==o&&l->live&&!l->retired&&l->row==i&&l->manager&&l->source_generation&&l->identity&&l->lease&&l->lease!=o->sheet_lease&&
 l->width==r->w&&l->height==r->h&&marvel_prologue_first_static_source(key(r),l->raw,&row)&&row==i&&
 o->ops->owns_raw(o->ops->ctx,o,key(r),l->raw,l->manager,l->source_generation)&&
 o->ops->owns_logical(o->ops->ctx,o,l);
}
bool marvel_prologue_first_static_load(MarvelPrologueFirstStaticBacking*o,MarvelCookedBytes k,MarvelCookedBytes raw,uint64_t manager,uint64_t gen,uint64_t id,const MarvelPrologueFirstStaticLogical**out){
 unsigned i=2;
 if(!meta(o)||!out||*out||!manager||!gen||!id||!marvel_prologue_first_static_source(k,raw,&i)||
    !o->ops->owns_load(o->ops->ctx,o,k,raw,manager,gen,id)||!o->ops->owns_raw(o->ops->ctx,o,k,raw,manager,gen))return false;
 MarvelPrologueFirstStaticLogical*l=o->logical+i,*other=o->logical+(1-i);
 if(l->live){
  if(l->retired||!same(l->raw,raw)||l->manager!=manager||l->source_generation!=gen||l->identity!=id||!marvel_prologue_first_static_owns(o,l))return false;
  *out=l;return true;
 }
 if(l->owner||l->retired||other->identity==id||other->lease==id||!load_sheet(o)||o->sheet_lease==id){o->failed=true;return false;}
 /* Native logical object, not C3D_Tex. Source root allocated id already;
  * independently allocate/register actual lease and verify its live owner. */
 *l=(MarvelPrologueFirstStaticLogical){.owner=o,.raw=raw,.manager=manager,.source_generation=gen,.identity=id,.row=i,.width=rows[i].w,.height=rows[i].h};
 uint64_t lease=0;
 if(!o->ops->register_logical(o->ops->ctx,o,l,&lease)||!lease||lease==id||lease==o->sheet_lease||lease==other->lease||lease==other->identity){o->failed=true;return false;}
 l->lease=lease;l->live=true;o->logical_count++;
 if(!marvel_prologue_first_static_owns(o,l)){o->failed=true;return false;}
 *out=l;return true;
}
bool marvel_prologue_first_static_view(const MarvelPrologueFirstStaticBacking*o,const MarvelPrologueFirstStaticLogical*l,MarvelPrologueFirstStaticView*out){
 if(!out||!marvel_prologue_first_static_owns(o,l))return false;
 const Row*r=rows+l->row;*out=(MarvelPrologueFirstStaticView){&o->sheet,pieces+r->first,o->palette,o->sheet_lease,r->w,r->h,r->count};return true;
}
bool marvel_prologue_first_static_retire_logical(MarvelPrologueFirstStaticBacking*o,const MarvelPrologueFirstStaticLogical*l,uint64_t frame){
 /* #9786 clears the source _loadedAssets before base Unload disposes
  * Texture2D. Do not require current cache hit during actual disposal. */
 if(!frame||!retained_meta(o)||!l||!physical(o)||!o->logical_count)return false;
 unsigned i=0;while(i<2&&l!=o->logical+i)i++;
 if(i>=2||l->owner!=o||!l->live||l->retired||l->row!=i||!l->manager||!l->source_generation||!l->identity||!l->lease||
    l->width!=rows[i].w||l->height!=rows[i].h||!o->ops->owns_dispose(o->ops->ctx,o,l,frame)||
    !o->ops->owns_completed_frame(o->ops->ctx,o,frame))return false;
 unsigned row=2;if(!marvel_prologue_first_static_source(key(rows+i),l->raw,&row)||row!=i)return false;
 MarvelPrologueFirstStaticLogical*x=o->logical+i;
 if(!o->ops->retire_logical(o->ops->ctx,o,x,frame))return false;
 x->live=false;x->retired=true;o->logical_count--;return true;
}
bool marvel_prologue_first_static_close(MarvelPrologueFirstStaticBacking*o,uint64_t frame){
 if(!retained_meta(o)||!frame||o->logical_count||o->logical[0].live||o->logical[1].live||!o->ops->owns_completed_frame(o->ops->ctx,o,frame))return false;
 /* Exact physical sheet lease survives both logical objects until true root
  * close. No deletion merely from ReloadableTexture.Uninit or first consumer. */
 if(o->sheet_live){
  if(!physical(o)||!o->ops->retire_sheet(o->ops->ctx,o,&o->sheet,o->sheet_lease,frame))return false;
  C3D_TexDelete(&o->sheet);memset(&o->sheet,0,sizeof o->sheet);o->sheet_live=false;o->sheet_lease=0;
 }
 if(o->sheet.data||o->sheet_lease)return false;
 o->closed=true;return true;
}

#endif /* TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT */
