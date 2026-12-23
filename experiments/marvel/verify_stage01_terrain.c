#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <assert.h>
#include "marvel_stage01_tstg_terrain_write.h"

static bool tile(void *ctx,size_t i,const MarvelCookedTileLayer *layer)
{
    MarvelStage01NativeContent *s=ctx;
    if (i==0 && !s->has_collision &&
        marvel_cooked_string_equals(layer->description,"Collision")) {
        s->collision=*layer;
        s->has_collision=true;
    } else if (i==1 && !s->has_ground &&
        marvel_cooked_string_equals(layer->description,"Ground")) {
        s->visible_ground=*layer;
        s->has_ground=true;
    } else return false;
    return true;
}
static bool objects(void *ctx,size_t i,MarvelCookedBytes desc,bool hidden)
{
    (void)desc; (void)hidden;
    MarvelStage01NativeContent *s=ctx;
    if (i!=2 || s->has_object_layer) return false;
    s->has_object_layer=true;
    return true;
}
/* Host-only verification of an independently raw-DEFLATE-decoded original
 * Playfield. Pass its private decoded path; optionally specify a private
 * output path for the six-plane section. Never create the output in Git. */
int main(int argc,char **argv)
{
    if(argc<2 || argc>3) {
        fprintf(stderr,"usage: %s decoded-private-playfield [private-native-terrain-output]\n",argv[0]);
        return 2;
    }
    FILE *f=fopen(argv[1],"rb"); assert(f);
    unsigned char *src=malloc(1024*1024); assert(src);
    size_t n=fread(src,1,1024*1024,f); assert(feof(f));
    fclose(f);
    MarvelStage01NativeContent s={0};
    MarvelCookedPlayfieldOps ops={.ctx=&s,.tile_layer=tile,.game_object_layer=objects};
    assert(marvel_cooked_playfield_read((MarvelCookedBytes){src,n},&ops,&s.playfield));
    assert(s.playfield.is_3d && s.playfield.declared_layers==3 &&
           s.playfield.accepted_layers==3 && s.has_collision && s.has_ground &&
           s.has_object_layer);
    s.height_count=(size_t)s.collision.width*(size_t)s.collision.height;
    s.height_rows=calloc(s.height_count,sizeof *s.height_rows); assert(s.height_rows);
    assert(marvel_cooked_heightmap(&s.collision,marvel_stage01_collision_mask,NULL,
                                  s.height_rows,s.height_count));
    unsigned char *out=malloc(8*1024*1024); assert(out);
    size_t bytes=0;
    assert(marvel_stage01_write_tstg_terrain(&s,out,8*1024*1024,&bytes));
    MarvelTstgTerrainReceipt receipt;
    assert(marvel_tstg_terrain_receipt(out,bytes,s.collision.width,s.collision.height,
            s.collision.tile_scale,&receipt));
    assert(marvel_stage01_tstg_terrain_matches(&s,&receipt));
    CollisionMap m;
    assert(physicsReadMap(&m,s.collision.width,s.collision.height,
            s.collision.tile_scale,out)==out+bytes);
    MarvelTstgFloorView floor;
    assert(marvel_tstg_terrain_bind_floor(&receipt,&m,&floor));
    size_t samples=0;
    for (int y=0;y<s.collision.height;++y) for (int x=0;x<s.collision.width;++x)
        for (int sub=0;sub<3;++sub) {
            float wx=(x+(sub==0?.25f:sub==1?.75f:.5f))*s.collision.tile_scale;
            float wy=(y+(sub==0?.75f:sub==1?.25f:.5f))*s.collision.tile_scale;
            MarvelCookedHeight a;
            MarvelTstgFloorSample b;
            assert(marvel_cooked_get_height(&s.collision,s.height_rows,s.height_count,
                wx,wy,&a));
            assert(marvel_tstg_world_floor(&floor,wx,wy,&b));
            assert(a.height==b.height && a.pit_detection_height==b.pit_height &&
                   a.flag==b.flags);
            ++samples;
        }
    // The handoff's authored Player0Spawn marker is sampled, not injected.
    MarvelTstgFloorSample spawn;
    assert(marvel_tstg_world_floor(&floor,272,744,&spawn));
    printf("Original typed playfield %dx%d scale %d, %zu cells; native terrain %zu bytes; %zu source/native floor comparisons; authored Player0Spawn floor %d flags %u\n",s.collision.width,s.collision.height,s.collision.tile_scale,s.height_count,bytes,samples,(int)spawn.height,(unsigned)spawn.flags);
    for(unsigned p=0;p<6;++p)printf("plane %u: %u strips\n",p,(unsigned)receipt.planes[p].extent.distinct_strips);
    if(argc==3) {
        FILE *o=fopen(argv[2],"wb"); assert(o);
        assert(fwrite(out,1,bytes,o)==bytes); fclose(o);
    }
    free(out);free(s.height_rows);free(src);
}
