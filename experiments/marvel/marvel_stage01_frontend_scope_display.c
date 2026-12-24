#include "marvel_stage01_frontend_scope_display.h"
#include <math.h>
#include <string.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool fail(MarvelFrontendScopeDisplay*d){if(d)d->failed=true;return false;}
static bool textis(MarvelCookedBytes b,const char*s){return marvel_cooked_string_equals(b,s);}
static bool source_scope(const MarvelFrontendRenderScope*s)
{
    return s&&s->ready&&!s->failed&&s->tree.live&&s->ops&&s->ops->owns_source_menu&&
       s->ops->owns_source_menu(s->ops->ctx,s->tree.typed,s->tree.content_owner)&&
       (!s->source_save||(s->ops->owns_source_save&&s->ops->owns_source_save(s->ops->ctx,s->source_save)&&
        s->source_save->live&&!s->source_save->failed&&!s->source_save->save.accepted_eula&&
        s->source_save->save.save_disabled&&!s->source_save->save.used&&!s->source_save->save.request_save));
}
static bool owns_node(void*ctx,const MarvelNativeMenuControl*n)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;
    return s&&s->owner&&!s->owner->failed&&source_scope(s->scope)&&n&&n->typed==s->scope->tree.typed&&
       n->ordinal<s->scope->tree.count&&n==s->scope->tree.node+n->ordinal&&n->live&&n->menu==s->scope->tree.id;
}
static const MarvelFrontendField *field(const MarvelNativeMenuControl*n,const char*k)
{return marvel_cooked_frontend_field(n->typed,n->ordinal,k);}
static bool acquire(void*ctx,MarvelCookedBytes key,MarvelCookedBytes texture,int32_t palette,MarvelFrontendAnimLease*out)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;
    return s&&s->owner&&!s->owner->failed&&marvel_frontend_retained_anim_acquire(s->owner->resources->animations,key,texture,palette,out);
}
static bool owns(void*ctx,MarvelCookedBytes key,const MarvelFrontendAnimLease*l)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;
    return s&&s->owner&&!s->owner->failed&&marvel_frontend_retained_anim_owns(s->owner->resources->animations,key,l);
}
static bool release(void*ctx,const MarvelFrontendAnimLease*l)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;
    return s&&s->owner&&marvel_frontend_retained_anim_release(s->owner->resources->animations,l);
}
static bool prepare_clip(void*ctx,const MarvelFrontendAnimLease*l,unsigned clip)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;
    return s&&s->owner&&!s->owner->failed&&marvel_frontend_retained_anim_prepare_clip(s->owner->resources->animations,l,clip);
}
static bool depth(void*ctx,MarvelCookedBytes name,float*out)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;if(!s||!s->owner||!out)return false;
    const MarvelFrontendScopeDisplayResources*r=s->owner->resources;
    if(!r->owns_original_priorities(r->ctx,r->original_priorities))return false;
    MarvelCookedReader rd={.bytes=r->original_priorities};
    MarvelCookedBytes tag,desc,key;if(!name.size)name=(MarvelCookedBytes){(const uint8_t*)"Default",7};
    int32_t count,found=-1;
    if(!marvel_cooked_string(&rd,&tag)||!textis(tag,"ParisSerializer.RenderPriorityListReadWriter")||
       !marvel_cooked_i32(&rd,&count)||count<=0)return false;
    for(int32_t i=0;i<count;++i){bool bg;
        if(!marvel_cooked_string(&rd,&tag)||!textis(tag,"ParisSerializer.RenderPriorityInfoReadWriter")||
           !marvel_cooked_string(&rd,&desc)||!marvel_cooked_flag(&rd,&bg)||!marvel_cooked_string(&rd,&key))return false;
        if(key.size==name.size&&!memcmp(key.data,name.data,key.size)){if(found>=0)return false;found=i;}
    }
    if(found<0||rd.at!=rd.bytes.size)return false;
    *out=1.f-(float)found/(float)count;return true;
}
static MarvelNativePagedFont *font(void*ctx,MarvelCookedBytes k)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;const MarvelFrontendScopeDisplayResources*r=s->owner->resources;
    return r->read_font(r->ctx,k);
}
static bool localized(void*ctx,MarvelCookedBytes k,MarvelCookedBytes*out)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;const MarvelFrontendScopeDisplayResources*r=s->owner->resources;
    return r->read_localized(r->ctx,k,out);
}
static bool resolve_color(void*ctx,MarvelCookedBytes k,uint32_t*out)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;const MarvelFrontendScopeDisplayResources*r=s->owner->resources;
    return r->resolve_color&&r->resolve_color(r->ctx,k,out);
}
static bool text_state(void*ctx,const MarvelNativeMenuControl*n,MarvelNativeFrontendTextState*out)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;if(!owns_node(ctx,n)||!out)return false;
    *out=(MarvelNativeFrontendTextState){0};
    const MarvelSourceFrontendVisualOverride*v=marvel_frontend_render_scope_override(s->scope,n->id);
    if(v){
        out->has_text=v->has_text;out->raw_text=v->text_override;out->has_loc=v->has_loc;out->loc_id=v->loc_id;
        out->has_color=v->has_color;out->color=v->color;out->has_outline=v->has_outline;out->outline=v->outline;
        out->has_box=v->has_box;out->box_width=v->box_width;out->box_height=v->box_height;
    }
    /* Original MissionSelect.UpdateStageInfos #1899 actually sets source
     * Location Dialog localized text to end of block, not a guessed
     * typewriter state. No-host absent/empty source Dialog remains empty. */
    if(textis(n->typed->key,"Menu\\Project\\MissionSelect")&&textis(n->source->base.name,"Location")&&
       textis(n->source->base.reader_name,T(DialogControl))&&s->scope->visual_stage&&v&&v->has_loc)
        out->dialog_fully_disclosed=true;
    return true;
}
static bool menu_action(void*ctx,const MarvelNativeMenuControl*n,int32_t action,MarvelCookedBytes*out,uint64_t*controller)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;
    return owns_node(ctx,n)&&s->owner->default_visual&&
       marvel_source_default_menu_visual_action(s->owner->default_visual,n,action,out,controller);
}
static bool draw_text(void*ctx,const MarvelNativeMenuControl*n,float x,float y,float z)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;
    if(!owns_node(ctx,n)||!marvel_native_frontend_text_draw(&s->text_ops,n,x,y,z))return false;
    ++s->owner->drawn_text;return true;
}
static bool color(const MarvelFrontendField*f,uint32_t*out)
{
    if(!f||!out||f->kind!=MARVEL_FRONTEND_RGBA)return false;
    *out=C2D_Color32(f->value.color.rgba[0],f->value.color.rgba[1],f->value.color.rgba[2],f->value.color.rgba[3]);return true;
}
static bool box(void*ctx,const MarvelNativeMenuControl*n,uint32_t*fill,uint32_t*outline)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;if(!owns_node(ctx,n)||!color(field(n,"Color"),fill)||!color(field(n,"OutlineColor"),outline))return false;
    const MarvelSourceFrontendVisualOverride*v=marvel_frontend_render_scope_override(s->scope,n->id);
    if(v&&v->has_color)*fill=v->color;
    if(v&&v->has_outline)*outline=v->outline;
    return true;
}
static bool absent_control(void*ctx,const MarvelNativeMenuControl*n,float x,float y,float z)
{(void)ctx;(void)n;(void)x;(void)y;(void)z;return false;} /* these source controls must be hidden in the exact scope */
static int panel(const MarvelFrontendScopeDisplaySlot*s,const MarvelNativeMenuControl*n)
{
    if(!owns_node((void*)s,n)||s!=&s->owner->root||!textis(n->source->base.reader_name,T(SubMenuControl)))return -1;
    const MarvelFrontendField*f=field(n,"MenuPath");if(!f||f->kind!=MARVEL_FRONTEND_STRING||
       !textis(f->value.text,"Menu\\Project\\CharacterSelectPanel"))return -1;
    static const char*const names[]={"Panel0","Panel1","Panel2","Panel3"};
    for(unsigned i=0;i<s->owner->panel_count;++i)if(textis(n->source->base.name,names[i]))return (int)i;
    return -1;
}
static bool tick_submenu(void*ctx,const MarvelNativeMenuControl*n,float dt)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;int i=panel(s,n);
    return i>=0&&marvel_frontend_presenter_tick(&s->owner->panels[i].presenter,dt);
}
static bool draw_submenu(void*ctx,const MarvelNativeMenuControl*n,float x,float y,float z)
{
    (void)z;MarvelFrontendScopeDisplaySlot*s=ctx;int i=panel(s,n);if(i<0)return false;
    MarvelFrontendScopeDisplaySlot*p=s->owner->panels+i;
    p->offset_x=x;p->offset_y=y;
    if(p->depth||!marvel_frontend_presenter_draw(&p->presenter,x,y)||p->depth)return false;
    ++s->owner->drawn_panels;return true;
}
static bool line(void*ctx,float x,float y,float bx,float by,unsigned width,uint32_t rgba,float z)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;const MarvelFrontendScopeDisplayResources*r=s->owner->resources;
    if(width!=2||z!=0||!r->draw_source_line||!r->draw_source_line(r->ctx,x+s->offset_x,y+s->offset_y,
       bx+s->offset_x,by+s->offset_y,width,rgba,z))return false;
    ++s->owner->drawn_lines;return true;
}
static bool render_step(void*ctx,const MarvelNativeMenuControl*n,float x,float y,float z)
{
    (void)x;(void)y;(void)z;MarvelFrontendScopeDisplaySlot*s=ctx;
    return owns_node(ctx,n)&&s==&s->owner->root&&textis(n->typed->key,"Menu\\Project\\MissionSelect")&&
        textis(n->source->base.name,"RenderLines")&&marvel_frontend_render_scope_lines(s->scope,n,line,s);
}
static bool children(void*ctx,const MarvelNativeMenuControl*n,bool enter)
{
    MarvelFrontendScopeDisplaySlot*s=ctx;if(!owns_node(ctx,n))return false;
    if(enter){
        ++s->depth;
        if(textis(n->source->base.reader_name,T(AnimatedObjectControl)))++s->owner->drawn_animated;
        if(s==&s->owner->root&&s->owner->grid.live&&n->id==s->owner->grid.zone)
            return marvel_native_hero_grid_art_draw(&s->owner->grid_art,n->id,s->offset_x,s->offset_y);
    }else{
        if(!s->depth)return false;
        --s->depth;
    }
    return true;
}
static bool effective(void*ctx,MarvelCookedBytes name,uint64_t id,MarvelOriginalEffectiveAction*out)
{
    MarvelFrontendScopeDisplay*d=ctx;
    return d->default_visual&&marvel_source_default_menu_visual_effective(d->default_visual,name,id,out);
}
static bool owns_effective(void*ctx,const MarvelOriginalEffectiveAction*a)
{
    MarvelFrontendScopeDisplay*d=ctx;
    return d->default_visual&&marvel_source_default_menu_visual_owns(d->default_visual,a);
}
static bool flash(void*ctx,uint64_t id,int32_t button,float*t,bool*disabled,bool*forced)
{
    MarvelFrontendScopeDisplay*d=ctx;
    return d->default_visual&&marvel_source_default_menu_visual_flash(d->default_visual,id,button,t,disabled,forced);
}
static bool keep(void*ctx,bool*on,float*w,float*h)
{
    MarvelFrontendScopeDisplay*d=ctx;
    return d->resources->keep_source_button_in_view&&
        d->resources->keep_source_button_in_view(d->resources->ctx,on,w,h);
}
static bool grid_occurrence(void*ctx,uint64_t zone,const MarvelNativeHeroGridItem*i)
{
    MarvelFrontendScopeDisplay*d=ctx;
    if(!d||d->failed||!d->grid_scope||!d->grid_scope->ready||d->grid_scope->failed||zone!=d->grid.zone||
       !d->grid_scope->catalog||d->grid.catalog!=d->grid_scope->catalog||!i||!i->character)return false;
    for(size_t k=0;k<d->grid.count;++k)if(d->grid.items+k==i)return i->character==d->grid.catalog->rows[k];
    return false;
}
static bool locked(void*ctx,uint64_t save,const MarvelStage01CharacterInfo*c,bool*out)
{return marvel_source_hero_grid_scope_locked(((MarvelFrontendScopeDisplay*)ctx)->grid_scope,save,c,out);}
static bool recommended(void*ctx,const MarvelStage01CharacterInfo*c,bool*out)
{return marvel_source_hero_grid_scope_recommended(((MarvelFrontendScopeDisplay*)ctx)->grid_scope,c,out);}
static bool create_grid(void*ctx,uint64_t zone,const MarvelNativeHeroGridItem*i,const char*a,const char*b,const char*l)
{return marvel_native_hero_grid_art_create(&((MarvelFrontendScopeDisplay*)ctx)->grid_art,zone,i,a,b,l);}
static bool owns_grid(void*ctx,const MarvelNativeHeroGridItem*i)
{return marvel_native_hero_grid_art_owns(&((MarvelFrontendScopeDisplay*)ctx)->grid_art,i);}
static bool not_position(void*ctx,const MarvelNativeMenuControl*n,float x,float y)
{(void)ctx;(void)n;(void)x;(void)y;return false;}
static bool not_pressed(void*ctx,uint64_t n,float x,float y)
{(void)ctx;(void)n;(void)x;(void)y;return false;}
static bool slot(MarvelFrontendScopeDisplay*d,MarvelFrontendScopeDisplaySlot*s,MarvelFrontendRenderScope*v)
{
    if(!source_scope(v))return false;
    const MarvelFrontendScopeDisplayResources*r=d->resources;
    s->owner=d;s->scope=v;
    s->text_ops=(MarvelNativeFrontendTextOps){.ctx=s,.owns_control=owns_node,.read_font=font,.read_localized=localized,
       .read_state=text_state,.resolve_color=resolve_color,.read_menu_action=menu_action,.action=&d->markup,
       .controller=r->controller,.controller_source=r->controller_source,.game_width=r->game_width,
       .button_text_offset={r->button_text_offset[0],r->button_text_offset[1]},.button_offset_y=r->button_offset_y,
       .button_vertical_center=r->button_vertical_center,.source_button_settings_ready=r->source_button_settings_ready,
       .source_original_alpha_blend=r->source_original_alpha_blend};
    s->presenter_ops=(MarvelFrontendPresenterOps){.ctx=s,.acquire_animation=acquire,.owns_animation=owns,.release_animation=release,
       .prepare_clip=prepare_clip,.resolve_depth=depth,.draw_text=draw_text,.draw_ninepatch=absent_control,
       .draw_selection=absent_control,.draw_submenu=draw_submenu,.tick_submenu=tick_submenu,.read_box_rgba=box,
       .draw_render_step=render_step,.render_children_scope=children};
    if(!marvel_frontend_presenter_bind(&s->presenter,&v->tree,&s->presenter_ops)||
       !marvel_frontend_render_scope_apply(v,&s->presenter))return false;
    s->ready=true;return true;
}
bool marvel_frontend_scope_display_prepare(MarvelFrontendScopeDisplay*d,const MarvelFrontendScopeDisplayResources*r,
    MarvelFrontendRenderScope*root,MarvelFrontendRenderScope*const panels[4],MarvelSourceDefaultMenuVisual*v,
    MarvelSourceHeroGridScope*g,uint64_t*serial)
{
    if(!d||d->ready||d->failed||!r||!r->animations||!r->owns_original_priorities||!r->read_font||
       !r->read_localized||r->game_width!=480.f||r->game_height!=270.f||!source_scope(root)||!serial)return fail(d);
    d->resources=r;d->default_visual=v;d->grid_scope=g;
    const bool character=textis(root->tree.typed->key,"Menu\\Project\\CharacterSelect");
    if(!character&&!textis(root->tree.typed->key,"Menu\\Project\\MissionSelect"))return fail(d);
    if(character){
        if(!panels||!v||!v->ready||v->failed||!g||!g->ready||g->failed||g->view!=root||!r->controller||
           !r->controller_source||!r->menu_textures||!r->texture_source||!r->keep_source_button_in_view||
           !r->source_button_settings_ready||root->source_max_players!=4)return fail(d);
        d->panel_count=4;
        d->markup=(MarvelOriginalActionMarkupOps){.ctx=d,.effective_action=effective,.owns_effective_action=owns_effective,
            .button_flash=flash,.keep_in_view=keep};
        for(unsigned i=0;i<4;++i){
            if(!panels[i]||panels[i]->panel_index!=i||!source_scope(panels[i])||
               !marvel_source_default_menu_visual_panel(v,panels[i])||!slot(d,d->panels+i,panels[i]))return fail(d);
        }
    }else if(panels||v||g||!r->draw_source_line)return fail(d);
    if(!slot(d,&d->root,root))return fail(d);
    if(character){
        if(!marvel_native_hero_grid_art_prepare(&d->grid_art,&d->root.presenter_ops,r->menu_textures,r->texture_source,d,grid_occurrence))return fail(d);
        d->grid_ops=(MarvelNativeMenuArtOps){.ctx=d,.read_locked=locked,.read_recommended=recommended,
            .create_grid_item=create_grid,.owns_grid_item=owns_grid,.set_control_position=not_position,.base_pressed=not_pressed};
        if(!marvel_native_hero_grid_init(&d->grid,&root->tree,g->catalog,g->fresh_visual_save?g->fresh_visual_save->save.id:0,
            serial,&d->grid_ops)||d->grid.count!=15)return fail(d);
    }
    d->ready=true;return true;
}
bool marvel_frontend_scope_display_tick(MarvelFrontendScopeDisplay*d,float dt)
{
    return (d&&d->ready&&!d->failed&&isfinite(dt)&&dt>=0&&marvel_frontend_presenter_tick(&d->root.presenter,dt)&&
       (!d->grid.live||marvel_native_hero_grid_art_tick(&d->grid_art,dt)))||fail(d);
}
bool marvel_frontend_scope_display_draw(MarvelFrontendScopeDisplay*d)
{
    if(!d||!d->ready||d->failed||d->root.depth)return fail(d);
    d->drawn_text=d->drawn_lines=d->drawn_animated=d->drawn_panels=0;
    if(!marvel_frontend_presenter_draw(&d->root.presenter,0,0)||d->root.depth||
       (d->panel_count?d->drawn_panels!=d->panel_count:d->drawn_lines!=20))return fail(d);
    return true;
}
static bool release_slot(MarvelFrontendScopeDisplaySlot*s)
{
    bool ok=true;
    for(size_t i=0;s->scope&&i<s->scope->tree.count;++i){
       MarvelFrontendPresentedControl*n=s->presenter.nodes+i;
       if(n->animated&&n->animation.lease){if(!release(s,&n->animation))ok=false;else n->animation=(MarvelFrontendAnimLease){0};}
    }
    s->ready=false;s->presenter.ready=false;return ok;
}
bool marvel_frontend_scope_display_release(MarvelFrontendScopeDisplay*d)
{
    if(!d||!d->resources)return false;
    bool ok=true;
    if(d->grid_art.ready&&!marvel_native_hero_grid_art_release(&d->grid_art))ok=false;
    if(!release_slot(&d->root))ok=false;
    for(unsigned i=0;i<d->panel_count;++i)if(!release_slot(d->panels+i))ok=false;
    d->ready=false;return ok;
}
