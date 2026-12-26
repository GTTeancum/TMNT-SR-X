#include "marvel_original_title_producer.h"
#include "ndsp_xbox.h"
#include <SDL_timer.h>
#include <limits.h>
#include <string.h>
/* A native worker stack is explicitly bounded; original audio sample
 * reserve remains exactly 4*32768 stereo PCM16 = 524288 bytes. */
#define TITLE_STACK (64u*1024u)
#define TITLE_POLL_MS 20u
static bool exact(const MarvelOriginalFrontendAudio*f,const MarvelOriginalScopedMusic*m,uint64_t generation)
{
    static const uint8_t guid[16]={0x6c,0x30,0xc4,0xc8,0x33,0xff,0xb2,0x44,0xb6,0x85,0x9e,0x2b,0x1e,0xd9,0x91,0xff};
    return f&&f->prepared&&f->backend&&f->catalog&&f->catalog->accepted&&generation&&
       f->catalog->generation==generation&&m&&(m==&f->music||m==&f->music_alt)&&f->current_music==m&&m!=f->retiring_music&&
       m->active&&m->shared_backend&&!m->diagnostic_boundary&&!m->diagnostic_paused&&m->requested_loop&&
       m->channel==2&&(f->voice_mask&(1u<<2))&&m->catalog==f->catalog&&m->ops==&f->music_ops&&
       !strcmp(m->requested_name,"MUS/Menus/MainMenu")&&marvel_cooked_string_equals(m->event.name,"MUS/Menus/MainMenu")&&
       !memcmp(m->event.guid,guid,16)&&m->event.kind==1&&m->plan.source_flags==0x1641u&&
       m->plan.loop_kind==2&&!m->plan.selection&&m->plan.variants==1&&!m->plan.automation&&
       m->plan.loop_first==67765u&&m->plan.timeline_end==2236235u&&m->variant.first==0&&m->variant.end==2236235u&&
       m->variant.pitch==0&&m->variant.volume_db==0&&m->variant.pcm.source_generation==generation&&
       m->stream.proof==&m->variant.pcm&&m->stream.ops==&m->pcm_ops&&
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
       !m->source_release_pending&&!m->source_release_scheduled&&
#endif
       m->stream.file_lease==&f->music_files[0]&&f->music_file_count==4;
}
static bool worker_owned(const MarvelOriginalTitleProducer*p)
{
    /* Only exact locked native storage and immutable source identity.
     * Never call source root/game/context getter on this physical thread. */
    return p&&p->frontend&&p->frontend->title_producer_attached&&p->lock&&p->music&&p->pin.physical_endpoint==p->frontend&&
       p->pin.stream==&p->music->stream&&p->pin.generation==p->generation&&
       exact(p->frontend,p->music,p->generation);
}
static int SDLCALL worker(void*u)
{
    MarvelOriginalTitleProducer*p=u;
    if(!p||!p->lock||SDL_LockMutex(p->lock)){if(p)SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_FAILED);return 1;}
    p->native_thread=SDL_ThreadID();
    if(!p->native_thread||!p->thread){SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_FAILED);SDL_UnlockMutex(p->lock);return 1;}
    if(SDL_AtomicGet(&p->stop)){SDL_UnlockMutex(p->lock);return 0;}
    SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_RUNNING);
    for(;;){
        if(SDL_AtomicGet(&p->stop)){SDL_UnlockMutex(p->lock);return 0;}
        bool ok=worker_owned(p);
        uint64_t before=ok?p->music->stream.submitted_serial:0;
        if(ok)ok=marvel_original_pcm_service_title_native(&p->pin);
        if(ok){
            uint64_t added=p->music->stream.submitted_serial-before;
            int services=SDL_AtomicGet(&p->services),refills=SDL_AtomicGet(&p->refills);
            ok=added<=MARVEL_PCM_QUEUE_COUNT&&services<INT_MAX&&refills<=INT_MAX-(int)added;
            if(ok){SDL_AtomicSet(&p->services,services+1);SDL_AtomicSet(&p->refills,refills+(int)added);}
        }
        if(!ok)SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_FAILED);
        if(SDL_UnlockMutex(p->lock)){SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_FAILED);return 1;}
        if(!ok)return 1; /* genuine lost owner/read/queue underrun, never restart */
        SDL_Delay(TITLE_POLL_MS); /* scheduler service only; not source time */
        if(SDL_LockMutex(p->lock)){SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_FAILED);return 1;}
    }
}
bool marvel_original_title_producer_start_locked(MarvelOriginalTitleProducer*p,SDL_mutex*lock,MarvelOriginalFrontendAudio*f,uint64_t generation)
{
    MarvelOriginalScopedMusic*m=f?f->current_music:NULL;
    if(!p||!lock||p->thread||p->joining||p->frontend||p->music||p->pin.stream||
       (SDL_AtomicGet(&p->status)!=0&&SDL_AtomicGet(&p->status)!=MARVEL_TITLE_PRODUCER_JOINED)||
       !f||f->failed||f->title_producer_attached||f->pending_live||!exact(f,m,generation)||
       m->stream.submitted_serial!=MARVEL_PCM_QUEUE_COUNT||m->stream.completed_serial||
       m->stream.current!=MARVEL_PCM_QUEUE_COUNT*MARVEL_VIDEO_PCM_RESERVE_FRAMES)return false;
    /* Existing R70 source thread already performed actual source claims,
     * volume, event start and native publication. Pin re-proves actual
     * existing source channel/lease through the source ops on this thread. */
    MarvelOriginalPcmTitlePin pin={0};
    if(!marvel_original_pcm_pin_title_native(&m->stream,f,generation,&pin))return false;
    p->lock=lock;p->frontend=f;p->music=m;p->pin=pin;p->generation=generation;p->native_thread=0;
    SDL_AtomicSet(&p->stop,0);SDL_AtomicSet(&p->services,0);SDL_AtomicSet(&p->refills,0);
    SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_STARTING);f->title_producer_attached=true;
    p->thread=SDL_CreateThreadWithStackSize(worker,"OriginalTitlePCM",TITLE_STACK,p);
    if(p->thread)return true; /* worker acquires lock AFTER source call returns */
    f->title_producer_attached=false;p->frontend=NULL;p->music=NULL;memset(&p->pin,0,sizeof p->pin);
    SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_FAILED);return false;
}
bool marvel_original_title_producer_stop_locked(MarvelOriginalTitleProducer*p)
{
    if(!p||!p->lock)return false;
    if(!p->thread)return !p->frontend&&!p->music&&!p->pin.stream;
    if(!p->frontend||!p->frontend->title_producer_attached||p->joining)return false;
    SDL_AtomicSet(&p->stop,1);
    if(SDL_AtomicGet(&p->status)!=MARVEL_TITLE_PRODUCER_FAILED)SDL_AtomicSet(&p->status,MARVEL_TITLE_PRODUCER_STOPPING);
    return true;
}
bool marvel_original_title_producer_join_stopped(MarvelOriginalTitleProducer*p)
{
    if(!p||!p->lock||SDL_LockMutex(p->lock))return false;
    if(!p->thread){bool ok=!p->frontend&&!p->music&&!p->pin.stream&&!p->joining&&SDL_AtomicGet(&p->status)!=MARVEL_TITLE_PRODUCER_FAILED;
        return !SDL_UnlockMutex(p->lock)&&ok;}
    if(p->joining||p->native_thread==SDL_ThreadID()||
       (!SDL_AtomicGet(&p->stop)&&SDL_AtomicGet(&p->status)!=MARVEL_TITLE_PRODUCER_FAILED)){
        SDL_UnlockMutex(p->lock);return false;
    }
    SDL_Thread*t=p->thread;p->joining=true;
    if(SDL_UnlockMutex(p->lock))return false;
    int result=1;SDL_WaitThread(t,&result); /* never while worker needs lock */
    if(SDL_LockMutex(p->lock))return false;
    bool ok=p->thread==t&&p->joining&&p->frontend&&p->frontend->title_producer_attached;
    if(ok)p->frontend->title_producer_attached=false;
    p->thread=NULL;p->joining=false;p->frontend=NULL;p->music=NULL;memset(&p->pin,0,sizeof p->pin);
    p->native_thread=0;p->generation=0;
    if(SDL_AtomicGet(&p->joined)==INT_MAX)ok=false;else SDL_AtomicAdd(&p->joined,1);
    ok=ok&&!result&&SDL_AtomicGet(&p->status)!=MARVEL_TITLE_PRODUCER_FAILED;
    SDL_AtomicSet(&p->status,ok?MARVEL_TITLE_PRODUCER_JOINED:MARVEL_TITLE_PRODUCER_FAILED);
    return !SDL_UnlockMutex(p->lock)&&ok;
}
