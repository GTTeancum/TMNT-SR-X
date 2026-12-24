/* Host-only independent readback of actual private typed Playfield, sealed
 * native paired TLVL and actual native terrain matched from that source.
 * No generated source stages or synthetic floor probes. */
#include "marvel_stage01_tstg_terrain_write.h"
#include "marvel_tstg_body_floor.h"
#include "level_format.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static uint8_t*readfile(const char*path,size_t*n)
{
    FILE*f=fopen(path,"rb");assert(f&&!fseek(f,0,SEEK_END));long size=ftell(f);assert(size>0&&!fseek(f,0,SEEK_SET));
    uint8_t*b=malloc((size_t)size);assert(b&&fread(b,1,(size_t)size,f)==(size_t)size&&!fclose(f));*n=(size_t)size;return b;
}
static bool tile(void*ctx,size_t i,const MarvelCookedTileLayer*l)
{
    MarvelStage01NativeContent*s=ctx;
    if(i==0&&!s->has_collision&&marvel_cooked_string_equals(l->description,"Collision")){s->collision=*l;s->has_collision=true;}
    else if(i==1&&!s->has_ground&&marvel_cooked_string_equals(l->description,"Ground")){s->visible_ground=*l;s->has_ground=true;}
    else return false;return true;
}
static bool objects(void*ctx,size_t i,MarvelCookedBytes d,bool hidden)
{(void)d;(void)hidden;MarvelStage01NativeContent*s=ctx;if(i!=2||s->has_object_layer)return false;s->has_object_layer=true;return true;}
static int16_t independent(const MarvelStage01NativeContent*s,BodyBox b,float x,float y)
{
    assert(b.w>0&&b.h>0);MarvelCookedHeight p;int16_t h=0;const int scale=s->collision.tile_scale;
    if(b.w>scale||b.h>scale){assert(marvel_cooked_get_height(&s->collision,s->height_rows,s->height_count,x+(b.x+b.w/2),y+(b.y+b.h/2),&p));h=p.height;}
    const int cx[]={b.x,b.x+b.w-1,b.x,b.x+b.w-1};
    const int cy[]={b.y,b.y,b.y+b.h-1,b.y+b.h-1};
    for(unsigned i=0;i<4;i++){assert(marvel_cooked_get_height(&s->collision,s->height_rows,s->height_count,x+cx[i],y+cy[i],&p));if(p.height>h)h=p.height;}
    return h;
}
int main(int argc,char**argv)
{
    assert(argc==4);size_t sn,tn,ln;uint8_t*src=readfile(argv[1],&sn),*terrain=readfile(argv[2],&tn),*level=readfile(argv[3],&ln);
    MarvelStage01NativeContent s={0};MarvelCookedPlayfieldOps ops={.ctx=&s,.tile_layer=tile,.game_object_layer=objects};
    assert(marvel_cooked_playfield_read((MarvelCookedBytes){src,sn},&ops,&s.playfield)&&s.playfield.is_3d&&s.has_collision&&s.has_ground&&s.has_object_layer);
    s.height_count=(size_t)s.collision.width*s.collision.height;s.height_rows=calloc(s.height_count,sizeof *s.height_rows);assert(s.height_rows);
    assert(marvel_cooked_heightmap(&s.collision,marvel_stage01_collision_mask,NULL,s.height_rows,s.height_count));
    MarvelTstgTerrainReceipt receipt;CollisionMap m;MarvelTstgFloorView v;
    assert(marvel_tstg_terrain_receipt(terrain,tn,s.collision.width,s.collision.height,s.collision.tile_scale,&receipt)&&marvel_stage01_tstg_terrain_matches(&s,&receipt));
    assert(physicsReadMap(&m,s.collision.width,s.collision.height,s.collision.tile_scale,terrain)==terrain+tn&&marvel_tstg_terrain_bind_floor(&receipt,&m,&v));
    assert(ln>=sizeof(LvlHeader));const LvlHeader*h=(const LvlHeader*)level;
    assert(h->objectCount==412&&h->basicAnimCount==60&&h->objectsOffset<=ln&&412*sizeof(LvlObject)<=ln-h->objectsOffset&&
        h->basicAnimsOffset<=ln&&60*sizeof(LvlBasicAnim)<=ln-h->basicAnimsOffset);
    const LvlObject*rows=(const LvlObject*)(level+h->objectsOffset);const LvlBasicAnim*ba=(const LvlBasicAnim*)(level+h->basicAnimsOffset);
    unsigned basics=0,shadows=0,overrides=0,queries=0,mismatches=0;bool seen[60]={0};
    for(unsigned i=0;i<412;i++)if(rows[i].kind==LVL_OBJ_BASICANIM){
        assert(rows[i].data>=0&&rows[i].data<60&&!seen[rows[i].data]);seen[rows[i].data]=true;basics++;
        const LvlBasicAnim*b=ba+rows[i].data;if(!b->hasShadow)continue;shadows++;
        if(b->shadowFloorHeightOverride>-1){overrides++;continue;}
        const Rect*z=&b->shadowDetectionZone;BodyBox box={z->x,z->y,z->w,z->h};
        float x=rows[i].pos[0],y=rows[i].pos[1];MarvelTstgFloorSample a;MarvelTstgBodyFloorResult r=marvel_tstg_body_floor(&v,box,x,y,&a);
        assert(r!=MARVEL_TSTG_BODY_FLOOR_UNAVAILABLE);
        int16_t exact=r==MARVEL_TSTG_BODY_FLOOR_ACTUAL_EMPTY?0:a.height,source=independent(&s,box,x,y);
        assert(exact==source);uint16_t flags;bool empty;
        int16_t legacy=physicsFindFloor(&m,box,x,y,&flags,&empty);mismatches+=legacy!=exact;queries++;
        printf("Actual source Basic native row %u detection rect %d,%d,%d,%d: exact=%d stock=%d\n",i,box.x,box.y,box.w,box.h,exact,legacy);
    }
    assert(basics==60&&shadows&&queries);
    printf("PASS actual paired Basic rows %u, original ShadowEnabled %u, authored overrides %u, independent source rectangle samples %u, stock mismatches at authored positions %u\n",basics,shadows,overrides,queries,mismatches);
    free(src);free(terrain);free(level);free(s.height_rows);return 0;
}
