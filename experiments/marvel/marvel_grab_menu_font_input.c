#include "marvel_grab_menu_font_input.h"
#include <string.h>

static bool tag(MarvelCookedReader*r,const char*s)
{MarvelCookedBytes a;return marvel_cooked_string(r,&a)&&marvel_cooked_string_equals(a,s);}
bool marvel_original_font_list_read(MarvelCookedBytes bytes,MarvelCookedBytes *rows,
    size_t cap,MarvelOriginalFontList*out)
{
    if(!rows||!cap||!out)return false;
    MarvelCookedReader r={.bytes=bytes};int32_t n;
    if(!tag(&r,"ParisSerializer.FontListReadWriter")||!marvel_cooked_i32(&r,&n)||
       n<1||(size_t)n>cap)return false;
    for(int32_t i=0;i<n;++i){
        if(!tag(&r,"ParisSerializer.FontListItemReadWriter")||
           !marvel_cooked_string(&r,&rows[i])||!rows[i].size)return false;
    }
    if(r.at!=bytes.size)return false;
    *out=(MarvelOriginalFontList){bytes,rows,(size_t)n};return true;
}
static bool rect(MarvelCookedReader*r,int32_t a[4])
{for(size_t i=0;i<4;i++)if(!marvel_cooked_i32(r,a+i))return false;return true;}
bool marvel_original_game_font_read(MarvelCookedBytes bytes,
    MarvelOriginalFontGlyph *rows,size_t cap,uint8_t seen[8192],MarvelOriginalGameFont*out)
{
    if(!rows||!cap||!seen||!out)return false;
    MarvelCookedReader r={.bytes=bytes};MarvelOriginalGameFont f={.source=bytes,.glyphs=rows};
    int32_t n,max_texture=0;
    if(!tag(&r,"ParisSerializer.GameFontReadWriter")||
       !marvel_cooked_i32(&r,&f.spacing)||!marvel_cooked_i32(&r,&f.font_size)||
       !marvel_cooked_i32(&r,&n)||n<1||(size_t)n>cap)return false;
    memset(seen,0,8192);
    for(int32_t i=0;i<n;++i){
        MarvelOriginalFontGlyph*g=rows+i;
        if(!marvel_cooked_i32(&r,&g->code)||g->code<0||g->code>65535||
           !marvel_cooked_i32(&r,&g->gradient_texture)||!rect(&r,g->gradient_zone)||
           !marvel_cooked_i32(&r,&g->kerning)||!marvel_cooked_i32(&r,&g->main_texture)||
           !marvel_cooked_i32(&r,&g->offset_y)||!marvel_cooked_i32(&r,&g->outline_texture)||
           !rect(&r,g->outline_zone)||!rect(&r,g->zone))return false;
        size_t b=(unsigned)g->code/8u;uint8_t bit=(uint8_t)(1u<<((unsigned)g->code%8u));
        if(seen[b]&bit)return false;
        seen[b]|=bit;
        const int32_t ids[]={g->gradient_texture,g->main_texture,g->outline_texture};
        for(size_t k=0;k<3;k++){if(ids[k]<0)return false;if(ids[k]>max_texture)max_texture=ids[k];}
    }
    if(!marvel_cooked_i32(&r,&f.space_size)||!marvel_cooked_string(&r,&f.texture_prefix)||
       !f.texture_prefix.size||r.at!=bytes.size)return false;
    f.glyph_count=(size_t)n;f.texture_count=(size_t)max_texture+1u;*out=f;return true;
}
static bool within(const int32_t r[4],const MarvelOriginalFontPage*p)
{
    if(r[2]<0||r[3]<0||r[0]<0||r[1]<0)return false;
    return r[0]<=p->width&&r[1]<=p->height&&r[2]<=p->width-r[0]&&r[3]<=p->height-r[1];
}
bool marvel_original_game_font_page_closure(const MarvelOriginalGameFont*f,
    MarvelOriginalFontPageFn read,void*ctx,MarvelOriginalFontPage*staging,size_t cap)
{
    if(!f||!read||!staging||!f->texture_count||f->texture_count>cap||
       !f->glyphs||!f->glyph_count)return false;
    for(size_t i=0;i<f->texture_count;i++){
        MarvelOriginalFontPage p={0};
        if(!read(ctx,f->texture_prefix,i,&p)||!p.source_resource||!p.retained_lease||
            p.width<=0||p.height<=0)return false;
        staging[i]=p;
    }
    for(size_t i=0;i<f->glyph_count;i++){
        const MarvelOriginalFontGlyph*g=f->glyphs+i;
        if(g->gradient_texture<0||(size_t)g->gradient_texture>=f->texture_count||
           g->main_texture<0||(size_t)g->main_texture>=f->texture_count||
           g->outline_texture<0||(size_t)g->outline_texture>=f->texture_count||
           !within(g->gradient_zone,staging+g->gradient_texture)||
           !within(g->outline_zone,staging+g->outline_texture)||
           !within(g->zone,staging+g->main_texture))return false;
    }
    return true;
}
