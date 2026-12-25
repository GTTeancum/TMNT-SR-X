#include "marvel_stage01_native_logo_visual.h"
#include "anim.h"
#include <math.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool fail(MarvelStage01NativeLogoVisual*v){if(v)v->failed=true;return false;}
static bool live(MarvelStage01NativeLogoVisual*v,uint64_t id){
    return v&&v->prepared&&!v->failed&&id&&v->context==id&&v->ops&&v->ops->owns_logo_context(v->ops->ctx,id)&&
        (v->product||(v->animations&&v->animations->ready))&&v->static_texture&&v->static_source&&v->serial;
}
static bool owns_animation(MarvelStage01NativeLogoVisual*v){
    return v->animated_owned&&v->animation.view&&v->animation.view==v->animator.set&&
        (v->product?v->product->owns(v->product->ctx,v->animation_key,&v->animation):marvel_frontend_retained_anim_owns(v->animations,v->animation_key,&v->animation));
}
bool marvel_stage01_native_logo_visual_prepare(MarvelStage01NativeLogoVisual*v,
    const MarvelStage01NativeLogoVisualOps*o,MarvelFrontendRetainedAnimOwner*a,
    MarvelNativeLogoTextureOwner*t,const MarvelControllerOriginalContent*source,uint64_t id,uint64_t*serial){
    if(!v||v->prepared||v->failed||!o||!o->owns_logo_context||!o->owns_texture_update||!o->read_actual_render_geometry||
       !o->owns_animated_retired||!a||!a->ready||!t||!t->prepared||!source||!serial||!id||!o->owns_logo_context(o->ctx,id))return fail(v);
    *v=(MarvelStage01NativeLogoVisual){.ops=o,.animations=a,.static_texture=t,.static_source=source,.context=id,.serial=serial,.prepared=true};
    return true;
}
bool marvel_stage01_native_logo_visual_prepare_product(MarvelStage01NativeLogoVisual*v,const MarvelStage01NativeLogoVisualOps*o,const MarvelStage01NativeLogoProductAnimOps*a,MarvelNativeLogoTextureOwner*t,const MarvelControllerOriginalContent*source,uint64_t id,uint64_t*serial){
 if(!v||v->prepared||v->failed||!o||!o->owns_logo_context||!o->owns_texture_update||!o->read_actual_render_geometry||!o->owns_animated_retired||
   !a||!a->begin_load||!a->end_load||!a->acquire||!a->owns||!a->prepare_clip||!a->release||!a->native_static_serial||!t||!t->prepared||!source||!id||!serial||!o->owns_logo_context(o->ctx,id))return fail(v);
 *v=(MarvelStage01NativeLogoVisual){.ops=o,.product=a,.static_texture=t,.static_source=source,.context=id,.serial=a->native_static_serial,.prepared=true};return true;
}
static bool acquire(MarvelStage01NativeLogoVisual*v,MarvelCookedBytes k,MarvelFrontendAnimLease*out){
 return v->product?v->product->acquire(v->product->ctx,k,out):marvel_frontend_retained_anim_acquire(v->animations,k,(MarvelCookedBytes){0},0,out);
}
static bool owns(MarvelStage01NativeLogoVisual*v,MarvelCookedBytes k,const MarvelFrontendAnimLease*l){
 return v->product?v->product->owns(v->product->ctx,k,l):marvel_frontend_retained_anim_owns(v->animations,k,l);
}
static bool release(MarvelStage01NativeLogoVisual*v,const MarvelFrontendAnimLease*l){
 return v->product?v->product->release(v->product->ctx,l):marvel_frontend_retained_anim_release(v->animations,l);
}
static bool prepare_clip(MarvelStage01NativeLogoVisual*v,const MarvelFrontendAnimLease*l,unsigned clip){
 return v->product?v->product->prepare_clip(v->product->ctx,l,clip):marvel_frontend_retained_anim_prepare_clip(v->animations,l,clip);
}
bool marvel_stage01_native_logo_visual_clear(MarvelStage01NativeLogoVisual*v,uint64_t id){
    if(!live(v,id)||v->loads>=3)return fail(v);
    /* Original LoadNextLogo first clears current Texture2D pointer.
     * Retain previous native Animator until reached animation data replace. */
    v->static_visible=false;return true;
}
static bool load_inner(MarvelStage01NativeLogoVisual*v,uint64_t id,const MarvelSourceLogoInfo*l,int animation){
    if(!live(v,id)||v->loads>=3||l!=marvel_source_original_logos+v->loads||
       !v->ops->owns_texture_update(v->ops->ctx,id)||v->static_visible)return fail(v);
    if(l->animated){
        if(animation!=0||l->hd)return fail(v);
        MarvelCookedBytes k=key(l->path);MarvelFrontendAnimLease next={0};
        if(!acquire(v,k,&next)||
           !owns(v,k,&next)||!next.view||!next.view->hdr||next.view->hdr->animCount!=1||
           next.view->hdr->msgCount||next.texture_variant||next.palette)return fail(v);
        /* Original source SetAnimationSetPath temporarily disables audio
         * during SetAnimationData; actual both original logo Animators
         * have no messages at all. Original CurrentAnimationID=0 setter
         * makes visible/unpaused, no invented clip or replay. */
        if(v->animated_owned){
            if(!owns_animation(v))return fail(v);
            MarvelFrontendAnimLease old=v->animation;bool audio=v->animator.audioOff;
            v->animator.audioOff=true;animatorSetData(&v->animator,next.view);v->animator.audioOff=audio;
            if(!release(v,&old))return fail(v);
        }else animatorInit(&v->animator,next.view);
        v->animation=next;v->animation_key=k;v->animated_owned=true;
        animatorSetAnim(&v->animator,0);
        v->animator.visible=true;v->animator.paused=false;
        if(!owns_animation(v)||!animatorRequireMarvelClip(&v->animator,0)||animatorMarvelMessageFault(&v->animator))return fail(v);
    }else{
        if(animation!=-1||!l->hd||strcmp(l->path,MARVEL_ORIGINAL_FMOD_LOGO_KEY)||!v->animated_owned||
           !owns_animation(v)||!marvel_native_logo_texture_load(v->static_texture,v->static_source,v->serial)||
           !marvel_native_logo_texture_live(v->static_texture))return fail(v);
        /* Original static branch sets Animator.Visible=false, not Stop. */
        v->animator.visible=false;v->static_visible=true;
    }
    v->current=l;++v->loads;return true;
}
bool marvel_stage01_native_logo_visual_load(MarvelStage01NativeLogoVisual*v,uint64_t id,const MarvelSourceLogoInfo*l,int animation){
 if(!live(v,id)||v->loads>=3||l!=marvel_source_original_logos+v->loads||!v->ops->owns_texture_update(v->ops->ctx,id)||v->static_visible)return fail(v);
 unsigned ordinal=v->loads;
 if(v->product&&!v->product->begin_load(v->product->ctx,id,l,ordinal))return fail(v);
 bool ok=load_inner(v,id,l,animation);
 if(v->product&&!v->product->end_load(v->product->ctx,id,l,ordinal,ok))ok=false;
 return ok||fail(v);
}
bool marvel_stage01_native_logo_visual_tick(MarvelStage01NativeLogoVisual*v,uint64_t id,float dt){
    if(!live(v,id)||!v->current||!isfinite(dt)||dt<0||!owns_animation(v))return fail(v);
    animatorTick(&v->animator,dt);
    return !animatorMarvelMessageFault(&v->animator)||fail(v);
}
bool marvel_stage01_native_logo_visual_draw(MarvelStage01NativeLogoVisual*v,uint64_t id){
    MarvelStage01NativeLogoGeometry g={0};
    if(!live(v,id)||!v->current||!v->ops->read_actual_render_geometry(v->ops->ctx,id,&g)||
       !isfinite(g.game_scale)||g.game_scale<=0||g.logical_width!=480||g.logical_height!=270||
       g.viewport_width!=(int32_t)(g.logical_width*g.game_scale)||g.viewport_height!=(int32_t)(g.logical_height*g.game_scale)||
       !isfinite(g.device_width)||g.device_width<g.viewport_width||!isfinite(g.device_height)||g.device_height<g.viewport_height)return fail(v);
    const MarvelSourceLogoInfo*l=v->current;
    if(v->animator.visible){
        if(!l->animated||v->static_visible||!owns_animation(v)||v->animator.anim!=0||
           !prepare_clip(v,&v->animation,0))return fail(v);
        animDrawFrameColored(v->animation.view,v->animation.texture_variant,animatorFrame(&v->animator),
            l->position[0],l->position[1],0,false,-1,0xffffffffu);
    }else if(v->static_visible){
        if(l->animated||!l->hd||!marvel_native_logo_texture_live(v->static_texture))return fail(v);
        /* LogoScreen.Render actual HD pass: viewportWidth/1920,
         * source pos plus half horizontal device/viewport difference,
         * actual texture center origin. Convert physical viewport to the
         * equal native logical source screen. No fixed aspect stretch. */
        float scale=(float)g.viewport_width/1920.f;
        float cx=((float)g.viewport_width*.5f+(l->position[0]+(g.device_width-g.viewport_width)*.5f)*scale)/g.game_scale;
        float cy=((float)g.viewport_height*.5f+l->position[1]*scale)/g.game_scale;
        float w=(float)v->static_texture->width*scale*l->scale/g.game_scale,h=(float)v->static_texture->height*scale*l->scale/g.game_scale;
        if(!marvel_native_logo_texture_draw(v->static_texture,(MarvelNativeMenuRect){cx-w*.5f,cy-h*.5f,w,h},0,0xffffffffu))return fail(v);
    }else return fail(v);
    ++v->draws;return true;
}
bool marvel_stage01_native_logo_visual_retire(MarvelStage01NativeLogoVisual*v,uint64_t id){
    if(!live(v,id)||!v->ops->owns_animated_retired(v->ops->ctx,id))return fail(v);
    if(v->animated_owned&&(!owns_animation(v)||!release(v,&v->animation)))return fail(v);
    /* Static loaded global source texture owner remains for independent
     * actual completed-frame source context-retirement callback; do not
     * unload an actual shared ContentManager resource behind its owner. */
    v->animated_owned=false;v->static_visible=false;v->prepared=false;return true;
}
