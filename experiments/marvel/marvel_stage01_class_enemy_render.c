#include "marvel_stage01_class_enemy_render.h"
#include <math.h>
#include <limits.h>
#include <string.h>
static bool same3(Vec3 a,Vec3 b){return a.x==b.x&&a.y==b.y&&a.z==b.z;}
static bool valid_int(float x){return isfinite(x)&&(double)x>=INT_MIN&&(double)x<=INT_MAX;}
static bool render_state(void*u,const MarvelStage01EagerEnemyRuntime*enemy,const MarvelStage01BossEagerRuntime*boss,const MarvelStage01LiveCharacter*a,
    const MarvelStage01CommonRuntimeActor*e,const Stage*stage,MarvelLevel01ClassHeroRenderState*out)
{
    MarvelStage01ClassLocalScope*q=u;const MarvelStage01ClassAdmissionProof*p=q?q->proof:NULL;
    MarvelCommonContext cx;const MarvelStage01SourceRegistryRow*row=NULL;
    if(!q||!p||!out||!stage||stage!=p->stage||!a||!e||!a->admitted||!a->initialized||!a->reset_done||
       a->failed||a->pool_allocated||a->room!=&p->room||a->scene!=p->room.scene||
       !a->source||a->source->type!=(boss?MARVEL_COOKED_STAGE_BEETLE:MARVEL_COOKED_STAGE_ENEMY)||!a->join||
       a->join->source_ordinal>=p->plan.catalog->object_count||
       a->source!=p->plan.catalog->objects+a->join->source_ordinal||
       !q->reset_active||!marvel_stage01_product_common_class_scene_live(q->common)||
       !marvel_stage01_product_common_read_context(q->common,&cx)||cx.editor||cx.active_scene!=a->scene||
       cx.room_generation!=p->room.room_generation||!marvel_stage01_source_registry_class_ready(&q->registry))return false;
    const Character*c=&a->native.common;const SceneObject*o=&c->obj;
    const MarvelStage01NativeCommonActor*base=&a->base;
    const MarvelStage01NativeAnimatedBase*n=&base->animated;
    if(o->kind!=OBJ_ENEMY||!o->initialized||o->disposed||o->pooled||
       !marvel_stage01_source_registry_find_body(&q->registry,o,&row)||!row||row->source!=a->source||
       row->native_row!=a->native_row||row->external||row->pooled||!row->member_id||
       e!=marvel_stage01_common_runtime_actor(&q->common->common,c)||e->eager!=a||e->hero||
       e->common!=base||!base->initialized||!n->initialized||n->object!=o||n->animator!=&c->anim)return false;
    if(boss){
        /* Actual source Boss/Beetle class inventory: no Render or
         * RenderCustomOverlay override. The initialized separate Beam
         * Animator is not an extra draw pass of Character.Render. */
        if(!boss->session||&boss->session->enemies!=enemy||boss->session->common!=q->common||
           boss->failed||!boss->beam_init||!boss->reset||!boss->source||boss->source->actor!=a||
           boss->member!=row->member_id||a->join->source_ordinal!=28||!marvel_cooked_string_equals(a->source->common.name,"Beetle")||
           boss->beam_asset!=e->primary||boss->beam_view.asset!=e->primary||boss->beam.set!=&boss->beam_view.native_view||
           !marvel_retained_anim_owns_view(q->common->common.animations,&boss->beam_view))return false;
    }
    /* Exact actual source GameObjectLayer.get_SubLayers MoveNext:
     * Active && Initialized && ShouldRenderGameObject. In noneditor
     * source scope no editor filters; source Scene2d.ShouldProcessGameObject
     * base returns true and actual Enemy inherits original Render.
     * Source inactive objects have no reached secondary render passes. */
    bool layer=o->active&&!n->source_editor_hidden;
    bool empty=!base->trail_present&&!base->equip_present&&!c->hasEquip&&
        !c->overlay.visible&&!c->flash.active&&(boss||base->reinforced_max_hp<=0);
    /* Boss.get_ShouldRenderArmoredHP exact original ldc.i4.0/ret,
     * despite actual authored active reinforced HP 200. Do not apply
     * this source class override to ordinary Enemy. */
    const MarvelStage01NativeEnemyMovement*movement=NULL;
    if(enemy){
        if(!enemy->prepared||enemy->failed||enemy->common!=&q->common->common)return false;
        for(size_t i=0;i<enemy->capacity;++i){
            const MarvelStage01EagerEnemyEntry*v=enemy->entries+i;
            if(v->actor!=a)continue;
            if(movement||v->allocation_generation!=e->allocation_generation||
               v->movement.actor!=a||v->movement.owner!=&a->native.enemy||
               !v->movement.constructed||!v->movement.initialized||!v->movement.reset)return false;
            movement=&v->movement;
        }
        if(!movement)return false;
    }
    /* Source EnemyMovementComponent derives CharacterComponent without
     * Render override. Base CharacterComponent.Render is exact ret.
     * Only permit the actual retained source movement component from
     * the same owner/actor/allocation, never a guessed pointer or kind. */
    for(size_t i=0;i<e->component_count;++i)
        if(e->components[i]!=&c->overlay&&e->components[i]!=movement)empty=false;
    /* Actual Character source position setter wrote ShadowRenderer
     * ObjectPosition/FloorHeight (separate from its _shadowPosition).
     * ShadowRenderer.Reset does not update _shadowPosition: only actual
     * original PostTick does. No synthesized source shadow pose. */
    if(!valid_int(base->shadow_position.z)||!valid_int(base->shadow_floor)||c->col.insidePit)return false;
    bool shadow=n->master_visibility&&!n->invisible_from_blinking&&e->shadow.initialized&&e->shadow.visible&&
        e->shadow.type!=3&&(e->shadow.force_from_pit||(int)base->shadow_position.z>=0)&&(int)base->shadow_floor>=0;
    bool override=false;MarvelCookedBytes priority;
    if(!marvel_stage01_common_runtime_read_render_priority(&q->common->common,c,&priority,&override))return false;
    if(!priority.size){
        const char*actual=NULL;
        for(size_t i=0;i<stage->hdr->priorityCount;++i){
            const char*k=marvel_draw_native_string(stage,stage->priorities[i].name);
            if(!k)return false;
            if(!strcmp(k,"Default")){if(actual)return false;actual=k;}
        }
        if(!actual)return false;
        priority=(MarvelCookedBytes){(const uint8_t*)actual,strlen(actual)};
    }
    *out=(MarvelLevel01ClassHeroRenderState){
      .layer_eligible=layer,.cheat8_value=0, /* Enemy has no Player.Render cheat branch */
      .animator_visible_rendered=c->anim.visible&&(n->source_blink_type!=3||n->source_is_blinking),
      .other_passes_empty=empty,.shadow_draw=shadow,
      .shadow_posttick=e->source_shadow_posttick_visits&&same3(e->shadow.object_position,o->pos),
      .shadow_ctor_pose=!a->post_reset_done&&!e->source_shadow_total_posttick_visits&&!e->source_shadow_posttick_visits&&
          e->shadow.x==0.f&&e->shadow.y==0.f&&!e->shadow.force_from_pit&&same3(base->shadow_position,o->pos),
      .effective_priority=priority};
    return true;
}


bool marvel_stage01_class_enemy_render_state_owned(void*u,const MarvelStage01EagerEnemyRuntime*enemy,const MarvelStage01LiveCharacter*a,
    const MarvelStage01CommonRuntimeActor*e,const Stage*s,MarvelLevel01ClassHeroRenderState*out)
{return render_state(u,enemy,NULL,a,e,s,out);}
bool marvel_stage01_class_boss_render_state_owned(void*u,const MarvelStage01BossEagerRuntime*boss,const MarvelStage01LiveCharacter*a,
    const MarvelStage01CommonRuntimeActor*e,const Stage*s,MarvelLevel01ClassHeroRenderState*out)
{return boss&&boss->session&&render_state(u,&boss->session->enemies,boss,a,e,s,out);}


bool marvel_stage01_class_enemy_render_state(void*u,const MarvelStage01LiveCharacter*a,
    const MarvelStage01CommonRuntimeActor*e,const Stage*s,MarvelLevel01ClassHeroRenderState*out)
{return marvel_stage01_class_enemy_render_state_owned(u,NULL,a,e,s,out);}
