#ifndef MARVEL_STAGE01_TSTG_TERRAIN_WRITE_H
#define MARVEL_STAGE01_TSTG_TERRAIN_WRITE_H

#include <string.h>
#include "marvel_stage01_tstg_terrain_match.h"

/* Encode the original typed Stage01 Collision layer and its actual
 * GenerateHeightMap result using the stock native TSTG v5 six-plane
 * representation. The caller must own an accepted, retained source room;
 * this does not infer its identity or emit a Stage, Level, actor or art.
 * Private aligned output buffer is disjoint from all input backing.
 * False leaves the public byte count unchanged; discard partial bytes.
 *
 * Match tools/pack_stages.py::strip_array first: zero-pad the final
 * logical strip, sorted numeric distinct strips, u16 LE lookup, four-byte
 * alignment. No padding words are semantic cells. Tile IDs are optional
 * only when no original speed-modifier tile occurs. */
static inline void marvel_tstg_terrain_write16(uint8_t *p, uint16_t v)
{
    p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8);
}
static inline void marvel_tstg_terrain_write32(uint8_t *p, uint32_t v)
{
    p[0]=(uint8_t)v; p[1]=(uint8_t)(v>>8);
    p[2]=(uint8_t)(v>>16); p[3]=(uint8_t)(v>>24);
}

static inline bool marvel_stage01_native_terrain_cell(
    const MarvelStage01NativeContent *source, unsigned plane, size_t cell,
    uint16_t *value)
{
    const MarvelCookedHeight *h=source->height_rows+cell;
    int32_t tile;
    uint8_t effect;
    MarvelCookedTileMask masks;
    if (plane == MAP_HEIGHTS) *value=(uint16_t)h->height;
    else if (plane == MAP_PIT_HEIGHTS) *value=(uint16_t)h->pit_detection_height;
    else if (plane == MAP_FLAGS) {
        if (h->flag>UINT16_MAX) return false;
        *value=(uint16_t)h->flag;
    } else {
        const MarvelCookedTileLayer *map=&source->collision;
        const size_t width=(size_t)map->width;
        if (!marvel_cooked_tile_word(map,(int)(cell%width),(int)(cell/width),
                &tile,&effect) || tile<0 || tile>UINT8_MAX ||
            !marvel_stage01_collision_mask(NULL,tile,effect,&masks) ||
            masks.mask>UINT16_MAX || masks.mask_with_flip>UINT16_MAX)
            return false;
        if (plane==MAP_TILE_IDS) *value=(uint16_t)tile;
        else if (plane==MAP_TILE_MASKS) *value=(uint16_t)masks.mask;
        else if (plane==MAP_TILE_MASKS_FLIPPED) *value=(uint16_t)masks.mask_with_flip;
        else return false;
    }
    return true;
}

/* np.unique on the native writer sorts signed height/pit strips by
 * int16 value; compare the other two-byte planes as unsigned. */
static inline int marvel_tstg_numeric_strip_cmp(
    unsigned plane, const uint8_t *a, const uint8_t *b)
{
    if (plane==MAP_TILE_IDS)
        return memcmp(a,b,32);
    for (unsigned i=0; i<32; ++i) {
        int32_t av=marvel_tstg_terrain_le16(a+i*2);
        int32_t bv=marvel_tstg_terrain_le16(b+i*2);
        if (plane==MAP_HEIGHTS || plane==MAP_PIT_HEIGHTS) {
            if (av>=32768) av-=65536;
            if (bv>=32768) bv-=65536;
        }
        if (av!=bv) return av<bv ? -1 : 1;
    }
    return 0;
}

/* All strip indices stay in LE16 range; no pointer aliasing or host
 * endian dependencies. Keep the sorted strip dictionary private until
 * independent receipt and authored correspondence accept every cell. */
static inline bool marvel_stage01_write_tstg_terrain_plane(
    const MarvelStage01NativeContent *source, unsigned plane,
    size_t cells, uint8_t *out, size_t cap, size_t *written)
{
    if (cap<4) return false;
    const size_t entries=(cells+31)/32;
    const size_t lookup_bytes=(entries*2+3)&~(size_t)3;
    const unsigned elem=plane==MAP_TILE_IDS ? 1u : 2u;
    const size_t strip_bytes=(size_t)32*elem;
    if (lookup_bytes>cap-4) return false;
    uint8_t *lookup=out+4;
    uint8_t *dict=lookup+lookup_bytes;
    const size_t remaining=cap-4-lookup_bytes;
    memset(lookup,0,lookup_bytes);
    size_t used=0;
    for (size_t i=0; i<entries; ++i) {
        uint8_t key[64]={0};
        for (unsigned j=0; j<32 && i*32+j<cells; ++j) {
            uint16_t v;
            if (!marvel_stage01_native_terrain_cell(source,plane,i*32+j,&v))
                return false;
            if (elem==1) key[j]=(uint8_t)v;
            else marvel_tstg_terrain_write16(key+j*2,v);
        }
        size_t lo=0,hi=used;
        while (lo<hi) {
            const size_t mid=lo+(hi-lo)/2;
            if (marvel_tstg_numeric_strip_cmp(plane,dict+mid*strip_bytes,key)<0)
                lo=mid+1;
            else hi=mid;
        }
        if (lo==used || marvel_tstg_numeric_strip_cmp(
                plane,dict+lo*strip_bytes,key)!=0) {
            if (used==UINT16_MAX || used>=remaining/strip_bytes)
                return false;
            memmove(dict+(lo+1)*strip_bytes,dict+lo*strip_bytes,
                    (used-lo)*strip_bytes);
            memcpy(dict+lo*strip_bytes,key,strip_bytes);
            /* Sorted insertion changes the dictionary ids already
             * recorded for all earlier strips at or after this rank. */
            for (size_t j=0; j<i; ++j) {
                uint16_t old=marvel_tstg_terrain_le16(lookup+j*2);
                if (old>=lo) marvel_tstg_terrain_write16(lookup+j*2,old+1u);
            }
            ++used;
        }
        marvel_tstg_terrain_write16(lookup+i*2,(uint16_t)lo);
    }
    marvel_tstg_terrain_write32(out,(uint32_t)used);
    *written=4+lookup_bytes+used*strip_bytes;
    return true;
}

static inline bool marvel_stage01_write_tstg_terrain(
    const MarvelStage01NativeContent *source, uint8_t *out,
    size_t out_capacity, size_t *out_written)
{
    if (!source || !source->has_collision || !source->height_rows ||
        !out || (uintptr_t)out%4 || !out_written)
        return false;
    const MarvelCookedTileLayer *collision=&source->collision;
    if (collision->width<=0 || collision->height<=1 || collision->tile_scale<=0 ||
        !marvel_cooked_string_equals(collision->tileset_asset,"Editor\\collisionkit"))
        return false;
    const size_t cells=(size_t)collision->width*(size_t)collision->height;
    if (source->height_count!=cells) return false;
    bool emit_ids=false;
    /* Validate every original tile, including tiles hidden in drawing;
     * no stock fallback values or normalized support strips. */
    for (size_t i=0; i<cells; ++i) {
        uint16_t id;
        if (!marvel_stage01_native_terrain_cell(source,MAP_TILE_IDS,i,&id))
            return false;
        if (marvel_stage01_terrain_speed_id(id)) emit_ids=true;
    }
    size_t at=0;
    for (unsigned p=0; p<6; ++p) {
        if (p==MAP_TILE_IDS && !emit_ids) {
            if (out_capacity-at<4) return false;
            marvel_tstg_terrain_write32(out+at,0);
            at+=4;
        } else {
            size_t n=0;
            if (!marvel_stage01_write_tstg_terrain_plane(
                    source,p,cells,out+at,out_capacity-at,&n))
                return false;
            at+=n;
        }
    }
    MarvelTstgTerrainReceipt receipt;
    if (!marvel_tstg_terrain_receipt(out,at,collision->width,collision->height,
            collision->tile_scale,&receipt) ||
        !marvel_stage01_tstg_terrain_matches(source,&receipt))
        return false;
    *out_written=at;
    return true;
}
#endif
