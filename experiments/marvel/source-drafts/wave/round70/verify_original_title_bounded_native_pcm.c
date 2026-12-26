/* HOST fixture of actual user-provided retained title PCM and actual native
 * mixer queue. No source Main lifecycle claim or output audio file. */
#define TMNX_NDSP_TEST 1
#include "ndsp_xbox.c"
#include "marvel_original_pcm_stream.h"
#include <assert.h>
#include <stdlib.h>
static const char*root;static bool authority=true;static MarvelOriginalPcmFileLease lease;
void dataPath(const char*k,char*out,size_t n){int x=snprintf(out,n,"%s/%s",root,k);assert(x>0&&(size_t)x<n);}
static bool file_owner(void*u,const MarvelOriginalPcmProof*p,FILE*f){return authority&&u==p&&f==lease.file;}
static bool channel_owner(void*u,uint64_t g,int ch){return authority&&u&&g==1&&ch==2;}
static MarvelOriginalPcmFileLease*borrow(void*u,const MarvelOriginalPcmProof*p){return authority&&u==p?&lease:NULL;}
static bool owns(void*u,const MarvelOriginalPcmFileLease*l,const MarvelOriginalPcmProof*p){return authority&&u==p&&l==&lease&&marvel_original_pcm_file_lease_matches(l,p);}
int main(int argc,char**argv){
 assert(argc==2);root=argv[1];const uint8_t h[32]={0xcd,0x8b,0xc0,0xcb,0x04,0xba,0x28,0x34,0x82,0x36,0x44,0x75,0xd7,0x63,0x0e,0xac,
 0x2d,0xe4,0x18,0x53,0x93,0x5f,0x11,0xc8,0x27,0xa1,0x8d,0x31,0x81,0x1c,0xc6,0x81};
 MarvelOriginalPcmProof p={.key="audio/Original/FSB/MUS/00016.wav",.source_generation=1,.frames=2236236,.sample_rate=48000,.channels=2,.extent=8944988};
 memcpy(p.sha256,h,32);assert(marvel_original_pcm_file_lease_load(&lease,&p));assert(!ndspInit());
 MarvelOriginalPcmOps ops={.ctx=&p,.verify_actual_file=file_owner,.owns_channel=channel_owner,.borrow_file_lease=borrow,.owns_file_lease=owns};
 static MarvelOriginalPcmStream s;
 assert(!marvel_original_pcm_open_title_loop(&s,&p,&ops,3,1,1));authority=false;assert(!marvel_original_pcm_open_title_loop(&s,&p,&ops,2,1,1));authority=true;
 p.sha256[0]^=1;assert(!marvel_original_pcm_open_title_loop(&s,&p,&ops,2,1,1));p.sha256[0]^=1;
 assert(marvel_original_pcm_open_title_loop(&s,&p,&ops,2,1,1));
 assert(s.title_pcm_reserve&&s.title_pcm_reserve_extent==524288&&!s.video_pcm_reserve&&!s.whole_logo_wave&&s.submitted_serial==4&&s.current==131072);
 char path[256];dataPath(p.key,path,sizeof path);FILE*f=fopen(path,"rb");assert(f&&!fseek(f,44,SEEK_SET));
 /* Compare entire authored first interval and over one full native reserve
  * after the exact original 67765 loop target, through actual native mixer. */
 uint32_t source=0;int16_t output[512*2];uint8_t raw[4];uint32_t total=2236235u+200000u;
 for(uint32_t n=0;n<total;){
    if(n%65536u==0)assert(marvel_original_pcm_update(&s));
    unsigned count=total-n<512u?total-n:512u;render_stereo(output,count);
    for(unsigned i=0;i<count;i++){
       if(source==2236235u){source=67765u;assert(!fseek(f,44+(long)source*4,SEEK_SET));}
       assert(fread(raw,1,4,f)==4);int16_t l=(int16_t)((uint16_t)raw[0]|((uint16_t)raw[1]<<8));int16_t r=(int16_t)((uint16_t)raw[2]|((uint16_t)raw[3]<<8));
       assert(output[2*i]==l&&output[2*i+1]==r);++source;
    }n+=count;
 }
 uint64_t complete=0,wraps=0,played=0;uint32_t cursor=0;bool playing=false;
 assert(marvel_original_pcm_update(&s)&&marvel_original_pcm_progress(&s,&complete,&wraps,&cursor)&&tmnxAudioReadUnitPCMProgress(2,&played,&playing));
 assert(played==total&&wraps==1&&playing&&!s.exhausted&&complete>2236235u);
 marvel_original_pcm_close(&s);assert(!s.title_pcm_reserve&&!lease.borrower[0]&&!lease.borrower[1]);
 assert(marvel_original_pcm_open_title_loop(&s,&p,&ops,2,1,1));
 for(unsigned n=0;n<131072u/512;n++)render_stereo(output,512);
 assert(!marvel_original_pcm_update(&s)&&s.failed&&!s.exhausted&&s.completed_cursor==131072);
 marvel_original_pcm_close(&s);assert(!s.title_pcm_reserve&&!lease.borrower[0]&&!lease.borrower[1]);assert(marvel_original_pcm_file_lease_release(&lease));fclose(f);ndspExit();
 printf("HOST actual title %u bit-exact source PCM frames including authored loop wrap, 512KiB native reserve, wrong proof/owner and genuine empty queue rejected.\n",total);
}
