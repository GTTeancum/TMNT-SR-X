#include "marvel_stage01_class_hero_render.h"
#include <string.h>
static bool same3(Vec3 a,Vec3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
bool marvel_stage01_class_hero_render_state(void*u,const MarvelStage01ClassHeroSpawn*x,
    const MarvelStage01CommonRuntimeActor*e,const Stage*stage,MarvelLevel01ClassHeroRenderState*out)
{
    MarvelStage01ClassHeroSession*s=u;MarvelCommonContext cx;
    if(!s||!s->passed||s->failed||x!=&s->spawn||!x->complete||x->failed||!x->body||!e||
       !s->scope||!s->scope->proof||s->scope->proof->stage!=stage||
       !marvel_stage01_product_common_class_scene_live(s->scope->common)||
       !marvel_stage01_product_common_read_context(s->scope->common,&cx)||cx.editor||
       cx.active_scene!=x->body->player.c.scene||cx.room_generation!=x->room_generation||
       e!=marvel_stage01_common_runtime_actor(&s->scope->common->common,&x->body->player.c)||
       e->hero!=x->body||e->common!=&x->body->common||e->hero->has_web||
       e->hero->player.c.state!=MARVEL_NATIVE_SOURCE_WAIT_PLAYER_INFO||e->hero->player_info)return false;
    MarvelStage01DetachedBody*b=x->body;const Character*c=&b->player.c;
    const MarvelStage01NativeAnimatedBase*a=&b->common.animated;
    const MarvelSourceHeroRuntimeEntry*entry=marvel_source_hero_runtime_entry(&s->runtime,b);
    const MarvelStage01SourceRegistryRow*row=NULL;
    if(!entry||!entry->registered||entry->member!=x->member||
       !marvel_stage01_source_registry_find_body(x->registry,&c->obj,&row)||!row||!row->external||
       row->external_owner!=&s->runtime||row->member_id!=x->member||
       !marvel_stage01_source_registry_class_ready(x->registry)||!a->initialized||
       !entry->trail.initialized||!b->hero_components||!b->hero_components->ring.initialized)return false;
    int32_t cheat;
    if(!s->hooks.cheat_value||!s->hooks.cheat_value(s->hooks.ctx,8,&cheat))return false;
    bool empty=true;
    for(size_t i=0;i<entry->trail.count;++i)if(entry->trail.items[i].visible)empty=false;
    empty=empty&&!e->common->trail_present&&!e->common->equip_present&&
        !c->overlay.visible&&!c->flash.active&&!b->swap_in.visible;
    for(size_t i=0;i<e->component_count;++i)if(e->components[i]!=&c->overlay)empty=false;
    bool overridden;MarvelCookedBytes priority;
    if(!marvel_stage01_common_runtime_read_render_priority(&s->scope->common->common,c,&priority,&overridden))return false;
    if(!priority.size){
        const char*actual=NULL;
        for(size_t i=0;i<stage->hdr->priorityCount;++i){
            const char*n=marvel_draw_native_string(stage,stage->priorities[i].name);
            if(!n)return false;
            if(!strcmp(n,"Default")){if(actual)return false;actual=n;}
        }
        if(!actual)return false;
        priority=(MarvelCookedBytes){(const uint8_t*)actual,strlen(actual)};
    }
    /* Original Character.RenderShadow reads actual IsVisibleOnScreen.
     * Full same-camera/CP scope uses that source state. The older
     * independent authored-route visual diagnostic is explicitly
     * separate. The primary Animator Render itself has no such
     * explicit visibility property gate; actual renderer culls it. */
    const bool source_current_camera=s->peer_guids!=NULL;
    bool shadow=(!source_current_camera||c->obj.visibleOnScreen)&&
        a->master_visibility&&!a->invisible_from_blinking&&e->shadow.initialized&&e->shadow.visible;
    /* Original noneditor scope, exact base Scene2d.ShouldProcessGameObject returns true.
     * Primary Render has no PlayerInfo or RigidBody.Enabled check. */
    *out=(MarvelLevel01ClassHeroRenderState){.layer_eligible=!a->source_editor_hidden,.cheat8_value=cheat,
        .animator_visible_rendered=c->anim.visible&&(a->source_blink_type!=3||a->source_is_blinking),
        .other_passes_empty=empty,.shadow_draw=shadow,
        .shadow_posttick=e->source_shadow_posttick_visits&&same3(e->shadow.object_position,c->obj.pos),
        .effective_priority=priority};
    return true;
}
