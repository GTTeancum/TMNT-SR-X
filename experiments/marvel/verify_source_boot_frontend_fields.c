/* HOST original typed source read; no actual entered context or media. */
#include "marvel_stage01_source_boot_frontend.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){
    assert(argc==2);
    FILE*f=fopen(argv[1],"rb");assert(f&&!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0&&!fseek(f,0,SEEK_SET));
    uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n&&!fclose(f));
    MarvelSourceBootFrontendFields x={0};assert(marvel_source_boot_frontend_fields_read((MarvelCookedBytes){b,(size_t)n},&x));
    printf("entry=%.*s\nlogo=%.*s\nmain=%.*s\nvideo=%.*s\n",(int)x.entry.size,x.entry.data,(int)x.logo.size,x.logo.data,
        (int)x.main_menu.size,x.main_menu.data,(int)x.opening_video.size,x.opening_video.data);
    assert(x.found==15&&x.ready&&x.source.data==b);
    MarvelSourceBootFrontendFields truncated={0};assert(!marvel_source_boot_frontend_fields_read((MarvelCookedBytes){b,(size_t)n-1},&truncated)&&!truncated.ready);
    free(b);return 0;
}
