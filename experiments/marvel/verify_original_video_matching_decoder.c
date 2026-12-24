/* Private diagnostic of genuine original source bytes using official
 * libogg and a matching Xiph 1.1.1 Theora decoder version. No image
 * repair or inferred frames; report actual decoder packet outcomes,
 * not a nominal timestamp-to-frame production map. */
#include <ogg/ogg.h>
#include <theora/theoradec.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
static FILE *report,*raw;
static int write_actual_frame(const th_info*i,th_ycbcr_buffer planes){
 for(unsigned j=0;j<3;j++){
  unsigned shift=j?1:0,w=i->pic_width>>shift,h=i->pic_height>>shift,x=i->pic_x>>shift,y=i->pic_y>>shift;
  if((i->pic_x&1u)||(i->pic_y&1u)||!planes[j].data||planes[j].stride<planes[j].width||
     x+w>(unsigned)planes[j].width||y+h>(unsigned)planes[j].height)return 0;
  for(unsigned row=0;row<h;row++)if(fwrite(planes[j].data+(y+row)*planes[j].stride+x,1,w,raw)!=w)return 0;
 }
 return 1;
}
static int drain(ogg_stream_state*stream,th_info*info,th_comment*comment,
 th_setup_info**setup,th_dec_ctx**decoder,size_t*headers,size_t*index,
 size_t*images,size_t*dups,size_t*errors,size_t*holes){
 ogg_packet p;int got;
 while((got=ogg_stream_packetout(stream,&p))!=0){
  if(got<0){++*holes;fprintf(report,"HOLE before packet outcome %zu\n",*index);continue;}
  if(*headers<3){
   int r=th_decode_headerin(info,comment,setup,&p);
   if(r<=0)return 0;
   ++*headers;
   if(*headers==3){
    if(info->pic_width!=1920||info->pic_height!=1080||info->fps_numerator!=60||
       info->fps_denominator!=1||info->pixel_fmt!=TH_PF_420)return 0;
    *decoder=th_decode_alloc(info,*setup);if(!*decoder)return 0;
   }
   continue;
  }
  ogg_int64_t granule=-1;int r=th_decode_packetin(*decoder,&p,&granule);
  if(r==0){++*images;th_ycbcr_buffer planes;if(th_decode_ycbcr_out(*decoder,planes)!=0||(raw&&!write_actual_frame(info,planes)))return 0;}
  else if(r==TH_DUPFRAME)++*dups;
  else ++*errors;
  fprintf(report,"PACKET %zu %lld %ld %d %lld\n",(*index)++,(long long)p.packetno,p.bytes,r,(long long)th_granule_frame(*decoder,granule));
 }
 return 1;
}
int main(int argc,char**argv){
 if(argc<2||argc>3||(argc==3&&strcmp(argv[2],"--raw-yuv420p")))return 2;
 report=argc==3?stderr:stdout;raw=argc==3?stdout:NULL;
 FILE*f=fopen(argv[1],"rb");if(!f)return 2;
 ogg_sync_state sync;ogg_stream_state stream;ogg_page page;th_info info;th_comment comment;
 th_setup_info*setup=NULL;th_dec_ctx*decoder=NULL;
 size_t packet=0,images=0,duplicates=0,errors=0,holes=0,headers=0,pages=0;
 int serial=0,stream_set=0,source_eos=0,ok=1,physical_eof=0;
 ogg_sync_init(&sync);th_info_init(&info);th_comment_init(&comment);
 fprintf(report,"DECODER %s\n",th_version_string());
 while(ok){
  int r=ogg_sync_pageout(&sync,&page);
  if(r<0){fputs("SOURCE_SYNC_DISCONTINUITY\n",report);ok=0;break;}
  if(r==0){
   char*buf=ogg_sync_buffer(&sync,4096);if(!buf){ok=0;break;}
   size_t n=fread(buf,1,4096,f);
   if(!n){physical_eof=feof(f)!=0&&!ferror(f);break;}
   if(ogg_sync_wrote(&sync,(long)n)!=0){ok=0;break;}
   continue;
  }
  ++pages;
  if(!stream_set&&ogg_page_bos(&page)&&page.body_len>=7&&
     !memcmp(page.body,"\200theora",7)){
   serial=ogg_page_serialno(&page);if(ogg_stream_init(&stream,serial)!=0){ok=0;break;}
   stream_set=1;
  }
  if(!stream_set||ogg_page_serialno(&page)!=serial)continue;
  if(ogg_stream_pagein(&stream,&page)!=0){ok=0;break;}
  if(ogg_page_eos(&page))source_eos=1;
  if(!drain(&stream,&info,&comment,&setup,&decoder,&headers,&packet,&images,&duplicates,&errors,&holes)){ok=0;break;}
 }
 fprintf(report,"SUMMARY actual_pages=%zu headers=%zu outcomes=%zu real_images=%zu repeats=%zu errors=%zu holes=%zu source_page_eos=%d physical_eof=%d\n",
   pages,headers,packet,images,duplicates,errors,holes,source_eos,physical_eof);
 if(decoder)th_decode_free(decoder);
 if(setup)th_setup_free(setup);
 th_comment_clear(&comment);th_info_clear(&info);if(stream_set)ogg_stream_clear(&stream);ogg_sync_clear(&sync);fclose(f);
 return ok&&stream_set&&headers==3&&source_eos&&physical_eof&&packet&&(!raw||(!fflush(raw)&&!ferror(raw)&&!errors&&!holes))?0:1;
}
