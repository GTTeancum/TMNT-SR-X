#include "marvel_original_special_layer_prefix.h"
/* Reuse exact R217 patched abstract TileLayer constructor provider;
 * no actual source object allocation. */
#define main previous_r217_fixture_main
#include "verify-original-tile-layer-construction.c"
#undef main
typedef struct Special {
    F f;
    bool deny_call,deny_parent,deny_new,lose_parent_after_child;
    MarvelOriginalTileLayerCtorOps tile;
    MarvelOriginalLayerCtorOps base;
} Special;
static bool owns_call(void*p,const MarvelOriginalSpecialLayerCallRef*r){
    Special*s=p;return s->f.own&&!s->deny_call&&eq(r->playfield,R(11))&&eq(r->occurrence,R(15))&&
       (r->index==0||r->index==-2)&&(eq(r->description,R(13))||!r->description.object)&&
       (eq(r->filename,R(14))||!r->filename.object);
}
static bool owns_parent(void*p,const MarvelOriginalPlayfieldSpecialLayerBoundary*b,const MarvelOriginalSpecialLayerCallRef*r){
    return owns_call(p,r)&&!((Special*)p)->deny_parent&&(!((Special*)p)->lose_parent_after_child||!((Special*)p)->f.n)&&eq(b->actual.occurrence,R(12));
}
static bool allocate(void*p,const MarvelOriginalSpecialLayerCallRef*r,MarvelOriginalLayerCtorRef*out,const MarvelOriginalTileLayerCtorOps**ops){
    Special*s=p;assert(owns_call(p,r));*out=(MarvelOriginalLayerCtorRef){R(0),R(1)};*ops=&s->tile;return step(&s->f,'Q');
}
static bool owns_new(void*p,const MarvelOriginalSpecialLayerCallRef*r,const MarvelOriginalLayerCtorRef*t){
    return owns_call(p,r)&&!((Special*)p)->deny_new&&eq(t->layer,R(0))&&eq(t->occurrence,R(1));
}
static void prepare(Special*s){
    memset(s,0,sizeof*s);reset(&s->f);
    s->base=(MarvelOriginalLayerCtorOps){.ctx=s,.owns_constructor=own,.write_empty_description=desc,.object_ctor=base};
    s->tile=(MarvelOriginalTileLayerCtorOps){.ctx=s,.owns_constructor=own,.write_tile_size=size,.write_empty_tileset_filename=filename,
        .new_texture_list=textures,.write_texture_list=wtextures,.write_tile_scale=scale,.new_index_list=indexes,.write_index_list=windexes,
        .vector2_zero=zero,.write_super_parallax_position=pos,.write_empty_tileset_info_path=info,.write_super_parallax_speed=speed,
        .new_render_priority_id=priority,.write_priority=wpriority,.base=&s->base,.new_tilemap=newmap,.write_tilemap_field=wmap,
        .read_tilemap_field=readmap,.new_tile_row=newrow,.store_map_row=storerow,.read_map_row=readrow,.new_tile_receiver=newtile,
        .store_row_tile=storetile,.color_white=white,.write_color_tint=tint};
    s->f.tileops.ctx=s;
}
int main(void){
    Special s;prepare(&s);
    MarvelOriginalSpecialLayerCallRef r={R(11),R(15),0,R(13),R(14)};
    MarvelOriginalPlayfieldSpecialLayerBoundary prior={{R(11),R(12)},R(13),R(14),16502,0x82,16527,0};
    MarvelOriginalSpecialLayerPrefixOps o={&s,owns_call,owns_parent,allocate,owns_new};
    MarvelOriginalSpecialLayerFilenameBoundary b={0};
    const char*trace="QsftTSnNzpizvrPDBmMgaAgjkOIK";
    T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_AWAIT_FILENAME);
    T(!strcmp(s.f.log,trace));T(b.method==16527&&b.call_il==9&&b.callee==16605&&eq(b.actual.playfield,r.playfield)&&eq(b.actual.occurrence,r.occurrence)&&b.actual.index==0&&eq(b.actual.description,r.description)&&eq(b.actual.filename,r.filename)&&eq(b.tile_layer.layer,R(0))&&eq(b.tile_layer.occurrence,R(1)));
    for(size_t i=1;i<=strlen(trace);i++){prepare(&s);s.f.fail=i;b=(MarvelOriginalSpecialLayerFilenameBoundary){0};T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE&&!b.method&&s.f.n==i&&!strncmp(s.f.log,trace,i));prepare(&s);s.f.lose=i;T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE&&!b.method&&s.f.n==i&&!strncmp(s.f.log,trace,i));}
    prepare(&s);s.deny_parent=true;T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE&&!s.f.n);
    prepare(&s);s.lose_parent_after_child=true;b=(MarvelOriginalSpecialLayerFilenameBoundary){0};T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE&&!b.method&&!strcmp(s.f.log,trace));
    prepare(&s);prior.call_il++;T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE&&!s.f.n);prior.call_il--;
    prepare(&s);prior.actual.occurrence.lifetime++;T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE&&!s.f.n);prior.actual.occurrence.lifetime--;
    prepare(&s);prior.filename.lifetime++;T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE&&!s.f.n);prior.filename.lifetime--;
    prepare(&s);r.index=-2;T(marvel_original_playfield_ctor_special_layer_prefix(&prior,&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE&&!s.f.n);
    T(marvel_original_playfield_special_layer_prefix(&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_AWAIT_FILENAME&&b.actual.index==-2&&!strcmp(s.f.log,trace));
    prepare(&s);r.index=0;r.description=(MarvelOriginalRepresentativeRef){0};r.filename=(MarvelOriginalRepresentativeRef){0};
    T(marvel_original_playfield_special_layer_prefix(&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_AWAIT_FILENAME&&!b.actual.description.object&&!b.actual.filename.object&&!strcmp(s.f.log,trace));
    prepare(&s);s.deny_new=true;T(marvel_original_playfield_special_layer_prefix(&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE&&!strcmp(s.f.log,"Q"));
    prepare(&s);s.tile.ctx=NULL;T(marvel_original_playfield_special_layer_prefix(&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_INCOMPLETE&&!strcmp(s.f.log,"Q"));
    prepare(&s);s.deny_call=true;T(marvel_original_playfield_special_layer_prefix(&r,&o,&b)==MARVEL_ORIGINAL_SPECIAL_LAYER_UNAVAILABLE&&!s.f.n);
    printf("PASS %u original special-layer prefix composition checks\n",checks);
}
