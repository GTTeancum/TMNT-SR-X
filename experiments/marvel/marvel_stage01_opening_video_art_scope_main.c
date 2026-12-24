/* Actual original video image proof only, not source context or playback.
 * Approved corrected original BT709 MVOP v2, real original source OGV
 * SHA, exact native TETC physical selected source frame read and render.
 * No synthesized image, input, consent, audio event or artificial EOF. */
#include "marvel_stage01_opening_video_proof_owner.h"
#include "render.h"
#include "data.h"
#include "pal.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <limits.h>
extern FILE *tmnx_fopen(const char*,const char*);
#ifndef MARVEL_VIDEO_SCOPE_PTS
#define MARVEL_VIDEO_SCOPE_PTS 600u
#endif
volatile uint32_t marvel_smoke_record[32];
static MarvelStage01OpeningVideoProofOwner*owner;
static const uint8_t manifest_sha[32]={
    0xa2,0xf5,0x15,0xd2,0x1f,0x78,0x6b,0x7c,0x5d,0xbb,0xc4,0xc5,0x4b,0x51,0x78,0xc8,
    0x5e,0x87,0x8d,0x55,0x6a,0x83,0x00,0xdd,0x5a,0x8b,0x19,0x09,0x23,0x7f,0x5f,0x96};
static void report(void){
    if(owner){
        marvel_smoke_record[4]=owner->prepared;marvel_smoke_record[5]=owner->source.verified;
        marvel_smoke_record[6]=owner->source_images;marvel_smoke_record[7]=owner->source_holds;
        marvel_smoke_record[8]=owner->proof.source_duration_ticks;marvel_smoke_record[9]=owner->proof.audio.frames;
        marvel_smoke_record[10]=owner->source_pages;marvel_smoke_record[11]=owner->source_headers;
    }
}
int main(void){
    marvel_smoke_record[0]=0x4d415256;marvel_smoke_record[1]=0x424f4f54;marvel_smoke_record[2]=1;
    marvel_smoke_record[3]=0x56494431; /* VID1 */
    gfxInitDefault();
    if(!aptMainLoop()||!C3D_Init(C3D_DEFAULT_CMDBUF_SIZE)||!C2D_Init(C2D_DEFAULT_MAX_OBJECTS))goto failed;
    C2D_Prepare();if(!palInit())goto failed;marvel_smoke_record[2]=2;
    owner=calloc(1,sizeof *owner);if(!owner)goto failed;
    if(!marvel_stage01_opening_video_proof_prepare_disc(owner,"manifest/OriginalOpeningVideo.mvop",manifest_sha,1))goto failed;
    report();marvel_smoke_record[2]=3;
    const MarvelStage01OriginalVideoProof*p=&owner->proof;
    /* Actual unchanged source PCM file, hash only in this image scope. */
    char path[512];dataPath(p->audio.key,path,sizeof path);FILE*audio=tmnx_fopen(path,"rb");
    if(!audio)goto failed;bool audio_ok=marvel_stage01_opening_video_proof_verify_audio(owner,&p->audio,audio);
    if(fclose(audio)||!audio_ok)goto failed;marvel_smoke_record[12]=1;marvel_smoke_record[2]=4;
    uint32_t tick=MARVEL_VIDEO_SCOPE_PTS;
    if(tick>=p->source_duration_ticks)goto failed;
    size_t lo=0,hi=p->source_pts_count;
    while(lo<hi){size_t mid=lo+(hi-lo)/2;if(p->source_pts[mid]<=tick)lo=mid+1;else hi=mid;}
    if(!lo)goto failed;
    uint32_t i=(uint32_t)(lo-1);marvel_smoke_record[13]=tick;marvel_smoke_record[14]=i;marvel_smoke_record[15]=p->source_pts[i];
    uint64_t offset=sizeof(VideoHeader)+(uint64_t)i*p->frame_bytes;
    if(offset>LONG_MAX||p->native_extent>LONG_MAX)goto failed;
    dataPath(p->native_key,path,sizeof path);FILE*f=tmnx_fopen(path,"rb");uint8_t*b=malloc(p->frame_bytes);
    if(!f||!b)goto failed;VideoHeader h={0};
    bool valid=!fseek(f,0,SEEK_END)&&ftell(f)==(long)p->native_extent&&!fseek(f,0,SEEK_SET)&&
        fread(&h,1,sizeof h,f)==sizeof h&&!ferror(f)&&h.magic==VIDEO_MAGIC&&h.version==VIDEO_VERSION&&
        h.width==p->padded_width&&h.height==p->padded_height&&h.fps==p->fps&&h.frameCount==p->frame_count&&
        h.frameBytes==p->frame_bytes&&!h.reserved[0]&&!h.reserved[1]&&!h.reserved[2]&&
        !fseek(f,(long)offset,SEEK_SET)&&fread(b,1,p->frame_bytes,f)==p->frame_bytes&&!ferror(f);
    if(fclose(f)||!valid)goto failed;
    uint8_t sha[32];marvel_source_sha256(b,p->frame_bytes,sha);
    if(memcmp(sha,p->frame_sha[i],32))goto failed;
    marvel_smoke_record[16]=1;marvel_smoke_record[17]=p->frame_bytes;marvel_smoke_record[2]=5;
    C3D_Tex tex={0};
    if(!C3D_TexInit(&tex,512,512,GPU_ETC1)||!tex.data||tex.width!=512||tex.height!=512||tex.size!=131072)goto failed;
    memset(tex.data,0,tex.size);C3D_TexSetFilter(&tex,GPU_LINEAR,GPU_LINEAR);
    uint32_t row=p->padded_width/8u*32u,texrow=tex.width/8u*32u,rows=p->padded_height/8u;
    if((uint64_t)rows*texrow>tex.size||rows*row!=p->frame_bytes)goto failed;
    for(uint32_t y=0;y<rows;y++)memcpy((uint8_t*)tex.data+y*texrow,b+y*row,row);
    GSPGPU_FlushDataCache(tex.data,(size_t)rows*texrow);free(b);
    marvel_smoke_record[18]=(uint32_t)tex.size;
    Tex3DS_SubTexture sub={p->visible_width,p->visible_height,0.f,1.f,(float)p->visible_width/tex.width,1.f-(float)p->visible_height/tex.height};
    C2D_Image image={&tex,&sub};C3D_RenderTarget*t=tmnxRenderOriginalTop(p->visible_width,p->visible_height);
    if(!t||!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))goto failed;
    C2D_TargetClear(t,C2D_Color32(0,0,0,255));C2D_SceneBegin(t);
    bool drawn=C2D_DrawImageAt(image,0,0,0,NULL,1,1);C3D_FrameEnd(0);if(!drawn)goto failed;
    const uint32_t*pixels=NULL;unsigned w=0,vh=0;
    if(!tmnxRenderOriginalTopPixels(t,&pixels,&w,&vh)||!pixels||w!=480||vh!=270)goto failed;
    uint32_t changed=0,checksum=2166136261u;
    for(size_t j=0;j<(size_t)w*vh;j++){
        uint32_t c=pixels[j];changed+=c!=0xff000000u;
        for(unsigned k=0;k<4;k++){checksum^=(c>>(8*k))&255u;checksum*=16777619u;}
    }
    marvel_smoke_record[19]=w;marvel_smoke_record[20]=vh;marvel_smoke_record[21]=changed;marvel_smoke_record[22]=checksum;
    /* Actual guest artifact one frame; no native source media playback,
     * no registered VideoContext and no full native file streaming claim. */
    if(!changed)goto failed;
    report();marvel_smoke_record[2]=6;marvel_smoke_record[1]=0x4c4f4144;
    for(;;)svcSleepThread(100000000LL);
failed:
    report();marvel_smoke_record[1]=0x4641494c;
    for(;;)svcSleepThread(100000000LL);
}
