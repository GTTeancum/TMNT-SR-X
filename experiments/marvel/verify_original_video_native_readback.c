/* Independent host readback of the actual original source-derived TETC.
 * Exact native VideoHeader, every payload SHA, source decoder image PTS
 * and the actual Xbox ETC1 visible-region codec. No guest or display claim.
 * Compile actual xbox/render/textures.c with gc-sections, no fake GPU. */
#include "video_format.h"
#include "marvel_source_sha256.h"
#include <citro3d.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern bool tmnxDecodeETCRegion(const C3D_Tex*,unsigned,unsigned,unsigned,unsigned,uint32_t*);
enum {W=480,H=272,VISIBLE_H=270,TEX=512,PAYLOAD=W/8*(H/8)*32,IMAGES=5755,TICKS=5979};
static bool read_exact(FILE*f,void*p,size_t n){return fread(p,1,n,f)==n;}
static bool finish(FILE*f){return fgetc(f)==EOF&&feof(f)&&!ferror(f);}
static uint32_t le32(const uint8_t*b){return (uint32_t)b[0]|((uint32_t)b[1]<<8)|((uint32_t)b[2]<<16)|((uint32_t)b[3]<<24);}
int main(int argc,char**argv){
 if(argc!=4)return 2;
 FILE*video=fopen(argv[1],"rb"),*pts=fopen(argv[2],"rb"),*hash=fopen(argv[3],"rb");
 if(!video||!pts||!hash)return 2;
 VideoHeader h;if(!read_exact(video,&h,sizeof h)||h.magic!=VIDEO_MAGIC||h.version!=VIDEO_VERSION||
    h.width!=W||h.height!=H||h.fps!=60||h.frameCount!=IMAGES||h.frameBytes!=PAYLOAD||
    h.reserved[0]||h.reserved[1]||h.reserved[2])return 1;
 uint8_t*frame=malloc(PAYLOAD),*tex=calloc(TEX*TEX/2,1);uint32_t*pixels=malloc(W*H*sizeof *pixels);
 if(!frame||!tex||!pixels)return 2;
 C3D_Tex t={.width=TEX,.height=TEX,.fmt=GPU_ETC1,.size=TEX*TEX/2,.data=tex};
 uint32_t prior=0;uint64_t holds=0,total=0,nonblack=0,hash64=UINT64_C(14695981039346656037);
 unsigned distinct=0;uint64_t previous=0;
 for(unsigned i=0;i<IMAGES;i++){
  uint8_t ts[4],want[32],actual[32];
  if(!read_exact(video,frame,PAYLOAD)||!read_exact(pts,ts,4)||!read_exact(hash,want,32))return 1;
  uint32_t tick=le32(ts);if((!i&&tick)||(i&&tick<=prior)||tick>=TICKS)return 1;
  if(i)holds+=(uint64_t)tick-prior-1;prior=tick;
  marvel_source_sha256(frame,PAYLOAD,actual);if(memcmp(want,actual,32))return 1;
  /* Exact actual video.c frameToTexture row placement into actual
   * 512×512 ETC1 source texture, then actual Xbox region block decoder. */
  for(unsigned r=0;r<H/8;r++)memcpy(tex+r*(TEX/8)*32,frame+r*(W/8)*32,(W/8)*32);
  if(!tmnxDecodeETCRegion(&t,0,0,W,H,pixels))return 1;
  uint64_t local=UINT64_C(14695981039346656037);
  for(unsigned j=0;j<W*VISIBLE_H;j++){
   uint32_t p=pixels[j];if((p>>24)!=255)return 1;
   local=(local^p)*UINT64_C(1099511628211);
   if(p&UINT32_C(0xffffff))++nonblack;
  }
  total+=W*VISIBLE_H;hash64=(hash64^local)*UINT64_C(1099511628211);
  if(!i||local!=previous)++distinct;previous=local;
  if((i+1)%1000==0)printf("ACTUAL native ETC1 host decode %u/%u\n",i+1,(unsigned)IMAGES);
 }
 if(prior!=TICKS-1||holds!=224||!finish(video)||!finish(pts)||!finish(hash)||!nonblack||distinct<2)return 1;
 printf("ACTUAL TETC native host readback images=%u sourceTicks=%u holds=%llu pixelCount=%llu nonblack=%llu changed=%u pixelChecksum=%016llx\n",
  (unsigned)IMAGES,(unsigned)TICKS,(unsigned long long)holds,(unsigned long long)total,(unsigned long long)nonblack,distinct,(unsigned long long)hash64);
 free(frame);free(tex);free(pixels);fclose(video);fclose(pts);fclose(hash);return 0;
}
