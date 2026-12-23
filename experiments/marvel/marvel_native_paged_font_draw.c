#include "marvel_native_paged_font_draw.h"
#include "marvel_native_controller_owner.h"
#include "marvel_native_original_ui_blend.h"
#include <citro2d.h>
#include <math.h>
typedef struct Draw {
 MarvelNativePagedFont *owner;
 float x,y,scale,depth;
 uint32_t color;
 bool premultiplied;
} Draw;
static bool acquire(void*u,const MarvelOriginalGameFont*f,const MarvelPagedFontPiece*p){
 Draw*d=u;const C3D_Tex*t=NULL;
 return f==&d->owner->source&&marvel_native_paged_font_acquire_piece(d->owner,p,&t)&&t;
}
static bool render(void*u,const MarvelOriginalGameFont*f,const MarvelOriginalFontGlyph*g,MarvelOriginalGlyphLayer l,const MarvelPagedFontPiece*p){
 Draw*d=u;const C3D_Tex*t=NULL;(void)g;(void)l;
 if(f!=&d->owner->source||!marvel_native_paged_font_acquire_piece(d->owner,p,&t)||!t)return false;
 Tex3DS_SubTexture sub={.width=(uint16_t)p->width,.height=(uint16_t)p->height,
  .left=(float)p->local_x/t->width,.right=(float)(p->local_x+p->width)/t->width,
  .top=1.0f-(float)p->local_y/t->height,.bottom=1.0f-(float)(p->local_y+p->height)/t->height};
 C2D_Image img={(C3D_Tex*)t,&sub};C2D_ImageTint tint;C2D_PlainImageTint(&tint,d->premultiplied?marvel_native_original_ui_premult_color(d->color):d->color,1.0f);
 return C2D_DrawImageAt(img,d->x+p->dest_x*d->scale,d->y+p->dest_y*d->scale,d->depth,&tint,d->scale,d->scale);
}
static bool layer(Draw*d,const MarvelOriginalFontGlyph*g,MarvelOriginalGlyphLayer l){
 MarvelPagedFontDrawOps ops={d,acquire,render};
 return marvel_paged_font_draw_layer(&d->owner->source,g,l,d->owner->source_pages,d->owner->page_count,&ops);
}
bool marvel_native_paged_font_draw_glyph(MarvelNativePagedFont*o,int32_t code,int32_t prev,bool has_prev,bool has_next,const MarvelNativeFontDrawStyle*s,float*advance){
 if(!o||!o->frame_open||!marvel_native_paged_font_live(o)||!s||!advance||s->source_font_shader_active||
    !isfinite(s->x)||!isfinite(s->y)||!isfinite(s->scale)||s->scale<=0||!isfinite(s->depth))return false;
 if(code==32||code==160){*advance=o->source.space_size*s->scale;return true;}
 if(code==10)return false; /* line transition belongs original text walker */
 MarvelOriginalFontGlyph value;if(!marvel_native_paged_font_glyph_read(o,code,&value))return false;
 const MarvelOriginalFontGlyph*g=&value;
 Draw d={o,s->x,s->y+g->offset_y*s->scale,s->scale,s->depth,s->outline,s->source_original_alpha_blend};
 C2D_SetTintMode(C2D_TintMult);
 bool ok=true;
 if((s->outline>>24)>0){
  MarvelOriginalFontGlyph outline=*g;
  /* Exact nonopaque outline source skips first column after any preceding
   * source char except literal space; original destination shift is 1 px. */
  if((s->outline>>24)<255&&has_prev&&prev!=32&&outline.outline_zone[2]>0){
   ++outline.outline_zone[0];--outline.outline_zone[2];d.x+=1.0f;
  }
  ok=layer(&d,&outline,MARVEL_FONT_OUTLINE);d.x=s->x;
 }
 if(ok&&(s->color>>24)){d.color=s->color;ok=layer(&d,g,MARVEL_FONT_MAIN);}
 if(ok&&(s->gradient>>24)){d.color=s->gradient;ok=layer(&d,g,MARVEL_FONT_GRADIENT);}
 C2D_SetTintMode(C2D_TintSolid);
 if(!ok)return false;
 *advance=(g->zone[2]+(has_next?o->source.spacing+g->kerning:0))*s->scale;
 return true;
}
bool marvel_native_draw_controller_texture(const MarvelNativeControllerTexture*t,float x,float y,float depth,uint32_t color){
 if(!t||!t->live||!t->texture.data||!t->width||!t->height||
    t->width>t->texture.width||t->height>t->texture.height||!isfinite(x)||!isfinite(y)||!isfinite(depth))return false;
 Tex3DS_SubTexture sub={.width=(uint16_t)t->width,.height=(uint16_t)t->height,.left=0,
  .right=(float)t->width/t->texture.width,.top=1.0f,.bottom=1.0f-(float)t->height/t->texture.height};
 C2D_Image img={(C3D_Tex*)&t->texture,&sub};C2D_ImageTint tint;C2D_PlainImageTint(&tint,color,1.0f);
 C2D_SetTintMode(C2D_TintMult);bool ok=C2D_DrawImageAt(img,x,y,depth,&tint,1.0f,1.0f);C2D_SetTintMode(C2D_TintSolid);
 return ok;
}
