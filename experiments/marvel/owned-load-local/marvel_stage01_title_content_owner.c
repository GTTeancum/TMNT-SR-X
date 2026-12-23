#include "marvel_stage01_title_content_owner.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <xboxkrnl/xboxkrnl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern FILE *tmnx_fopen(const char *,const char *);
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool normalize(MarvelCookedBytes k,char out[160])
{
    if(!k.data||!k.size||k.size>=160)return false;
    size_t part=0;
    for(size_t i=0;i<=k.size;++i){
        uint8_t c=i==k.size?0:k.data[i];if(i<k.size&&!c)return false;
        if(c=='\\'||c=='/'||!c){
            size_t n=i-part;if(!n||(n==1&&k.data[part]=='.')||(n==2&&k.data[part]=='.'&&k.data[part+1]=='.'))return false;
            out[i]=c?'/':0;part=i+1;
        }else if(c<32||c>=127||c==':'||c=='*'||c=='?'||c=='"'||c=='<'||c=='>'||c=='|')return false;
        else out[i]=(char)c;
    }
    return true;
}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&a.data&&b.data&&!memcmp(a.data,b.data,a.size);}
static bool same_pointer(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size==b.size;}
static MarvelTitleSourceFile *find(MarvelTitleContentOwner*o,MarvelCookedBytes name,bool raw)
{
    char path[160];if(!o||!normalize(name,path))return NULL;
    for(size_t i=0;i<o->count;++i)if(o->files[i].raw==raw&&!strcmp(o->files[i].key,path))return o->files+i;
    return NULL;
}
bool marvel_stage01_title_content_owns(void *ctx,MarvelCookedBytes name,MarvelCookedBytes b,uint64_t generation)
{
    MarvelTitleContentOwner *o=ctx;MarvelTitleSourceFile*f=find(o,name,false);
    return o&&!o->failed&&o->generation==generation&&f&&same_pointer(f->bytes,b);
}
static bool cooked(MarvelTitleContentOwner*o,MarvelCookedBytes name,size_t capacity,MarvelCookedBytes*out)
{
    if(!o||!out||!capacity)return false;
    MarvelTitleSourceFile*f=find(o,name,false);if(f){if(f->released)return false;*out=f->bytes;return true;}
    if(o->count>=MARVEL_TITLE_SOURCE_CAPACITY)return false;
    f=o->files+o->count;if(!normalize(name,f->key))return false;
    uint8_t *b=malloc(capacity);if(!b)return false;
    MarvelXboxOwnedFiles file={.compressed_limit=capacity};
    MarvelCookedFileOps op=marvel_xbox_owned_file_ops(&file);
    MarvelCookedBytes v={0};
    if(marvel_cooked_open_typed(name,&op,o->path,sizeof o->path,b,capacity,o->window,sizeof o->window,&v)!=MARVEL_COOKED_CONTENT_OK||
        !v.size||v.data!=b){free(b);return false;}
    uint8_t* exact=realloc(b,v.size);if(exact)v.data=exact;
    f->bytes=v;marvel_source_sha256(v.data,v.size,f->sha256);f->immutable=true;++o->count;*out=v;return true;
}
static bool original_raw_page(MarvelTitleContentOwner*o,const char *name,MarvelCookedBytes*out)
{
    if(o->count>=MARVEL_TITLE_SOURCE_CAPACITY||!out)return false;
    MarvelTitleSourceFile*f=find(o,key(name),true);if(f){if(f->released)return false;*out=f->bytes;return true;}
    f=o->files+o->count;if(!normalize(key(name),f->key)||(strncmp(f->key,"Fonts/",6)&&strncmp(f->key,"Menu/",5)))return false;
    char path[512];int n=snprintf(path,sizeof path,"D:/Marvel/%s.zxnb",f->key);
    if(n<0||(size_t)n>=sizeof path)return false;
    FILE*file=tmnx_fopen(path,"rb");if(!file)return false;
    if(fseek(file,0,SEEK_END)){fclose(file);return false;}long extent=ftell(file);
    if(extent<=0||extent>8*1024*1024||fseek(file,0,SEEK_SET)){fclose(file);return false;}
    uint8_t*b=malloc((size_t)extent);if(!b){fclose(file);return false;}
    const bool read=fread(b,1,(size_t)extent,file)==(size_t)extent&&!ferror(file);
    const bool closed=fclose(file)==0;
    if(!read||!closed){free(b);return false;}
    f->raw=true;f->bytes=(MarvelCookedBytes){b,(size_t)extent};marvel_source_sha256(b,(size_t)extent,f->sha256);f->immutable=true;++o->count;*out=f->bytes;return true;
}
/* Shared scoped original frontend content owner; exact existing immutable
 * XISO occurrence (raw texture or cooked source) must remain retained. */
bool marvel_stage01_title_content_read_cooked(MarvelTitleContentOwner*o,MarvelCookedBytes name,size_t capacity,MarvelCookedBytes*out)
{return o&&o->prepared&&!o->failed&&cooked(o,name,capacity,out);}
bool marvel_stage01_title_content_raw_owns(void*ctx,const char*name,MarvelCookedBytes b,uint64_t generation)
{
    MarvelTitleContentOwner*o=ctx;MarvelTitleSourceFile*f=find(o,key(name),true);
    return o&&o->prepared&&!o->failed&&generation==o->generation&&f&&!f->released&&f->immutable&&same_pointer(f->bytes,b);
}
bool marvel_stage01_title_content_raw_read(void*ctx,const char*name,MarvelCookedBytes*out,uint64_t*generation)
{
    MarvelTitleContentOwner*o=ctx;if(!o||!name||!out||!generation||!o->prepared||o->failed)return false;
    char normalized[160];if(!normalize(key(name),normalized)||strncmp(normalized,"Menu/",5))return false;
    if(!original_raw_page(o,normalized,out))return false;
    *generation=o->generation;return marvel_stage01_title_content_raw_owns(o,normalized,*out,*generation);
}
static bool font_owns(void *ctx,const char*name,const uint8_t sha[32],bool decoded,uint64_t generation)
{
    MarvelTitleContentOwner*o=ctx;MarvelTitleSourceFile*f=find(o,key(name),!decoded);
    /* The immutable native XISO read-only D:/Marvel actual file visit
     * produced this SHA, before releasing the temporary source buffer.
     * Never infer authority from the hash supplied by the manifest. */
    return o&&!o->failed&&o->generation==generation&&f&&f->immutable&&!memcmp(f->sha256,sha,32);
}
static bool release_source_buffer(MarvelTitleContentOwner*o,MarvelCookedBytes name,bool raw)
{
    MarvelTitleSourceFile*f=find(o,name,raw);
    if(!f||!f->immutable||f->released||!f->bytes.data)return false;
    free((void*)f->bytes.data);f->bytes=(MarvelCookedBytes){0};f->released=true;return true;
}
static bool digest(const char*hex,uint8_t out[32])
{
    if(!hex||strlen(hex)!=64)return false;
    for(unsigned i=0;i<32;++i){unsigned v=0;for(unsigned j=0;j<2;++j){char c=hex[2*i+j];
        if(c>='0'&&c<='9')v=v*16u+(unsigned)(c-'0');else if(c>='a'&&c<='f')v=v*16u+(unsigned)(c-'a'+10);else return false;}out[i]=(uint8_t)v;}
    return true;
}
static bool manifest(const char*name,const char*hex,MarvelCookedBytes*out)
{
    uint8_t wanted[32],actual[32];if(!out||!digest(hex,wanted))return false;size_t n=0;void*b=dataReadFile(name,&n);
    if(!b||!n){free(b);return false;}marvel_source_sha256(b,n,actual);
    if(memcmp(wanted,actual,32)){free(b);return false;}
    *out=(MarvelCookedBytes){b,n};return true;
}
static bool actual_language(MarvelTitleContentOwner *o)
{
    ULONG type=0,value=0,bytes=0;
    if(!NT_SUCCESS(ExQueryNonVolatileSetting(XC_LANGUAGE,&type,&value,sizeof value,&bytes))||bytes!=sizeof value)return false;
    /* Normal Xbox language codes (read real user-authorized EEPROM
     * setting). Unknown source locale uses original LocData default index0.
     * No save, EULA or user options writes. */
    static const char*const languages[]={ "", "en","ja","de","fr","sp","it","kr","zh-hant","pt-br"};
    const char *locale=value<sizeof languages/sizeof languages[0]?languages[value]:"";
    o->native_language=value;o->language=marvel_original_loc_os_index(key(locale));
    return o->language>=0&&o->language<MARVEL_ORIGINAL_LANGUAGE_COUNT;
}
bool marvel_stage01_title_content_lookup(MarvelTitleContentOwner*o,MarvelCookedBytes id,MarvelCookedBytes*out)
{
    if(!o||!o->prepared||!out||o->language<0||o->language>=MARVEL_ORIGINAL_LANGUAGE_COUNT||
        !marvel_original_loc_source_closure(&o->loc))return false;
    const MarvelOriginalLocLanguage*l=o->loc.languages+o->language;
    for(size_t i=0;i<l->count;++i)if(equal(l->rows[i].id,id)){*out=l->rows[i].value;return true;}
    return false;
}
MarvelNativePagedFont *marvel_stage01_title_content_font(MarvelTitleContentOwner*o,MarvelCookedBytes name)
{
    if(!o||!o->prepared)return NULL;
    static const char*const names[]={"NutshellNews","AverageJoe","Groundhog"};
    for(unsigned i=0;i<MARVEL_TITLE_FONT_COUNT;++i)if((!name.size&&i==0)||equal(name,key(names[i])))
        return marvel_native_paged_font_live(o->fonts+i)?o->fonts+i:NULL;
    return NULL;
}
bool marvel_stage01_title_content_prepare(MarvelTitleContentOwner*o,uint64_t*serial,const char*anim_sha,
    const char*const font_sha[MARVEL_TITLE_FONT_COUNT])
{
    if(!o||o->prepared||o->failed||o->generation||!serial||*serial==UINT64_MAX||!font_sha)return false;
    o->generation=++*serial;o->step=1;
    if(!cooked(o,key("Global/EngineSettings"),8192,&o->engine_bytes)||
        !marvel_cooked_boot_engine_settings(o->engine_bytes,&o->engine)||
        !cooked(o,key("Global/MenuSettings"),8192,&o->menu_bytes)||
        !marvel_cooked_boot_menu_settings(o->menu_bytes,&o->menu_settings)||
        !cooked(o,key("Global/RenderPriorities"),8192,&o->priorities))goto fail;
    o->step=2;
    if(!cooked(o,key("Menu/Project/MainMenu"),65536,&o->main_menu_bytes))goto fail;
    o->main_menu=(MarvelFrontendMenu){.nodes=calloc(128,sizeof *o->main_menu.nodes),
        .fields=calloc(4096,sizeof *o->main_menu.fields),.capacity=128,.field_capacity=4096};
    if(!o->main_menu.nodes||!o->main_menu.fields||
        !marvel_cooked_frontend_menu_read(key("Menu\\Project\\MainMenu"),o->main_menu_bytes,&o->main_menu))goto fail;
    o->step=3;
    MarvelCookedBytes m={0};
    if(!manifest("manifest/FrontendAssets.manb",anim_sha,&m)||!marvel_retained_anim_manifest_read(&o->assets,m))goto fail;
    free((void*)m.data);
    for(size_t i=0;i<o->assets.count;++i){
        MarvelCookedBytes a=key(o->assets.assets[i].source_key),bytes={0};
        if(!cooked(o,a,512*1024,&bytes)||!marvel_retained_anim_load(&o->assets,a,bytes,o->generation))goto fail;
        ++o->assets_loaded;
    }
    if(!marvel_frontend_retained_anim_prepare(&o->frontend_assets,&o->assets,o,marvel_stage01_title_content_owns,128))goto fail;
    o->step=4;
    for(unsigned i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;++i){
        MarvelCookedBytes bytes={0};
        if(!cooked(o,key(marvel_original_loc_languages[i].source_key),512*1024,&bytes)||
            !marvel_original_loc_load(&o->loc,i,bytes,o->generation))goto fail;
        ++o->localized_tables;
    }
    if(!marvel_original_loc_source_closure(&o->loc)||!actual_language(o))goto fail;
    o->step=5;o->font_authority=(MarvelNativeFontSourceAuthority){.ctx=o,.still_owns=font_owns};
    MarvelCookedBytes list={0};if(!cooked(o,o->engine.font_list,8192,&list))goto fail;
    static const char*const keys[]={"Fonts/NutshellNewsSettings","Fonts/AverageJoeSettings","Fonts/GroundhogSettings"};
    static const char*const manifests[]={"manifest/TitleNutshellNews.mfnb","manifest/TitleAverageJoe.mfnb","manifest/TitleGroundhog.mfnb"};
    for(size_t i=0;i<MARVEL_TITLE_FONT_COUNT;++i){
        MarvelCookedBytes font={0},fm={0};MarvelNativePagedFont*f=o->fonts+i;
        if(!cooked(o,key(keys[i]),3*1024*1024,&font)||!manifest(manifests[i],font_sha[i],&fm)||
            !marvel_native_paged_font_prepare(f,fm,list,font,o->generation,8*1024*1024))goto fail;
        free((void*)fm.data);
        if(!marvel_native_paged_font_enable_streamed(f,&o->font_authority)||
            !release_source_buffer(o,key(keys[i]),false))goto fail;
        for(size_t page=0;page<f->page_count;++page){
            MarvelCookedBytes raw={0};if(!original_raw_page(o,f->pages[page].source_key,&raw)||
                !marvel_native_paged_font_register_page_streamed(f,page,raw)||
                !release_source_buffer(o,key(f->pages[page].source_key),true))goto fail;
        }
        if(!marvel_native_paged_font_compact_source(f)||!marvel_native_paged_font_init(f))goto fail;
        ++o->fonts_initialized;
    }
    o->step=6;o->prepared=true;return true;
fail:o->failed=true;return false;
}
