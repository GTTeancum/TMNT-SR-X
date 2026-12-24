/* Actual isolated native AudioManager.Init source service worker proof.
 * Original uploaded source metadata and native exact PCM; no source menu,
 * no simulated input/consent, no original normal preloader publication. */
#include <3ds.h>
#include <windows.h>
#include <hal/video.h>
#include <SDL.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include "marvel_stage01_audio_catalog_preflight.h"
#include "marvel_original_audio_init_guest_probe.h"
#include "marvel_source_sha256.h"
#include "cooked_boot_settings.h"
#include "data.h"
volatile uint32_t marvel_smoke_record[64];
static uint8_t stream[4096],engine_bytes[8192],menu_bytes[8192];
static char path[512];
typedef struct Scope {
    MarvelStage01AudioCatalogPreflight catalog;
    MarvelOriginalAudioScalarMix mix;
    MarvelOriginalLayerCatalog layers;
    MarvelOriginalVoiceCurves voices;
    MarvelOriginalAudioIdentityOrder ids;
    MarvelOriginalAudioDescriptionSource descriptions;
    MarvelOriginalAudioInitGuestRecord record;
    MarvelCookedBytes engine,menu,manifest[5];
    uint64_t serial;
    bool exclusive;
} Scope;
static Scope *owner;
static const char *const manifests[]={"manifest/OriginalAudioMix.mvca","manifest/OriginalAudioLayers.mly",
    "manifest/OriginalAudioVoiceCurves.mcv","manifest/OriginalAudioIdentity.maio","manifest/OriginalAudioDescription.madp"};
static const char *const digest[]={
    "30c88032bda82cee0fab8641d94e0b2514ad8bb6836471581e49956eefaca86c",
    "b3d5bac95327e424c3779ea21e0b2df65183887ba3db321b6aad0986280cd3a7",
    "4fd3bda56962243d655c986061efc170d4b4f97044d0a16b459a6c939b1099b6",
    "53f835e92af2fe8224e7194ce9295d56d39ec75edea587e74e3f42177b28a1b8",
    "a5db1f4ec45919885b7a9673d17cf9cc7ec3ee53d726e355b931dd4365820a3f"};
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool sha(MarvelCookedBytes b,const char*s){
    uint8_t wanted[32],h[32];if(!b.data||!b.size||!s||strlen(s)!=64)return false;
    for(unsigned i=0;i<32;i++){unsigned x=0;for(unsigned j=0;j<2;j++){
      char c=s[i*2+j];if(c>='0'&&c<='9')x=x*16+(unsigned)(c-'0');else if(c>='a'&&c<='f')x=x*16+(unsigned)(c-'a'+10);else return false;}
      wanted[i]=(uint8_t)x;}
    marvel_source_sha256(b.data,b.size,h);return !memcmp(wanted,h,32);
}
static bool original(const char*k,uint8_t*b,size_t capacity,const char*hash,MarvelCookedBytes*out){
    MarvelXboxOwnedFiles f={.compressed_limit=256u*1024u};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&f);
    return marvel_cooked_open_typed((MarvelCookedBytes){(const uint8_t*)k,strlen(k)},&ops,path,sizeof path,
        b,capacity,stream,sizeof stream,out)==MARVEL_COOKED_CONTENT_OK&&sha(*out,hash);
}
static bool auth(Scope*s,uint64_t g,MarvelCookedBytes b,unsigned i){
    return s&&s==owner&&s->catalog.accepted&&s->catalog.catalog.accepted&&g==s->catalog.generation&&
      same(b,s->manifest[i])&&sha(b,digest[i]);
}
static bool mix(void*u,uint64_t g,MarvelCookedBytes b){return auth(u,g,b,0);}
static bool layers(void*u,uint64_t g,MarvelCookedBytes b){return auth(u,g,b,1);}
static bool voices(void*u,uint64_t g,MarvelCookedBytes b){return auth(u,g,b,2);}
static bool ids(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){Scope*s=u;return s&&c==&s->catalog.catalog&&auth(s,c->generation,b,3);}
static bool descriptions(void*u,const MarvelOriginalAudioIdentityOrder*i,MarvelCookedBytes b){Scope*s=u;return s&&i==&s->ids&&i->accepted&&auth(s,s->catalog.generation,b,4);}
static bool scoped(void*u,uint64_t generation,MarvelCookedBytes e,MarvelCookedBytes m){
    Scope*s=u;return s&&s==owner&&s->exclusive&&generation==s->catalog.generation&&s->catalog.accepted&&
      s->descriptions.accepted&&same(e,s->engine)&&same(m,s->menu);
}
int main(void){
    volatile uint32_t*w=marvel_smoke_record;w[0]=0x4d415256;w[1]=0x424f4f54;w[2]=1;w[3]=0x41494e31; /* AIN1 */
    XVideoSetMode(640,480,32,REFRESH_DEFAULT);
    owner=calloc(1,sizeof *owner);
    if(!owner||SDL_Init(SDL_INIT_TIMER))goto failed;
    Scope*s=owner;
    if(!original("Global/EngineSettings",engine_bytes,sizeof engine_bytes,"8e79a1131a2efbd793586ad0f23c73a651840edc69fc3871c8e6c849a1bbad24",&s->engine)||
       !original("Global/MenuSettings",menu_bytes,sizeof menu_bytes,"91ad9dcacfd2a83695bc805efe5738ea54fd282b7cd4703169aad758483e0445",&s->menu))goto failed;
    w[2]=2;w[4]=s->engine.size;w[5]=s->menu.size;
    if(!marvel_stage01_audio_catalog_preflight(&s->catalog,&s->serial,stream,sizeof stream,path,sizeof path,
       "df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997")||
       !sha(s->catalog.settings,"8b0aa4fbe27325560d2adf5bcd3ed2cdd26cb630434bf3cbf6086e8aa16e9195"))goto failed;
    w[6]=s->catalog.catalog.event_count;w[7]=s->catalog.settings.size;
    for(unsigned i=0;i<5;i++){
      size_t n=0;void*b=dataReadFile(manifests[i],&n);s->manifest[i]=(MarvelCookedBytes){b,n};
      if(!sha(s->manifest[i],digest[i])){w[2]=10+i;goto failed;}
    }
    w[2]=3;
    const MarvelOriginalAudioCatalog*c=&s->catalog.catalog;
    if(!marvel_original_audio_scalar_admit(&s->mix,c,s->manifest[0],mix,s)||
       !marvel_original_layer_catalog_admit(&s->layers,c,s->manifest[1],layers,s)||
       !marvel_original_voice_curves_admit(&s->voices,c,s->manifest[2],voices,s)||
       !marvel_original_audio_identity_order_admit(&s->ids,c,s->manifest[3],s,ids)||
       !marvel_original_audio_description_source_admit(&s->descriptions,&s->ids,s->manifest[4],s,descriptions))goto failed;
    w[2]=4;s->exclusive=true;
    MarvelOriginalAudioInitGuestOps ops={.ctx=s,.owns_exclusive_scope=scoped,.progress=&w[8]};
    bool ok=marvel_original_audio_init_guest_probe(&s->record,&s->descriptions,&s->mix,&s->layers,&s->voices,s->engine,s->menu,&ops);
    const MarvelOriginalAudioInitGuestRecord*p=&s->record;
    w[9]=p->created;w[10]=p->sfx;w[11]=p->music;w[12]=p->callbacks;
    w[13]=p->settings_rows;w[14]=p->settings_writes;w[15]=p->initial_globals;w[16]=p->bank_visits;w[17]=p->parameters;w[18]=p->worker_id;
    w[19]=(uint32_t)p->logo_before;w[20]=(uint32_t)p->logo_after;w[21]=p->physical_opens;w[22]=p->output_callbacks;w[23]=p->active_voices;
    w[24]=p->source_samples;w[25]=p->source_bytes;w[26]=p->actual_worker_joined;w[27]=p->actual_endpoint;
    w[28]=p->actual_no_play;w[29]=p->retired;w[30]=p->diagnostic_only;
    if(!ok||p->step!=4||!p->actual_worker_joined||!p->actual_endpoint||!p->actual_no_play||!p->retired||
       !p->physical_opens||!p->output_callbacks||!p->diagnostic_only)goto failed;
    s->exclusive=false;w[2]=5;w[1]=0x4c4f4144;while(1)Sleep(1000);
failed:w[1]=0x4641494c;while(1)Sleep(1000);
}
