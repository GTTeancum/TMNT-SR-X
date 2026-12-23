#include "marvel_stage01_popup_selection_geometry.h"
#include <math.h>
#include <string.h>
static const MarvelFrontendField*field(const MarvelNativeMenuControl*c,const char*n,MarvelFrontendFieldKind kind,unsigned count)
{const MarvelFrontendField*f=marvel_cooked_frontend_field(c->typed,c->ordinal,n);return f&&f->kind==kind&&f->count==count?f:NULL;}
bool marvel_source_popup_selection_geometry(const MarvelSourcePopupVisual*p,const MarvelSourcePopupSelectionMeasure m[2],
    bool focused,MarvelSourcePopupSelectionGeometry*out)
{
    if(!p||!p->ready||p->failed||!p->tree||!m||!out||p->selected>1)return false;
    const MarvelNativeMenuControl*s=NULL,*c=NULL;
    for(size_t i=0;i<p->tree->count;++i){
        const MarvelNativeMenuControl*n=p->tree->node+i;
        if(n->id==p->selected_control)s=n;
        else if(n->parent==p->selected_control&&marvel_cooked_string_equals(n->source->base.name,"Cursor"))c=n;
    }
    if(!s||!c||!s->live||!c->live||!p->selection.has_selection_offset)return false;
    const MarvelFrontendField *align=field(s,"Alignment",MARVEL_FRONTEND_I32,1),*individual=field(s,"UseIndividualItemAlignement",MARVEL_FRONTEND_FLAG,1),
        *over=field(s,"CursorDrawnOver",MARVEL_FRONTEND_FLAG,1),*always=field(s,"RenderAsActiveWhenNotInFocus",MARVEL_FRONTEND_FLAG,1),
        *offset=field(s,"CursorOffset",MARVEL_FRONTEND_F32,2),*anim=field(s,"CursorAnim",MARVEL_FRONTEND_STRING,1),
        *clip=field(s,"CursorAnimID",MARVEL_FRONTEND_ANIMATION,1),*color=field(s,"CursorColor",MARVEL_FRONTEND_RGBA,1),
        *size=field(c,"Size",MARVEL_FRONTEND_I32,4),*texture=field(c,"TexturePath",MARVEL_FRONTEND_STRING,1),
        *l=field(c,"MarginLeft",MARVEL_FRONTEND_U32,1),*r=field(c,"MarginRight",MARVEL_FRONTEND_U32,1),
        *t=field(c,"MarginTop",MARVEL_FRONTEND_U32,1),*b=field(c,"MarginBottom",MARVEL_FRONTEND_U32,1),
        *stretch=field(c,"StretchMiddle",MARVEL_FRONTEND_FLAG,1);
    if(!align||align->value.i[0]!=2||!individual||individual->value.flag||!over||!always||!offset||!anim||!clip||!color||
        !size||!texture||!l||!r||!t||!b||!stretch)return false;
    MarvelSourcePopupSelectionGeometry g={0};
    for(unsigned i=0;i<2;++i){
        if(!isfinite(m[i].width)||m[i].width<=0||m[i].width>10000||!isfinite(m[i].height)||m[i].height<=0||m[i].height>10000)return false;
        g.label_x[i]=s->x+i*p->selection.selection_offset_x;
        g.label_y[i]=s->y+i*p->selection.selection_offset_y;
        g.zone[i][0]=(int32_t)g.label_x[i]-(int32_t)m[i].width/2;
        g.zone[i][1]=(int32_t)(g.label_y[i]-m[i].height);
        g.zone[i][2]=(int32_t)m[i].width;g.zone[i][3]=(int32_t)m[i].height;
    }
    const unsigned i=p->selected;
    const float cached_x=s->source->base.x-c->source->base.x,cached_y=s->source->base.y-c->source->base.y;
    g.cursor_x=g.zone[i][0]-cached_x;g.cursor_y=g.zone[i][1]+g.zone[i][3]-cached_y;
    g.arrow_x=g.label_x[i]+offset->value.f[0];g.arrow_y=g.label_y[i]+offset->value.f[1];
    memcpy(g.cursor_size,size->value.i,sizeof g.cursor_size);g.cursor_texture=texture->value.text;
    g.cursor_left=l->value.u;g.cursor_right=r->value.u;g.cursor_top=t->value.u;g.cursor_bottom=b->value.u;
    g.arrow_animation=anim->value.text;g.arrow_clip=clip->value.text;
    for(unsigned j=0;j<4;++j)g.arrow_color|=(uint32_t)color->value.color.rgba[j]<<(8*j);
    g.stretch_middle=stretch->value.flag;g.draw_arrow_over=over->value.flag;g.visible=focused||always->value.flag;*out=g;return true;
}
