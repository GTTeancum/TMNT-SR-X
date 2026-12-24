#include "marvel_stage01_frontend_scope_disc_owner.h"
#include "marvel_owned_files.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <xboxkrnl/xboxkrnl.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,s?strlen(s):0};}
static bool normalize(MarvelCookedBytes k,char out[160]){
    if(!k.data||!k.size||k.size>=160)return false;
    size_t part=0;
    for(size_t i=0;i<=k.size;++i){
        uint8_t c=i==k.size?0:k.data[i];if(i<k.size&&!c)return false;
        if(c=='\\'||c=='/'||!c){
            size_t n=i-part;
            if(!n||(n==1&&k.data[part]=='.')||(n==2&&k.data[part]=='.'&&k.data[part+1]=='.'))return false;
            out[i]=c?'/':0;part=i+1;
        }else if(c<32||c>=127||c==':'||c=='*'||c=='?'||c=='"'||c=='<'||c=='>'||c=='|')return false;
        else out[i]=(char)c;
    }
    return true;
}
static MarvelFrontendScopeDiscFile *find(MarvelFrontendScopeDiscOwner*o,MarvelCookedBytes k){
    char path[160];if(!o||!normalize(k,path))return NULL;
    for(size_t i=0;i<o->count;++i)if(!strcmp(o->files[i].key,path))return o->files+i;
    return NULL;
}
bool marvel_frontend_scope_disc_owns(void*ctx,MarvelCookedBytes k,MarvelCookedBytes bytes,uint64_t gen){
    MarvelFrontendScopeDiscOwner*o=ctx;MarvelFrontendScopeDiscFile*f=find(o,k);
    /* Source immutable owned bytes: exact object and generation, not
     * a borrowed pointer into temporary parser scratch. Source digest
     * is captured at original strict file read. */
    return o&&!o->failed&&gen==o->generation&&f&&f->bytes.data==bytes.data&&f->bytes.size==bytes.size&&bytes.data&&bytes.size;
}
bool marvel_frontend_scope_disc_owns_cstr(void*ctx,const char*k,MarvelCookedBytes b,uint64_t gen){return k&&marvel_frontend_scope_disc_owns(ctx,key(k),b,gen);}
bool marvel_frontend_scope_disc_read(void*ctx,MarvelCookedBytes k,size_t capacity,MarvelCookedBytes*out){
    MarvelFrontendScopeDiscOwner*o=ctx;
    if(!o||!o->generation||o->failed||!out||!capacity||capacity>4*1024*1024)return false;
    MarvelFrontendScopeDiscFile*f=find(o,k);if(f){if(f->bytes.size>capacity)return false;*out=f->bytes;return true;}
    if(o->count>=128)return false;
    f=o->files+o->count;if(!normalize(k,f->key))return false;
    uint8_t*b=malloc(capacity);if(!b)return false;
    MarvelXboxOwnedFiles file={.compressed_limit=capacity};MarvelCookedFileOps op=marvel_xbox_owned_file_ops(&file);
    MarvelCookedBytes v={0};
    if(marvel_cooked_open_typed(k,&op,o->path,sizeof o->path,b,capacity,o->window,sizeof o->window,&v)!=MARVEL_COOKED_CONTENT_OK||
        !v.size||v.data!=b){free(b);return false;}
    uint8_t*exact=realloc(b,v.size);if(exact)v.data=exact;
    f->bytes=v;marvel_source_sha256(v.data,v.size,f->sha256);
    ++o->count;*out=v;return true;
}
static bool digest(const char*hex,uint8_t out[32]){
    if(!hex||strlen(hex)!=64)return false;
    for(size_t i=0;i<32;++i){
        int x=0;for(size_t j=0;j<2;++j){char c=hex[2*i+j];unsigned k;
            if(c>='0'&&c<='9')k=(unsigned)(c-'0');else if(c>='a'&&c<='f')k=(unsigned)(c-'a'+10);else return false;
            x=x*16+(int)k;
        }out[i]=(uint8_t)x;
    }
    return true;
}
static bool read_language(uint32_t*native,int*out){
    ULONG type=0,value=0,bytes=0;
    if(!native||!out||!NT_SUCCESS(ExQueryNonVolatileSetting(XC_LANGUAGE,&type,&value,sizeof value,&bytes))||bytes!=sizeof value)return false;
    /* Same original scoped platform language mapping as title native
     * proof, read actual kernel EEPROM setting, never write. */
    static const char*const labels[]={"","en","ja","de","fr","sp","it","kr","zh-hant","pt-br"};
    int i=marvel_original_loc_os_index(key(value<sizeof labels/sizeof labels[0]?labels[value]:""));
    if(i<0||i>=MARVEL_ORIGINAL_LANGUAGE_COUNT)return false;
    *native=value;*out=i;return true;
}
bool marvel_frontend_scope_disc_language(void*ctx,const MarvelOriginalLocOwner*l,int*out){
    MarvelFrontendScopeDiscOwner*o=ctx;uint32_t native;int lang;
    if(!o||!o->ready||o->failed||l!=&o->locale||!out||!marvel_original_loc_source_closure(l)||
        !read_language(&native,&lang)||native!=o->native_language||lang!=o->source_language)return false;
    *out=lang;return true;
}
bool marvel_frontend_scope_disc_prepare(MarvelFrontendScopeDiscOwner*o,uint64_t*serial,const char*manifest,const char*sha){
    uint8_t expected[32],actual[32];
    if(!o||o->phase||o->ready||o->failed||!serial||*serial==UINT64_MAX||!manifest||strncmp(manifest,"manifest/",9)||!digest(sha,expected))return false;
    o->phase=1;o->generation=++*serial;
    size_t n=0;void*b=dataReadFile(manifest,&n);
    if(!b||!n){free(b);goto fail;}
    marvel_source_sha256(b,n,actual);
    bool ok=!memcmp(expected,actual,32)&&marvel_retained_anim_manifest_read(&o->animation_masters,(MarvelCookedBytes){b,n});
    free(b);if(!ok||!o->animation_masters.count||o->animation_masters.count>80)goto fail;
    o->phase=2;
    for(size_t i=0;i<o->animation_masters.count;++i){
        MarvelCookedBytes k=key(o->animation_masters.assets[i].source_key),payload;
        /* Source metadata is retained, actual native sheet hashes admitted,
         * but no physical GPU sheet allocation until original control draw. */
        if(!marvel_frontend_scope_disc_read(o,k,2*1024*1024,&payload)||
            !marvel_retained_anim_load_paged(&o->animation_masters,k,payload,o->generation))goto fail;
        ++o->loaded_animations;
    }
    if(!marvel_frontend_retained_anim_prepare(&o->animations,&o->animation_masters,o,marvel_frontend_scope_disc_owns,192))goto fail;
    o->phase=3;
    for(unsigned i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;++i){
        MarvelCookedBytes payload;
        if(!marvel_frontend_scope_disc_read(o,key(marvel_original_loc_languages[i].source_key),1024*1024,&payload)||
            !marvel_original_loc_load(&o->locale,i,payload,o->generation))goto fail;
        ++o->loaded_localizations;
    }
    if(!marvel_original_loc_source_closure(&o->locale)||!read_language(&o->native_language,&o->source_language))goto fail;
    o->data=(MarvelFrontendScopeDataOps){.ctx=o,.read_source=marvel_frontend_scope_disc_read,
        .owns_source=marvel_frontend_scope_disc_owns,.animation_masters=&o->animation_masters};
    o->phase=4;o->ready=true;return true;
fail:o->failed=true;return false;
}
