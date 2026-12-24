/* Actual original loose ordinary FX typed source assertion. Native asset
 * parser/full sheet decoder independently qualifies exact Spark source. */
#include "marvel_stage01_attack_fx_input.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 unsigned char b[1024];size_t n=fread(b,1,sizeof b,f);assert(feof(f)&&!ferror(f));fclose(f);
 const char*k="FX\\CosmicCubePickupSparks";
 MarvelCookedBytes key={(const unsigned char*)k,strlen(k)};
 MarvelStage01AttackFXInput x;
 assert(marvel_stage01_attack_fx_input_read((MarvelCookedBytes){b,n},key,&x));
 assert(n==310&&marvel_cooked_string_equals(x.animator_key,"Animations\\Pickup\\CosmicCube\\Spark\\Spark")&&
    !x.start_animation.size&&!x.end_animation.size&&x.time_min==0.f&&x.time_max==0.f&&x.die_animation&&!x.die_timer&&
    !x.persistent&&x.prefix.starts_active&&x.enable_messages&&x.orientation==0&&x.face_right&&!x.prefix.render_priority.size);
 for(size_t i=0;i<4;i++)assert(x.animation_color[i]==255);
 assert(!marvel_stage01_attack_fx_input_read((MarvelCookedBytes){b,n-1},key,&x));
 puts("Actual original ordinary FX typed exact EOF; source time range 0..0, original equal range still consumes actual NextDouble");
 return 0;
}
