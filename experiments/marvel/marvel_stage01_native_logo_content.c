#include "marvel_stage01_native_logo_content.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern FILE *tmnx_fopen(const char *,const char *);
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){
    if(!a.data||!b.data||a.size!=b.size)return false;
    for(size_t i=0;i<a.size;i++){
        uint8_t x=a.data[i],y=b.data[i];
        if(x=='\\')x='/';
        if(y=='\\')y='/';
        if(x!=y)return false;
    }
    return true;
}
static bool hash(MarvelCookedBytes b,const uint8_t expected[32]){
    uint8_t d[32];if(!b.data||!b.size||!expected)return false;marvel_source_sha256(b.data,b.size,d);return !memcmp(d,expected,32);
}
static bool manifest(const char*k,const uint8_t sha[32],MarvelCookedBytes*out){
    if(!k||strncmp(k,"manifest/",9)||strstr(k,"..")||strchr(k,'\\')||strchr(k,':')||!out)return false;
    size_t n=0;void*b=dataReadFile(k,&n);MarvelCookedBytes v={b,n};
    if(!n||n>4*1024*1024||!hash(v,sha)){free(b);return false;}*out=v;return true;
}
static bool fail(MarvelStage01NativeLogoContent*c){if(c)c->failed=true;return false;}
static bool owns_anim(void*ctx,MarvelCookedBytes canonical,MarvelCookedBytes decoded,uint64_t gen){
    MarvelStage01NativeLogoContent*c=ctx;
    if(!c||c->failed||gen!=c->generation||!decoded.data||!decoded.size)return false;
    for(size_t i=0;i<c->loaded;i++)if(same(canonical,key(marvel_source_original_logos[i].path)))
        return decoded.data==c->decoded[i].data&&decoded.size==c->decoded[i].size;
    return false;
}
static bool raw_owns(void*ctx,const char*k,MarvelCookedBytes bytes,uint64_t gen){
    MarvelStage01NativeLogoContent*c=ctx;
    return c&&c->prepared&&!c->failed&&k&&!strcmp(k,MARVEL_ORIGINAL_FMOD_LOGO_KEY)&&gen==c->generation&&
        bytes.data&&bytes.size&&bytes.data==c->raw_static.data&&bytes.size==c->raw_static.size;
}
static bool raw_read(void*ctx,const char*k,MarvelCookedBytes*out,uint64_t*gen){
    MarvelStage01NativeLogoContent*c=ctx;
    if(!c||!c->prepared||c->failed||!k||strcmp(k,MARVEL_ORIGINAL_FMOD_LOGO_KEY)||!out||!gen)return false;
    if(!c->raw_static.data){
        FILE*f=tmnx_fopen("D:/Marvel/Global/Logos/fmod-logo.zxnb","rb");if(!f)return fail(c);
        if(fseek(f,0,SEEK_END)){fclose(f);return fail(c);}
        long n=ftell(f);if(n<=0||n>8*1024*1024||fseek(f,0,SEEK_SET)){fclose(f);return fail(c);}
        uint8_t*b=malloc((size_t)n);if(!b){fclose(f);return fail(c);}
        bool read=fread(b,1,(size_t)n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f);
        bool closed=fclose(f)==0;MarvelCookedBytes v={b,(size_t)n};
        if(!read||!closed||!hash(v,c->static_texture.source_sha)){free(b);return fail(c);}c->raw_static=v;
    }
    *out=c->raw_static;*gen=c->generation;return raw_owns(c,k,*out,*gen);
}
static bool decoded(MarvelCookedBytes k,MarvelCookedBytes*out){
    const size_t capacity=64*1024;
    uint8_t*b=malloc(capacity),window[4096];char path[256];
    if(!b)return false;
    MarvelXboxOwnedFiles f={.compressed_limit=capacity};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&f);
    MarvelCookedBytes v={0};
    if(marvel_cooked_open_typed(k,&ops,path,sizeof path,b,capacity,window,sizeof window,&v)!=MARVEL_COOKED_CONTENT_OK||
       !v.size||v.data!=b){free(b);return false;}
    uint8_t*p=realloc(b,v.size);if(p)v.data=p;*out=v;return true;
}
bool marvel_stage01_native_logo_content_prepare(MarvelStage01NativeLogoContent*c,
    const char*am,const uint8_t ah[32],const char*tm,const uint8_t th[32],uint64_t g){
    if(!c||c->phase||c->prepared||c->failed||!g)return false;
    c->generation=g;c->phase=1;MarvelCookedBytes v={0};
    if(!manifest(am,ah,&v))return fail(c);
    bool ok=marvel_retained_anim_manifest_read(&c->masters,v);free((void*)v.data);
    if(!ok||c->masters.count!=2)return fail(c);
    /* Original actual source classes use same Context ContentManager only
     * when reached; independently verified immutable source preflight may
     * retain their data/metadata, never pretend source Init occurred. */
    c->phase=2;
    for(size_t i=0;i<2;i++){
        MarvelCookedBytes k=key(marvel_source_original_logos[i].path);
        if(!decoded(k,&c->decoded[i])||!marvel_retained_anim_load_paged(&c->masters,k,c->decoded[i],g))return fail(c);
        const MarvelRetainedAnimAsset*a=marvel_retained_anim_read_paged(&c->masters,k);
        if(!a||!a->parsed.hdr||a->parsed.hdr->animCount!=1||a->parsed.hdr->msgCount)return fail(c);
        c->loaded++;
    }
    if(!marvel_frontend_retained_anim_prepare(&c->animations,&c->masters,c,owns_anim,2))return fail(c);
    c->phase=3;
    if(!manifest(tm,th,&v))return fail(c);
    ok=marvel_native_logo_texture_prepare(&c->static_texture,v,g);free((void*)v.data);
    if(!ok||c->static_texture.width!=964||c->static_texture.height!=253)return fail(c);
    c->static_source=(MarvelControllerOriginalContent){c,raw_read,raw_owns};
    c->phase=4;c->prepared=true;return true;
}
bool marvel_stage01_native_logo_content_bind(MarvelStage01NativeLogoContent*c,
    const MarvelStage01NativeLogoVisualOps*o,uint64_t id,uint64_t*serial){
    if(!c||!c->prepared||c->failed||c->phase!=4)return fail(c);
    if(!marvel_stage01_native_logo_visual_prepare(&c->visual,o,&c->animations,&c->static_texture,&c->static_source,id,serial))return fail(c);
    c->phase=5;return true;
}
typedef struct Retirement {
    MarvelStage01NativeLogoContent*c;void*authority;uint64_t frame;
    bool (*owns)(void*,const MarvelStage01NativeLogoContent*,uint64_t);
} Retirement;
static bool owns_static_retired(void*ctx,const MarvelNativeLogoTextureOwner*t,uint64_t frame){
    Retirement*r=ctx;return t==&r->c->static_texture&&frame==r->frame&&r->owns(r->authority,r->c,frame);
}
bool marvel_stage01_native_logo_content_retire(MarvelStage01NativeLogoContent*c,
    void*a,uint64_t frame,bool(*owns)(void*,const MarvelStage01NativeLogoContent*,uint64_t)){
    if(!c||!c->prepared||c->failed||c->phase!=5||c->visual.prepared||c->visual.animated_owned||
       !frame||!owns||!owns(a,c,frame))return fail(c);
    Retirement r={c,a,frame,owns};
    if(c->static_texture.live){if(!marvel_native_logo_texture_retire(&c->static_texture,&r,frame,owns_static_retired))return fail(c);}
    else if(!marvel_native_logo_texture_release_unloaded(&c->static_texture))return fail(c);
    if(!marvel_frontend_retained_anim_finish(&c->animations)||!marvel_retained_anim_owner_release_checked(&c->masters))return fail(c);
    for(size_t i=0;i<2;i++)free((void*)c->decoded[i].data);
    free((void*)c->raw_static.data);memset(c,0,sizeof *c);return true;
}
