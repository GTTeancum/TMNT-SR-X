/* HOST-only actual original retained WAV + actual native PCM queue/mixer
 * fixture. No guest/source Context lifecycle claim, no output audio file. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_pcm_stream.h"
#include <assert.h>
#include <stdlib.h>
static const char*root;
static bool authority=true;
void dataPath(const char*key,char*out,size_t n){
    int used=snprintf(out,n,"%s/%s",root,key);assert(used>0&&(size_t)used<n);
}
static bool file_owner(void*ctx,const MarvelOriginalPcmProof*p,FILE*f){return authority&&ctx==p&&f;}
static bool channel_owner(void*ctx,uint64_t gen,int ch){return authority&&ctx&&gen==1&&ch==3;}
int main(int argc,char**argv){
    assert(argc==2);root=argv[1];
    const uint8_t digest[32]={0x53,0x0d,0xd8,0x6c,0x64,0x63,0xd3,0xb4,0xde,0x0c,0xe9,0x1d,0xf3,0xa6,0xab,0x72,
        0x7a,0xeb,0xf1,0x75,0x1b,0x5f,0x91,0x6e,0xfa,0x12,0xff,0x12,0x13,0x1c,0xab,0x0e};
    MarvelOriginalPcmProof p={.key="video/MCI_IntroAnimation.wav",.source_generation=1,.sample_rate=48000,
       .channels=2,.frames=4787200,.extent=19148844};
    memcpy(p.sha256,digest,32);
    MarvelOriginalPcmOps ops={.ctx=&p,.verify_actual_file=file_owner,.owns_channel=channel_owner};
    static MarvelOriginalPcmStream s;
    assert(!ndspInit());
    assert(!marvel_original_pcm_open_video_paused(&s,&p,&ops,2,1,1));
    p.sha256[0]^=1;assert(!marvel_original_pcm_open_video_paused(&s,&p,&ops,3,1,1));p.sha256[0]^=1;
    authority=false;assert(!marvel_original_pcm_open_video_paused(&s,&p,&ops,3,1,1));authority=true;
    assert(marvel_original_pcm_open_video_paused(&s,&p,&ops,3,1,1));
    assert(s.video_pcm_reserve&&s.video_pcm_reserve_extent==524288&&
      s.current==131072&&s.submitted_serial==4&&s.completed_serial==0&&!s.exhausted);
    assert(!s.whole_logo_wave&&!s.loop);
    int channel=3;uint64_t start=0;
    assert(tmnxAudioStartPCMGroup(&channel,1,&start));
    char path[256];dataPath(p.key,path,sizeof path); FILE*f=fopen(path,"rb");
    assert(f&&fseek(f,44,SEEK_SET)==0);
    int16_t out[512*2];uint8_t raw[512*4];uint64_t nonzero=0,acks=0,prior=0;
    uint32_t position=0;
    while(position<p.frames){
        /* Simulated host service gap 65,536 real mixer frames (larger
         * than V18 failed 32,768 queue frontier), no guest timing claim. */
        if((position%65536u)==0){
            assert(marvel_original_pcm_update(&s));
            assert(s.completed_serial>=prior);acks+=s.completed_serial-prior;prior=s.completed_serial;
        }
        unsigned n=p.frames-position<512?p.frames-position:512;
        assert(fread(raw,4,n,f)==n);render_stereo(out,n);
        for(unsigned i=0;i<n;i++){
            const uint8_t*b=raw+4*i;
            int16_t l=(int16_t)((uint16_t)b[0]|((uint16_t)b[1]<<8));
            int16_t r=(int16_t)((uint16_t)b[2]|((uint16_t)b[3]<<8));
            assert(out[2*i]==l&&out[2*i+1]==r);nonzero+=l||r;
        }
        position+=n;
    }
    assert(fgetc(f)==EOF&&!ferror(f));
    bool playing=true;uint64_t rendered=0,completed=0,wraps=1;uint32_t cursor=0;
    assert(marvel_original_pcm_update(&s)&&marvel_original_pcm_progress(&s,&completed,&wraps,&cursor)&&
       tmnxAudioReadUnitPCMProgress(3,&rendered,&playing));
    assert(!playing&&s.exhausted&&rendered==p.frames&&completed==p.frames&&cursor==p.frames&&!wraps&&nonzero);
    assert(s.completed_serial==s.submitted_serial&&s.completed_serial==147);
    acks+=s.completed_serial-prior;assert(acks==147);
    marvel_original_pcm_close(&s);assert(!s.video_pcm_reserve&&!marvel_original_pcm_source_live(&s));
    assert(!ndspChnIsPlaying(3));fclose(f);
    /* Do not conceal a genuine producer underrun by restarting or treating
     * it as source EOF. Physical callback drains the initial reserve only. */
    assert(marvel_original_pcm_open_video_paused(&s,&p,&ops,3,1,1));
    assert(tmnxAudioStartPCMGroup(&channel,1,&start));
    for(unsigned i=0;i<131072u/512u;i++)render_stereo(out,512);
    assert(!marvel_original_pcm_update(&s)&&s.failed&&!s.exhausted&&
       s.completed_cursor==131072&&s.completed_serial==4);
    marvel_original_pcm_close(&s);assert(!s.video_pcm_reserve);
    ndspExit();
    printf("HOST actual source native mixer: %u bit-exact stereo frames, %llu native DONE receipts, 512KiB reserve, wrong proof/owner rejected and actual empty queue still fails closed.\n",p.frames,(unsigned long long)acks);
    return 0;
}
