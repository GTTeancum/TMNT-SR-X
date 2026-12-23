#include "marvel_stage01_audio_catalog_preflight.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <string.h>
static bool auth(void*ctx,uint64_t generation,MarvelCookedBytes m,MarvelCookedBytes settings)
{
    MarvelStage01AudioCatalogPreflight*p=ctx;uint8_t sha[32];
    if(!p||generation!=p->generation||m.data!=p->manifest.data||m.size!=p->manifest.size||
       settings.data!=p->settings.data||settings.size!=p->settings.size)return false;
    marvel_source_sha256(m.data,m.size,sha);return !memcmp(sha,p->expected_sha,32);
}
static bool digest(const char*s,uint8_t out[32])
{
    if(!s||strlen(s)!=64)return false;
    for(unsigned i=0;i<32;++i){unsigned n=0;for(unsigned j=0;j<2;++j){
        char c=s[i*2+j];if(c>='0'&&c<='9')n=n*16u+(unsigned)(c-'0');
        else if(c>='a'&&c<='f')n=n*16u+(unsigned)(c-'a'+10);else return false;}out[i]=(uint8_t)n;}
    return true;
}
bool marvel_stage01_audio_catalog_preflight(MarvelStage01AudioCatalogPreflight*p,uint64_t*serial,
    uint8_t*stream,size_t stream_capacity,char*path,size_t path_capacity,const char*sha)
{
    if(!p||p->accepted||p->generation||!serial||*serial==UINT64_MAX||!digest(sha,p->expected_sha))return false;
    p->generation=++*serial;
    static const char key[]="Audio/SoundsSettings";
    MarvelXboxOwnedFiles f={.compressed_limit=256u*1024u};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&f);
    if(marvel_cooked_open_typed((MarvelCookedBytes){(const uint8_t*)key,sizeof key-1u},&ops,
        path,path_capacity,p->settings_storage,sizeof p->settings_storage,stream,stream_capacity,&p->settings)!=MARVEL_COOKED_CONTENT_OK)return false;
    size_t bytes=0;void*m=dataReadFile("manifest/OriginalAudio.maud",&bytes);
    if(!m||!bytes)return false;p->manifest=(MarvelCookedBytes){m,bytes};
    p->accepted=marvel_original_audio_catalog_admit(&p->catalog,p->manifest,p->settings,p->generation,
        p->offsets,sizeof p->offsets/sizeof p->offsets[0],auth,p);
    return p->accepted;
}
