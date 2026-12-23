#include "marvel_stage01_source_frontend_visual.h"
#include <math.h>
#include <string.h>
static MarvelNativeMenuControl *by_name(MarvelNativeMenuTree *t,const char *name)
{
    if(!t||!t->live||t->failed)return NULL;
    MarvelNativeMenuControl *result=NULL;
    for(size_t i=0;i<t->count;++i)if(marvel_cooked_string_equals(t->node[i].source->base.name,name)){
        if(result)return NULL;
        result=t->node+i;
    }
    return result;
}
static bool show(MarvelNativeMenuTree *t,const char *name,bool state)
{MarvelNativeMenuControl*c=by_name(t,name);if(!c)return false;c->visible=state;return true;}
static const MarvelFrontendField *field(const MarvelNativeMenuControl *c,const char *s)
{return c?marvel_cooked_frontend_field(c->typed,c->ordinal,s):NULL;}
static uint32_t color(uint8_t r,uint8_t g,uint8_t b,uint8_t a)
{return (uint32_t)r|((uint32_t)g<<8)|((uint32_t)b<<16)|((uint32_t)a<<24);}
static bool fail(MarvelSourceFrontendTitle *t){if(t)t->failed=true;return false;}
bool marvel_source_frontend_title_visual(MarvelSourceFrontendTitle *t,MarvelNativeMenuTree *m,MarvelCookedBytes version)
{
    if(!t||t->ready||t->failed||!m||!m->live||!version.data||!version.size||
        !marvel_cooked_string_equals(m->typed->key,"Menu\\Project\\MainMenu"))return fail(t);
    /* MainMenu.Init #1838: actual hide title during Init, desc boxes,
     * all right sections, right container, source Reset #1841 Fade zero
     * and VersionNumber string, then StateTitleScreen #1869 toggles exact
     * title/selection and PressAnyButton. No guessed root visibility. */
    const char *hidden[]={"MainSectionDescriptionBG","RightPanelDescriptionBG","RightPanel","ExtrasGroup",
        "OptionsGroup","StoryMenuGroup","ControlsGroup","MainMenuGroup"};
    for(size_t i=0;i<sizeof hidden/sizeof *hidden;++i)if(!show(m,hidden[i],false))return fail(t);
    if(!show(m,"TitleScreen",true)||!show(m,"PressAnyButton",true))return fail(t);
    MarvelNativeMenuControl *press=by_name(m,"PressAnyButton"),*ver=by_name(m,"VersionNumber"),*fade=by_name(m,"Fade");
    const MarvelFrontendField *fill=field(press,"TextColor");
    if(!press||!ver||!fade||!fill||fill->kind!=MARVEL_FRONTEND_OPTIONAL_COLOR)return fail(t);
    *t=(MarvelSourceFrontendTitle){.tree=m,.ready=true,
        .press={.control=press->id,.color=color(fill->value.color.rgba[0],fill->value.color.rgba[1],fill->value.color.rgba[2],255),
            .outline=color(91,53,140,255),.has_color=true,.has_outline=true},
        .version={.control=ver->id,.text_override=version,.has_text=true},
        .fade={.control=fade->id,.color=0,.has_color=true}};
    return true;
}
bool marvel_source_frontend_title_tick(MarvelSourceFrontendTitle *t,float dt)
{
    if(!t||!t->ready||t->failed||!isfinite(dt)||dt<0)return fail(t);
    /* Source #1869 uses current elapsed before increment. SnapToFraction
     * #12395 Math.Round AwayFromZero on double then divide. */
    double a=cos((double)(t->elapsed*4.f))*.5+(double).6f;
    if(a<0)a=0;
    if(a>1)a=1;
    const float alpha=(float)(round(a*32.0)/32.0);
    uint32_t a8=(uint32_t)(alpha*255.f);
    t->press.color=(t->press.color&0xffffffu)|(a8<<24);t->press.outline=(t->press.outline&0xffffffu)|0xff000000u;
    t->elapsed+=dt;return true;
}
bool marvel_source_frontend_title_pressed(MarvelSourceFrontendTitle*t)
{
    if(!t||!t->ready||t->failed||!show(t->tree,"PressAnyButton",true))return fail(t);
    t->press.color|=0xff000000u;t->press.outline|=0xff000000u;
    return true;
}
const MarvelSourceFrontendVisualOverride *marvel_source_frontend_title_override(const MarvelSourceFrontendTitle*t,uint64_t id)
{
    if(!t||!t->ready||t->failed)return NULL;
    if(id==t->press.control)return &t->press;
    if(id==t->version.control)return &t->version;
    if(id==t->fade.control)return &t->fade;
    return NULL;
}
static bool fail_popup(MarvelSourcePopupVisual*p){if(p)p->failed=true;return false;}
bool marvel_source_popup_visual_prepare(MarvelSourcePopupVisual *p,MarvelNativeMenuTree*t,const MarvelSourcePopupVisualOps *o,
    float rx,float ry,bool warning,bool centered,MarvelCookedBytes title,MarvelCookedBytes message,MarvelCookedBytes options[2])
{
    if(!p||p->failed||p->ready||!t||!t->live||!o||!o->measure_dialog||!o->measure_selection||!options||
        !options[0].size||!options[1].size||!message.size||!isfinite(rx)||!isfinite(ry)||rx<=0||ry<=0||
        !marvel_cooked_string_equals(t->typed->key,"Menu\\Project\\Popup"))return fail_popup(p);
    MarvelNativeMenuControl *warn=by_name(t,"Warning"),*info=by_name(t,"Info"),*dialog=by_name(t,"DialogControl"),
        *head=by_name(t,"TitleText"),*sel=by_name(t,"SelectionMenuControl");
    if(!warn||!info||!dialog||!head||!sel)return fail_popup(p);
    const MarvelFrontendField *initial=field(dialog,"BoxSize");
    if(!initial||initial->kind!=MARVEL_FRONTEND_F32||initial->count!=2||initial->value.f[0]<=0)return fail_popup(p);
    const float width0=initial->value.f[0],dx0=dialog->x-warn->x,dy0=dialog->y-warn->y,ty0=head->y-warn->y;
    MarvelSourcePopupDialogMeasure body={0},heading={0};
    if(!o->measure_dialog(o->ctx,dialog,message,width0,centered,&body))return fail_popup(p);
    if(body.lines>=5&&!o->measure_dialog(o->ctx,dialog,message,264.f,centered,&body))return fail_popup(p);
    const MarvelFrontendField *title_box=field(head,"BoxSize"),*title_center=field(head,"CenterText");
    if(!title_box||title_box->kind!=MARVEL_FRONTEND_F32||title_box->count!=2||!title_center||title_center->kind!=MARVEL_FRONTEND_FLAG||
        (title.size&&!o->measure_dialog(o->ctx,head,title,title_box->value.f[0],title_center->value.flag,&heading)))return fail_popup(p);
    float sh=0,ch=0;
    if(!o->measure_selection(o->ctx,sel,options,width0*.5f,&sh,&ch)||!isfinite(sh)||!isfinite(ch)||
        !isfinite(body.actual_box_width)||!isfinite(body.position_x)||!isfinite(body.selection_height)||!isfinite(body.text_offset_y)||
        !isfinite(heading.selection_height))return fail_popup(p);
    if(ch>sh)sh=ch;
    /* Source #9828 locals int widths and zone heights; Math.Round
     * default midpoint-even for centered source window. */
    const int32_t width=(int32_t)body.actual_box_width,title_term=title.size?(int32_t)ty0+(int32_t)heading.selection_height:0;
    const int32_t height=(int32_t)body.selection_height+2*(int32_t)body.text_offset_y+(int32_t)sh+16+title_term;
    if(width<=0||height<=0)return fail_popup(p);
    MarvelNativeMenuControl *box=warning?warn:info;
    warn->visible=warning;info->visible=!warning;dialog->visible=true;head->visible=title.size!=0;sel->visible=true;
    box->x=(float)nearbyint((rx-width)*.5);box->y=(float)nearbyint((ry-height)*.5);
    head->y=box->y+ty0;dialog->x=box->x+dx0;dialog->y=box->y+dy0+title_term;
    sel->x=body.position_x+width0*.25f;sel->y=box->y+height-16;
    *p=(MarvelSourcePopupVisual){.tree=t,.box={.control=box->id,.box_width=width,.box_height=height,.has_box=true},
        .title={.control=head->id,.text_override=title,.has_text=true},
        .dialog={.control=dialog->id,.text_override=message,.has_text=true,.box_width=width,.box_height=height-title_term,.has_box=true},
        .selection={.control=sel->id,.selection_offset_x=width0*.5f,.selection_offset_y=0,.has_selection_offset=true},
        .options={options[0],options[1]},.selected_control=sel->id,.selected=0,.visible=true,.warning=warning,.ready=true};
    return true;
}
const MarvelSourceFrontendVisualOverride *marvel_source_popup_override(const MarvelSourcePopupVisual*p,uint64_t id)
{
    if(!p||!p->ready||p->failed)return NULL;
    if(id==p->box.control)return &p->box;
    if(id==p->title.control)return &p->title;
    if(id==p->dialog.control)return &p->dialog;
    if(id==p->selection.control)return &p->selection;
    return NULL;
}
