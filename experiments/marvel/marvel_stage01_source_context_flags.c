#include "marvel_stage01_source_context_flags.h"
#include <string.h>
typedef struct SourceFlagSetting {int32_t hp;bool found;} SourceFlagSetting;
static bool field(void*u,const MarvelCookedGlobalField*f)
{
    SourceFlagSetting*s=u;
    if(f->list||strcmp(f->owner,"GameSettings")||strcmp(f->name,"DoubleHPMultiplier"))return true;
    if(s->found||f->kind!=MARVEL_GLOBAL_I32||f->width!=1||f->u.ints[0]<=0)return false;
    s->hp=f->u.ints[0];s->found=true;return true;
}
static bool live(MarvelSourceClassContext*c,MarvelCommonContext*out)
{
    MarvelStage01ProductCommonOwner*p=c?c->product:NULL;
    return c&&c->prepared&&p&&c->source_generation==p->source_generation&&
        marvel_stage01_product_common_owns_globals(p,p->common.settings.engine,p->common.settings.game,c->source_generation)&&
        marvel_stage01_product_common_read_context(p,out);
}
bool marvel_source_class_context_prepare(MarvelSourceClassContext*c,MarvelStage01ProductCommonOwner*p,const MarvelSourceClassContextOps*ops)
{
    if(!c||c->prepared||!p||!p->prepared||(!p->class_only&&(!ops||!ops->read_game_mode||!ops->read_active_custom_profile)))return false;
    MarvelCommonContext current;
    if(!marvel_stage01_product_common_read_context(p,&current))return false;
    SourceFlagSetting s={0};MarvelCookedGameSettingsOps decoder={.ctx=&s,.field=field};
    if(marvel_cooked_game_settings_read(p->common.settings.game,&decoder,NULL,NULL)!=MARVEL_GAME_SETTINGS_OK||!s.found)return false;
    *c=(MarvelSourceClassContext){.product=p,.ops=ops,.source_generation=p->source_generation,.double_hp_multiplier=s.hp,.prepared=true};
    return true;
}
bool marvel_source_class_context_custom_active(MarvelSourceClassContext*c,int32_t flag,bool*out)
{
    MarvelCommonContext cx;int32_t mode;
    if(!out||flag<0||!live(c,&cx))return false;
    /* Source GameInfoBase ctor sets Difficulty=1 only, concrete GameInfo
     * ctor sets MainMenuSaveState255 and ArcadeContinuesLeft1; GameMode
     * backing field stays CLR zero. Explicit class diagnostic never
     * enters any user Story/Arcade/custom selection. */
    if(c->product->class_only)mode=0;
    else if(!c->ops||!c->ops->read_game_mode||!c->ops->read_game_mode(c->ops->ctx,c->source_generation,&mode))return false;
    if(mode!=1){*out=false;return true;}
    return c->ops&&c->ops->read_active_custom_profile&&
        c->ops->read_active_custom_profile(c->ops->ctx,c->source_generation,flag,out);
}
static bool actual(MarvelSourceClassContext*c,const MarvelStage01SubtypeActor*s,MarvelCommonContext*out)
{
    if(!live(c,out)||!s||s->failed||!s->class_prepared||!s->runtime||s->runtime->common!=&c->product->common||
       !s->actor||s->actor->room!=c->product->room||!s->actor->source||s->type!=s->actor->source->type)return false;
    MarvelStage01CommonRuntimeActor*a=marvel_stage01_common_runtime_actor(&c->product->common,&s->actor->native.common);
    return a&&a->eager==s->actor&&a->common==&s->actor->base&&a->common_ops.owns_actual_actor&&
        a->common_ops.owns_actual_actor(a->common_ops.ctx,a->common);
}
static bool enemy_type(MarvelCookedStageType type)
{return type==MARVEL_COOKED_STAGE_ENEMY||type==MARVEL_COOKED_STAGE_ENEMY_RUSHER||
    type==MARVEL_COOKED_STAGE_TROOPER_SHIELD||type==MARVEL_COOKED_STAGE_BEETLE;}
bool marvel_source_class_read_tougher_enemies(void*u,const MarvelStage01SubtypeActor*s,bool*out,int*multiplier)
{
    MarvelSourceClassContext*c=u;MarvelCommonContext cx;bool active;
    if(!out||!multiplier||!actual(c,s,&cx)||!enemy_type(s->type)||
       !marvel_source_class_context_custom_active(c,7,&active))return false;
    /* Original Enemy.ComputeMaxHP calls virtual CanApplyTougherEnemies...
     * Enemy=true, Boss=false (Beetle derives Boss, no override). */
    *out=active&&s->type!=MARVEL_COOKED_STAGE_BEETLE;
    *multiplier=c->double_hp_multiplier;return true;
}
bool marvel_source_class_read_enemy_passive_speed(void*u,const MarvelStage01SubtypeActor*s,bool*out)
{
    MarvelCommonContext cx;
    if(!out||!actual(u,s,&cx)||!enemy_type(s->type))return false;
    /* Enemy base virtual returns true; EnemyRusher override false.
     * Actual supported TrooperShield/Beetle source classes do not override. */
    *out=s->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER;return true;
}
bool marvel_source_class_read_autoscroll_level(void*u,const MarvelStage01SubtypeActor*s,bool*out)
{
    MarvelSourceClassContext*c=u;MarvelCommonContext cx;
    if(!out||!actual(c,s,&cx)||!cx.active_scene||cx.editor||
       (s->type!=MARVEL_COOKED_STAGE_BREAKABLE&&s->type!=MARVEL_COOKED_STAGE_CUBE_BREAKABLE))return false;
    Scene*scene=cx.active_scene;
    if(scene->objectCount<0||scene->objectCount>SCENE_MAX_OBJECTS||
       !scene->nativeMembership||scene->nativeMembership!=&c->product->room->membership)return false;
    /* Breakable.Reset source MethodSpec #30 GetGameObjectsOfType<
     * AutoScrollController> then FirstOrDefault. Enumerate actual current
     * physical original Scene (not authored catalog or stock room type). */
    *out=false;
    for(int i=0;i<scene->objectCount;i++){
        SceneObject*object=scene->objects[i];uint64_t life;
        if(!object||!sceneNativeMembershipRead(scene->nativeMembership,scene,object,&life)||!life)return false;
        if(object->kind==OBJ_AUTOSCROLL){
            if(!c->ops||!c->ops->owns_autoscroll||!c->ops->owns_autoscroll(c->ops->ctx,scene,object))return false;
            *out=true;return true;}
    }
    return true;
}
