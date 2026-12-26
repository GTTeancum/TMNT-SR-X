/* Existing authorized source audio input/owner qualification only.
 * No native endpoint initialization, queueing, waveform output or playback.
 * argv: current private PCM root, exact already-decoded original
 * SoundSettings, exact already-decoded original MenuSettings. */
#include "cooked_boot_settings.h"
#include "marvel_original_audio_description_source.h"
#include "marvel_original_audio_layers.h"
#include "marvel_stage01_product_level_format.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef VERIFY_POPUP_PAUSE_ZERO_OWNER
#include "marvel_original_audio_init_owner.h"
#endif
static const char *root;
void dataPath(const char*key,char*out,size_t cap)
{int n=snprintf(out,cap,"%s/%s",root,key);assert(n>0&&(size_t)n<cap);}
static MarvelCookedBytes read_file(const char*path){
 FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));return(MarvelCookedBytes){b,(size_t)n};
}
static unsigned hex(char c){return c<='9'?(unsigned)(c-'0'):(unsigned)(c-'a'+10);}
static bool digest(MarvelCookedBytes b,const char*s){
 uint8_t h[32];marvel_product_sha256(b.data,b.size,h);for(unsigned i=0;i<32;i++)if(h[i]!=(hex(s[i*2])<<4|hex(s[i*2+1])))return false;return true;
}
static MarvelCookedBytes load(const char*name,const char*sha){
 char path[512];dataPath(name,path,sizeof path);MarvelCookedBytes b=read_file(path);assert(digest(b,sha));return b;
}
static bool cat_auth(void*u,uint64_t gen,MarvelCookedBytes m,MarvelCookedBytes settings){
 (void)u;return gen==1&&digest(m,"df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997")&&
 digest(settings,"8b0aa4fbe27325560d2adf5bcd3ed2cdd26cb630434bf3cbf6086e8aa16e9195");
}
static bool id_auth(void*u,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes b){
 return u==c&&digest(b,"53f835e92af2fe8224e7194ce9295d56d39ec75edea587e74e3f42177b28a1b8");
}
static bool desc_auth(void*u,const MarvelOriginalAudioIdentityOrder*c,MarvelCookedBytes b){
 return u==c&&digest(b,"a5db1f4ec45919885b7a9673d17cf9cc7ec3ee53d726e355b931dd4365820a3f");
}
static bool layer_auth(void*u,uint64_t gen,MarvelCookedBytes b){
 (void)u;return gen==1&&digest(b,"b3d5bac95327e424c3779ea21e0b2df65183887ba3db321b6aad0986280cd3a7");
}
#ifdef VERIFY_POPUP_PAUSE_ZERO_OWNER
/* Explicit source-data-only host guard fixture; this is NOT an initialized
 * real AppOwner or actual endpoint. No Audio.Init or playback call occurs. */
static bool fixture_manager(void*u,const MarvelOriginalAudioInitOwner*o,uint64_t generation,MarvelCookedBytes engine){
 return u==o&&generation==1&&engine.data==o->engine_source.data&&engine.size==o->engine_source.size;
}
static void verify_pause_zero_host_fixture(const MarvelOriginalAudioDescriptionSource*d,const MarvelOriginalAudioCatalog*c,MarvelCookedBytes engine,const MarvelCookedBytes names[3]){
 static MarvelOriginalAudioSourceInstance rows[MARVEL_ORIGINAL_PUBLIC_EVENTS];
 MarvelCookedBootEngineSettings es={0};assert(marvel_cooked_boot_engine_settings(engine,&es));
 MarvelOriginalAudioInitOwner o={0};MarvelOriginalAudioInitOps ops={.ctx=&o,.owns_actual_source_manager=fixture_manager};
 o.descriptions=d;o.engine_source=engine;o.generation=1;o.prepared=true;o.ops=&ops;o.instances=rows;o.capacity=MARVEL_ORIGINAL_PUBLIC_EVENTS;
 atomic_init(&o.failed_ready,0);atomic_init(&o.manager_ready,1);atomic_init(&o.source_initialized,1);
 atomic_init(&o.published_events,MARVEL_ORIGINAL_PUBLIC_EVENTS);atomic_init(&o.published_sfx,MARVEL_ORIGINAL_SFX_EVENTS);
 for(size_t i=0;i<d->event_count;i++){
    MarvelOriginalAudioSourceDescription x;assert(marvel_original_audio_description_source_event(d,i,&x));
    rows[i]=(MarvelOriginalAudioSourceInstance){.source_name=x.identity.name,.ordinal=(uint32_t)i,.category_index=x.identity.source_category_index,
       .native_handle=x.identity.opaque_handle,.callback_mask=(x.identity.kind&1)?0:2080,.duration=(float)x.length_ms/1000.f,
       .parameter_slot=x.parameter_slot,.initialized=true,.game_sound_instance=true,.parse_info_complete=true,
       .is_music=(x.identity.kind&1)!=0,.is_vo=(x.identity.kind&2)!=0,.is_loop=!x.properties.oneshot};
 }
 MarvelOriginalAudioSourceGlobal*pause=NULL;
 for(size_t i=0;i<d->parameter_count;i++){
    MarvelOriginalAudioSourceParameter p;assert(marvel_original_audio_description_source_parameter(d,i,&p));
    if((p.bank_mask&1)&&(p.source_flags&1)){assert(o.global_count<8);MarvelOriginalAudioSourceGlobal*g=o.globals+o.global_count++;
       *g=(MarvelOriginalAudioSourceGlobal){p,p.default_value};if(marvel_cooked_string_equals(p.name,"Pause"))pause=g;}
 }
 assert(o.global_count==8&&pause);
 for(unsigned i=0;i<3;i++){
    int32_t h=-1,ix=-1;MarvelOriginalAudioEvent e;const MarvelOriginalAudioSourceInstance*x=NULL;
    assert(marvel_original_audio_find_event(c,names[i],false,&h)&&marvel_original_audio_event_by_handle(c,h,&e)&&
       marvel_original_audio_init_find_current_sfx_bytes(&o,e.name,&ix)&&marvel_original_audio_init_current_sfx(&o,ix,&x)&&
       marvel_original_audio_init_popup_pause_zero(&o,&e));
    pause->value=.25f;assert(!marvel_original_audio_init_popup_pause_zero(&o,&e));pause->value=0.f;
    rows[x->ordinal].duration=1.f;assert(!marvel_original_audio_init_popup_pause_zero(&o,&e));rows[x->ordinal].duration=0.f;
    MarvelOriginalAudioEvent bad=e;bad.guid[0]^=1;assert(!marvel_original_audio_init_popup_pause_zero(&o,&bad));
    atomic_store(&o.manager_ready,0);assert(!marvel_original_audio_init_popup_pause_zero(&o,&e));atomic_store(&o.manager_ready,1);
 }
 puts("Isolated source-data host Pause0 guard accepted exact three descriptors; nonzero Pause, wrong duration/GUID, unready source rejected. No source worker or playback.");
}
#endif
int main(int argc,char**argv){
#ifdef VERIFY_POPUP_PAUSE_ZERO_OWNER
 assert(argc==5);
#else
 assert(argc==4);
#endif
 root=argv[1];
 MarvelCookedBytes menu=read_file(argv[3]),settings=read_file(argv[2]);
 assert(digest(menu,"91ad9dcacfd2a83695bc805efe5738ea54fd282b7cd4703169aad758483e0445"));
 MarvelCookedBootMenuSettings m={0};assert(marvel_cooked_boot_menu_settings(menu,&m));
 MarvelCookedBytes maud=load("manifest/OriginalAudio.maud","df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997");
 MarvelCookedBytes maio=load("manifest/OriginalAudioIdentity.maio","53f835e92af2fe8224e7194ce9295d56d39ec75edea587e74e3f42177b28a1b8");
 MarvelCookedBytes madp=load("manifest/OriginalAudioDescription.madp","a5db1f4ec45919885b7a9673d17cf9cc7ec3ee53d726e355b931dd4365820a3f");
 MarvelCookedBytes mly=load("manifest/OriginalAudioLayers.mly","b3d5bac95327e424c3779ea21e0b2df65183887ba3db321b6aad0986280cd3a7");
 static uint32_t offsets[65536];MarvelOriginalAudioCatalog c={0};
 static MarvelOriginalAudioIdentityOrder identities;MarvelOriginalAudioDescriptionSource descriptions={0};MarvelOriginalLayerCatalog layers={0};
 assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat_auth,NULL));
 assert(marvel_original_audio_identity_order_admit(&identities,&c,maio,&c,id_auth)&&
        marvel_original_audio_description_source_admit(&descriptions,&identities,madp,&identities,desc_auth)&&
        marvel_original_layer_catalog_admit(&layers,&c,mly,layer_auth,NULL));
 const char*names[]={"SFX/UI/CursorMove_Vertical","SFX/UI/Confirm","SFX/UI/Exit"};
 MarvelCookedBytes n[]={m.cursor_move,m.menu_confirm,m.menu_exit};
 const uint8_t ids[][16]={{0xaa,0x7a,0xe7,0x2a,0xcd,0xed,0x5b,0x4a,0x99,0xa8,0xff,0xd9,0x86,0x2c,0xe7,0xa5},
 {0x9c,0x80,0xd3,0xbc,0x7f,0x6b,0xa5,0x4e,0x9e,0xfd,0xcb,0x38,0x32,0xd9,0xe2,0xa7},
 {0x9a,0x57,0x70,0x2e,0x7b,0xf6,0x19,0x41,0xac,0xe7,0x13,0x4c,0x5a,0x1d,0xce,0xa0}};
 const uint8_t pause_guid[]={0xfc,0x57,0x44,0xba,0x7e,0x99,0xa9,0x42,0x87,0x5c,0xd7,0x14,0x58,0xe2,0x9d,0x60};
 for(unsigned i=0;i<3;i++){
    assert(marvel_cooked_string_equals(n[i],names[i]));int32_t h=-1,ix=-1;MarvelOriginalAudioEvent e;MarvelOriginalAudioPlan plan;MarvelOriginalLayerPlan lp;
    assert(marvel_original_audio_find_event(&c,n[i],false,&h)&&h>0&&marvel_original_audio_event_by_handle(&c,h,&e)&&
       e.bank==2&&e.kind==0&&!memcmp(e.guid,ids[i],16)&&e.chance==1.f&&!e.cooldown&&!e.plan&&
       !marvel_original_audio_read_plan(&c,&e,&plan)&&!marvel_original_layer_find(&layers,n[i],&lp));
    assert(marvel_original_audio_identity_find_sfx(&identities,n[i],&ix)&&ix>=0);
    MarvelOriginalAudioSourceDescription d;MarvelOriginalAudioSourceParameter p,g;
    assert(marvel_original_audio_description_source_sfx(&descriptions,ix,&d)&&d.identity.opaque_handle==h&&
       d.identity.raw_flags==0x1c41&&d.properties.oneshot&&!d.properties.is3d&&!d.properties.stream&&
       !d.timeline_ticks&&!d.length_ms&&d.parameter_slot>=0&&
       marvel_original_audio_description_source_event_parameter(&descriptions,&d,0,&p)&&
       marvel_original_audio_description_source_global(&descriptions,p.name,&g));
    assert(!memcmp(p.guid,pause_guid,16)&&!memcmp(g.guid,p.guid,16)&&marvel_cooked_string_equals(p.name,"Pause")&&
       p.source_flags==1&&p.type==0&&p.minimum==0.f&&p.maximum==1.f&&p.default_value==0.f&&p.source_values[4]==3.f&&p.bank_mask==5);
    printf("%s source SFX index %d native opaque handle %d, exact oneshot length0, Pause global default0/seek3; NO current scalar/layer plan.\n",names[i],ix,h);
 }
 /* Only two already-authorized native PCM members needed by the Confirm
  * source graph exist in the current verified layered cache. Inspect the
  * same retained source proofs, NOT a substituted existing event. */
 const uint32_t sub[]={181,1962};const uint32_t frames[]={2400,38400};const uint32_t channels[]={1,2};const uint32_t extent[]={4844,153644};
 const char*sha[]={"cf6f4b2bfa8006bc90897ca94d57369f1020b7bce2689584f8199a95daaa87b5","ab8db64e8dd23fcbe4879d33666d5dda09df1efd632c03c977f95153cc03b63d"};
 const uint8_t wave[][16]={{0x08,0xf3,0x4d,0xf3,0x40,0xd6,0xf5,0x4d,0x8c,0xeb,0xb7,0x63,0xff,0x61,0xe6,0x02},
 {0x5c,0x96,0xaa,0xdd,0x1b,0xc7,0x97,0x43,0x87,0xb3,0xde,0x5d,0x9c,0x46,0x81,0xdd}};
 for(unsigned i=0;i<2;i++){
    bool found=false;
    for(size_t k=0;k<layers.count;k++){MarvelOriginalLayerPlan lp;assert(marvel_original_layer_plan_at(&layers,k,&lp));
       for(size_t j=0;j<lp.direct+lp.alternatives;j++){MarvelOriginalLayerRow row;assert(marvel_original_layer_read_row(&layers,&lp,j,&row));
         if(row.subsound!=sub[i])continue;
         assert(!memcmp(row.waveform,wave[i],16)&&row.pcm.frames==frames[i]&&row.pcm.channels==channels[i]&&row.pcm.sample_rate==48000&&row.pcm.extent==extent[i]);
         char path[512];dataPath(row.pcm.key,path,sizeof path);MarvelCookedBytes file=read_file(path);assert(digest(file,sha[i]));
         assert(file.size==extent[i]);free((void*)file.data);
         MarvelOriginalPcmResident resident={0};
         assert(marvel_original_pcm_resident_load(&resident,&row.pcm,extent[i])&&marvel_original_pcm_resident_matches(&resident,&row.pcm));
         MarvelOriginalPcmProof bad=row.pcm;bad.sha256[0]^=1;assert(!marvel_original_pcm_resident_matches(&resident,&bad));
         marvel_original_pcm_resident_release(&resident);
         assert(!marvel_original_pcm_resident_load(&resident,&bad,extent[i]));
         found=true;
       }
    }assert(found);printf("Actual existing SFX subsound %u: exact retained WAV proof %u frames, %u channels; native resident loader accepted/wrong hash rejected (no queue or playback).\n",sub[i],frames[i],channels[i]);
 }
#ifdef VERIFY_POPUP_PAUSE_ZERO_OWNER
 MarvelCookedBytes engine=read_file(argv[4]);verify_pause_zero_host_fixture(&descriptions,&c,engine,n);free((void*)engine.data);
#endif
 free((void*)menu.data);free((void*)settings.data);free((void*)maud.data);free((void*)maio.data);free((void*)madp.data);free((void*)mly.data);return 0;
}
