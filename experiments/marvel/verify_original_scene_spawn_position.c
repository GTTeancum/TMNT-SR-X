#include "marvel_original_scene_spawn_position.h"
#include <assert.h>
#include <stdio.h>
typedef struct Fixture {
    uint8_t id;MarvelOriginalSpawnPosition forced,markers[4],body[2];
    int32_t indices[4],tile;
    MarvelOriginalSpawnCamera camera;
    size_t markers_count,bodies_count,cam_reads,body_reads,drop_reads;
    bool is3d,allows_pits,drop,valid,active[2],selected[2];
    int16_t height;
    float resolution;
} Fixture;
static bool forced(void*u,uint8_t*i,MarvelOriginalSpawnPosition*p){Fixture*f=u;*i=f->id;*p=f->forced;return true;}
static bool camera(void*u,MarvelOriginalSpawnCamera*c){Fixture*f=u;*c=f->camera;++f->cam_reads;return true;}
static bool markers(void*u,size_t*n){*n=((Fixture*)u)->markers_count;return true;}
static bool marker(void*u,size_t i,int32_t*id,MarvelOriginalSpawnPosition*p){Fixture*f=u;assert(i<f->markers_count);*id=f->indices[i];*p=f->markers[i];return true;}
static bool bodies(void*u,size_t*n){*n=((Fixture*)u)->bodies_count;return true;}
static bool body(void*u,size_t i,bool*a,bool*s,MarvelOriginalSpawnPosition*p){Fixture*f=u;assert(i<f->bodies_count);++f->body_reads;*a=f->active[i];*s=f->selected[i];*p=f->body[i];return true;}
static bool field(void*u,bool*d,int32_t*s){Fixture*f=u;*d=f->is3d;*s=f->tile;return true;}
static bool flag(void*u,float x,float y,uint32_t*v){Fixture*f=u;(void)x;(void)y;*v=f->valid?512:0;return true;}
static bool height(void*u,float x,float y,int16_t*v){Fixture*f=u;(void)x;(void)y;*v=f->height;return true;}
static bool pits(void*u,bool*v){*v=((Fixture*)u)->allows_pits;return true;}
static bool drop(void*u,bool*v){Fixture*f=u;*v=f->drop;++f->drop_reads;return true;}
static bool resolution(void*u,float*v){*v=((Fixture*)u)->resolution;return true;}
static Fixture init(void){return(Fixture){.camera={0,0,64,32,1},.tile=8,.is3d=true,.height=7,.resolution=270};}
static MarvelOriginalSpawnPositionReceipt query(Fixture*f,int32_t id,bool at)
{
    MarvelOriginalSpawnPosOps o={f,forced,camera,markers,marker,bodies,body,field,flag,height,pits,drop,resolution};
    MarvelOriginalSpawnPositionReceipt r;assert(marvel_original_scene_get_spawn_position(&o,id,at,&r));return r;
}
static bool p(MarvelOriginalSpawnPositionReceipt r,float x,float y,float z){return r.result.x==x&&r.result.y==y&&r.result.z==z;}
int main(void)
{
    Fixture f=init();f.forced=(MarvelOriginalSpawnPosition){12,34,56};
    MarvelOriginalSpawnPositionReceipt r=query(&f,0,false);assert(r.branch==MARVEL_ORIGINAL_SPAWN_FORCED&&p(r,12,34,56)&&!f.cam_reads&&!r.height_reads);
    f.id=1;f.markers_count=2;f.indices[0]=1;f.indices[1]=0;f.markers[0]=(MarvelOriginalSpawnPosition){10,15,20};f.markers[1]=(MarvelOriginalSpawnPosition){100,140,6};
    r=query(&f,0,false);assert(r.branch==MARVEL_ORIGINAL_SPAWN_MARKER&&p(r,10,15,7)&&r.spawn_points==2&&r.height_reads==1);
    r=query(&f,0,true);assert(r.branch==MARVEL_ORIGINAL_SPAWN_MARKER&&p(r,100,140,6)&&!r.height_reads);
    f=init();f.markers_count=1;f.indices[0]=0;f.markers[0]=(MarvelOriginalSpawnPosition){64,15,9};
    f.bodies_count=2;f.active[0]=f.selected[0]=true;f.body[0]=(MarvelOriginalSpawnPosition){22,24,3};f.active[1]=f.selected[1]=true;f.body[1]=(MarvelOriginalSpawnPosition){44,10,9};
    f.drop=true;r=query(&f,0,false);assert(r.branch==MARVEL_ORIGINAL_SPAWN_EXISTING_PLAYER&&p(r,22,24,277)&&r.player_bodies==2&&f.body_reads==1);
    f=init();f.valid=f.allows_pits=f.drop=true;
    r=query(&f,0,true);assert(r.branch==MARVEL_ORIGINAL_SPAWN_TERRAIN&&p(r,32,24,39)&&r.terrain_candidates==2&&r.flag_reads==6&&r.height_reads==2&&f.drop_reads==2);
    f.drop=false;r=query(&f,0,false);assert(r.branch==MARVEL_ORIGINAL_SPAWN_TERRAIN&&p(r,32,24,7)&&r.height_reads==3);
    f.allows_pits=false;f.markers_count=1;f.indices[0]=0;f.markers[0]=(MarvelOriginalSpawnPosition){100,140,6};
    r=query(&f,0,false);assert(r.branch==MARVEL_ORIGINAL_SPAWN_RELEASE_THROW_FALLBACK&&p(r,100,140,7)&&r.release_throw_visits==1&&r.flag_reads==25);
    f=init();f.markers_count=1;f.indices[0]=0;f.markers[0]=(MarvelOriginalSpawnPosition){-.25f,.25f,11}; /* FNA ToPoint trunc zero */
    r=query(&f,0,false);assert(r.branch==MARVEL_ORIGINAL_SPAWN_MARKER&&p(r,-.25f,.25f,7));
    puts("PASS exact source GetSpawnPosition value fixtures forced/ordered marker/active Player/terrain/drop/actual release Throw fallback; no native placement.");
}
