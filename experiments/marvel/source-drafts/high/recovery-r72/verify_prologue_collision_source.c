#include "marvel_prologue_collision_source.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
typedef struct Owner {MarvelCookedBytes b;unsigned reads;bool allow;}Owner;
static bool owns(void*u,MarvelCookedBytes k,MarvelCookedBytes b){Owner*o=u;++o->reads;return o->allow&&marvel_cooked_string_equals(k,"Level\\Playfield\\LevelPrologue\\LevelPrologue")&&b.data==o->b.data&&b.size==o->b.size;}
int main(int argc,char**argv){
 assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);
 uint8_t*b=malloc(51834);assert(b);size_t n=fread(b,1,51834,f);assert(n==51833&&feof(f)&&!fclose(f));
 Owner owner={{b,n},0,true};MarvelPrologueCollisionSourceOps ops={&owner,owns};
 const char*k="Level\\Playfield\\LevelPrologue\\LevelPrologue";MarvelCookedBytes key={(const uint8_t*)k,strlen(k)};
 const size_t count=357u*36u;MarvelCookedHeight *rows=calloc(count,sizeof *rows);assert(rows);MarvelCookedTileLayer layer={0};
 assert(marvel_prologue_collision_heightmap(&ops,key,owner.b,&layer,rows,count)&&owner.reads==2);
 unsigned pit=0;for(int y=0;y<36;y++)for(int x=0;x<357;x++){int32_t id;uint8_t e;assert(marvel_cooked_tile_word(&layer,x,y,&id,&e));
 const MarvelCookedHeight*h=rows+(size_t)y*357+x;if(id==13){assert(h->height==-768&&h->flag==512);++pit;}}
 assert(pit==348);const MarvelCookedHeight*h=rows+19u*357+134;assert(h->height==-768&&h->flag==512);
 printf("actual Prologue source coordinate(134,19) Height%d PitDetectionHeight%d ScreenSpaceHeight%d Flag%u; actual%d pit cells\n",h->height,h->pit_detection_height,h->screen_space_height,h->flag,pit);
 MarvelCookedTileMask m;assert(!marvel_stage01_collision_mask(NULL,13,0,&m));
 owner.allow=false;assert(!marvel_prologue_collision_heightmap(&ops,key,owner.b,&layer,rows,count));owner.allow=true;
 assert(!marvel_prologue_collision_heightmap(&ops,(MarvelCookedBytes){key.data,key.size-1},owner.b,&layer,rows,count));
 assert(!marvel_prologue_collision_heightmap(&ops,key,owner.b,&layer,rows,count-1));
 /* Changed actual authored pit ID must not satisfy completed source profile. */
 size_t at=(size_t)(layer.words.data-owner.b.data)+(19u*357+134)*2u;assert(b[at]==13);b[at]=4;
 assert(!marvel_prologue_collision_heightmap(&ops,key,owner.b,&layer,rows,count));b[at]=13;
 free(rows);free(b);puts("source-qualified actual Prologue heightmap host pass; Stage01 guard unchanged");
}
