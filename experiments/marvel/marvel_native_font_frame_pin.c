#include "marvel_native_font_frame_pin.h"
#include <string.h>

static bool add(size_t*a,size_t b){if(b>SIZE_MAX-*a)return false;*a+=b;return true;}
static bool exact_tile(const MarvelNativeFontTile*t){
 return t&&t->live&&t->texture.data&&t->texture.width==t->width&&t->texture.height==t->height&&
   (uint32_t)t->texture.fmt==t->format&&t->texture.size==t->decoded_bytes&&t->decoded_bytes;
}
size_t marvel_native_font_pin_plan_scratch(const MarvelNativePagedFont*f){
 return marvel_native_paged_font_live(f)&&f->tile_count&&f->tile_count<=SIZE_MAX-7u?(f->tile_count+7u)/8u:0;
}
static bool plan_live(const MarvelNativeFontPinPlan*p){
 const MarvelNativePagedFont*f=p?p->font:NULL;
 return p&&p->live&&!p->failed&&p->seen&&marvel_native_paged_font_live(f)&&!f->frame_open&&
   p->generation==f->source_generation&&p->resource==f->resource&&p->lease==f->lease&&p->clock==f->clock&&
   p->tile_count==f->tile_count&&p->scratch_bytes==marvel_native_font_pin_plan_scratch(f);
}
bool marvel_native_font_pin_plan_begin(MarvelNativeFontPinPlan*p,const MarvelNativePagedFont*f,uint8_t*b,size_t n){
 size_t need=marvel_native_font_pin_plan_scratch(f);
 if(!p||p->live||!need||!b||n<need||f->frame_open)return false;
 memset(b,0,need);*p=(MarvelNativeFontPinPlan){.font=f,.seen=b,.scratch_bytes=need,.tile_count=f->tile_count,
   .generation=f->source_generation,.resource=f->resource,.lease=f->lease,.clock=f->clock,.live=true};return true;
}
static bool visit(void*u,const MarvelPagedFontPiece*q){
 MarvelNativeFontPinPlan*p=u;const MarvelNativePagedFont*f=p->font;
 if(!q||q->source_page>=f->page_count||q->source_x<0||q->source_y<0||q->local_x<0||q->local_y<0||q->width<=0||q->height<=0)return false;
 const MarvelNativeFontPage*page=f->pages+q->source_page;
 if(page->extent.width<=0||page->extent.height<=0||page->first_tile>f->tile_count||page->tile_count>f->tile_count-page->first_tile)return false;
 size_t columns=((size_t)page->extent.width+MARVEL_FONT_TILE_SIZE-1u)/MARVEL_FONT_TILE_SIZE,
   lines=((size_t)page->extent.height+MARVEL_FONT_TILE_SIZE-1u)/MARVEL_FONT_TILE_SIZE;
 if(!columns||q->tile_x>=columns||q->tile_y>=lines||q->tile_y>(SIZE_MAX-q->tile_x)/columns)return false;
 size_t offset=q->tile_y*columns+q->tile_x;if(offset>=page->tile_count)return false;
 size_t i=page->first_tile+offset;const MarvelNativeFontTile*t=f->tiles+i;
 if(t->page!=q->source_page||t->x!=(size_t)q->tile_x*MARVEL_FONT_TILE_SIZE||t->y!=(size_t)q->tile_y*MARVEL_FONT_TILE_SIZE||
    t->x>(size_t)q->source_x||t->y>(size_t)q->source_y||(size_t)q->source_x-t->x!=(size_t)q->local_x||
    (size_t)q->source_y-t->y!=(size_t)q->local_y||(size_t)q->local_x>t->source_width||
    (size_t)q->local_y>t->source_height||(size_t)q->width>t->source_width-(size_t)q->local_x||
    (size_t)q->height>t->source_height-(size_t)q->local_y||!t->decoded_bytes)return false;
 uint8_t bit=(uint8_t)(1u<<(i&7u));
 if(!(p->seen[i/8u]&bit)){
  if(!add(&p->selected,1)||!add(&p->logical_bytes,t->decoded_bytes))return false;
  p->seen[i/8u]|=bit;
 }
 return true;
}
bool marvel_native_font_pin_plan_glyph(MarvelNativeFontPinPlan*p,int32_t code,unsigned layers){
 if(!plan_live(p)||!layers||(layers&~7u))return false;
 const MarvelNativePagedFont*f=p->font;MarvelOriginalFontGlyph g;
 if(!marvel_native_paged_font_glyph_read(f,code,&g)){p->failed=true;return false;}
 for(unsigned l=0;l<3;l++)if(layers&(1u<<l))
  if(!marvel_paged_font_glyph_pieces(&f->source,&g,(MarvelOriginalGlyphLayer)l,f->source_pages,f->page_count,visit,p)){p->failed=true;return false;}
 if(!add(&p->glyph_visits,1)){p->failed=true;return false;}return true;
}
bool marvel_native_font_frame_pin_snapshot(const MarvelNativePagedFont*f,MarvelNativeFontFramePinSnapshot*out){
 if(!out||!marvel_native_paged_font_live(f)||!f->tiles)return false;
 MarvelNativeFontFramePinSnapshot r={.fonts=1,.generation=f->source_generation,.frame_open=f->frame_open,.cache_budget=f->cache_budget};
 for(size_t i=0;i<f->tile_count;i++){
  const MarvelNativeFontTile*t=f->tiles+i;
  if(!t->live){if(t->pinned)return false;continue;}
  if(!exact_tile(t)||!add(&r.resident_tiles,1)||!add(&r.resident_bytes,t->decoded_bytes))return false;
  if(t->pinned&&(!f->frame_open||!add(&r.pinned_tiles,1)||!add(&r.pinned_bytes,t->decoded_bytes)))return false;
 }
 if(r.resident_bytes!=f->resident_bytes||r.resident_bytes>r.cache_budget||r.pinned_bytes>r.resident_bytes)return false;
 *out=r;return true;
}
bool marvel_native_font_pin_plan_result(const MarvelNativeFontPinPlan*p,MarvelNativeFontPinRequirement*out){
 if(!out||!plan_live(p))return false;
 MarvelNativeFontFramePinSnapshot actual;if(!marvel_native_font_frame_pin_snapshot(p->font,&actual)||actual.pinned_tiles)return false;
 MarvelNativeFontPinRequirement r={.glyph_visits=p->glyph_visits,.cache_budget=p->font->cache_budget};
 for(size_t i=0;i<p->tile_count;i++)if(p->seen[i/8u]&(1u<<(i&7u))){
  const MarvelNativeFontTile*t=p->font->tiles+i;
  if(!add(&r.tile_count,1)||!add(&r.logical_bytes,t->decoded_bytes))return false;
  if(t->live){if(!exact_tile(t)||!add(&r.already_resident_tiles,1)||!add(&r.already_resident_bytes,t->decoded_bytes))return false;}
  else if(!add(&r.missing_tiles,1)||!add(&r.missing_bytes,t->decoded_bytes))return false;
 }
 if(r.tile_count!=p->selected||r.logical_bytes!=p->logical_bytes)return false;
 r.fits_logical_budget=r.logical_bytes<=r.cache_budget;*out=r;return true;
}
bool marvel_native_font_manager_frame_pin_snapshot(const MarvelNativeFontManager*m,MarvelNativeFontFramePinSnapshot*out){
 if(!out||!marvel_native_font_manager_live(m))return false;
 MarvelNativeFontFramePinSnapshot r={.generation=m->generation,.frame_open=m->frame_open};
 for(size_t i=0;i<m->capacity;i++){
  MarvelNativeFontFramePinSnapshot q;
  if(!marvel_native_font_frame_pin_snapshot(m->fonts+i,&q)||q.generation!=r.generation||q.frame_open!=r.frame_open||
    !add(&r.fonts,q.fonts)||!add(&r.resident_tiles,q.resident_tiles)||!add(&r.resident_bytes,q.resident_bytes)||
    !add(&r.pinned_tiles,q.pinned_tiles)||!add(&r.pinned_bytes,q.pinned_bytes)||!add(&r.cache_budget,q.cache_budget))return false;
 }
 if(r.fonts!=m->capacity||r.cache_budget!=m->allocated_cache_budget||r.cache_budget>m->total_cache_budget)return false;
 *out=r;return true;
}
