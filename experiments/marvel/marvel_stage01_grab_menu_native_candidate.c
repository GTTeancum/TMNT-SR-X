#include "marvel_stage01_grab_menu_native_candidate.h"
#include <string.h>
#include <math.h>

static bool text(char *dst,size_t n,MarvelCookedBytes s)
{
    if(s.size>=n||(s.size&&(!s.data||memchr(s.data,0,s.size))))return false;
    memset(dst,0,n);if(s.size)memcpy(dst,s.data,s.size);return true;
}
static bool finite_pose(const MarvelCookedObjectPrefix *p)
{
    return isfinite(p->x)&&isfinite(p->y)&&isfinite(p->z)&&p->z==0.0f&&!p->render_priority.size;
}
static bool color_authored_default(const MarvelStage01OptionalColor *c)
{
    return !c->named_color.size;
}
bool marvel_stage01_grab_menu_native_candidate(const MarvelStage01GrabReactionMenu *m,
    uint8_t *out,size_t cap,size_t *written)
{
    if(!m||!out||!written||cap<MARVEL_GRAB_MENU_NATIVE_SIZE||
       !m->exact_payload.data||!m->exact_payload.size||
       !marvel_cooked_string_equals(m->exact_key,"Menu\\Project\\GrabReaction")||
       !marvel_cooked_string_equals(m->group.reader_name,"ParisSerializer.GroupControlReadWriter")||
       !marvel_cooked_string_equals(m->button.reader_name,"ParisSerializer.MenuTextControlReadWriter")||
       !marvel_cooked_string_equals(m->button.name,"ButtonToPress")||
       !finite_pose(&m->group)||!finite_pose(&m->button)||m->group.x!=0.0f||m->group.y!=0.0f||
       m->keep_in_safe_frame||m->line_break_size||
       m->font_id.size||m->localization_id.size||
       !isfinite(m->scale)||m->scale<=0||!isfinite(m->drop_shadow_offset[0])||
       !isfinite(m->drop_shadow_offset[1])||m->alignment<0||m->alignment>2||
       m->text_case<0||m->text_case>2||
       !color_authored_default(&m->drop_shadow)||!color_authored_default(&m->outline)||
       !color_authored_default(&m->text_color)||!color_authored_default(&m->text_gradient))return false;
    /* Use actual native struct sizes. Only the positively supported
     * original scope above is admitted: unknown omitted fields fail
     * closed, not normalized away. This still needs a live native owner
     * for the unsupported per-control lifecycle and text services. */
    const uint16_t endian=1;
    if(*(const uint8_t*)&endian!=1)return false;
    MenuControlData c[2]={0};
    MenuControlExt ext[2]={0};
    if(!text(c[0].name,sizeof c[0].name,m->group.name)||
       !text(c[1].name,sizeof c[1].name,m->button.name)||
       !text(c[1].overrideString,sizeof c[1].overrideString,m->override_string))return false;
    strcpy(c[0].type,"GroupControl");strcpy(c[1].type,"MenuTextControl");
    c[0].parent=-1;c[0].scale=1.0f;c[0].visible=m->group.starts_active;
    c[1].parent=0;c[1].x=m->button.x;c[1].y=m->button.y;
    c[1].scale=m->scale;c[1].visible=m->button.starts_active;
    /* Original FNA alignment enum Left=0, Right=1, Centered=2.
     * Native MenuControlData explicitly stores Left=0, Centered=1,
     * Right=2. A numeric blind copy would right-align the button! */
    static const int32_t alignment[3]={0,2,1};
    c[1].alignment=alignment[m->alignment];
    memcpy(c[1].textColor,m->text_color.when_empty,4);
    memcpy(c[1].outlineColor,m->outline.when_empty,4);
    memcpy(c[1].dropShadowColor,m->drop_shadow.when_empty,4);
    memcpy(c[1].dropShadowOffset,m->drop_shadow_offset,sizeof c[1].dropShadowOffset);
    /* Retain authored raw optional gradient in the available color2
     * slot. The real renderer must still distinguish disabled gradient
     * (transparent original) and the actual selected default font. */
    memcpy(c[1].textColor2,m->text_gradient.when_empty,4);
    for(size_t i=0;i<2;++i){
        ext[i].repeat[0]=ext[i].repeat[1]=1.0f;
        ext[i].flags=MENU_BG_LEFT|MENU_BG_RIGHT|MENU_BAR_LEFT|MENU_BAR_RIGHT|
                     MENU_BG_START_VISIBLE|MENU_BAR_START_VISIBLE; /* stock writer inert here */
        memset(ext[i].startAnimColor,255,4);
    }
    ext[1].textCase=m->text_case;
    memcpy(out,"TMNU\x02\x00\x00\x00",8);
    memcpy(out+8,c,sizeof c);
    memcpy(out+8+sizeof c,"TMNX",4);
    memcpy(out+8+sizeof c+4,ext,sizeof ext);
    *written=MARVEL_GRAB_MENU_NATIVE_SIZE;
    return true;
}
