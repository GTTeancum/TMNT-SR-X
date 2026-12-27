#include "marvel_prologue_native_map_owner.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
enum {WIDTH=357,HEIGHT=36,TILE_SIZE=8,CELLS=WIDTH*HEIGHT,STRIPS=(CELLS+31)/32,VALUES=STRIPS*32};
struct MarvelPrologueNativeMapStorage {
 uint16_t strip[STRIPS]; /* same identity lookup on all six native planes */
 int16_t heights[VALUES],pit[VALUES];
 uint16_t flags[VALUES],masks[VALUES],flipped[VALUES];
 uint8_t ids[VALUES];
};
_Static_assert(STRIPS==402&&VALUES==12864&&sizeof(MarvelPrologueNativeMapStorage)==142308,"native source map extent");
static bool fail(MarvelPrologueNativeMapOwner*o){if(o)o->failed=true;return false;}
static bool same(const MarvelPrologueNativeMapOwner*o,const MarvelProloguePlayfieldRuntime*p){
 return o&&o->prepared&&!o->failed&&!o->retired&&o->ops&&p&&p==o->playfield&&p->prepared&&
    p->scene==o->scene&&p->stage_owner==o->stage_owner&&p->actual_registry==o->registry&&p->actual_playfield==o->actual_playfield&&
    p->context==o->context&&p->ticket==o->ticket&&p->scene_id==o->scene_id&&p->incarnation==o->incarnation;
}
/* Native physics.h array representation, not a file format or alternate
   terrain generator. The actual #16550 source rows already exist. Identity
   strips are valid native 32-cell lookup; no compression is required.
   The unused final 12 cells are never source coordinates. */
static bool materialize(MarvelPrologueNativeMapStorage*s,CollisionMap*m,const MarvelCookedTileLayer*l,const MarvelCookedHeight*h,size_t n){
 if(!s||!m||!l||!h||n!=CELLS||l->width!=WIDTH||l->height!=HEIGHT||l->tile_size!=TILE_SIZE||l->tile_scale!=TILE_SIZE)return false;
 for(unsigned i=0;i<STRIPS;i++)s->strip[i]=(uint16_t)i;
 unsigned c4=0,c5=0,c13=0;
 for(size_t i=0;i<n;i++){
  int32_t id;uint8_t effect;
  if(!marvel_cooked_tile_word(l,(int)(i%WIDTH),(int)(i/WIDTH),&id,&effect)||effect||h[i].flag>UINT16_MAX)return false;
  uint16_t mask;
  switch(id){case 4:mask=256;c4++;break;case 5:mask=128;c5++;break;case 13:mask=512;c13++;break;default:return false;}
  s->ids[i]=(uint8_t)id;s->heights[i]=h[i].height;s->pit[i]=h[i].pit_detection_height;s->flags[i]=(uint16_t)h[i].flag;s->masks[i]=s->flipped[i]=mask;
 }
 if(c4!=5721||c5!=6783||c13!=348)return false;
 *m=(CollisionMap){.width=WIDTH,.height=HEIGHT,.tileSize=TILE_SIZE,.heights=s->heights,.flags=s->flags,.pitHeights=s->pit,.tileMasks=s->masks,.tileMasksFlipped=s->flipped,.tileIds=s->ids,.tilePow2=true,.tileShift=3,.tileInverse=.125f};
 for(unsigned i=0;i<6;i++)m->strips[i]=s->strip;
 return true;
}
bool marvel_prologue_native_map_prepare(MarvelPrologueNativeMapOwner*o,const MarvelPrologueNativeMapOwnerOps*ops,MarvelProloguePlayfieldRuntime*p){
 if(!o||o->prepared||!ops||!p||!p->prepared||p->failed||p->initialized||p->heightmap_generation_visits||p->heightmap_publish_live||!p->scene||p->scene->map||
    !ops->owns_prepare||!ops->owns_generated_source||!ops->retain_native_allocation||!ops->owns_native_allocation||!ops->owns_retirement||!ops->retire_native_allocation)return false;
 *o=(MarvelPrologueNativeMapOwner){.ops=ops,.playfield=p,.scene=p->scene,.stage_owner=p->stage_owner,.registry=p->actual_registry,.actual_playfield=p->actual_playfield,.context=p->context,.ticket=p->ticket,.scene_id=p->scene_id,.incarnation=p->incarnation,.prepared=true};
 return same(o,p)&&ops->owns_prepare(ops->ctx,o,p)||fail(o);
}
static bool backing(const MarvelPrologueNativeMapOwner*o){
 const MarvelPrologueNativeMapStorage*s=o->storage;const CollisionMap*m=&o->map;
 if(!s||m->width!=WIDTH||m->height!=HEIGHT||m->tileSize!=TILE_SIZE||!m->tilePow2||m->tileShift!=3||m->tileInverse!=.125f||
    m->heights!=s->heights||m->flags!=s->flags||m->pitHeights!=s->pit||m->tileMasks!=s->masks||m->tileMasksFlipped!=s->flipped||m->tileIds!=s->ids)return false;
 for(unsigned i=0;i<6;i++)if(m->strips[i]!=s->strip||o->lease.strip_count[i]!=STRIPS||o->lease.value_count[i]!=VALUES)return false;
 return o->lease.map==m&&o->lease.allocation==o->allocation&&o->allocation;
}
bool marvel_prologue_native_map_publish(MarvelPrologueNativeMapOwner*o,const MarvelProloguePlayfieldRuntime*p,const MarvelCookedTileLayer*l,const MarvelCookedHeight*h,size_t n){
 if(!same(o,p)||o->published||o->storage||p->failed||p->scene->map||
    !marvel_prologue_playfield_runtime_owns_heightmap_publish(p,l,h,n)||
    !o->ops->owns_generated_source(o->ops->ctx,o,p,l,h,n))return fail(o);
 MarvelPrologueNativeMapStorage*s=calloc(1,sizeof *s);if(!s)return fail(o);
 if(!materialize(s,&o->map,l,h,n)){free(s);memset(&o->map,0,sizeof o->map);return fail(o);}
 /* Real root records native storage lifetime separately from source
    Playfield incarnation. No guessed serial or successful claim on error. */
 o->storage=s;o->source_layer=l;o->source_heights=h;o->count=n;
 if(!o->ops->retain_native_allocation(o->ops->ctx,o,&o->map,s,&o->allocation)||!o->allocation)return fail(o);
 o->lease=(MarvelPrologueNativeMapLease){.map=&o->map,.allocation=o->allocation};
 for(unsigned i=0;i<6;i++){o->lease.strip_count[i]=STRIPS;o->lease.value_count[i]=VALUES;}
 if(!backing(o)||!marvel_prologue_playfield_runtime_owns_heightmap_publish(p,l,h,n)||
    !o->ops->owns_generated_source(o->ops->ctx,o,p,l,h,n)||
    !o->ops->owns_native_allocation(o->ops->ctx,o,&o->map,s,o->allocation)||p->scene->map)return fail(o);
 /* Actual native Scene backing now installed, not a synthetic Stage or
    a second map. R73 immediately checks all 12,852 cells and exact lease. */
 p->scene->map=&o->map;o->published=true;return true;
}
bool marvel_prologue_native_map_owns(const MarvelPrologueNativeMapOwner*o,const MarvelProloguePlayfieldRuntime*p,const MarvelPrologueNativeMapLease*l){
 if(!same(o,p)||!o->published||!l||p->scene->map!=&o->map||o->source_layer!=&p->collision||o->source_heights!=p->heights||o->count!=p->count||
    p->heightmap_generation_visits!=1||!backing(o)||l->map!=&o->map||l->allocation!=o->allocation)return false;
 for(unsigned i=0;i<6;i++)if(l->strip_count[i]!=o->lease.strip_count[i]||l->value_count[i]!=o->lease.value_count[i])return false;
 return o->ops->owns_native_allocation(o->ops->ctx,o,&o->map,o->storage,o->allocation);
}
bool marvel_prologue_native_map_read(const MarvelPrologueNativeMapOwner*o,const MarvelProloguePlayfieldRuntime*p,MarvelPrologueNativeMapLease*out){
 if(!out||!o||!marvel_prologue_native_map_owns(o,p,&o->lease))return false;*out=o->lease;return true;
}
bool marvel_prologue_native_map_read_floor_view(const MarvelPrologueNativeMapOwner*o,const MarvelProloguePlayfieldRuntime*p,MarvelTstgFloorView*out){
 if(!out||!o||!marvel_prologue_native_map_owns(o,p,&o->lease)||
    !p->ops->owns_actual_visit(p->ops->ctx,p,MPF_HEIGHT_QUERY,p->resets))return false;
 /* Retained native map extents are actual allocation lengths, not
    inferred from borrowed pointers. Reuse existing exact source query. */
 const MarvelTstgFloorExtent e={STRIPS,STRIPS};
 *out=(MarvelTstgFloorView){&o->map,e,e,e};return true;
}
bool marvel_prologue_native_map_retire(MarvelPrologueNativeMapOwner*o){
 /* A partial failure may still own storage. Never release an admitted
    physical backing behind a native consumer, even on failure. */
 if(!o||!o->prepared||o->retired||!o->storage||!o->ops->owns_retirement(o->ops->ctx,o))return false;
 if(o->published&&o->scene->map!=&o->map)return false;
 if(o->allocation&&(!o->ops->owns_native_allocation(o->ops->ctx,o,&o->map,o->storage,o->allocation)||
    !o->ops->retire_native_allocation(o->ops->ctx,o,o->allocation)))return false;
 if(o->published)o->scene->map=NULL;
 free(o->storage);o->storage=NULL;o->allocation=0;memset(&o->map,0,sizeof o->map);memset(&o->lease,0,sizeof o->lease);
 o->source_layer=NULL;o->source_heights=NULL;o->count=0;o->published=false;o->retired=true;return true;
}
#endif
