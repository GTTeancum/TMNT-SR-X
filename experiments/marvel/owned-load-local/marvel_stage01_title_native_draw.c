#include "marvel_stage01_title_native_draw.h"
#include "marvel_native_font_text_line.h"
#include "render.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool type(const MarvelNativeMenuControl*n,const char*t){return n&&n->source&&marvel_cooked_string_equals(n->source->base.reader_name,t);}
static const MarvelFrontendField *field(const MarvelNativeMenuControl*n,const char*k){return marvel_cooked_frontend_field(n->typed,n->ordinal,k);}
static bool owns_node(MarvelTitleNativeDraw*d,const MarvelNativeMenuControl*n)
{
    return d&&d->content&&d->content->prepared&&n&&n->typed==&d->content->main_menu&&
        n->ordinal<d->tree.count&&n==d->tree.node+n->ordinal&&n->source==n->typed->nodes+n->ordinal&&
        n->menu==d->tree.id&&n->live;
}
/* This renderer-only data projection is intentionally distinct from
 * marvel_native_menu_tree_init (which executes real complete source
 * context Init and all subtype dependencies). No fake Init callback. */
static bool project(MarvelTitleNativeDraw*d)
{
    const MarvelFrontendMenu*m=&d->content->main_menu;
    if(!m->count||m->count>MARVEL_NATIVE_MENU_NODES||!marvel_stage01_title_content_owns(d->content,m->key,m->source,d->content->generation))return false;
    d->serial=d->content->generation;
    d->tree=(MarvelNativeMenuTree){.id=++d->serial,.content_owner=d->content->generation,.typed=m,.count=m->count,.live=true};
    for(size_t i=0;i<m->count;++i){
        const MarvelFrontendNode*n=m->nodes+i;
        if(n->parent!=SIZE_MAX&&n->parent>=i)return false;
        d->tree.node[i]=(MarvelNativeMenuControl){.id=++d->serial,
            .parent=n->parent==SIZE_MAX?0:d->tree.node[n->parent].id,.menu=d->tree.id,.source=n,.typed=m,.ordinal=i,
            .x=n->base.x,.y=n->base.y,.z=n->base.z,.visible=n->base.starts_active,.live=true};
    }
    return true;
}
static bool acquire(void*u,MarvelCookedBytes k,MarvelCookedBytes t,int32_t p,MarvelFrontendAnimLease*l)
{return marvel_frontend_retained_anim_acquire(&((MarvelTitleNativeDraw*)u)->content->frontend_assets,k,t,p,l);}
static bool owns(void*u,MarvelCookedBytes k,const MarvelFrontendAnimLease*l)
{return marvel_frontend_retained_anim_owns(&((MarvelTitleNativeDraw*)u)->content->frontend_assets,k,l);}
static bool release(void*u,const MarvelFrontendAnimLease*l)
{return marvel_frontend_retained_anim_release(&((MarvelTitleNativeDraw*)u)->content->frontend_assets,l);}
static bool depth(void*u,MarvelCookedBytes k,float*out)
{
    MarvelTitleNativeDraw*d=u;MarvelCookedReader r={.bytes=d->content->priorities};MarvelCookedBytes tag,desc,name;
    int32_t count,found=-1;if(!k.size)k=key("Default");
    if(!out||!marvel_cooked_string(&r,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityListReadWriter")||
        !marvel_cooked_i32(&r,&count)||count<=0)return false;
    for(int32_t i=0;i<count;++i){bool bg;
        if(!marvel_cooked_string(&r,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.RenderPriorityInfoReadWriter")||
            !marvel_cooked_string(&r,&desc)||!marvel_cooked_flag(&r,&bg)||!marvel_cooked_string(&r,&name))return false;
        if(name.size==k.size&&!memcmp(name.data,k.data,k.size)){if(found>=0)return false;found=i;}
    }
    if(found<0||r.at!=r.bytes.size)return false;
    *out=1.f-(float)found/(float)count;return true;
}
static bool rgba_field(const MarvelFrontendField*f,uint32_t *out)
{
    if(!f||!out||(f->kind!=MARVEL_FRONTEND_RGBA&&f->kind!=MARVEL_FRONTEND_OPTIONAL_COLOR)||
       (f->kind==MARVEL_FRONTEND_OPTIONAL_COLOR&&f->value.color.id.size))return false;
    const uint8_t*c=f->value.color.rgba;*out=C2D_Color32(c[0],c[1],c[2],c[3]);return true;
}
static bool text_case(MarvelCookedBytes text,int mode,char *storage,size_t n,MarvelCookedBytes*out)
{
    if(!out||!text.data||text.size>=n||(mode!=0&&mode!=2))return false;
    memcpy(storage,text.data,text.size);
    if(mode==2)for(size_t i=0;i<text.size;++i){
        unsigned char c=(unsigned char)storage[i];if(c>=128)return false; /* title ASCII case path only */
        if(c>='a'&&c<='z')storage[i]=(char)(c-('a'-'A'));
    }
    storage[text.size]=0;*out=(MarvelCookedBytes){(const uint8_t*)storage,text.size};return true;
}
static bool line(MarvelTitleNativeDraw*d,MarvelNativePagedFont*f,MarvelCookedBytes s,float x,float y,
    float scale,float z,int alignment,uint32_t fill,uint32_t outline,uint32_t gradient,
    uint32_t shadow,float dx,float dy,bool shadow_outline)
{
    MarvelNativeFontLineMeasure m={0};float advance=0;
    if(!marvel_native_font_measure_line(f,s,false,true,&m)||!isfinite(m.width))return false;
    if(alignment==1)x-=m.width*scale;else if(alignment==2)x-=ceilf(m.width*.5f)*scale;else if(alignment!=0)return false;
    MarvelNativeFontDrawStyle st={.x=nearbyintf(x),.y=nearbyintf(y),.scale=scale,.depth=z,.color=fill,.outline=outline,.gradient=gradient};
    if((shadow>>24)&&(dx||dy)){
        MarvelNativeFontDrawStyle drop=st;drop.x=nearbyintf(x+dx);drop.y=nearbyintf(y+dy);drop.color=shadow;drop.outline=shadow_outline&&(outline>>24)?shadow:0;drop.gradient=0;
        if(!marvel_native_font_draw_line(f,s,false,&drop,&advance))return false;
    }
    if(!marvel_native_font_draw_line(f,s,false,&st,&advance))return false;
    ++d->drawn_lines;return true;
}
static bool draw_text(void*u,const MarvelNativeMenuControl*n,float x,float y,float z)
{
    MarvelTitleNativeDraw*d=u;if(!owns_node(d,n))return false;
    const MarvelFrontendField *font=field(n,"TextFont"),*cas=field(n,"Case"),*shadow_offset=field(n,"DropShadowOffset");
    if(!font||font->kind!=MARVEL_FRONTEND_FONT||!cas||cas->kind!=MARVEL_FRONTEND_I32||
        !shadow_offset||shadow_offset->kind!=MARVEL_FRONTEND_F32||shadow_offset->count!=2)return false;
    MarvelNativePagedFont*f=marvel_stage01_title_content_font(d->content,font->value.text);if(!f)return false;
    uint32_t fill,outline,shadow,gradient=0;
    if(!rgba_field(field(n,"TextColor"),&fill)||!rgba_field(field(n,"OutlineColor"),&outline)||
        !rgba_field(field(n,"DropShadowColor"),&shadow))return false;
    const MarvelSourceFrontendVisualOverride*override=marvel_source_frontend_title_override(&d->title,n->id);
    if(override&&override->has_color)fill=override->color;
    if(override&&override->has_outline)outline=override->outline;
    MarvelCookedBytes src={0};
    if(override&&override->has_text)src=override->text_override;
    else{
        const MarvelFrontendField*text=field(n,"Text"),*literal=field(n,"OverrideString");
        if(!text||text->kind!=MARVEL_FRONTEND_STRING||!literal||literal->kind!=MARVEL_FRONTEND_STRING)return false;
        if(literal->value.text.size)src=literal->value.text;
        else if(!marvel_stage01_title_content_lookup(d->content,text->value.text,&src))return false;
    }
    char storage[1024];MarvelCookedBytes s={0};
    if(!text_case(src,cas->value.i[0],storage,sizeof storage,&s))return false;
    if(type(n,T(DialogControl))){
        /* Actual source noninteractive two-line title legal block: authored
         * box, center x and explicit source line-break spacing. No dynamic
         * dialog/popup layout substituted into this narrow title scope. */
        const MarvelFrontendField*box=field(n,"BoxSize"),*center=field(n,"CenterText"),
            *vertical=field(n,"CenterTextVertical"),*offset=field(n,"LineOffset"),*text_offset=field(n,"TextOffset");
        if(!box||box->kind!=MARVEL_FRONTEND_F32||box->count!=2||!center||center->kind!=MARVEL_FRONTEND_FLAG||
            !center->value.flag||!vertical||vertical->value.flag||!offset||offset->kind!=MARVEL_FRONTEND_F32||
            offset->count!=2||!text_offset||text_offset->kind!=MARVEL_FRONTEND_F32||text_offset->count!=2||
            !marvel_cooked_string_equals(n->source->base.name,"LegalLines"))return false;
        const MarvelFrontendField*base_offset=field(n,"Offset"),*first=field(n,"FirstLineOffsetX");
        if(!base_offset||base_offset->kind!=MARVEL_FRONTEND_F32||base_offset->count!=2||
            !first||first->kind!=MARVEL_FRONTEND_F32)return false;
        const float text_width=box->value.f[0]-2.f*text_offset->value.f[0];
        if(text_width<=0.f)return false;
        float tx=x+base_offset->value.f[0]+text_offset->value.f[0]+ceilf(text_width*.5f);
        float ty=y+base_offset->value.f[1]+text_offset->value.f[1];
        bool first_line=true;
        for(size_t i=0,start=0;i<=s.size;++i)if(i==s.size||s.data[i]=='\n'){
            MarvelCookedBytes one={s.data+start,i-start};MarvelNativeFontLineMeasure measure={0};
            if(!one.size||!marvel_native_font_measure_line(f,one,false,true,&measure)||measure.width>text_width||
                !line(d,f,one,tx-floorf(measure.width*.5f)+(first_line?first->value.f[0]:0.f),ty,1.f,z,0,
                    fill,outline,0,shadow,shadow_offset->value.f[0],shadow_offset->value.f[1],false))return false;
            first_line=false;ty+=offset->value.f[1];start=i+1;
        }
    }else if(type(n,T(MenuTextControl))||type(n,T(FloatTextControl))){
        const MarvelFrontendField*scale=field(n,"Scale"),*align=field(n,"TextAlignement");
        if(type(n,T(FloatTextControl))){
            const MarvelFrontendField*offset=field(n,"TextOffset");
            if(!offset||offset->kind!=MARVEL_FRONTEND_F32||offset->count!=2)return false;
            x+=offset->value.f[0];y+=offset->value.f[1];
        }
        if(!scale||scale->kind!=MARVEL_FRONTEND_F32||!align||align->kind!=MARVEL_FRONTEND_I32||
            !rgba_field(field(n,"TextGradientColor"),&gradient)||
            !line(d,f,s,x,y,scale->value.f[0],z,align->value.i[0],fill,outline,gradient,shadow,
                  shadow_offset->value.f[0],shadow_offset->value.f[1],type(n,T(MenuTextControl))))return false;
    }else return false;
    ++d->drawn_text_controls;return true;
}
static bool box(void*u,const MarvelNativeMenuControl*n,uint32_t *fill,uint32_t*edge)
{
    MarvelTitleNativeDraw*d=u;if(!owns_node(d,n)||!fill||!edge||
        !rgba_field(field(n,"Color"),fill)||!rgba_field(field(n,"OutlineColor"),edge))return false;
    const MarvelSourceFrontendVisualOverride*v=marvel_source_frontend_title_override(&d->title,n->id);
    if(v&&v->has_color)*fill=v->color;
    if(marvel_cooked_string_equals(n->source->base.name,"Fade")&&!*fill)*edge=0;
    return true;
}
/* These control classes are absent from the real title visible projection.
 * If any becomes reached, refuse instead of rendering stock/fake control. */
static bool unsupported_draw(void*u,const MarvelNativeMenuControl*n,float x,float y,float z)
{(void)u;(void)n;(void)x;(void)y;(void)z;return false;}
static bool unsupported_tick(void*u,const MarvelNativeMenuControl*n,float dt)
{(void)u;(void)n;(void)dt;return false;}
static bool children(void*u,const MarvelNativeMenuControl*n,bool enter)
{
    MarvelTitleNativeDraw*d=u;if(!owns_node(d,n))return false;
    if(enter){++d->scope_depth;if(type(n,T(AnimatedObjectControl)))++d->drawn_animation_controls;++d->visible_controls;}
    else{if(!d->scope_depth)return false;--d->scope_depth;}
    return true;
}
bool marvel_stage01_title_native_draw(MarvelTitleNativeDraw*d,MarvelTitleContentOwner*c,MarvelCookedBytes version)
{
    if(!d||d->accepted||d->step||!c||!c->prepared||!version.data||!version.size)return false;
    d->content=c;d->step=1;
    if(!project(d)||!marvel_source_frontend_title_visual(&d->title,&d->tree,version)||
       !marvel_source_frontend_title_tick(&d->title,0.f))return false;
    d->ops=(MarvelFrontendPresenterOps){.ctx=d,.acquire_animation=acquire,.owns_animation=owns,.release_animation=release,
        .resolve_depth=depth,.draw_text=draw_text,.draw_ninepatch=unsupported_draw,.draw_selection=unsupported_draw,
        .draw_submenu=unsupported_draw,.tick_submenu=unsupported_tick,.read_box_rgba=box,
        .draw_render_step=unsupported_draw,.render_children_scope=children};
    d->step=2;if(!marvel_frontend_presenter_bind(&d->presenter,&d->tree,&d->ops))return false;
    if(c->engine.logical_resolution[0]!=480.f||c->engine.logical_resolution[1]!=270.f)return false;
    d->target=tmnxRenderOriginalTop((unsigned)c->engine.logical_resolution[0],(unsigned)c->engine.logical_resolution[1]);
    if(!d->target)return false;
    d->step=3;
    for(unsigned i=0;i<MARVEL_TITLE_FONT_COUNT;++i)if(!marvel_native_paged_font_frame_begin(c->fonts+i))return false;
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW))return false;
    C2D_TargetClear(d->target,C2D_Color32(0,0,0,255));C2D_SceneBegin(d->target);
    bool drawn=marvel_frontend_presenter_draw(&d->presenter,0.f,0.f)&&!d->scope_depth;
    C3D_FrameEnd(0);
    for(unsigned i=0;i<MARVEL_TITLE_FONT_COUNT;++i)if(!marvel_native_paged_font_frame_end(c->fonts+i))drawn=false;
    if(!drawn)return false;
    d->step=4;
    const uint32_t*p=NULL;unsigned width=0,height=0;
    if(!tmnxRenderOriginalTopPixels(d->target,&p,&width,&height)||width!=480||height!=270)return false;
    uint32_t changed=0,hash=2166136261u;
    for(size_t i=0;i<(size_t)width*height;++i){uint32_t v=p[i];if(v!=0xff000000u)++changed;
        for(unsigned j=0;j<4;++j){hash^=(v>>(8*j))&255u;hash*=16777619u;}}
    d->logical_width=width;d->logical_height=height;d->nonclear_pixels=changed;d->rgba_checksum=hash;
    d->accepted=changed>0&&d->drawn_animation_controls==3&&d->drawn_text_controls==3;
    if(d->accepted)d->step=5;
    return d->accepted;
}
