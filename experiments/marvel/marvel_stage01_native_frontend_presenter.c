#include "marvel_stage01_native_frontend_presenter.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelFrontendPresenter *p){if(p)p->failed=true;return false;}
static bool type(const MarvelNativeMenuControl*c,const char*t){return marvel_cooked_string_equals(c->source->base.reader_name,t);}
#define T(x) "ParisSerializer." #x "ReadWriter"
static const MarvelFrontendField *field(const MarvelNativeMenuControl*c,const char*s)
{return marvel_cooked_frontend_field(c->typed,c->ordinal,s);}
static bool exact(const MarvelFrontendField *f,MarvelFrontendFieldKind k){return f&&f->kind==k;}
static uint32_t rgba(const MarvelFrontendField*f){return C2D_Color32(f->value.color.rgba[0],f->value.color.rgba[1],f->value.color.rgba[2],f->value.color.rgba[3]);}
static bool cstring(MarvelCookedBytes b,char *out,size_t extent)
{
    if(!b.data||b.size>=extent||memchr(b.data,0,b.size))return false;
    memcpy(out,b.data,b.size);out[b.size]=0;return true;
}
static bool select_clip(MarvelFrontendPresenter *p,MarvelFrontendPresentedControl *c,MarvelCookedBytes clip)
{
    char name[128];
    if(!cstring(clip,name,sizeof name)||!p->ops->owns_animation(p->ops->ctx,c->source_anim,&c->animation))return false;
    int i=animFind(c->animation.view,name);
    if(i<0||!animatorRequireMarvelClip(&c->animator,(unsigned)i)||
        !animLoadRequiredVariantClip(c->animation.view,(unsigned)i,c->animation.texture_variant))return false;
    /* AnimatedObjectControl.PlayAnimation = CurrentAnimationName (not
     * forced replay). Existing native source-correct index setter. */
    animatorSetAnim(&c->animator,i);return true;
}
static bool acquire(MarvelFrontendPresenter*p,MarvelFrontendPresentedControl*c,MarvelCookedBytes key,
    MarvelCookedBytes texture,int32_t palette,MarvelCookedBytes clip)
{
    MarvelFrontendAnimLease lease={0};
    if(!key.size||!p->ops->acquire_animation(p->ops->ctx,key,texture,palette,&lease)||!lease.view||!lease.view->hdr||
        !lease.resource||!lease.lease||!lease.source_generation||
        !p->ops->owns_animation(p->ops->ctx,key,&lease))return false;
    c->source_anim=key;c->animation=lease;c->animated=true;
    animatorInit(&c->animator,lease.view);
    /* This scoped menu asset conversion is complete no-message v4 source
     * (actual message-bearing bodies need real message owner). */
    if(clip.size)return select_clip(p,c,clip);
    return c->animator.anim>=0&&animatorRequireMarvelClip(&c->animator,(unsigned)c->animator.anim)&&
        animLoadRequiredVariantClip(lease.view,(unsigned)c->animator.anim,lease.texture_variant);
}
bool marvel_frontend_presenter_bind(MarvelFrontendPresenter *p,MarvelNativeMenuTree *t,const MarvelFrontendPresenterOps *ops)
{
    if(!p||p->ready||p->failed||!t||!t->live||!ops||!ops->acquire_animation||!ops->owns_animation||
        !ops->release_animation||!ops->resolve_depth||!ops->draw_text||!ops->draw_ninepatch||!ops->draw_selection||
        !ops->draw_submenu||!ops->tick_submenu||!ops->read_box_rgba||!ops->draw_render_step||!ops->render_children_scope)return fail(p);
    *p=(MarvelFrontendPresenter){.ops=ops,.tree=t};
    for(size_t i=0;i<t->count;++i){
        const MarvelNativeMenuControl *n=t->node+i;
        MarvelFrontendPresentedControl *c=p->nodes+i;
        c->node=n;c->ready=true;
        if(!type(n,T(AnimatedObjectControl)))continue;
        const MarvelFrontendField *a=field(n,"AnimationPath"),*v=field(n,"AnimationTexture"),*palette=field(n,"ShaderPaletteIndex"),
            *clip=field(n,"StartAnim"),*scale=field(n,"Scale"),*color=field(n,"StartAnimColor"),*flip=field(n,"StartHorizontalFlipped");
        if(!exact(a,MARVEL_FRONTEND_STRING)||!exact(v,MARVEL_FRONTEND_ANIMATION_TEXTURE)||!exact(palette,MARVEL_FRONTEND_I32)||
            !exact(clip,MARVEL_FRONTEND_ANIMATION)||!exact(scale,MARVEL_FRONTEND_F32)||!exact(color,MARVEL_FRONTEND_RGBA)||
            !exact(flip,MARVEL_FRONTEND_FLAG)||!isfinite(scale->value.f[0])||scale->value.f[0]<=0)return fail(p);
        c->scale=scale->value.f[0];c->color=rgba(color);c->flip=flip->value.flag;
        /* Source Reset #15146 applies StartAnim/texture/palette/color/flip.
         * StartAnimFrame authored retained but not set in source Reset. */
        if(!acquire(p,c,a->value.text,v->value.text,palette->value.i[0],clip->value.text))return fail(p);
    }
    p->ready=true;return true;
}
static MarvelFrontendPresentedControl *control(MarvelFrontendPresenter*p,uint64_t id)
{
    if(!p||!p->ready||p->failed||!id)return NULL;
    for(size_t i=0;i<p->tree->count;++i)if(p->nodes[i].node->id==id&&p->nodes[i].animated)return p->nodes+i;
    return NULL;
}
bool marvel_frontend_presenter_play(MarvelFrontendPresenter*p,uint64_t id,MarvelCookedBytes clip)
{MarvelFrontendPresentedControl*c=control(p,id);return (c&&select_clip(p,c,clip))||fail(p);}
bool marvel_frontend_presenter_change_animation(MarvelFrontendPresenter*p,uint64_t id,MarvelCookedBytes key,
    MarvelCookedBytes texture,int32_t palette,MarvelCookedBytes clip)
{
    MarvelFrontendPresentedControl*c=control(p,id);if(!c)return fail(p);
    MarvelFrontendAnimLease old=c->animation;
    if(!acquire(p,c,key,texture,palette,clip)||!p->ops->release_animation(p->ops->ctx,&old))return fail(p);
    return true;
}
static bool visible(const MarvelNativeMenuTree*t,size_t i)
{
    const MarvelNativeMenuControl*n=t->node+i;
    for(unsigned depth=0;depth<33;++depth){
        if(!n->live||!n->visible)return false;
        if(!n->parent)return true;
        bool found=false;
        for(size_t k=0;k<t->count;++k)if(t->node[k].id==n->parent){n=t->node+k;found=true;break;}
        if(!found)return false;
    }
    return false;
}
static bool tick_node(MarvelFrontendPresenter*p,size_t i,float dt)
{
    MarvelFrontendPresentedControl*c=p->nodes+i;
    if(!visible(p->tree,i))return true;
    for(size_t k=i+1;k<p->tree->count;++k)
        if(p->tree->node[k].parent==c->node->id&&!tick_node(p,k,dt))return false;
    if(!c->animated)return !type(c->node,T(SubMenuControl))||p->ops->tick_submenu(p->ops->ctx,c->node,dt);
    if(!p->ops->owns_animation(p->ops->ctx,c->source_anim,&c->animation))return false;
    animatorTick(&c->animator,dt);return true;
}
bool marvel_frontend_presenter_tick(MarvelFrontendPresenter*p,float dt)
{
    if(!p||!p->ready||p->failed||!isfinite(dt)||dt<0)return fail(p);
    for(size_t i=0;i<p->tree->count;++i)
        if(!p->tree->node[i].parent&&!tick_node(p,i,dt))return fail(p);
    return true;
}
static bool draw_node(MarvelFrontendPresenter*p,size_t i,float ox,float oy)
{
    const MarvelNativeMenuControl*n=p->tree->node+i;MarvelFrontendPresentedControl*c=p->nodes+i;
    if(!n->visible)return true;
    float depth;
    if(!p->ops->resolve_depth(p->ops->ctx,n->source->base.render_priority,&depth)||!isfinite(depth))return false;
    float x=n->x+ox,y=n->y+oy;
    if(c->animated){
        if(!p->ops->owns_animation(p->ops->ctx,c->source_anim,&c->animation)||
            !animLoadRequiredVariantClip(c->animation.view,(unsigned)c->animator.anim,c->animation.texture_variant))return false;
        uint32_t frame=animatorFrame(&c->animator);
        if(c->animator.visible){
            if(c->scale==1)animDrawFrameColored(c->animation.view,c->animation.texture_variant,frame,x,y,depth,c->flip,-1,c->color);
            else{
                /* Original #15153 scaled branch draws first raw texture.
                 * Only actual source single-variant0 direct menu set in
                 * this scope. Do not use indexed/tint substitution. */
                if(c->animation.texture_variant!=0||c->animation.view->hdr->paletteRows)return false;
                C2D_ImageTint tint;C2D_PlainImageTint(&tint,c->color,1);
                if(c->color!=0xffffffff)C2D_SetTintMode(C2D_TintMult);
                animDrawFrameScaled(c->animation.view,0,frame,x,y,depth,c->flip,c->scale,c->color==0xffffffff?NULL:&tint);
                if(c->color!=0xffffffff)C2D_SetTintMode(C2D_TintSolid);
            }
        }
    }else if(type(n,T(ColoredBoxControl))){
        const MarvelFrontendField *d=field(n,"Dimensions"),*col=field(n,"Color"),*outline=field(n,"OutlineColor");
        if(!exact(d,MARVEL_FRONTEND_I32)||d->count!=4||!exact(col,MARVEL_FRONTEND_RGBA)||!exact(outline,MARVEL_FRONTEND_RGBA))return false;
        float a=x+d->value.i[0],b=y+d->value.i[1],w=d->value.i[2],h=d->value.i[3];
        uint32_t fill,edge;
        if(!p->ops->read_box_rgba(p->ops->ctx,n,&fill,&edge))return false;
        if(fill>>24)C2D_DrawRectSolid(a,b,depth,w,h,fill);
        if(edge>>24){
            C2D_DrawRectSolid(a,b,depth,w,1,edge);C2D_DrawRectSolid(a,b+h-1,depth,w,1,edge);
            C2D_DrawRectSolid(a,b,depth,1,h,edge);C2D_DrawRectSolid(a+w-1,b,depth,1,h,edge);
        }
    }else if(type(n,T(MenuTextControl))||type(n,T(FloatTextControl))||type(n,T(ButtonControl))||type(n,T(DialogControl))){
        if(!p->ops->draw_text(p->ops->ctx,n,x,y,depth))return false;
    }else if(type(n,T(NinePatchControl))){
        if(!p->ops->draw_ninepatch(p->ops->ctx,n,x,y,depth))return false;
    }else if(type(n,T(GameSelectionMenuControl))||type(n,T(MultiDirectionSelectionMenuControl))){
        if(!p->ops->draw_selection(p->ops->ctx,n,x,y,depth))return false;
    }else if(type(n,T(RenderStepControl))){
        if(!p->ops->draw_render_step(p->ops->ctx,n,x,y,depth))return false;
    }else if(!type(n,T(GroupControl))&&!type(n,T(SubMenuControl)))return false;
    if(!p->ops->render_children_scope(p->ops->ctx,n,true))return false;
    for(size_t k=i+1;k<p->tree->count;++k)if(p->tree->node[k].parent==n->id&&!draw_node(p,k,ox,oy))return false;
    if(!p->ops->render_children_scope(p->ops->ctx,n,false))return false;
    /* SubMenuControl.Render #14416: base MenuObject.Render first, THEN
     * Renderer.Offset += source Position and actual nested GameMenu.Render. */
    return !type(n,T(SubMenuControl))||p->ops->draw_submenu(p->ops->ctx,n,x,y,depth);
}
bool marvel_frontend_presenter_draw(MarvelFrontendPresenter*p,float ox,float oy)
{
    if(!p||!p->ready||p->failed||!isfinite(ox)||!isfinite(oy))return fail(p);
    for(size_t i=0;i<p->tree->count;++i)if(!p->tree->node[i].parent&&!draw_node(p,i,ox,oy))return fail(p);
    return true;
}
