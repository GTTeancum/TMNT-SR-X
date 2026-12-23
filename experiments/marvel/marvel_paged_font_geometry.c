#include "marvel_paged_font_geometry.h"
static bool clip(const MarvelOriginalFontGlyph*g,MarvelOriginalGlyphLayer l,int32_t*page,const int32_t**r){
 switch(l){
 case MARVEL_FONT_MAIN:*page=g->main_texture;*r=g->zone;return true;
 case MARVEL_FONT_OUTLINE:*page=g->outline_texture;*r=g->outline_zone;return true;
 case MARVEL_FONT_GRADIENT:*page=g->gradient_texture;*r=g->gradient_zone;return true;
 default:return false;}
}
bool marvel_paged_font_glyph_pieces(const MarvelOriginalGameFont*f,const MarvelOriginalFontGlyph*g,
 MarvelOriginalGlyphLayer l,const MarvelOriginalFontPage*pages,size_t n,MarvelPagedFontPieceFn send,void*ctx){
 if(!f||!g||!pages||!send||n!=f->texture_count)return false;
 int32_t page;const int32_t*r;
 if(!clip(g,l,&page,&r)||page<0||(size_t)page>=n)return false;
 const MarvelOriginalFontPage*p=pages+page;
 if(r[0]<0||r[1]<0||r[2]<0||r[3]<0||r[0]>p->width||r[1]>p->height||
    r[2]>p->width-r[0]||r[3]>p->height-r[1])return false;
 if(!r[2]||!r[3])return true;
 int32_t right=r[0]+r[2],bottom=r[1]+r[3];
 for(int32_t y=r[1];y<bottom;){
    int32_t h=MARVEL_FONT_TILE_SIZE-y%MARVEL_FONT_TILE_SIZE;if(h>bottom-y)h=bottom-y;
    for(int32_t x=r[0];x<right;){
        int32_t w=MARVEL_FONT_TILE_SIZE-x%MARVEL_FONT_TILE_SIZE;if(w>right-x)w=right-x;
        MarvelPagedFontPiece q={(size_t)page,(size_t)x/MARVEL_FONT_TILE_SIZE,(size_t)y/MARVEL_FONT_TILE_SIZE,
         x,y,w,h,x%MARVEL_FONT_TILE_SIZE,y%MARVEL_FONT_TILE_SIZE,x-r[0],y-r[1]};
        if(!send(ctx,&q))return false;
        x+=w;
    }
    y+=h;
 }
 return true;
}
typedef struct Draw {const MarvelOriginalGameFont*f;const MarvelOriginalFontGlyph*g;
 MarvelOriginalGlyphLayer l;const MarvelPagedFontDrawOps*ops;} Draw;
static bool acquire(void*u,const MarvelPagedFontPiece*p){Draw*d=u;return d->ops->acquire_slice(d->ops->ctx,d->f,p);}
static bool render(void*u,const MarvelPagedFontPiece*p){Draw*d=u;return d->ops->draw_piece(d->ops->ctx,d->f,d->g,d->l,p);}
bool marvel_paged_font_draw_layer(const MarvelOriginalGameFont*f,const MarvelOriginalFontGlyph*g,
 MarvelOriginalGlyphLayer l,const MarvelOriginalFontPage*p,size_t n,const MarvelPagedFontDrawOps*ops){
 if(!ops||!ops->acquire_slice||!ops->draw_piece)return false;
 Draw d={f,g,l,ops};
 return marvel_paged_font_glyph_pieces(f,g,l,p,n,acquire,&d)&&marvel_paged_font_glyph_pieces(f,g,l,p,n,render,&d);
}
