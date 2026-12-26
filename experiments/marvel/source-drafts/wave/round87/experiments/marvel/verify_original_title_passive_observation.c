/* Host only: real SDL worker/mutex + actual native mixer logic with explicit
 * logical test endpoint, original user-provided retained PCM. No physical
 * guest/device, no source Main/Play occurrence claim; no audio file output. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_title_producer.h"
#include "marvel_stage01_product_level_format.h"
#include <SDL.h>
#include <assert.h>
#include <stdlib.h>
static const char*root;static bool authority=true;
static MarvelOriginalFrontendAudio f;
static MarvelOriginalTitleProducer producer;
static MarvelOriginalAudioCatalog c;
static SDL_mutex*source_lock;
void dataPath(const char*k,char*out,size_t n){int x=snprintf(out,n,"%s/%s",root,k);assert(x>0&&(size_t)x<n);}
static MarvelCookedBytes file(const char*path){
 FILE*a=fopen(path,"rb");assert(a&&!fseek(a,0,SEEK_END));long n=ftell(a);assert(n>0&&!fseek(a,0,SEEK_SET));
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,a)==(size_t)n&&!fclose(a));return(MarvelCookedBytes){b,(size_t)n};}
static bool digest(MarvelCookedBytes b,const char*s){
 uint8_t h[32];marvel_product_sha256(b.data,b.size,h);char actual[65];for(unsigned i=0;i<32;i++)snprintf(actual+2*i,3,"%02x",h[i]);return !strcmp(actual,s);}
static bool cat_auth(void*u,uint64_t g,MarvelCookedBytes m,MarvelCookedBytes settings){
 return u==&c&&g==1&&digest(m,"df577e55995dfcd6f45dc2cc2c6d97b94672d4f3de0885dd074baf86443cd997")&&
 digest(settings,"8b0aa4fbe27325560d2adf5bcd3ed2cdd26cb630434bf3cbf6086e8aa16e9195");}
static bool file_owner(void*u,const MarvelOriginalPcmProof*p,FILE*opened){return authority&&u==&f.music&&p==&f.music.variant.pcm&&opened==f.music_files[0].file;}
static bool channel_owner(void*u,uint64_t g,int ch){return authority&&u==&f.music&&g==1&&ch==2;}
static MarvelOriginalPcmFileLease*borrow(void*u,const MarvelOriginalPcmProof*p){return authority&&u==&f.music&&p==&f.music.variant.pcm?&f.music_files[0]:NULL;}
static bool owns_file(void*u,const MarvelOriginalPcmFileLease*l,const MarvelOriginalPcmProof*p){return authority&&u==&f.music&&l==&f.music_files[0]&&marvel_original_pcm_file_lease_matches(l,p);}
static void stage(void){
 MarvelOriginalScopedMusic*m=&f.music;
 m->pcm_ops=(MarvelOriginalPcmOps){.ctx=m,.verify_actual_file=file_owner,.owns_channel=channel_owner,.borrow_file_lease=borrow,.owns_file_lease=owns_file};
 assert(marvel_original_pcm_open_title_loop(&m->stream,&m->variant.pcm,&m->pcm_ops,2,1,1));
 m->active=true;f.current_music=m;assert(m->stream.title_pcm_reserve_extent==524288&&m->stream.submitted_serial==4);
}
static void stop_join(bool failed){
 assert(!SDL_LockMutex(source_lock));assert(marvel_original_title_producer_stop_locked(&producer));assert(!SDL_UnlockMutex(source_lock));
 assert(marvel_original_title_producer_join_stopped(&producer)!=failed);assert(!producer.thread&&!producer.pin.stream&&!f.title_producer_attached);
}
static void wait_for(SDL_atomic_t*a,int n){
 Uint32 start=SDL_GetTicks();while(SDL_AtomicGet(a)<n&&SDL_GetTicks()-start<5000u)SDL_Delay(1);
 assert(SDL_AtomicGet(a)>=n);
}
int main(int argc,char**argv){
 assert(argc==3);root=argv[1];assert(SDL_Init(SDL_INIT_TIMER)==0);source_lock=SDL_CreateMutex();assert(source_lock);
 char path[512];dataPath("manifest/OriginalAudio.maud",path,sizeof path);MarvelCookedBytes maud=file(path),settings=file(argv[2]);
 static uint32_t offsets[65536];assert(marvel_original_audio_catalog_admit(&c,maud,settings,1,offsets,65536,cat_auth,&c));
 MarvelOriginalScopedMusic*m=&f.music;int32_t h;const char*name="MUS/Menus/MainMenu";
 assert(marvel_original_audio_find_event(&c,(MarvelCookedBytes){(const uint8_t*)name,strlen(name)},true,&h)&&
   marvel_original_audio_event_by_handle(&c,h,&m->event)&&marvel_original_audio_read_plan(&c,&m->event,&m->plan)&&
   marvel_original_audio_read_variant(&c,&m->event,&m->plan,0,&m->variant));
 m->catalog=&c;m->ops=&f.music_ops;m->channel=2;m->shared_backend=true;m->requested_loop=true;strcpy(m->requested_name,name);
 f.catalog=&c;f.backend=f.prepared=true;f.voice_mask=1u<<2;f.music_file_count=4; /* structural fixture, only exact title file read */
 assert(marvel_original_pcm_file_lease_load(&f.music_files[0],&m->variant.pcm)&&tmnxAudioProductEndpointInit(&f)==0);
 assert(!SDL_LockMutex(source_lock));stage();
 MarvelOriginalPcmTitlePin bad={0};
 assert(!marvel_original_pcm_pin_title_native(&m->stream,&producer,1,&bad)); /* wrong endpoint */
 assert(!marvel_original_title_producer_start_locked(&producer,source_lock,&f,2)); /* wrong source epoch */
 authority=false;assert(!marvel_original_title_producer_start_locked(&producer,source_lock,&f,1));authority=true;
 m->variant.pcm.sha256[0]^=1;assert(!marvel_original_title_producer_start_locked(&producer,source_lock,&f,1));m->variant.pcm.sha256[0]^=1;
 m->event.guid[0]^=1;assert(!marvel_original_title_producer_start_locked(&producer,source_lock,&f,1));m->event.guid[0]^=1;
 assert(marvel_original_title_producer_start_locked(&producer,source_lock,&f,1));
 assert(!marvel_original_title_producer_start_locked(&producer,source_lock,&f,1)); /* duplicate rejected */
 assert(!SDL_UnlockMutex(source_lock));wait_for(&producer.services,1);
 assert(SDL_AtomicGet(&producer.status)==2);
 MarvelOriginalTitleSnapshot observed={0};
 assert(!SDL_LockMutex(source_lock));
 assert(marvel_original_title_producer_observe_locked(&producer,&observed)&&observed.pcm.completed_wraps==0&&observed.pcm.playing&&observed.pcm.channel==2);
 assert(!marvel_original_title_producer_observe_locked(&producer,NULL));
 uint64_t prior_generation=producer.generation;producer.generation=2;
 assert(!marvel_original_title_producer_observe_locked(&producer,&observed));producer.generation=prior_generation;
 assert(!SDL_UnlockMutex(source_lock));
 assert(!marvel_original_title_producer_join_stopped(&producer)); /* must stop first, no deadlock */
 /* Source app calls NO foreground PCM update for the entire original
  * source first interval and subsequent loop. Host mixer callback fixture
  * serializes with the real source lock because its TMNX_NDSP_TEST
  * device lock is intentionally absent. Actual guest device lock is independent. */
 dataPath(m->variant.pcm.key,path,sizeof path);FILE*raw=fopen(path,"rb");assert(raw&&!fseek(raw,44,SEEK_SET));
 uint32_t source=0,total=2236235u+200000u;int16_t output[512*2];uint8_t b[4];
 for(uint32_t n=0;n<total;){
    unsigned count=total-n<512u?total-n:512u;
    assert(!SDL_LockMutex(source_lock));render_stereo(output,count);assert(!SDL_UnlockMutex(source_lock));
    for(unsigned i=0;i<count;i++){
      if(source==2236235u){source=67765;assert(!fseek(raw,44+(long)source*4,SEEK_SET));}
      assert(fread(b,1,4,raw)==4);assert(output[2*i]==(int16_t)(b[0]|((uint16_t)b[1]<<8))&&output[2*i+1]==(int16_t)(b[2]|((uint16_t)b[3]<<8)));++source;
    }
    n+=count;
    /* At most one completed block between service opportunities.
     * Wait on real worker receipts, not a foreground queue refill. */
    if(n%32768u==0){
       int services=SDL_AtomicGet(&producer.services);wait_for(&producer.services,services+1);
       assert(SDL_AtomicGet(&producer.status)==2);
    }
 }
 int services=SDL_AtomicGet(&producer.services);wait_for(&producer.services,services+1);
 uint64_t played=0;bool playing=false;
 assert(!SDL_LockMutex(source_lock));
 assert(tmnxAudioReadUnitPCMProgress(2,&played,&playing)&&played==total&&playing&&m->stream.completed_wraps==1&&m->stream.completed_source_frames>2236235u);
 assert(marvel_original_title_producer_observe_locked(&producer,&observed));
 assert(observed.pcm.physical_frames==total&&observed.pcm.completed_wraps==1&&observed.pcm.completed_source_frames>2236235u&&
        observed.pcm.completed_source_frames==m->stream.completed_source_frames&&observed.pcm.completed_cursor==m->stream.completed_cursor&&
        observed.pcm.channel==2&&observed.pcm.playing&&observed.services>0&&observed.refills>4&&!observed.stop&&!observed.joined);
 /* Observe only: repeat under lock cannot change any physical source cursor or DONE receipt in this logical mixer fixture. */
 MarvelOriginalTitleSnapshot again={0};assert(marvel_original_title_producer_observe_locked(&producer,&again));
 assert(again.pcm.physical_frames==observed.pcm.physical_frames&&again.pcm.submitted==observed.pcm.submitted&&again.pcm.completed==observed.pcm.completed&&again.services==observed.services);
 f.current_music=NULL;assert(!marvel_original_title_producer_observe_locked(&producer,&again));f.current_music=m;
 m->variant.pcm.sha256[0]^=1;assert(!marvel_original_title_producer_observe_locked(&producer,&again));m->variant.pcm.sha256[0]^=1;
 assert(!SDL_UnlockMutex(source_lock));assert(SDL_AtomicGet(&producer.refills)>4);
 stop_join(false);assert(SDL_AtomicGet(&producer.joined)==1&&SDL_AtomicGet(&producer.status)==4);
 assert(!SDL_LockMutex(source_lock));
 assert(!marvel_original_title_producer_observe_locked(&producer,&observed)); /* joined producer rejected */
 /* Cannot reattach to previously produced/advanced old stream. */
 assert(!marvel_original_title_producer_start_locked(&producer,source_lock,&f,1));
 marvel_original_pcm_close(&m->stream);assert(!f.music_files[0].borrower[0]&&!f.music_files[0].borrower[1]);
 /* Real stop request while source lock is held and worker cannot yet
  * acquire it. Release before join, no buffer change or startup hang. */
 stage();assert(marvel_original_title_producer_start_locked(&producer,source_lock,&f,1));
 assert(marvel_original_title_producer_stop_locked(&producer));assert(!SDL_UnlockMutex(source_lock));
 assert(marvel_original_title_producer_join_stopped(&producer)&&SDL_AtomicGet(&producer.joined)==2&&SDL_AtomicGet(&producer.services)==0);
 assert(!SDL_LockMutex(source_lock));marvel_original_pcm_close(&m->stream);
 /* Actual worker knows the exact same retained current music and file
  * proof every service. An externally stale current-slot identity must
  * fail before any new physical read; no mutation of the stale source. */
 MarvelOriginalTitleProducer stale={0};stage();
 assert(marvel_original_title_producer_start_locked(&stale,source_lock,&f,1));
 assert(!SDL_UnlockMutex(source_lock));wait_for(&stale.services,1);
 assert(!SDL_LockMutex(source_lock));f.current_music=NULL;assert(!SDL_UnlockMutex(source_lock));
 wait_for(&stale.status,5);assert(!marvel_original_title_producer_join_stopped(&stale));
 assert(SDL_AtomicGet(&stale.joined)==1&&!f.title_producer_attached&&m->stream.submitted_serial==4&&!m->stream.failed);
 assert(!SDL_LockMutex(source_lock));f.current_music=m;marvel_original_pcm_close(&m->stream);
 stage();assert(marvel_original_title_producer_start_locked(&producer,source_lock,&f,1));
 /* Hostile whole-source-lock stall: all four initial blocks really DONE
  * before worker acquires source lock. Worker must fail, never refill a
  * dead voice, restart, or fabricate actual native playback. */
 for(unsigned i=0;i<131072u/512u;i++)render_stereo(output,512);
 assert(!SDL_UnlockMutex(source_lock));wait_for(&producer.status,5);
 assert(SDL_AtomicGet(&producer.status)==5);stop_join(true);
 assert(m->stream.failed&&!m->stream.exhausted&&m->stream.completed_cursor==131072&&m->stream.submitted_serial==4);
 assert(!SDL_LockMutex(source_lock));marvel_original_pcm_close(&m->stream);
 assert(marvel_original_pcm_file_lease_release(&f.music_files[0])&&tmnxAudioProductEndpointExit(&f));
 assert(!SDL_UnlockMutex(source_lock));assert(SDL_AtomicGet(&producer.joined)==3);
 SDL_DestroyMutex(source_lock);SDL_Quit();fclose(raw);free((void*)maud.data);free((void*)settings.data);
 printf("HOST real independent SDL title worker: %u bit-exact original PCM frames and loop with no foreground service; owner/epoch/hash/duplicate/live join and actual drained queue rejected, four actual joins (including stale current-slot). Logical test endpoint only.\n",total);
 return 0;
}
