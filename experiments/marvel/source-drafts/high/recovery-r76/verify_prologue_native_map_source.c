/* Actual named source -> native CollisionMap arrays, host diagnostic only.
   No actual physical Stage/Scene owner or source publication is simulated. */
#include "marvel_prologue_native_map_owner.c"
#include <assert.h>
#include <stdio.h>
typedef struct Fixture{MarvelCookedBytes source;}Fixture;
static bool owns_source(void*u,MarvelCookedBytes k,MarvelCookedBytes b){
 Fixture*f=u;return b.data==f->source.data&&b.size==f->source.size&&marvel_cooked_string_equals(k,"Level\\Playfield\\LevelPrologue\\LevelPrologue");
}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);uint8_t*b=malloc(51834);assert(b);
 size_t n=fread(b,1,51834,f);assert(n==51833&&feof(f)&&!fclose(f));
 Fixture a={{b,n}};MarvelPrologueCollisionSourceOps ops={&a,owns_source};
 const char*key="Level\\Playfield\\LevelPrologue\\LevelPrologue";MarvelCookedBytes k={(const uint8_t*)key,strlen(key)};
 MarvelCookedTileLayer l={0};MarvelCookedHeight*h=calloc(CELLS,sizeof *h);assert(h);
 assert(marvel_prologue_collision_heightmap(&ops,k,a.source,&l,h,CELLS));
 MarvelPrologueNativeMapStorage*s=calloc(1,sizeof *s);assert(s);CollisionMap m={0};
 assert(materialize(s,&m,&l,h,CELLS));
 unsigned pits=0;size_t queries=0,stock_differences=0;
 const MarvelTstgFloorExtent extent={STRIPS,STRIPS};const MarvelTstgFloorView view={&m,extent,extent,extent};
 for(size_t i=0;i<CELLS;i++){
  int32_t id;uint8_t e;assert(marvel_cooked_tile_word(&l,(int)(i%WIDTH),(int)(i/WIDTH),&id,&e)&&!e);
  uint16_t mask=id==4?256:id==5?128:512;
  assert(mapHeight(&m,i)==h[i].height&&mapFlags(&m,i)==h[i].flag&&mapPitHeight(&m,i)==h[i].pit_detection_height&&mapTileMask(&m,i)==mask&&mapTileMaskFlipped(&m,i)==mask&&mapTileId(&m,i)==id);
  if(id==13){++pits;assert(h[i].height==-768&&h[i].flag==512);}
  float x=(float)(i%WIDTH)*8.f,y=(float)(i/WIDTH)*8.f;
  for(unsigned dy=0;dy<2;dy++)for(unsigned dx=0;dx<2;dx++){
   float px=x+(dx?4.f:0.f),py=y+(dy?4.f:0.f);MarvelCookedHeight z;uint16_t flags;
   assert(marvel_cooked_get_height(&l,h,CELLS,px,py,&z));
   MarvelTstgFloorSample sample;assert(marvel_tstg_world_floor(&view,px,py,&sample));
   assert(sample.height==z.height&&sample.flags==z.flag&&sample.pit_height==z.pit_detection_height);++queries;
   /* Stock path stays unchanged; actual source row rule is distinct. */
   if(physicsHeightAt(&m,px,py,&flags)!=z.height||flags!=z.flag||physicsPitHeightAt(&m,px,py)!=z.pit_detection_height)++stock_differences;
  }
 }
 assert(pits==348&&queries==CELLS*4&&mapHeight(&m,19*WIDTH+134)==-768);
 assert(!materialize(s,&m,&l,h,CELLS-1));
 /* Deliberately absent actual root/Playfield publish occurrence must not
    create or attach a map even with real source rows. */
 MarvelPrologueNativeMapOwner no={0};Scene scene={0};MarvelProloguePlayfieldRuntime p={.scene=&scene};
 assert(!marvel_prologue_native_map_publish(&no,&p,&l,h,CELLS)&&!scene.map&&!no.storage&&!no.published);
 printf("actual named source -> native map host %d cells, %u pits, %zu height/pit/flag native query comparisons, %d strips, %d values, storage %zu bytes; %zu stock world-query differences (not source path). No actual Scene.map publication.\n",CELLS,pits,queries,STRIPS,VALUES,sizeof *s,stock_differences);
 free(s);free(h);free(b);return 0;
}
