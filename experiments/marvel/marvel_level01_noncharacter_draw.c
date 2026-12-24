#include "marvel_level01_noncharacter_draw.h"
#include "marvel_cooked_animator_palette_source.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelLevel01NonCharacterDraw*d){if(d)d->failed=true;return false;}
static bool live(const MarvelLevel01NonCharacterDraw*d)
{
    if(!d||!d->prepared||d->failed||!d->scope||!d->scope->proof||!d->animation||!d->animation->prepared||d->animation->failed||
       !d->pickups||!d->pickups->prepared||d->pickups->failed||!d->spawners||!d->spawners->prepared||d->spawners->failed||
       !d->visibility||!d->visibility->completed||d->visibility->actual_proof!=d->scope->proof||
       d->visibility->actual_scene!=d->scope->proof->room.scene||d->visibility->actual_camera_runtime!=d->scope->camera_runtime||
       d->visibility->registry_generation!=d->scope->registry.generation||d->visibility->authored_physical!=412||d->visibility->authored_textures!=5||
       d->pickups->scope!=d->scope||d->spawners->scope!=d->scope||d->animation->registry!=&d->scope->registry||
       d->animation->common!=d->scope->common||d->animation->animations!=d->scope->common->common.animations||
       !d->scope->owns_camera_runtime||!d->scope->owns_camera_runtime(d->scope->camera_runtime,d->scope)||
       !marvel_stage01_source_registry_class_ready(&d->scope->registry))return false;
    return true;
}
bool marvel_level01_noncharacter_draw_prepare(MarvelLevel01NonCharacterDraw*d,const MarvelStage01ClassLocalScope*s,
    const MarvelStage01NonCharacterAnimatedOwner*a,const MarvelStage01PickupEagerRuntime*p,const MarvelStage01SpawnerEagerRuntime*e,
    const MarvelLevel01FullVisibilityRecord*v)
{
    if(!d||d->prepared||!a||a->count!=20||!p||p->count!=9||!e||e->count!=11)return false;
    *d=(MarvelLevel01NonCharacterDraw){.scope=s,.animation=a,.pickups=p,.spawners=e,.visibility=v,.prepared=true};
    if(!live(d))return fail(d);
    for(size_t i=0;i<p->count;i++){
        const MarvelStage01LivePickup*body=p->entries[i].pickup;const MarvelRetainedAnimAsset*asset=NULL;
        for(size_t j=0;j<a->count;j++)if(a->entries[j].pickup==body){
            if(asset)return fail(d);asset=a->entries[j].asset;}
        MarvelCookedAnimatorPaletteSource source={0};
        if(!body||!asset||!marvel_retained_anim_owns(a->animations,asset)||
           !marvel_cooked_animator_palette_source_read(asset->source_data,&source))return fail(d);
        bool disabled=source.shader_palette.size==0;
        bool ok=source.palette_count==asset->source_palette_name_count&&
          (disabled?asset->source_palette_rows==0:asset->source_palette_rows>0);
        marvel_cooked_animator_palette_source_release(&source);
        if(!ok)return fail(d);
        d->flash_shader_disabled[i]=disabled;
    }
    return true;
}
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool eq3(Vec3 a,Vec3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
static const char*priority(const Stage*s,MarvelCookedBytes k)
{
    if(!s||!s->hdr||!s->priorities)return NULL;
    if(!k.size)k=(MarvelCookedBytes){(const uint8_t*)"Default",7};
    const char*found=NULL;
    for(size_t i=0;i<s->hdr->priorityCount;i++){
        const char*n=marvel_draw_native_string(s,s->priorities[i].name);
        if(!n)return NULL;
        if(marvel_cooked_string_equals(k,n)){if(found)return NULL;found=n;}
    }
    return found;
}
static bool frame(const AnimSet*s,const Animator*a,uint8_t variant,uint32_t*out)
{
    if(!s||!s->hdr||!a||!a->set||s->anims!=a->set->anims||s->frames!=a->set->frames||
       a->anim<0||(unsigned)a->anim>=s->hdr->animCount||a->frame<0||(unsigned)a->frame>=s->anims[a->anim].frameCount||
       animatorMarvelMessageFault(a)||variant>=s->hdr->variantCount||
       !animLoadRequiredVariantClip((AnimSet*)s,(unsigned)a->anim,variant)||!animRequiredVariantClipReady((AnimSet*)s,(unsigned)a->anim,variant))return false;
    *out=animatorFrame(a);return *out<s->hdr->frameCount;
}
static void row(StageActor*out,const MarvelStage01NonCharacterAnimatedEntry*e,const AnimSet*set,const Animator*a,
    uint32_t index,uint8_t variant,const char*layer,const uint8_t rgba[4],uint16_t order,float bias,bool hidden)
{
    const MarvelStage01NativeAnimatedBase*b=e->base;const SceneObject*o=e->object;float alpha=(float)rgba[3]/255.f;
    *out=(StageActor){.set=set,.frame=index,.x=o->pos.x,.y=o->pos.y,.z=o->pos.z,.flipX=o->flipped,
       .layer=layer,.variant=variant,.scale=1,.hidden=hidden,.marvelOriginalBasicColor=true,.marvelHasOriginalSortY=true,
       .marvelOriginalSortY=b->animator_position.y,.marvelOriginalPriorityBias=bias,
       .marvelDrawOffsetX=b->animation_offset.x,.marvelDrawOffsetY=b->animation_offset.y,.marvelDrawOffsetZ=b->animation_offset.z,
       .marvelActualObject=o,.marvelSourceOrdinalPlusOne=(uint32_t)e->join->source_ordinal+1,.marvelSourceDrawSuborder=order};
    (void)a;
    out->marvelComposedColor=C2D_Color32((uint8_t)(rgba[0]*alpha),(uint8_t)(rgba[1]*alpha),(uint8_t)(rgba[2]*alpha),rgba[3]);
}
bool marvel_level01_noncharacter_draw_collect(MarvelLevel01NonCharacterDraw*d,const SceneObject*o,StageActor*out,size_t cap,size_t*written)
{
    if(!live(d)||!o||!out||!cap||!written||!o->initialized||!o->active||o->disposed||o->pooled)return fail(d);
    *written=0;const MarvelStage01NonCharacterAnimatedEntry*e=NULL;const MarvelStage01SourceRegistryRow*r=NULL;
    for(size_t i=0;i<d->animation->count;i++)if(d->animation->entries[i].object==o){if(e)return fail(d);e=d->animation->entries+i;}
    if(!e||e->failed||!e->prepared||!!e->pickup==!!e->spawner||!e->join||!e->source||!e->asset||!e->base||!e->animator||
       !marvel_stage01_source_registry_find_body(&d->scope->registry,o,&r)||!r||r->source!=e->source||r->native_row!=e->native_row||
       r->external||r->pooled||r->pending||!r->member_id||e->join->source_ordinal>=417||o->marvelSourceOrdinalPlusOne!=e->join->source_ordinal+1||
       !marvel_retained_anim_owns(d->animation->animations,e->asset)||e->animator->set!=&e->asset->base||
       !marvel_stage01_native_animated_is_live(e->base)||e->base->object!=o||e->base->animator!=e->animator||
       e->base->orientation!=0||!finite3(o->pos)||!finite3(e->base->animation_offset)||
       !eq3(e->base->animator_position,(Vec3){o->pos.x+e->base->animation_offset.x,o->pos.y+e->base->animation_offset.y,o->pos.z+e->base->animation_offset.z}))return fail(d);
    const Stage*stage=d->scope->proof->stage;
    MarvelCookedBytes layerkey=e->render_priority_override.size?e->render_priority_override:e->source->common.render_priority;
    const char*layer=priority(stage,layerkey);if(!layer)return fail(d);
    const bool visible=e->animator->visible&&(e->base->source_blink_type!=3||e->base->source_is_blinking);
    const bool primary=visible&&e->base->master_visibility&&!e->base->invisible_from_blinking;
    uint32_t f;if(!frame(&e->asset->base,e->animator,0,&f))return fail(d);
    static const uint8_t white[4]={255,255,255,255};
    if(e->pickup){
        const MarvelStage01LivePickup*p=e->pickup;const MarvelStage01PickupEagerEntry*x=NULL;size_t ix=SIZE_MAX;
        for(size_t i=0;i<d->pickups->count;i++)if(d->pickups->entries[i].pickup==p){if(x)return fail(d);x=d->pickups->entries+i;ix=i;}
        if(!x||o!=&p->native.obj||o->kind!=OBJ_PICKUP||!p->reset_done||p->failed||!x->allocation||x->member!=r->member_id||
           x->source!=e->source||!x->fsm_initialized||x->fsm_count!=3||p->native.state!=0||p->native.flashIdleTimer!=0||p->native.col.insidePit||
           !marvel_stage01_noncharacter_owns_pickup(d->animation,p)||!marvel_stage01_live_pickup_matches(p,o))return fail(d);
        /* The original RigidBody.Reset explicitly writes IsInsidePit=false.
         * No RigidBody.Tick has been reached in this source scope; guard any
         * changed native pit flag before using the original base priority.
         * Original Actor2d.IsInsidePit reads the actual body getter. */
        /* Actual initial Pickup.StateIdle phase3 Render is literal no
         * draw. Source ShouldRenderFlash: Idle timer mod4=0 < .016,
         * actual CanFlashDuringIdle true reaches exact explicit variant0,
         * FlashPalette, white, independent of MasterVisibility. */
        const bool flash=x->flash_idle&&visible;
        bool shadow=p->has_shadow&&e->animator->visible&&x->shadow_visible;
        if(!primary&&!shadow&&!flash){d->pickup_rows++;return true;}
        if(primary||shadow){
            row(out,e,&e->asset->base,e->animator,f,0,layer,e->base->current_rgba,1,0,!primary);
            if(shadow){
                const Animator*b=&x->shadow;
                if(!x->shadow_initialized||x->shadow_force_from_pit||x->effective_shadow_type!=2||
                   x->actual_shadow_posttick_visits||x->shadow_render_x||x->shadow_render_y||!x->shadow_asset||
                   !marvel_retained_anim_owns(d->animation->animations,x->shadow_asset)||b->set!=&x->shadow_asset->base||
                   !isfinite(x->shadow_floor)||!eq3(x->shadow_position,o->pos))return fail(d);
                uint32_t sf;if(!frame(b->set,b,0,&sf))return fail(d);
                float floor=x->shadow_floor,air=fmaxf(o->pos.z-fmaxf(floor,0),0);
                out->shadow=true;out->floorHeight=floor;out->shadowDX=x->shadow_render_x-o->pos.x;
                out->shadowDY=x->shadow_render_y-o->pos.y+fmaxf(floor,0);out->hasShadowZ=true;out->shadowZ=o->pos.z;
                out->shadowBlobSet=b->set;out->shadowBlobFrame=sf;out->shadowBlobScale=.75f+.25f*(1-fminf(air/80.f,1));
                d->shadow_rows++;
            }++*written;
        }
        if(flash){
            if(*written>=cap||ix>=9||x->flash_palette<0)return fail(d);
            const AnimSet*flash_set=&e->asset->base;
            /* Source Animator2dData.LoadTextures creates _indexedShaderData
             * ONLY if actual ShaderPaletteFile nonempty and texture not
             * yet loaded. Actual source empty path therefore makes
             * StartShaderEffect return without indexed shader; the
             * explicit source FlashPalette is ignored, white texture
             * draw still occurs. Native baked per-sheet palette groups
             * are a physical format, not source row palette override. */
            if(d->flash_shader_disabled[ix]){
                if(e->asset->source_palette_rows||d->flash_views[ix].live)return fail(d);
            }else{
                if((size_t)x->flash_palette>=e->asset->source_palette_rows)return fail(d);
                MarvelRetainedAnimView*v=d->flash_views+ix;
                if(!v->live&&!marvel_retained_anim_create_view(d->animation->animations,e->asset,x->flash_palette,0,v))return fail(d);
                if(v->asset!=e->asset||v->requested_source_palette!=x->flash_palette||v->effective_source_palette!=x->flash_palette||
                   !marvel_retained_anim_owns_view(d->animation->animations,v))return fail(d);
                flash_set=&v->native_view;
            }
            if(!frame(flash_set,e->animator,0,&f))return fail(d);
            row(out+*written,e,flash_set,e->animator,f,0,layer,white,2,0,false);
            ++*written;++d->flash_rows;
        }
        ++d->pickup_rows;return true;
    }
    const MarvelStage01LiveSpawner*p=e->spawner;const MarvelStage01SpawnerEagerEntry*x=NULL;
    for(size_t i=0;i<d->spawners->count;i++)if(d->spawners->entries[i].spawner==p){if(x)return fail(d);x=d->spawners->entries+i;}
    if(!x||o!=&p->obj||o->kind!=OBJ_MARVEL_ENEMY_SPAWNER||!p->reset_done||p->failed||!x->allocation||x->member!=r->member_id||
       x->source!=e->source||!x->fsm_initialized||x->state_count!=4||p->state!=0||!x->overlay_initialized||x->primary!=e->asset||
       !marvel_stage01_noncharacter_owns_spawner(d->animation,p)||!marvel_stage01_live_spawner_matches(p,o))return fail(d);
    if(primary){row(out,e,&e->asset->base,e->animator,f,0,layer,e->base->current_rgba,1,0,false);++*written;}
    /* Actual original StateIdle resets overlay Animator then Stop hides;
     * current overlay.Visible false is expected. If source later reaches
     * visible overlay it needs actual source Animator RGBA/blink and
     * native virtual SetPosition/flip owner, never silently omit. */
    if(p->overlay_animator.visible)return fail(d);
    ++d->spawner_rows;return true;
}
bool marvel_level01_noncharacter_draw_retire(MarvelLevel01NonCharacterDraw*d,void*ctx,bool(*retired)(void*,const MarvelLevel01NonCharacterDraw*))
{
    if(!d||!d->prepared||!retired||!retired(ctx,d))return false;
    for(size_t i=0;i<9;i++)if(d->flash_views[i].live)marvel_retained_anim_release_view(d->flash_views+i);
    memset(d,0,sizeof *d);return true;
}
