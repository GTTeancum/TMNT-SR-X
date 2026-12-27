/* Host original source fixture only: no native resource or process cache
 * certification. Reads actual private original compressed Saving metadata. */
#include "cooked_animation_read.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <zlib.h>
typedef struct Trace{
 size_t clip_ctor,frame_ctor,frame_read,clip_read,name;
 size_t deny_frame;
 bool reject;
 MarvelCookedFrame first,last;
} Trace;
static bool clip_ctor(void*u,size_t c){Trace*t=u;assert(!c&&!t->clip_ctor&&!t->frame_ctor);return ++t->clip_ctor==1;}
static bool frame_ctor(void*u,size_t c,size_t f){Trace*t=u;assert(!c&&t->clip_ctor==1&&f==t->frame_ctor&&f==t->frame_read);if(t->reject&&f==t->deny_frame)return false;return ++t->frame_ctor<=28;}
static bool anchor(void*u,size_t c,size_t f,size_t i,MarvelCookedBytes b,float x,float y){return false;}
static bool box(void*u,size_t c,size_t f,size_t i,bool a,MarvelCookedRect r,MarvelCookedBytes b){return false;}
static bool msg(void*u,size_t c,size_t f,size_t i,const MarvelCookedFrameMessage*m){return false;}
static bool frame(void*u,size_t c,size_t f,const MarvelCookedFrame*q){
 Trace*t=u;assert(!c&&f==t->frame_read&&t->frame_ctor==f+1&&!q->texture_id&&q->duration>0&&isfinite(q->duration));
 assert(q->atlas_rect.x>=0&&q->atlas_rect.y>=0&&q->atlas_rect.w>=0&&q->atlas_rect.h>=0&&q->atlas_rect.x+q->atlas_rect.w<=126&&q->atlas_rect.y+q->atlas_rect.h<=51);
 if(!f)t->first=*q;if(f==27)t->last=*q;return ++t->frame_read<=28;
}
static bool clip(void*u,size_t c,const MarvelCookedClip*q){Trace*t=u;assert(!c&&t->frame_read==28&&!t->clip_read&&q->frame_count==28&&!q->loop_frame&&!q->cycle_last&&!q->freeze_allowed_only&&marvel_cooked_string_equals(q->name,"Saving"));return ++t->clip_read==1;}
static bool palette(void*u,size_t i,MarvelCookedBytes b){return false;}
static bool texture(void*u,size_t i,MarvelCookedBytes b){Trace*t=u;assert(!i&&t->clip_read==1&&!t->name&&marvel_cooked_string_equals(b,"SavingTexture"));return ++t->name==1;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 uint8_t raw[244],decoded[1378],h[32];assert(fread(raw,1,sizeof raw,f)==243&&feof(f)&&!ferror(f)&&!fclose(f));
 z_stream z={.next_in=raw,.avail_in=243,.next_out=decoded,.avail_out=1378};
 assert(inflateInit2(&z,-15)==Z_OK&&inflate(&z,Z_FINISH)==Z_STREAM_END&&z.total_in==243&&z.total_out==1377&&inflateEnd(&z)==Z_OK);
 static const uint8_t sha[]={0x8f,0xad,0x53,0xc0,0x83,0x87,0xb0,0x4d,0x78,0xc8,0x6e,0xc8,0xcf,0xbf,0x8a,0xa7,0x9d,0x5b,0x76,0x2d,0xa0,0xe5,0x3f,0x81,0x9b,0x22,0xe4,0xb5,0xa3,0x40,0xc8,0x16};
 marvel_source_sha256(decoded,1377,h);assert(!memcmp(sha,h,32));
 MarvelCookedBytes b={decoded,1377};Trace t={0};MarvelCookedAnimatorMeta meta={0};
 MarvelCookedAnimatorOps o={.ctx=&t,.anchor=anchor,.hitbox=box,.message=msg,.frame=frame,.clip=clip,.palette=palette,.texture=texture};
 MarvelCookedAnimatorCtorOps ctor={&t,clip_ctor,frame_ctor};
 assert(marvel_cooked_animator_constructed(b,&o,&ctor,&meta));
 assert(t.clip_ctor==1&&t.frame_ctor==28&&t.frame_read==28&&t.clip_read==1&&t.name==1&&meta.clips==1&&meta.base_texture_count==1&&meta.texture_count==1&&!meta.palette_count&&!meta.shader_palette.size);
 assert(t.first.atlas_rect.x==0&&t.first.atlas_rect.y==0&&t.first.atlas_rect.w==17&&t.first.atlas_rect.h==16&&t.first.x==-7&&t.first.y==-14);
 assert(t.last.atlas_rect.x==124&&t.last.atlas_rect.y==0&&t.last.atlas_rect.w==1&&t.last.atlas_rect.h==1);
 t=(Trace){.reject=true,.deny_frame=13};assert(!marvel_cooked_animator_constructed(b,&o,&ctor,&meta)&&t.frame_read==13&&t.frame_ctor==13&&!t.clip_read&&!t.name);
 t=(Trace){0};assert(!marvel_cooked_animator_constructed((MarvelCookedBytes){decoded,1376},&o,&ctor,&meta));
 puts("original Saving Animator source 243/1377 EOF + SHA, ctor/read 1 clip/28 ordered frames, zero anchor/box/message, one filename, constructor refusal and truncation PASS (host source only)");
 return 0;
}
