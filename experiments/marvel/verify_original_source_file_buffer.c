/* Independent read-only comparison of the exact same original PCM file
 * bytes under absolute seeks versus actual-position-aware retained buffer.
 * No audio render, event request, generated music or native playback. */
#include <assert.h>
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);
 FILE*ref=fopen(argv[1],"rb"),*candidate=fopen(argv[1],"rb");assert(ref&&candidate);
 assert(!setvbuf(candidate,NULL,_IOFBF,65536));
 assert(!fseek(ref,0,SEEK_END));long extent=ftell(ref);assert(extent>131072);
 assert(!fseek(ref,0,SEEK_SET));
 uint8_t a[16384],b[16384];
 size_t checks=0,skips=0;
 /* Traverse every real byte twice in bounded chunks: sequential pass and
  * interleave two borrower positions on one actual retained FILE. */
 for(unsigned pass=0;pass<2;pass++){
  long first=0,second=extent/2;
  for(;;){
   long at;
   if(!pass){if(first>=extent)break;at=first;first+=sizeof a;}
   else if(first>=extent/2&&second>=extent)break;
   else if((checks&1u)&&second<extent){at=second;second+=sizeof a;}
   else if(first<extent/2){at=first;first+=sizeof a;}
   else{at=second;second+=sizeof a;}
   size_t n=extent-at<(long)sizeof a?(size_t)(extent-at):sizeof a;
   assert(!fseek(ref,at,SEEK_SET)&&fread(a,1,n,ref)==n);
   long here=ftell(candidate);
   if(here==at)++skips;else assert(!fseek(candidate,at,SEEK_SET));
   assert(fread(b,1,n,candidate)==n&&!memcmp(a,b,n));++checks;
  }
 }
 assert(!fseek(ref,0,SEEK_END)&&!fseek(candidate,0,SEEK_END));
 assert(fgetc(ref)==EOF&&fgetc(candidate)==EOF&&feof(ref)&&feof(candidate)&&!ferror(ref)&&!ferror(candidate));
 assert(skips&&checks&&fclose(ref)==0&&fclose(candidate)==0);
 printf("Actual private source bytes: %zu chunk comparisons, %zu exact matching-position redundant seeks avoided; identical bytes and EOF\n",checks,skips);
 return 0;
}
