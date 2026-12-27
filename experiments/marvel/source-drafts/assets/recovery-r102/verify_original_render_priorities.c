#include "cooked_scene_read.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
static bool verify(MarvelCookedBytes raw,size_t *count,size_t*bg,size_t*def){
 MarvelCookedBytes tag,desc,name,prior[256];int32_t n;MarvelCookedReader p={.bytes=raw};bool b;size_t bgs=0,default_row=(size_t)-1;
 if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityListReadWriter")||
    !marvel_cooked_i32(&p,&n)||n<=0||n>256)return false;
 float step=1.0f/(float)n;
 for(int i=0;i<n;i++){
  if(!marvel_cooked_string(&p,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityInfoReadWriter")||
     !marvel_cooked_string(&p,&desc)||!marvel_cooked_flag(&p,&b)||!marvel_cooked_string(&p,&name)||!name.size)return false;
  for(int j=0;j<i;j++)if(prior[j].size==name.size&&!memcmp(prior[j].data,name.data,name.size))return false;
  prior[i]=name;bgs+=b;
  if(marvel_cooked_string_equals(name,"Default"))default_row=(size_t)i;
  float value=1.0f-(float)i*step;
  assert(isfinite(value)&&value>=0.0f&&value<=1.0f);
 }
 if(default_row==(size_t)-1||p.at!=raw.size)return false;
 *count=(size_t)n;*bg=bgs;*def=default_row;return true;
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);rewind(f);uint8_t*b=malloc(n);
 assert(b&&fread(b,1,n,f)==(size_t)n&&fgetc(f)==EOF&&!ferror(f)&&!fclose(f));
 size_t count,bg,def;assert(verify((MarvelCookedBytes){b,(size_t)n},&count,&bg,&def));
 printf("Actual original RenderPriorityList rows %zu backgrounds %zu Default ordinal %zu, source step %.9g Default value %.9g, strict EOF\n",count,bg,def,1.0f/(float)count,1.0f-(float)def*(1.0f/(float)count));
 for(size_t i=0;i<(size_t)n;i++)assert(!verify((MarvelCookedBytes){b,i},&count,&bg,&def));free(b);puts("All source truncations refused; original source primitive typed host projection only.");
}
