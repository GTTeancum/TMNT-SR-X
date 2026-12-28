#include "marvel_original_dotemu_animator_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_source_sha256.h"
#include <math.h>
#include <string.h>
typedef struct Read {MarvelDotemuSourceAnimator*a;void*ctx;bool(*newid)(void*,uint64_t*);} Read;
static bool digest(MarvelCookedBytes b){
 static const char sha[]="92e611a25ed18401807b3da47a961ddccd47421f198b9a1fec811092126784b3";
 static const char hex[]="0123456789abcdef";uint8_t d[32];
 if(!b.data||b.size!=5673)return false;marvel_source_sha256(b.data,b.size,d);
 for(unsigned i=0;i<32;i++)if(sha[i*2]!=hex[d[i]>>4]||sha[i*2+1]!=hex[d[i]&15])return false;return true;
}
static bool id(Read*r,uint64_t*out){return !*out&&r->newid(r->ctx,out)&&*out;}
static bool ids(Read*r,uint64_t*p,unsigned n){for(unsigned i=0;i<n;i++)if(!id(r,p+i))return false;return true;}
static bool begin_clip(void*u,size_t c){
 Read*r=u;return c==0&&!r->a->clip_identity&&id(r,&r->a->clip_identity)&&id(r,&r->a->frame_list);
}
static bool begin_frame(void*u,size_t c,size_t f){
 Read*r=u;MarvelDotemuSourceAnimator*a=r->a;
 if(c||f>=121||!a->clip_identity||f!=a->frame_ctor||f!=a->frame_count)return false;
 MarvelDotemuSourceFrame*q=a->frames+f;
 if(!id(r,&q->identity)||!ids(r,q->lists,4)||!ids(r,q->dicts,3))return false;
 ++a->frame_ctor;return true;
}
static bool no_anchor(void*u,size_t c,size_t f,size_t i,MarvelCookedBytes n,float x,float y){(void)u;(void)c;(void)f;(void)i;(void)n;(void)x;(void)y;return false;}
static bool no_box(void*u,size_t c,size_t f,size_t i,bool attack,MarvelCookedRect r,MarvelCookedBytes n){(void)u;(void)c;(void)f;(void)i;(void)attack;(void)r;(void)n;return false;}
static bool no_message(void*u,size_t c,size_t f,size_t i,const MarvelCookedFrameMessage*m){(void)u;(void)c;(void)f;(void)i;(void)m;return false;}
static bool palette(void*u,size_t i,MarvelCookedBytes n){
 MarvelDotemuSourceAnimator*a=((Read*)u)->a;
 if(i||a->palette_name.data||!marvel_cooked_string_equals(n,"Default"))return false;a->palette_name=n;return true;
}
static bool frame(void*u,size_t c,size_t f,const MarvelCookedFrame*x){
 MarvelDotemuSourceAnimator*a=((Read*)u)->a;
 if(c||f>=121||f!=a->frame_count||a->frame_ctor!=f+1||!x||x->texture_id||!isfinite(x->duration)||x->duration<=0||
 !isfinite(x->x)||!isfinite(x->y)||x->atlas_rect.x<0||x->atlas_rect.y<0||x->atlas_rect.w<0||x->atlas_rect.h<0||
 x->atlas_rect.x+x->atlas_rect.w>1710||x->atlas_rect.y+x->atlas_rect.h>1575)return false;
 a->frames[f].source=*x;a->frames[f].read=true;++a->frame_count;return true;
}
static bool clip(void*u,size_t c,const MarvelCookedClip*x){
 MarvelDotemuSourceAnimator*a=((Read*)u)->a;
 if(c||a->clip_read||a->frame_count!=121||!x||!marvel_cooked_string_equals(x->name,"Dotemusplashlogo")||x->frame_count!=121||!x->cycle_last||x->loop_frame||x->freeze_allowed_only)return false;
 a->clip=*x;a->clip_read=true;return true;
}
static bool filename(void*u,size_t i,MarvelCookedBytes n){
 MarvelDotemuSourceAnimator*a=((Read*)u)->a;
 if(i||a->filename.data||!marvel_cooked_string_equals(n,"DotemuTexture"))return false;a->filename=n;return true;
}
bool marvel_dotemu_source_animator_read_fields(MarvelDotemuSourceAnimator*a,MarvelCookedBytes b,void*u,bool(*newid)(void*,uint64_t*)){
 if(!a||a->identity||a->read||a->failed||!newid||!digest(b))return false;
 Read r={a,u,newid};a->decoded=b;
 /* #16967 actual new Animations/TextureFilenames, source palette flag
    true, PaletteNames/Textures, Path empty, case-insensitive name map.
    Five distinct source collection identities, no source texture loaded. */
 if(!id(&r,&a->identity)||!ids(&r,a->collections,2))goto failed;
 a->shader_palette_enabled=true;
 if(!ids(&r,a->collections+2,2))goto failed;
 static const uint8_t empty[]={0};a->path=(MarvelCookedBytes){empty,0};
 if(!id(&r,&a->collections[4]))goto failed;
 MarvelCookedAnimatorOps o={.ctx=&r,.anchor=no_anchor,.hitbox=no_box,.message=no_message,.frame=frame,.clip=clip,.palette=palette,.texture=filename};
 MarvelCookedAnimatorCtorOps c={.ctx=&r,.begin_clip=begin_clip,.begin_frame=begin_frame};
 if(!marvel_cooked_animator_constructed(b,&o,&c,&a->meta)||!a->clip_read||a->frame_count!=121||
    a->meta.clips!=1||a->meta.texture_count!=1||a->meta.base_texture_count!=1||a->meta.palette_count!=1||!a->palette_name.data||
    a->meta.shader_palette.size||!a->filename.data||a->textures[0]||a->texture_count||a->initialized)goto failed;
 a->read=true;return true;
failed:a->failed=true;return false;
}
#endif
