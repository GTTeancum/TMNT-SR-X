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
    if(i<0||!animatorRequireMarvelClip(&c->animator,(unsigned)i))return false;
    /* AnimatedObjectControl.PlayAnimation = CurrentAnimationName (not
     * forced replay). Existing native source-correct index setter. */
    animatorSetAnim(&c->animator,i);return !animatorMarvelMessageFault(&c->animator);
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
    if(p->ops->bind_animator&&!p->ops->bind_animator(p->ops->ctx,&lease,&c->animator))return false;
    /* This scoped menu asset conversion is complete no-message v4 source
     * (actual message-bearing bodies need real message owner). */
    if(clip.size)return select_clip(p,c,clip);
    return c->animator.anim>=0&&animatorRequireMarvelClip(&c->animator,(unsigned)c->animator.anim);
}
bool marvel_frontend_presenter_bind(MarvelFrontendPresenter *p,MarvelNativeMenuTree *t,const MarvelFrontendPresenterOps *ops)
{
    if(!p||p->ready||p->failed||!t||!t->live||!ops||!ops->acquire_animation||!ops->owns_animation||
        !ops->release_animation||!ops->prepare_clip||!ops->resolve_depth||!ops->draw_text||!ops->draw_ninepatch||!ops->draw_selection||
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
bool marvel_frontend_presenter_ordered_begin(MarvelFrontendPresenter*p,MarvelNativeMenuTree*t,const MarvelFrontendPresenterOps*o)
{
    if(!p||p->ready||p->failed||p->tree||!t||!t->constructing_source||t->live||t->failed||t->source_initialized||
       !o||!o->acquire_animation||!o->owns_animation||!o->release_animation||!o->prepare_clip||
       !o->bind_animator||!o->resolve_depth||!o->draw_text||!o->draw_ninepatch||!o->draw_selection||
       !o->draw_submenu||!o->tick_submenu||!o->read_box_rgba||!o->draw_render_step||!o->render_children_scope)return fail(p);
    *p=(MarvelFrontendPresenter){.ops=o,.tree=t,.ordered_source=true};return true;
}
static bool ordered_member(MarvelFrontendPresenter*p,const MarvelNativeMenuControl*n)
{return p&&p->ordered_source&&!p->failed&&p->tree&&p->tree->live&&!p->tree->failed&&n&&n->live&&n->ordinal<p->tree->count&&n==p->tree->node+n->ordinal;}
bool marvel_frontend_presenter_ordered_construct_control(MarvelFrontendPresenter*p,const MarvelNativeMenuControl*n)
{
    if(!p||!p->ordered_source||p->failed||!p->tree||!p->tree->constructing_source||p->tree->live||p->tree->failed||!n||n->ordinal!=p->source_controls_constructed||n!=p->tree->node+n->ordinal||p->source_controls_constructed>=p->tree->count)return fail(p);
    MarvelFrontendPresentedControl*c=p->nodes+n->ordinal;
    if(c->node||c->ready)return fail(p);c->node=n;
    if(type(n,T(AnimatedObjectControl))){
        const MarvelFrontendField*a=field(n,"AnimationPath"),*v=field(n,"AnimationTexture"),*palette=field(n,"ShaderPaletteIndex"),
            *clip=field(n,"StartAnim"),*scale=field(n,"Scale"),*col=field(n,"StartAnimColor"),*flip=field(n,"StartHorizontalFlipped");
        if(!exact(a,MARVEL_FRONTEND_STRING)||!exact(v,MARVEL_FRONTEND_ANIMATION_TEXTURE)||!exact(palette,MARVEL_FRONTEND_I32)||
           !exact(clip,MARVEL_FRONTEND_ANIMATION)||!exact(scale,MARVEL_FRONTEND_F32)||!exact(col,MARVEL_FRONTEND_RGBA)||
           !exact(flip,MARVEL_FRONTEND_FLAG)||!isfinite(scale->value.f[0])||scale->value.f[0]<=0||
           !a->value.text.size||v->value.text.size||palette->value.i[0]!=0||!p->ops->acquire_animation(p->ops->ctx,a->value.text,v->value.text,palette->value.i[0],&c->animation)||
           !c->animation.view||!c->animation.view->hdr||!p->ops->owns_animation(p->ops->ctx,a->value.text,&c->animation))return fail(p);
        c->source_anim=a->value.text;c->animated=true;
        c->scale=scale->value.f[0];c->color=rgba(col);c->flip=flip->value.flag;
        /* Actual deserialized AnimationPath setter loads source data with
         * audio disabled and invokes Animator.Init. Original initial
         * palette/texture are default. Nondefault authored variant requires
         * a second native source view at original Reset, not implemented
         * in this product initial-boot tree route. */
        animatorInit(&c->animator,c->animation.view);
        if(!p->ops->bind_animator(p->ops->ctx,&c->animation,&c->animator)||
           !animatorRequireMarvelClip(&c->animator,0))return fail(p);
        c->animator.audioOff=true;animatorSetData(&c->animator,c->animation.view);c->animator.audioOff=false;
        if(animatorMarvelMessageFault(&c->animator))return fail(p);
    }
    ++p->source_controls_constructed;return true;
}
bool marvel_frontend_presenter_ordered_init_control(MarvelFrontendPresenter*p,const MarvelNativeMenuControl*n)
{
    if(!ordered_member(p,n)||p->ready||p->tree->source_initialized||p->source_controls_constructed!=p->tree->count||p->source_controls_initialized>=p->tree->count)return fail(p);
    MarvelFrontendPresentedControl*c=p->nodes+n->ordinal;
    if(c->node!=n||c->ready)return fail(p);
    if(c->animated){
        if(!p->ops->owns_animation(p->ops->ctx,c->source_anim,&c->animation)||animatorMarvelMessageFault(&c->animator))return fail(p);
        /* Actual second Animator.Init resets visibility/blink/audio fields,
         * retains same source data and its current animation. */
        c->animator.visible=true;c->animator.reversed=false;c->animator.audioOff=false;
    }
    c->ready=true;++p->source_controls_initialized;return true;
}
bool marvel_frontend_presenter_ordered_finish(MarvelFrontendPresenter*p)
{
    if(!p||!p->ordered_source||p->ready||p->failed||!p->tree||!p->tree->source_initialized||
       p->source_controls_initialized!=p->tree->count)return fail(p);
    for(size_t i=0;i<p->tree->count;++i)if(!p->nodes[i].ready||p->nodes[i].node!=p->tree->node+i)return fail(p);
    p->ready=true;return true;
}
bool marvel_frontend_presenter_ordered_reset_control(MarvelFrontendPresenter*p,const MarvelNativeMenuControl*n)
{
    if(!ordered_member(p,n)||!p->ready)return fail(p);
    MarvelFrontendPresentedControl*c=p->nodes+n->ordinal;
    if(!c->ready||c->node!=n)return fail(p);
    if(!c->animated)return true; /* caller owns exact nonanim subtype Reset */
    const MarvelFrontendField*clip=field(n,"StartAnim");
    if(!exact(clip,MARVEL_FRONTEND_ANIMATION)||!p->ops->owns_animation(p->ops->ctx,c->source_anim,&c->animation))return fail(p);
    /* Original Animator2d.Reset suppresses messages for initial restart;
     * original AnimatedObjectControl.Reset then sets authored StartAnim. */
    animatorReset(&c->animator);
    if(clip->value.text.size){
        char name[128];if(!cstring(clip->value.text,name,sizeof name))return fail(p);
        int index=animFind(c->animation.view,name);
        /* Original AnimatedObjectControl.Reset tests AnimationID.IsValid:
         * TryGetAnimID exact source name table misses => false, does not
         * call CurrentAnimationID. Keep actual Animator.Reset result. The
         * original MultiplayerDash Dash StartAnim "Overlay" is absent
         * from its original Panel set (Panelbgl/Panelbgr/Lobbypanel).
         * This is an authored invalid source ID, not a substituted clip. */
        if(index<0)++p->source_invalid_start_ids;
        else{
            if(!animatorRequireMarvelClip(&c->animator,(unsigned)index))return fail(p);
            animatorSetAnim(&c->animator,index);
        }
    }
    return !animatorMarvelMessageFault(&c->animator)||fail(p);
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
    if(!c->animated){
        if(p->ordered_source&&p->ops->tick_source_control&&!p->ops->tick_source_control(p->ops->ctx,c->node,dt))return false;
        return !type(c->node,T(SubMenuControl))||p->ops->tick_submenu(p->ops->ctx,c->node,dt);
    }
    if(!p->ops->owns_animation(p->ops->ctx,c->source_anim,&c->animation))return false;
    animatorTick(&c->animator,dt);return !animatorMarvelMessageFault(&c->animator);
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
        if(!p->ops->owns_animation(p->ops->ctx,c->source_anim,&c->animation))return false;
        if(c->animator.visible){
            if(c->animator.anim<0||!p->ops->prepare_clip(p->ops->ctx,&c->animation,(unsigned)c->animator.anim))return false;
            uint32_t frame=animatorFrame(&c->animator);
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
    }else if(!type(n,T(GroupControl))&&!type(n,T(SubMenuControl))&&!type(n,T(RenderStepControl)))return false;
    if(!p->ops->render_children_scope(p->ops->ctx,n,true))return false;
    for(size_t k=i+1;k<p->tree->count;++k)if(p->tree->node[k].parent==n->id&&!draw_node(p,k,ox,oy))return false;
    if(!p->ops->render_children_scope(p->ops->ctx,n,false))return false;
    /* RenderStepControl.Render #13812 calls base MenuObject.Render
     * first, then invokes the source delegate (if installed). */
    if(type(n,T(RenderStepControl)))return p->ops->draw_render_step(p->ops->ctx,n,x,y,depth);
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


static bool uninit_node(MarvelFrontendPresenter*p,size_t i)
{
    MarvelFrontendPresentedControl*c=p->nodes+i;const MarvelNativeMenuControl*n=p->tree->node+i;
    /* #14082 original base Uninit first then children forward; #14412
     * SubMenuControl.Uninit then nested GameMenu. Actual owner must perform
     * original source base effects; native view release isn't Uninit. */
    if(!p->ops->uninit_control_base(p->ops->ctx,n))return false;
    for(size_t k=i+1;k<p->tree->count;++k)if(p->tree->node[k].parent==n->id&&!uninit_node(p,k))return false;
    if(type(n,T(SubMenuControl))&&(!p->ops->uninit_submenu||!p->ops->uninit_submenu(p->ops->ctx,n)))return false;
    if(c->animation.lease&&!p->ops->release_animation(p->ops->ctx,&c->animation))return false;
    c->animation=(MarvelFrontendAnimLease){0};c->ready=false;c->animated=false;
    p->tree->node[i].live=false;return true;
}
bool marvel_frontend_presenter_uninit(MarvelFrontendPresenter*p)
{
    if(!p||!p->ready||p->failed||!p->ops||!p->ops->uninit_control_base||!p->tree||!p->tree->live)return false;
    for(size_t i=0;i<p->tree->count;++i)if(!p->tree->node[i].parent&&!uninit_node(p,i))return fail(p);
    p->ready=false;p->tree->live=false;return true;
}
