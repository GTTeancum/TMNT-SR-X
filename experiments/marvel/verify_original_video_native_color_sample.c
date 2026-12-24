/* Independent actual native ETC1 decode of original decoded image100.
 * Compare against actual original image's explicit BT709 and BT601
 * scaler output, not synthetic reference. ETC1 quantization is lossy;
 * source BT709 candidate must be closer to actual proper reference. */
#include "video_format.h"
#include <citro3d.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern bool tmnxDecodeETCRegion(const C3D_Tex*,unsigned,unsigned,unsigned,unsigned,uint32_t*);
enum {W=480,H=272,VISIBLE=270,TEX=512,PAYLOAD=W/8*(H/8)*32,ORD=100};
static bool read_exact(FILE*f,void*p,size_t n){return fread(p,1,n,f)==n;}
int main(int argc,char**argv){
 if(argc!=4)return 2;
 FILE*f=fopen(argv[1],"rb"),*a=fopen(argv[2],"rb"),*b=fopen(argv[3],"rb");if(!f||!a||!b)return 2;
 VideoHeader h;if(!read_exact(f,&h,sizeof h)||h.magic!=VIDEO_MAGIC||h.version!=VIDEO_VERSION||h.width!=W||h.height!=H||h.frameBytes!=PAYLOAD||h.frameCount<=ORD)return 1;
 uint8_t*frame=malloc(PAYLOAD),*tex=calloc(TEX*TEX/2,1),*rgb709=malloc(W*H*3),*rgb601=malloc(W*H*3);
 uint32_t*pixels=malloc(W*H*sizeof*pixels);if(!frame||!tex||!rgb709||!rgb601||!pixels)return 2;
 if(fseek(f,(long)(sizeof h+ORD*PAYLOAD),SEEK_SET)||!read_exact(f,frame,PAYLOAD)||
   !read_exact(a,rgb709,W*H*3)||!read_exact(b,rgb601,W*H*3)||fgetc(a)!=EOF||fgetc(b)!=EOF||!memcmp(rgb709,rgb601,W*H*3))return 1;
 for(unsigned r=0;r<H/8;r++)memcpy(tex+r*(TEX/8)*32,frame+r*(W/8)*32,(W/8)*32);
 C3D_Tex t={.width=TEX,.height=TEX,.fmt=GPU_ETC1,.size=TEX*TEX/2,.data=tex};
 if(!tmnxDecodeETCRegion(&t,0,0,W,H,pixels))return 1;
 uint64_t error709=0,error601=0;
 for(unsigned i=0;i<W*VISIBLE;i++){
  uint32_t p=pixels[i];if((p>>24)!=255)return 1;
  for(unsigned c=0;c<3;c++){
   int x=(int)((p>>(8*c))&255),d=x-rgb709[i*3+c],e=x-rgb601[i*3+c];
   error709+=(unsigned)(d*d);error601+=(unsigned)(e*e);
  }
 }
 printf("ACTUAL native decoded image100 color SSE BT709=%llu BT601=%llu\n",(unsigned long long)error709,(unsigned long long)error601);
 free(frame);free(tex);free(rgb709);free(rgb601);free(pixels);fclose(f);fclose(a);fclose(b);
 return error709<error601?0:1;
}
