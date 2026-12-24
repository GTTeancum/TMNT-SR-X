#include "marvel_original_pcm_stream.h"
#include "data.h"
#include "ndsp_xbox.h"
#include "marvel_native_artifact_manifest.h"
#include <string.h>
#include <limits.h>
#include <math.h>
#include <stdatomic.h>
#include <stdlib.h>
#include "marvel_stage01_product_level_format.h"
#ifdef TMNX_XBOX
/* Native dataPath returns the Xbox filesystem root. Use the actual Xbox
 * path bridge even when this source object is compiled separately. */
#include "fs-wrap.h"
#endif

static uint16_t le16(const uint8_t*p){return p[0]|((uint16_t)p[1]<<8);}
static uint32_t le32(const uint8_t*p){return p[0]|((uint32_t)p[1]<<8)|((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);}
static bool canonical(const char*k)
{
    static const char prefix[]="audio/Original/FSB/";
    if(!k||strncmp(k,prefix,sizeof prefix-1))return false;
    k+=sizeof prefix-1;
    if(!strncmp(k,"MUS/",4)||!strncmp(k,"SFX/",4))k+=4;
    else if(!strncmp(k,"Master/",7))k+=7;
    else return false;
    for(unsigned i=0;i<5;i++)if(k[i]<'0'||k[i]>'9')return false;
    return !strcmp(k+5,".wav");
}
static bool exact_wave(FILE*f,const MarvelOriginalPcmProof*p,uint32_t*offset)
{
    if(p->extent<44||p->extent>LONG_MAX||fseek(f,0,SEEK_END)||ftell(f)!=(long)p->extent||
       fseek(f,0,SEEK_SET))return false;
    uint8_t h[16];
    if(fread(h,1,12,f)!=12||memcmp(h,"RIFF",4)||memcmp(h+8,"WAVE",4)||le32(h+4)!=p->extent-8)return false;
    size_t at=12,bytes=0;bool format=false,data=false;
    *offset=0;
    while(at<p->extent){
        if(p->extent-at<8||fread(h,1,8,f)!=8)return false;
        size_t n=le32(h+4);at+=8;
        if(n>p->extent-at||n+(n&1)>p->extent-at)return false;
        if(!memcmp(h,"fmt ",4)){
            if(format||n!=16||fread(h,1,16,f)!=16||le16(h)!=1||
               le16(h+2)!=p->channels||le32(h+4)!=p->sample_rate||
               le32(h+8)!=p->sample_rate*p->channels*2||le16(h+12)!=p->channels*2||le16(h+14)!=16)return false;
            format=true;
        }else if(!memcmp(h,"data",4)){
            if(data||at>UINT32_MAX)return false;
            bytes=n;*offset=(uint32_t)at;data=true;
        }else return false; /* exact known vgmstream PCM16 RIFF fmt/data only */
        at+=n+(n&1);if(fseek(f,(long)at,SEEK_SET))return false;
    }
    return format&&data&&p->frames<=SIZE_MAX/(2u*p->channels)&&bytes==(size_t)p->frames*p->channels*2u;
}
bool marvel_original_pcm_resident_matches(const MarvelOriginalPcmResident*r,const MarvelOriginalPcmProof*p)
{
    return r&&r->accepted&&r->bytes&&r->offset==44&&p&&p->key&&r->proof.key==r->key&&!strcmp(p->key,r->key)&&
      r->proof.source_generation==p->source_generation&&r->proof.frames==p->frames&&r->proof.sample_rate==p->sample_rate&&
      r->proof.channels==p->channels&&r->proof.extent==p->extent&&!memcmp(r->proof.sha256,p->sha256,32);
}
bool marvel_original_pcm_resident_load(MarvelOriginalPcmResident*r,const MarvelOriginalPcmProof*p,size_t budget)
{
    if(!r||r->accepted||r->bytes||!p||!canonical(p->key)||strncmp(p->key,"audio/Original/FSB/SFX/",sizeof("audio/Original/FSB/SFX/")-1)||
       strlen(p->key)>=sizeof r->key||!p->source_generation||p->sample_rate!=48000||(p->channels!=1&&p->channels!=2)||
       !p->frames||p->frames>(SIZE_MAX-44)/(2*p->channels)||p->extent!=44+(size_t)p->frames*2*p->channels||p->extent>budget||p->extent>LONG_MAX)return false;
    /* Bound allocation before reading: the actual file extent must equal
     * its authenticated source receipt, not a claimed archive filename. */
    char path[256];dataPath(p->key,path,sizeof path);FILE*f=fopen(path,"rb");
    if(!f)return false;
    size_t n=p->extent;uint8_t*b=NULL,hash[32];
    if(fseek(f,0,SEEK_END)||ftell(f)!=(long)n||fseek(f,0,SEEK_SET)||(b=malloc(n))==NULL){fclose(f);free(b);return false;}
    bool read=fread(b,1,n,f)==n;int closed=fclose(f);
    if(!read||closed){free(b);return false;}
    marvel_product_sha256(b,n,hash);
    if(memcmp(hash,p->sha256,32)||memcmp(b,"RIFF",4)||le32(b+4)!=n-8||memcmp(b+8,"WAVEfmt ",8)||le32(b+16)!=16||
       le16(b+20)!=1||le16(b+22)!=p->channels||le32(b+24)!=p->sample_rate||le32(b+28)!=p->sample_rate*p->channels*2||
       le16(b+32)!=p->channels*2||le16(b+34)!=16||memcmp(b+36,"data",4)||le32(b+40)!=n-44){free(b);return false;}
    memset(r,0,sizeof *r);r->bytes=b;r->offset=44;r->proof=*p;memcpy(r->key,p->key,strlen(p->key)+1);r->proof.key=r->key;r->accepted=true;return true;
}
void marvel_original_pcm_resident_release(MarvelOriginalPcmResident*r)
{if(r){free(r->bytes);memset(r,0,sizeof *r);}}
bool marvel_original_pcm_file_lease_matches(const MarvelOriginalPcmFileLease*r,const MarvelOriginalPcmProof*p)
{
    return r&&r->accepted&&r->file&&r->offset==44&&p&&p->key&&r->proof.key==r->key&&!strcmp(p->key,r->key)&&
      r->proof.source_generation==p->source_generation&&r->proof.frames==p->frames&&r->proof.sample_rate==p->sample_rate&&
      r->proof.channels==p->channels&&r->proof.extent==p->extent&&!memcmp(r->proof.sha256,p->sha256,32);
}
bool marvel_original_pcm_file_lease_load(MarvelOriginalPcmFileLease*r,const MarvelOriginalPcmProof*p)
{
    static const char music[]="audio/Original/FSB/MUS/";
    if(!r||r->accepted||r->file||!p||!canonical(p->key)||strncmp(p->key,music,sizeof music-1)||
       strlen(p->key)>=sizeof r->key||!p->source_generation||p->sample_rate!=48000u||(p->channels!=1&&p->channels!=2)||
       !p->frames||p->frames>(SIZE_MAX-44)/(2u*p->channels)||p->extent!=44+(size_t)p->frames*2u*p->channels||p->extent>LONG_MAX)return false;
    char path[256];dataPath(p->key,path,sizeof path);FILE*f=fopen(path,"rb");if(!f)return false;
    uint8_t digest[32];uint32_t offset;
    if(!marvel_native_artifact_sha256_file(f,p->extent,digest)||memcmp(digest,p->sha256,32)||!exact_wave(f,p,&offset)||offset!=44){
        fclose(f);return false;
    }
    memset(r,0,sizeof *r);r->file=f;r->offset=offset;r->proof=*p;strcpy(r->key,p->key);r->proof.key=r->key;r->accepted=true;return true;
}
bool marvel_original_pcm_file_lease_release(MarvelOriginalPcmFileLease*r)
{
    if(!r||r->borrower[0]||r->borrower[1])return false;
    if(r->file&&fclose(r->file))return false;
    memset(r,0,sizeof *r);return true;
}
static bool file_member(const MarvelOriginalPcmFileLease*r,const MarvelOriginalPcmStream*s)
{return r&&s&&((r->borrower[0]==s)!=(r->borrower[1]==s))&&s->file==r->file;}
static bool file_borrow(MarvelOriginalPcmFileLease*r,const MarvelOriginalPcmStream*s)
{
    if(!r||!s||r->borrower[0]==s||r->borrower[1]==s)return false;
    for(unsigned i=0;i<2;i++)if(!r->borrower[i]){r->borrower[i]=s;return true;}
    return false;
}
static bool file_return(MarvelOriginalPcmFileLease*r,const MarvelOriginalPcmStream*s)
{
    if(!file_member(r,s))return false;
    for(unsigned i=0;i<2;i++)if(r->borrower[i]==s){r->borrower[i]=NULL;return true;}
    return false;
}
bool marvel_original_pcm_source_live(const MarvelOriginalPcmStream*s)
{return s&&(s->file||s->resident);}
static bool owns(const MarvelOriginalPcmStream*s)
{return marvel_original_pcm_source_live(s)&&s->proof&&s->ops&&s->ops->owns_channel&&
    s->ops->owns_channel(s->ops->ctx,s->proof->source_generation,s->channel)&&
    (!s->resident||(s->ops->owns_resident&&marvel_original_pcm_resident_matches(s->resident,s->proof)&&
      s->ops->owns_resident(s->ops->ctx,s->resident,s->proof)))&&
    (!s->file_lease||(s->ops->owns_file_lease&&file_member(s->file_lease,s)&&marvel_original_pcm_file_lease_matches(s->file_lease,s->proof)&&
      s->ops->owns_file_lease(s->ops->ctx,s->file_lease,s->proof)));}
static void stage(const MarvelOriginalPcmOps*ops,uint32_t v){if(ops&&ops->diagnostic_stage)*ops->diagnostic_stage=v;}
static bool open_native(MarvelOriginalPcmStream*s,const MarvelOriginalPcmProof*p,
    const MarvelOriginalPcmOps*ops,int channel,uint32_t first,uint32_t physical_end,uint32_t end,bool loop,uint32_t loop_first,
    float rate,float left,float right,bool paused,bool video)
{
    stage(ops,1);
    if(!s||marvel_original_pcm_source_live(s)||s->started||!p||!ops||!ops->verify_actual_file||!ops->owns_channel||
       (!!ops->borrow_resident!=!!ops->owns_resident)||(!!ops->borrow_file_lease!=!!ops->owns_file_lease)||
       (ops->borrow_resident&&ops->borrow_file_lease)||
       channel<2||channel>=24||!p->source_generation||
       (video?(!p->key||strcmp(p->key,"video/MCI_IntroAnimation.wav")||p->channels!=2||loop||first||physical_end!=p->frames||rate!=48000.f||ops->borrow_resident||ops->borrow_file_lease||ops->transform_pcm):!canonical(p->key))||
       (p->channels!=1&&p->channels!=2)||p->sample_rate!=48000||!p->frames||
       first>=physical_end||physical_end>p->frames||end<physical_end||
       (end!=physical_end&&(!loop||rate!=48000.f||physical_end!=p->frames||physical_end==UINT32_MAX||end!=physical_end+1))||
       (loop&&loop_first>=physical_end)||(!loop&&loop_first)||
       !isfinite(rate)||rate<=0||rate>384000||!isfinite(left)||!isfinite(right)||
       left<0||left>8||right<0||right>8||
       !ops->owns_channel(ops->ctx,p->source_generation,channel))return false;
    stage(ops,2);
    FILE*f=NULL;const MarvelOriginalPcmResident*r=NULL;MarvelOriginalPcmFileLease*l=NULL;uint32_t offset=0;
    if(ops->borrow_resident){
        r=ops->borrow_resident(ops->ctx,p);stage(ops,3);
        if(!marvel_original_pcm_resident_matches(r,p)||!ops->owns_resident(ops->ctx,r,p))return false;
        offset=r->offset;stage(ops,7); /* actual resident integrity/geometry receipt */
    }else if(ops->borrow_file_lease){
        l=ops->borrow_file_lease(ops->ctx,p);stage(ops,3);
        if(!marvel_original_pcm_file_lease_matches(l,p)||!ops->owns_file_lease(ops->ctx,l,p)||
           !ops->verify_actual_file(ops->ctx,p,l->file)||!file_borrow(l,s))return false;
        f=l->file;offset=l->offset;stage(ops,7); /* actual same opened authenticated native-disc handle */
    }else{
        char path[256];dataPath(p->key,path,sizeof path);f=fopen(path,"rb");if(!f)return false;stage(ops,3);
        uint8_t digest[32];
        if(!ops->verify_actual_file(ops->ctx,p,f)){fclose(f);return false;}stage(ops,4);
        if(!marvel_native_artifact_sha256_file(f,p->extent,digest)){fclose(f);return false;}stage(ops,5);
        if(memcmp(digest,p->sha256,32)){fclose(f);return false;}stage(ops,6);
        if(!exact_wave(f,p,&offset)){fclose(f);return false;}stage(ops,7);
    }
    memset(s,0,sizeof *s);s->file=f;s->resident=r;s->file_lease=l;s->proof=p;s->ops=ops;s->channel=channel;
    s->data_offset=offset;s->first=s->current=s->completed_cursor=first;s->end=end;s->physical_end=physical_end;s->loop=loop;s->loop_first=loop_first;
    ndspChnReset(channel);if(paused)ndspChnSetPaused(channel,true);ndspChnSetRate(channel,rate);
    /* Unit-rate source PCM does not need resampling; use existing exact
     * source-compatible FIR when original authored pitch changes rate. */
    ndspChnSetInterp(channel,rate==48000?-1:NDSP_INTERP_POLYPHASE);
    float gain[12]={left,right};ndspChnSetMix(channel,gain);
    s->started=true;stage(ops,8);
    if(!marvel_original_pcm_update(s)){marvel_original_pcm_close(s);return false;}
    stage(ops,9);return true;
}
bool marvel_original_pcm_open_timeline(MarvelOriginalPcmStream*s,const MarvelOriginalPcmProof*p,
    const MarvelOriginalPcmOps*ops,int ch,uint32_t first,uint32_t physical_end,uint32_t event_end,bool loop,uint32_t loop_first,
    float rate,float left,float right)
{return open_native(s,p,ops,ch,first,physical_end,event_end,loop,loop_first,rate,left,right,false,false);}
bool marvel_original_pcm_open_timeline_paused(MarvelOriginalPcmStream*s,const MarvelOriginalPcmProof*p,
    const MarvelOriginalPcmOps*ops,int ch,uint32_t first,uint32_t physical_end,uint32_t event_end,bool loop,uint32_t loop_first,
    float rate,float left,float right)
{return open_native(s,p,ops,ch,first,physical_end,event_end,loop,loop_first,rate,left,right,true,false);}
bool marvel_original_pcm_open_paused(MarvelOriginalPcmStream*s,const MarvelOriginalPcmProof*p,
    const MarvelOriginalPcmOps*ops,int ch,uint32_t first,uint32_t end,float rate,float left,float right)
{return open_native(s,p,ops,ch,first,end,end,false,0,rate,left,right,true,false);}
bool marvel_original_pcm_open_video_paused(MarvelOriginalPcmStream*s,const MarvelOriginalPcmProof*p,const MarvelOriginalPcmOps*ops,
    int ch,float left,float right)
{
    return p&&open_native(s,p,ops,ch,0,p->frames,p->frames,false,0,48000.f,left,right,true,true);
}
bool marvel_original_pcm_open(MarvelOriginalPcmStream*s,const MarvelOriginalPcmProof*p,
    const MarvelOriginalPcmOps*ops,int channel,uint32_t first,uint32_t end,bool loop,uint32_t loop_first,
    float rate,float left,float right)
{return marvel_original_pcm_open_timeline(s,p,ops,channel,first,end,end,loop,loop_first,rate,left,right);}
static bool complete_receipts(MarvelOriginalPcmStream*s)
{
    /* Backend marks DONE only after read completed. Process in submission
     * order independent of reusable slot indices. Never count buffers
     * merely queued or cleared during a source stop. */
    while(s->completed_serial<s->submitted_serial){
        MarvelOriginalPcmBlock*b=NULL;
        for(unsigned i=0;i<MARVEL_PCM_QUEUE_COUNT;i++)
            if(s->blocks[i].submission==s->completed_serial+1){b=s->blocks+i;break;}
        if(!b)return false;
        unsigned status=atomic_load_explicit(&b->native.status,memory_order_acquire);
        if(status==NDSP_WBUF_PLAYING||status==NDSP_WBUF_QUEUED)break;
        if(status!=NDSP_WBUF_DONE||!b->source_frames||b->source_first>s->end||
           b->source_frames>s->end-b->source_first||b->tail_frames>b->source_frames||
           (b->tail_frames&&(b->tail_frames!=b->source_frames||b->source_first!=s->physical_end)))return false;
        uint32_t expected=s->completed_cursor;
        if(expected==s->end&&s->loop){expected=s->loop_first;s->completed_wraps++;}
        if(b->source_first!=expected)return false;
        s->completed_cursor=b->source_first+b->source_frames;
        s->completed_source_frames+=b->source_frames-b->tail_frames;s->completed_tail_frames+=b->tail_frames;s->completed_serial++;
        b->submission=0;
    }
    return true;
}
bool marvel_original_pcm_progress(const MarvelOriginalPcmStream*s,uint64_t*frames,uint64_t*wraps,uint32_t*cursor)
{
    if(!owns(s)||s->failed||!s->started||!frames||!wraps||!cursor)return false;
    *frames=s->completed_source_frames;*wraps=s->completed_wraps;*cursor=s->completed_cursor;return true;
}
bool marvel_original_pcm_update(MarvelOriginalPcmStream*s)
{
    if(!owns(s)||s->failed||!s->started||!complete_receipts(s))return false;
    if(s->submitted&&!s->exhausted&&!ndspChnIsPlaying(s->channel)){s->failed=true;return false;}
    const size_t stride=s->proof->channels*2u;
    /* Native owner marks DONE only after actual callback finished reading.
     * Fill/submit at most four bounded buffers per actual source tick. */
    for(unsigned i=0;i<MARVEL_PCM_QUEUE_COUNT;i++){
        MarvelOriginalPcmBlock*b=s->blocks+i;
        unsigned status=atomic_load_explicit(&b->native.status,memory_order_acquire);
        if(status==NDSP_WBUF_PLAYING||status==NDSP_WBUF_QUEUED||b->submission)continue;
        if(s->current==s->end){if(!s->loop){s->exhausted=true;break;}s->current=s->loop_first;}
        bool tail=s->current>=s->physical_end;
        uint32_t frames=(tail?s->end:s->physical_end)-s->current;
        if(frames>MARVEL_PCM_BLOCK_FRAMES)frames=MARVEL_PCM_BLOCK_FRAMES;
        uint64_t at=(uint64_t)s->data_offset+(uint64_t)s->current*stride;
        size_t bytes=(size_t)frames*stride;
        if(tail)memset(b->pcm,0,bytes); /* exact empty authored timeline interval */
        bool read_ok=frames!=0;
        if(read_ok&&!tail){
            if(s->resident){
                read_ok=at<=s->resident->proof.extent&&bytes<=s->resident->proof.extent-at;
                if(read_ok)memcpy(b->pcm,s->resident->bytes+(size_t)at,bytes);
            }else read_ok=at<=LONG_MAX&&!fseek(s->file,(long)at,SEEK_SET)&&fread(b->pcm,1,bytes,s->file)==bytes;
            if(read_ok&&s->ops->transform_pcm)read_ok=s->ops->transform_pcm(s->ops->ctx,s->proof,s->current,b->pcm,frames,s->proof->channels);
        }
        if(!read_ok||!tmnxAudioQueuePCM16(s->channel,&b->native,b->pcm,bytes,frames,s->proof->channels,false)){
            s->failed=true;ndspChnWaveBufClear(s->channel);return false;
        }
        b->source_first=s->current;b->source_frames=frames;b->tail_frames=tail?frames:0;b->submission=++s->submitted_serial;
        s->current+=frames;s->submitted=true;
    }
    if(s->current==s->end&&!s->loop)s->exhausted=true;
    return true;
}
bool marvel_original_pcm_is_playing(const MarvelOriginalPcmStream*s,bool*out)
{
    if(!owns(s)||!out||s->failed||!s->started)return false;
    *out=ndspChnIsPlaying(s->channel);
    /* A source loop or remaining source range cannot legitimately be
     * silent merely because producer did not service its real queue. */
    if(!*out&&!s->exhausted)return false;
    return true;
}
void marvel_original_pcm_close(MarvelOriginalPcmStream*s)
{
    if(!s)return;
    if(marvel_original_pcm_source_live(s)){
        if(owns(s))ndspChnWaveBufClear(s->channel);
        else return; /* actual stream remains pinned until real lease resolved */
        if(s->file_lease){if(!file_return(s->file_lease,s))return;}
        else if(s->file)fclose(s->file);
    }
    memset(s,0,sizeof *s);
}
