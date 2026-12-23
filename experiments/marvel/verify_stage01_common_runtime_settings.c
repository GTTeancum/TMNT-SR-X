#include "marvel_stage01_common_runtime_settings.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes load(const char*p)
{
    FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);
    rewind(f);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    return(MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv)
{
    assert(argc==3);
    MarvelCookedBytes eng=load(argv[1]),game=load(argv[2]);
    MarvelCommonRuntimeSettings s={0};
    assert(marvel_common_runtime_settings_read(eng,game,1,&s));
    assert(s.sector[0]==512&&s.sector[1]==512);
    printf("source original shadow=%d hop=%g blink=%g sector=%g,%g\n",
        s.shadow_type,s.hop_max,s.blink_frequency,s.sector[0],s.sector[1]);
    uint8_t clear[4]={0},custom[4]={9,10,11,255};
    for(int i=0;i<3;i++) {
        FlashAnim a={0},b={0};
        assert(marvel_common_runtime_pulse_native(s.pulse+i,clear,&a));
        assert(marvel_common_runtime_pulse_native(s.pulse+i,custom,&b));
        assert(a.count==b.count&&a.delay==.01f&&a.mode==FLASH_MODE_FLASH);
        for(int f=0;f<a.count;f++){assert(!memcmp(a.colors[f],s.pulse[i].rgba,3));assert(!memcmp(b.colors[f],custom,3));}
        printf("pulse %d %u,%u,%u,%u durations %g,%g steps %d native frames %d\n",i,
            s.pulse[i].rgba[0],s.pulse[i].rgba[1],s.pulse[i].rgba[2],s.pulse[i].rgba[3],
            s.pulse[i].fade_in,s.pulse[i].fade_out,s.pulse[i].steps,a.count);
        free(a.colors);free(b.colors);
    }
    assert(!marvel_common_runtime_settings_read((MarvelCookedBytes){eng.data,eng.size-1},game,1,&s));
    assert(!marvel_common_runtime_settings_read(eng,(MarvelCookedBytes){game.data,game.size-1},1,&s));
    free((void*)eng.data);free((void*)game.data);
    puts("actual source common runtime settings and pulse allocation: PASS");return 0;
}
