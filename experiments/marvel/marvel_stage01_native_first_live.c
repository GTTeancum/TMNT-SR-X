#include "marvel_stage01_native_body_materializer.h"
#include <math.h>
#include <string.h>
static const MarvelSourceDirection zero={0,0};
static const MarvelStage01NativeFirstLiveOps *ops(const MarvelStage01DetachedBody *b)
{
    return b && b->plan && b->plan->first_live ? b->plan->first_live:NULL;
}
static bool usable(const MarvelStage01DetachedBody *b)
{
    MarvelStage01DetachedBody *actual=NULL;
    return b && b->owner && !b->owner->failed && b->phase!=MARVEL_NATIVE_BODY_FAULT &&
        b->phase!=MARVEL_NATIVE_BODY_RETIRING &&
        marvel_stage01_native_materialized_body(b->owner,&b->player,&actual) && actual==b;
}
static bool source_actor_live(const MarvelStage01DetachedBody *b,const Scene *scene)
{
    uint64_t life;
    return usable(b) && scene && b->player.c.scene==scene && !b->player.c.obj.disposed &&
        scene->nativeMembership && sceneNativeMembershipRead(scene->nativeMembership,scene,&b->player.c.obj,&life);
}
bool marvel_stage01_first_live_dispatch_ready(const MarvelStage01NativeFirstLiveOps *o)
{
    return o && (o->character_owner||(o->owns_detached_catalog&&o->owns_detached_catalog(o->ctx))) && o->read_character_info && o->read_attack_owner &&
        o->read_fixed_hero && o->read_hero_hp && o->read_hero_max_hp &&
        o->write_hero_hp && o->write_hero_max_hp && o->read_stage_present && o->read_stage_prologue &&
        o->install_damage_taker_health && o->owns_damage_taker_health &&
        o->read_camera_horizontal_direction && o->settings && o->owns_original_settings && o->set_flipped &&
        o->read_status_slow && o->show_slow_effect && o->stop_hero_swap_trail &&
        o->read_current_hero_index && o->predicate && o->visit && o->read_direction &&
        o->read_sprint_direction && o->read_movement_factor;
}
static bool current_character(MarvelStage01DetachedBody *b,const MarvelStage01CharacterInfo **out)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    const MarvelStage01CharacterInfo *c;
    if (!usable(b) || !o || !o->character_owner || !o->read_character_info(o->ctx,b,&c) || !c ||
        c->character_info!=b->character_info ||
        !marvel_stage01_character_info_matches_body(c,o->character_owner,b->player_info,b->fixed_hero,
            b->plan->lease)) return false;
    *out=c; return true;
}
static bool guid_empty(const MarvelCookedRoleField *f)
{
    static const MarvelCookedGuid empty={0};
    return f && f->kind==MARVEL_ROLE_GUID && f->width>=2 && f->width<=3 &&
        !memcmp(&f->value.guid[f->width-1],&empty,sizeof empty);
}
static bool attack_lookup(MarvelStage01DetachedBody *b,const MarvelCookedRoleField *field,
    MarvelStage01GlobalAttackCast cast,const AttackStats **out)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    const MarvelNativeAttackOwner *actual=NULL;
    if (!usable(b) || !o || !field || !o->read_attack_owner(o->ctx,b,&actual) ||
        !actual || !marvel_native_attack_owner_still_live(actual)) return false;
    const MarvelCookedAttackCatalog *catalog=&actual->catalog;
    const MarvelAttackLineageMount *mount=&actual->lineage;
    MarvelStage01GuidAttackSource authored;
    const MarvelStage01GuidAttackResult result=marvel_stage01_guid_attack_source(catalog,field,cast,&authored);
    if (result==MARVEL_GUID_ATTACK_INVALID) return false;
    size_t ordinal=SIZE_MAX; const AttackStats *native=NULL;
    /* Real GetAttack, including GetAttackFromIndex Init before generic cast. */
    if (!marvel_native_attack_owner_read(actual,field,cast,&ordinal,&native) || !usable(b)) return false;
    if (result==MARVEL_GUID_ATTACK_WRONG_CLASS) return false;
    if (result==MARVEL_GUID_ATTACK_EMPTY || result==MARVEL_GUID_ATTACK_MISSING) {
        if (native) return false;
    } else if (!native || !marvel_stage01_guid_attack_verify(catalog,field,cast,mount,ordinal,native,&authored)) return false;
    *out=native; return true;
}
bool marvel_stage01_first_live_named_attack(MarvelStage01DetachedBody *b,MarvelCookedBytes name,const AttackStats **out)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    const MarvelNativeAttackOwner *actual=NULL;
    size_t ordinal=SIZE_MAX;
    if(!usable(b)||!o||!out)return false;
    /* Normal source initial detached worker explicitly visits the
     * published singleton. Don't poll mutable Load.Init completion while
     * that original pass may be executing on the other source thread. */
    if(b->phase==MARVEL_NATIVE_BODY_INITIALIZING&&o->read_reached_init_named_attack)
        return o->read_reached_init_named_attack(o->ctx,b,name,out)&&usable(b);
    return o->read_attack_owner(o->ctx,b,&actual)&&actual&&marvel_native_attack_owner_still_live(actual)&&
        marvel_native_attack_owner_read_named(actual,name,&ordinal,out)&&usable(b);
}
static bool char_attack(MarvelStage01DetachedBody *b,const MarvelStage01CharacterInfo *c,
    const char *name,const AttackStats **out)
{
    return attack_lookup(b,marvel_stage01_character_info_field(c,name),MARVEL_ATTACK_CAST_PLAYER,out);
}
static const MarvelCookedRoleField *body_field(const MarvelStage01DetachedBody *b,
    const char *owner,const char *name,const char *list,size_t ordinal)
{
    const MarvelStage01BodyInput *input=b->plan->lease->input;
    const MarvelCookedRoleField *found=NULL;
    for (size_t i=0;i<input->field_count;++i) {
        const MarvelCookedRoleField *f=&input->fields[i];
        if (strcmp(f->owner,owner) || strcmp(f->name,name) ||
            (list?(f->depth!=1 || strcmp(f->list[0],list) || f->index[0]!=ordinal):f->depth!=0)) continue;
        if (found) return NULL;
        found=f;
    }
    return found;
}
static bool char_list(MarvelStage01DetachedBody *b,const MarvelStage01CharacterInfo *c,
    const char *key,const AttackStats **slots,size_t *count)
{
    const MarvelCookedRoleField *size=marvel_stage01_character_info_field(c,key);
    if (!size || size->kind!=MARVEL_ROLE_LIST_COUNT ||
        size->value.count>MARVEL_STAGE01_NATIVE_ATTACK_LIST_CAPACITY) return false;
    *count=0; /* actual Clear */
    for (size_t i=0;i<size->value.count;++i) {
        const MarvelCookedRoleField *item=marvel_stage01_character_info_attack_item(c,key,i);
        const AttackStats *native;
        if (!attack_lookup(b,item,MARVEL_ATTACK_CAST_PLAYER,&native)) return false;
        slots[(*count)++]=native; /* original List.Add accepts null */
    }
    return true;
}
static bool text_copy(const MarvelCookedRoleField *f,char *out,size_t cap)
{
    if (!f || f->kind!=MARVEL_ROLE_STRING || f->width!=1 ||
        f->value.text[0].size>=cap || (f->value.text[0].size &&
        (!f->value.text[0].data || memchr(f->value.text[0].data,0,f->value.text[0].size)))) return false;
    if (f->value.text[0].size) memcpy(out,f->value.text[0].data,f->value.text[0].size);
    out[f->value.text[0].size]=0; return true;
}
bool marvel_stage01_first_live_setup_attacks(MarvelStage01DetachedBody *b)
{
    const MarvelStage01CharacterInfo *c;
    if (!current_character(b,&c)) return false;
    b->source_character_info=c;
    if (!text_copy(marvel_stage01_character_info_field(c,"IdleAnimation"),b->effective_idle,
        sizeof b->effective_idle)) return false;
    MarvelStage01PlayerAttackBank *a=&b->source_attacks;
    a->complete=false; a->character=c;
    /* Source Player.SetupAttacks # original game ordered list and field calls. */
    if (!char_list(b,c,"Attack",a->standard,&a->standard_count) ||
        !char_attack(b,c,"AttackFinisher",&a->slot[MARVEL_SOURCE_FINISHER]) ||
        !char_attack(b,c,"HeavySwingAttack",&a->slot[MARVEL_SOURCE_SWING]) ||
        !char_attack(b,c,"HeavySwingAttackFullyCharged",&a->slot[MARVEL_SOURCE_SWING_CHARGED]) ||
        !char_attack(b,c,"AirAttack",&a->slot[MARVEL_SOURCE_AIR]) ||
        !char_attack(b,c,"TackleAttack",&a->slot[MARVEL_SOURCE_TACKLE])) return false;
    const MarvelCookedRoleField *dodge=marvel_stage01_character_info_field(c,"DodgeTackleAttack");
    if (!dodge) return false;
    if (guid_empty(dodge)) a->slot[MARVEL_SOURCE_DODGE_TACKLE]=a->slot[MARVEL_SOURCE_TACKLE];
    else if (!attack_lookup(b,dodge,MARVEL_ATTACK_CAST_PLAYER,&a->slot[MARVEL_SOURCE_DODGE_TACKLE])) return false;
    if (!char_list(b,c,"PowerAttack",a->power,&a->power_count) ||
        !char_attack(b,c,"SpecialAttack",&a->slot[MARVEL_SOURCE_SPECIAL]) ||
        !char_attack(b,c,"SprintPassiveAttack",&a->slot[MARVEL_SOURCE_SPRINT_PASSIVE]) ||
        !char_list(b,c,"ParryAttack",a->parry,&a->parry_count)) return false;
    if (b->plan->lease->input->type==MARVEL_BODY_TEMPLATE_NOVA) {
        const MarvelCookedRoleField *n=body_field(b,"Nova","NovaForceAttacks",NULL,0);
        if (!n || n->kind!=MARVEL_ROLE_LIST_COUNT ||
            n->value.count>MARVEL_STAGE01_NATIVE_ATTACK_LIST_CAPACITY) return false;
        a->nova_force_count=0;
        for (size_t i=0;i<n->value.count;++i) {
            const MarvelCookedRoleField *f=body_field(b,"CharacterAttackInfo","AttackID","NovaForceAttacks",i);
            const AttackStats *native;
            if (!attack_lookup(b,f,MARVEL_ATTACK_CAST_PLAYER,&native)) return false;
            a->nova_force[a->nova_force_count++]=native;
        }
    } else if (b->plan->lease->input->type==MARVEL_BODY_TEMPLATE_SPIDERMAN) {
        if (!attack_lookup(b,body_field(b,"WebUsingPlayer","WebPullCapturedAttack",NULL,0),
                MARVEL_ATTACK_CAST_MELEE,&a->slot[MARVEL_SOURCE_WEB_CAPTURED]) ||
            !attack_lookup(b,body_field(b,"WebUsingPlayer","WebPullGrazedAttack",NULL,0),
                MARVEL_ATTACK_CAST_MELEE,&a->slot[MARVEL_SOURCE_WEB_GRAZED]) ||
            !char_attack(b,c,"SwingingKickAttack",&a->slot[MARVEL_SOURCE_SWINGING_KICK]) ||
            !a->slot[MARVEL_SOURCE_SWINGING_KICK]) return false; /* original assert */
        if (b->plan->lease->input->web_pull_can_activate &&
            (!a->slot[MARVEL_SOURCE_WEB_CAPTURED] || !a->slot[MARVEL_SOURCE_WEB_GRAZED])) return false;
        if (!attack_lookup(b,body_field(b,"Spiderman","WebPullDeliveredAttack",NULL,0),
                MARVEL_ATTACK_CAST_PLAYER,&a->slot[MARVEL_SOURCE_WEB_DELIVERED])) return false;
        if (b->plan->lease->input->web_pull_can_activate && !a->slot[MARVEL_SOURCE_WEB_DELIVERED]) return false;
    } else return false;
    a->complete=true; return true;
}
static bool fixed_hero(MarvelStage01DetachedBody *b,uint64_t *out)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    const MarvelStage01FixedHealth *h=&b->fixed_health;
    uint64_t hero;
    if (!usable(b) || !o || !h->participant ||
        (b->player_info && (h->participant!=b->player_info ||
            h->fixed_index!=b->player.marvelPlayerIndex || h->hero_info!=b->fixed_hero)) ||
        !o->read_fixed_hero(o->ctx,h->participant,h->fixed_index,&hero) ||
        hero!=h->hero_info) return false;
    *out=hero; return hero!=0;
}
static bool health_get(MarvelStage01DetachedBody *b,int32_t *hp,int32_t *max)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);uint64_t hero;
    return fixed_hero(b,&hero) && o->read_hero_hp(o->ctx,hero,hp) &&
        fixed_hero(b,&hero) && o->read_hero_max_hp(o->ctx,hero,max);
}
static bool set_hp(MarvelStage01DetachedBody *b,int32_t hp)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);uint64_t hero;
    bool stage=false,prologue=false;int32_t max;
    if (!fixed_hero(b,&hero) || !o->read_stage_present(o->ctx,&stage) ||
        (stage&&!o->read_stage_prologue(o->ctx,&prologue)) ||
        !o->read_hero_max_hp(o->ctx,hero,&max)) return false;
    int32_t min=prologue?1:b->fixed_health.min_hp;
    if (max<min) return false;
    if (hp<min) hp=min;
    if (hp>max) hp=max;
    return o->write_hero_hp(o->ctx,hero,hp);
}
bool marvel_stage01_first_live_install_health(MarvelStage01DetachedBody *b,uint64_t participant,unsigned index)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    int32_t hp,max;uint64_t hero;
    if (!usable(b) || !o || participant!=b->player_info || index!=b->player.marvelPlayerIndex) return false;
    b->fixed_health=(MarvelStage01FixedHealth){participant,b->fixed_hero,index,0,false};
    if (!fixed_hero(b,&hero) || !o->read_hero_hp(o->ctx,hero,&hp) ||
        !set_hp(b,hp) || !o->install_damage_taker_health(o->ctx,b,&b->fixed_health) ||
        !o->owns_damage_taker_health(o->ctx,b,&b->fixed_health) || !health_get(b,&hp,&max)) return false;
    b->fixed_health.installed=true;
    b->player.c.hp=hp;b->player.c.maxHP=max;b->player.c.minHP=0;
    return true;
}
bool marvel_stage01_first_live_health_read(MarvelStage01DetachedBody *b,int32_t *hp,int32_t *max)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    if (!o || !hp || !max || !b->fixed_health.installed ||
        !o->owns_damage_taker_health(o->ctx,b,&b->fixed_health)) return false;
    return health_get(b,hp,max);
}
static bool refresh_health(MarvelStage01DetachedBody *b)
{
    int32_t hp,max;
    if (!marvel_stage01_first_live_health_read(b,&hp,&max)) return false;
    b->player.c.hp=hp;b->player.c.maxHP=max;return true;
}
bool marvel_stage01_first_live_health_set_hp(MarvelStage01DetachedBody *b,int32_t hp)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    return o && b->fixed_health.installed && o->owns_damage_taker_health(o->ctx,b,&b->fixed_health) &&
        set_hp(b,hp) && refresh_health(b);
}
bool marvel_stage01_first_live_health_set_max_hp(MarvelStage01DetachedBody *b,int32_t max)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);uint64_t hero;int32_t hp;
    return o && b->fixed_health.installed && o->owns_damage_taker_health(o->ctx,b,&b->fixed_health) &&
        fixed_hero(b,&hero) && o->write_hero_max_hp(o->ctx,hero,max) &&
        fixed_hero(b,&hero) && o->read_hero_hp(o->ctx,hero,&hp) && set_hp(b,hp) && refresh_health(b);
}

bool marvel_stage01_first_live_health_reset_stat(MarvelStage01DetachedBody *b,bool reset_hp)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);int32_t hp,max;uint64_t hero;
    if(!o||!b->fixed_health.installed||!o->owns_damage_taker_health(o->ctx,b,&b->fixed_health)||
        !fixed_hero(b,&hero)||!o->read_hero_hp(o->ctx,hero,&hp))return false;
    b->fixed_health.min_hp=0;
    if(!set_hp(b,hp))return false;
    if(reset_hp) {
        if(!fixed_hero(b,&hero)||!o->read_hero_max_hp(o->ctx,hero,&max)||!set_hp(b,max))return false;
    }
    return refresh_health(b);
}
static bool setting(MarvelStage01DetachedBody *b,const char *name,float *v)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    return usable(b) && o->settings && b->plan->class_inputs &&
        o->settings->owner==b->plan->class_inputs->game_settings_owner &&
        o->owns_original_settings(o->ctx,b,o->settings) &&
        marvel_stage01_first_live_settings_read(o->settings,name,v);
}
static bool flip(MarvelStage01DetachedBody *b,bool f)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    return o->set_flipped(o->ctx,b,f) && usable(b) && b->player.c.obj.flipped==f;
}
static bool next(MarvelStage01DetachedBody *b,unsigned state)
{ return state<256 && marvel_stage01_native_body_change_state(b,(uint8_t)state); }
static bool active(MarvelStage01DetachedBody *b,bool value)
{ return marvel_stage01_native_body_active(b->owner,&b->player,value); }
bool marvel_stage01_first_live_activate(MarvelStage01DetachedBody *b)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    if (!usable(b) || !o || !source_actor_live(b,b->player.c.scene) || !b->source_attacks.complete || !b->fixed_health.installed) return false;
    const MarvelStage01NativeBodySourceOps *s=b->plan->source;
    Character *c=&b->player.c;
    if (!s->invalidate_original_game_object(s->ctx,b)) return false;
    /* Original indexed shader getter is true for source selected Nova/Spider
     * when actual alive primary uses retained native indexed art. */
    if (c->anim.set && c->anim.set->hdr && c->anim.set->hdr->paletteGroups) {
        MarvelStage01BodySelectedView draw;
        MarvelStage01BodySelectedRequest r=b->selected_draw.selected;
        if (!s->read_actual_hero_palette(s->ctx,b->fixed_hero,&r.original_palette_index) ||
            !marvel_stage01_body_native_selected_view(b->plan->assets,b->plan->lease,&r,&draw) ||
            !draw.native_view || draw.native_view->anims!=c->anim.set->anims ||
            draw.native_view->frames!=c->anim.set->frames) return false;
        b->selected_draw=draw;c->anim.set=draw.native_view;
    }
    b->old_energy=-1;
    b->source_state_before_deactivated=255;b->source_hero_swap_attacked=false;
    if (!setting(b,"HeroSwapAttackLinkTimeWindow",&b->source_time_since_attack) ||
        !setting(b,"HeroSwapCancelIntoPowerAttackTimeWindow",&b->source_hero_swap_cancel_window)) return false;
    b->source_current_attack_step=0;
    int32_t horizontal;
    if (!o->read_camera_horizontal_direction(o->ctx,b,&horizontal) ||
        !flip(b,horizontal<0) || !active(b,true) ||
        !marvel_stage01_native_body_clear_action_buffers(b)) return false;
    /* Source SelectActivatedState(null,null,0). Clear actual team-swap field
     * before authority branch; exact physical position vs actual floor. */
    b->source_team_swap_active=false;
    bool authority=false;
    if (!s->read_original_authority(s->ctx,b,&authority)) return false;
    if (authority && (!isfinite(c->obj.pos.z) || !isfinite(c->floorHeight) ||
        !next(b,c->obj.pos.z>c->floorHeight?9:5))) return false;
    /* In first activation local swap FX flag false. No synthetic swap
     * animation or source trail. Source Stop then Visible=false then Trail.Stop. */
    animatorStop(&b->swap_in);
    b->swap_in.visible=false;
    if (!o->stop_hero_swap_trail(o->ctx,b)) return false;
    bool slow=false;
    return o->read_status_slow(o->ctx,b,&slow) && (!slow || o->show_slow_effect(o->ctx,b)) && usable(b);
}
const char *marvel_stage01_first_live_idle_anim(const Character *c)
{
    const MarvelStage01DetachedBody *b=(const MarvelStage01DetachedBody *)c;
    if (!c || !c->cls) return NULL;
    /* Player.get_IdleAnimName calls Character base when CharacterInfo null. */
    return b->source_character_info ? b->effective_idle : c->cls->idleAnim;
}
bool marvel_stage01_first_live_is_ko(const Character *c)
{ return c && c->state==38; }
bool marvel_stage01_first_live_is_knockdown(const Character *c)
{ return c && c->state==30; }
bool marvel_stage01_first_live_is_hurt(const Character *c)
{ return c && c->state==28; }
static bool predicate(MarvelStage01DetachedBody *b,MarvelStage01InputPredicate p,bool *v)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    if(!usable(b)||!v)return false;
    if(p==MARVEL_PLAYER_ON_GROUND)return marvel_stage01_common_actor_is_on_ground(&b->common,v);
    if(p==MARVEL_PLAYER_FROZEN){*v=b->player.c.freezeTimer>0.f;return true;}
    if(p==MARVEL_PLAYER_FLYING){*v=b->source_is_flying;return true;}
    if(p==MARVEL_PLAYER_KO) {
        int32_t hp=b->player.c.hp,max=b->player.c.maxHP;
        if(b->fixed_health.installed&&!marvel_stage01_first_live_health_read(b,&hp,&max))return false;
        *v=hp<=0;return true;
    }
    return o->predicate(o->ctx,b,p,v) && usable(b);
}
static bool visit(MarvelStage01DetachedBody *b,MarvelStage01LocomotionVisit v,
    float dt,bool arg,MarvelSourceDirection d,bool *out)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    bool unused;
    return usable(b) && o->visit(o->ctx,b,v,dt,arg,d,out?out:&unused) && usable(b);
}
static bool direction(MarvelStage01DetachedBody *b,MarvelSourceDirection *d)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    return usable(b) && o->read_direction(o->ctx,b,d) && isfinite(d->x) && isfinite(d->y);
}
static bool grounded_move(MarvelStage01DetachedBody *b,float dt,bool *moved);
bool marvel_stage01_first_live_play_animation(MarvelStage01DetachedBody *b,const char *name,bool keep,float speed)
{
    return usable(b)&&b->common.initialized&&
        marvel_stage01_common_actor_play(&b->common,name,keep,speed);
}
static bool anim_play(MarvelStage01DetachedBody *b,const char *key,bool keep)
{
    return marvel_stage01_first_live_play_animation(b,key,keep,1.0f);
}
static bool info_clip(MarvelStage01DetachedBody *b,const char *field,char *out,size_t size)
{
    const MarvelStage01CharacterInfo *c;
    return current_character(b,&c) && c==b->source_character_info &&
        text_copy(marvel_stage01_character_info_field(c,field),out,size);
}
static bool name_is(MarvelStage01DetachedBody *b,const char *key)
{
    const char *name=animatorName(&b->player.c.anim);
    return name && key && !strcmp(name,key); /* System.String.op_Equality, not animFind's fold */
}
static bool start_idle(MarvelStage01DetachedBody *b)
{
    const char *idle=marvel_stage01_first_live_idle_anim(&b->player.c);
    return idle && (name_is(b,idle) || anim_play(b,idle,false));
}
static bool update_idle(MarvelStage01DetachedBody *b)
{
    const char *idle=marvel_stage01_first_live_idle_anim(&b->player.c);
    return idle && (name_is(b,idle) || !b->player.c.anim.finished || anim_play(b,idle,false));
}
static bool start_motion_anim(MarvelStage01DetachedBody *b,bool sprint)
{
    char start[128],walk_start[128],loop[128];
    if (!info_clip(b,"WalkStartAnimation",walk_start,sizeof walk_start) ||
        !info_clip(b,sprint?"RunAnimation":"WalkAnimation",loop,sizeof loop)) return false;
    /* Source Player.StartRunning branches on WalkStartAnimation.IsEmpty,
     * then compares/publishes RunStartAnimation. Preserve this quirk. */
    if (!*walk_start) return anim_play(b,loop,false);
    if (!info_clip(b,sprint?"RunStartAnimation":"WalkStartAnimation",start,sizeof start)) return false;
    return name_is(b,loop) || name_is(b,start) || anim_play(b,start,false);
}
static bool update_motion_anim(MarvelStage01DetachedBody *b,bool sprint)
{
    char loop[128];
    return info_clip(b,sprint?"RunAnimation":"WalkAnimation",loop,sizeof loop) &&
        (!b->player.c.anim.finished || name_is(b,loop) || anim_play(b,loop,false));
}
static bool reverse(MarvelStage01DetachedBody *b)
{
    Character *c=&b->player.c;
    if (!isfinite(c->speed.x)||!isfinite(c->speed.y)||!isfinite(c->maxSpeed.x)||!isfinite(c->maxSpeed.y)) return false;
    float factor;
    /* source Math.Sign equality including zero; exclusive X/else Y branch. */
    int sx=(c->speed.x>0)-(c->speed.x<0),mx=(c->maxSpeed.x>0)-(c->maxSpeed.x<0);
    int sy=(c->speed.y>0)-(c->speed.y<0),my=(c->maxSpeed.y>0)-(c->maxSpeed.y<0);
    if (sx && sx!=mx) {
        if (!setting(b,"PlayerMoveSpeedFactorWhenReversing",&factor)) return false;
        c->speed.x*= -factor;
    } else if (sy && sy!=my) {
        if (!setting(b,"PlayerMoveSpeedFactorWhenReversing",&factor)) return false;
        c->speed.y*= -factor;
    }
    return true;
}
static bool active_player(MarvelStage01DetachedBody *b,bool *out)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    Character *c=&b->player.c;
    *out=false;
    if (!c->obj.active || c->state==0 || !b->player_info) return true;
    unsigned index;
    if (!o->read_current_hero_index(o->ctx,b,&index)) return false;
    if (index!=b->player.marvelPlayerIndex) return true;
    if (!refresh_health(b)) return false;
    *out=c->hp>0;return true;
}
static bool defense(MarvelStage01DetachedBody *b,MarvelSourceDirection d,bool direction_known)
{
    const MarvelStage01CharacterInfo *c;
    if (!current_character(b,&c)) return false;
    const MarvelCookedRoleField *f=marvel_stage01_character_info_field(c,"Defense");
    if (!f || f->kind!=MARVEL_ROLE_I32) return false;
    if (f->value.intv[0]) return next(b,35);
    if (!direction_known && !direction(b,&d)) return false;
    return visit(b,MARVEL_PLAYER_DODGE,0,false,d,NULL);
}
static bool try_standard(MarvelStage01DetachedBody *b)
{
    bool started;
    if (!visit(b,MARVEL_PLAYER_TRY_STANDARD_ATTACK,0,false,zero,&started)) return false;
    if (!started) return true;
    b->source_current_attack_step=0;
    return next(b,11);
}
static bool idle_input(MarvelStage01DetachedBody *b,float dt)
{
    bool yes,frozen,ground,moved;
    if (!predicate(b,MARVEL_PLAYER_SWAP,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_DODGE_BLOCK_PARRY,&yes)) return false;
    if (yes) return defense(b,zero,false);
    if (!predicate(b,MARVEL_PLAYER_RISE,&yes)) return false;
    if (yes) return next(b,13);
    if (!predicate(b,MARVEL_PLAYER_LAUNCH,&yes)) return false;
    if (yes) return next(b,14);
    if (!predicate(b,MARVEL_PLAYER_FROZEN,&frozen) ||
        (!frozen&&!predicate(b,MARVEL_PLAYER_ON_GROUND,&ground))) return false;
    if (!frozen&&!ground) return next(b,9);
    if (!predicate(b,MARVEL_PLAYER_JUMP,&yes)) return false;
    if (yes) return next(b,8);
    if (!predicate(b,MARVEL_PLAYER_ATTACK,&yes)) return false;
    if (yes) return try_standard(b);
    if (!predicate(b,MARVEL_PLAYER_POWER_ATTACK,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_SPECIAL_ATTACK,&yes)) return false;
    if (yes) return true;
    if (!visit(b,MARVEL_PLAYER_CHECK_HEAVY,dt,false,zero,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_HEAVY_ATTACK,&yes)) return false;
    if (yes && b->player.c.stateChanged) return true;
    /* Exact SelectMovementState(dt,false): actual HandleMovement then
     * source state6 if movement; no state5 fallback on neutral here. */
    if (!grounded_move(b,dt,&moved)) return false;
    return !moved || b->player.c.state==6 || next(b,6);
}
static bool idle_state(MarvelStage01DetachedBody *b,int phase,float dt)
{
    Character *c=&b->player.c;
    bool flight;
    if (phase==STEP_CONSTRUCTOR) {
        if (!reverse(b)) return false;
        char clip[128];
        if (c->previousState==7) {
            float decel;
            if (!setting(b,"SprintDeceleration",&decel)) return false;
            c->accel=(Vec3){decel,decel,c->cls->gravityAcceleration};
            if (!info_clip(b,"SprintStopAnimation",clip,sizeof clip) ||
                (*clip?!anim_play(b,clip,false):!start_idle(b))) return false;
        } else if (c->previousState==6 || c->previousState==35) {
            if (!info_clip(b,c->previousState==6?"WalkEndAnimation":"BlockEndAnim",clip,sizeof clip) ||
                (*clip?!anim_play(b,clip,false):!start_idle(b))) return false;
        } else {
            if (!predicate(b,MARVEL_PLAYER_FLYING,&flight)) return false;
            if (!flight) {
                c->speed=(Vec3){0,0,0};
                c->accel=(Vec3){0,0,c->cls->gravityAcceleration};
            }
            if (!start_idle(b)) return false;
        }
        if (!predicate(b,MARVEL_PLAYER_FLYING,&flight)) return false;
        c->maxSpeed=(Vec3){0,0,flight?c->maxSpeed.z:c->cls->gravityMaxSpeed};
        return true;
    }
    if (phase==STEP_TICK) {
        bool live;
        if (!update_idle(b) || !active_player(b,&live)) return false;
        if (!live && !next(b,40)) return false; /* source continues after change */
        if (c->anim.finished) {
            char clip[128];
            if (!info_clip(b,"SprintStopAnimation",clip,sizeof clip)) return false;
            if ((name_is(b,"Idlewait")||name_is(b,clip)) &&
                !anim_play(b,marvel_stage01_first_live_idle_anim(c),false)) return false;
        }
        if (!visit(b,MARVEL_PLAYER_SPRINT_UPDATE,dt,false,zero,NULL)) return false;
        bool ko;
        if (!predicate(b,MARVEL_PLAYER_KO,&ko)) return false;
        if (ko) return visit(b,MARVEL_PLAYER_KILL,0,false,zero,NULL);
        if (!active_player(b,&live)) return false;
        return !live || c->state==1 || idle_input(b,dt);
    }
    return phase==STEP_DESTRUCTOR || phase==STEP_POSTTICK; /* Character.EndIdle no effect */
}

static bool walk_state(MarvelStage01DetachedBody *b,int phase,float dt)
{
    Character *c=&b->player.c;
    bool flight,moved,yes;
    if (phase==STEP_CONSTRUCTOR) {
        if (!start_motion_anim(b,false)) return false;
        c->accel.z=c->cls->gravityAcceleration;
        if (!predicate(b,MARVEL_PLAYER_FLYING,&flight)) return false;
        if (!flight) c->maxSpeed.z=c->cls->gravityMaxSpeed;
        return reverse(b) && grounded_move(b,0,&moved) &&
            visit(b,MARVEL_PLAYER_SPRINT_START,0,false,zero,NULL);
    }
    if (phase==STEP_DESTRUCTOR) {
        if (c->turningAround && c->nextState!=5) {
            if (!flip(b,!c->obj.flipped)) return false;
            c->turningAround=false;
        }
        return true;
    }
    if (phase==STEP_POSTTICK) return true;
    if (phase!=STEP_TICK) return false;
    if (!update_motion_anim(b,false) || !grounded_move(b,dt,&moved) ||
        !visit(b,MARVEL_PLAYER_SPRINT_UPDATE,dt,moved,zero,NULL)) return false;
    MarvelSourceDirection d;
    char loop[128],start[128];
    if (!direction(b,&d)) return false;
    if (!c->turningAround) {
        if (!info_clip(b,"WalkAnimation",loop,sizeof loop) ||
            !info_clip(b,"WalkStartAnimation",start,sizeof start)) return false;
        if (!name_is(b,loop) && !name_is(b,start) && !anim_play(b,loop,true)) return false;
    }
    if (!predicate(b,MARVEL_PLAYER_KO,&yes)) return false;
    if (yes) return next(b,30);
    if (!predicate(b,MARVEL_PLAYER_SWAP,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_DODGE_BLOCK_PARRY,&yes)) return false;
    if (yes) return defense(b,d,true);
    if (!predicate(b,MARVEL_PLAYER_RISE,&yes)) return false;
    if (yes) return next(b,13);
    if (!predicate(b,MARVEL_PLAYER_LAUNCH,&yes)) return false;
    if (yes) return next(b,14);
    if (!predicate(b,MARVEL_PLAYER_JUMP,&yes)) return false;
    if (yes) return next(b,8);
    if (!predicate(b,MARVEL_PLAYER_ON_GROUND,&yes)) return false;
    if (!yes) return next(b,9);
    if (!predicate(b,MARVEL_PLAYER_ATTACK,&yes)) return false;
    if (yes) return try_standard(b);
    if (!predicate(b,MARVEL_PLAYER_POWER_ATTACK,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_SPECIAL_ATTACK,&yes)) return false;
    if (yes) return true;
    if (!visit(b,MARVEL_PLAYER_DO_SPRINT_CHECK,0,true,zero,&yes)) return false;
    if (yes) return true;
    if (!moved) {
        if (!visit(b,MARVEL_PLAYER_DO_SPRINT_CHECK,0,false,zero,&yes)) return false;
        if (yes) return true;
        if (!predicate(b,MARVEL_PLAYER_SPRINT_FAILED,&yes)) return false;
        return !yes || next(b,5);
    }
    if (!predicate(b,MARVEL_PLAYER_HEAVY_ATTACK,&yes)) return false;
    if (!yes || d.x*d.x+d.y*d.y<=0.f) return true;
    if (!visit(b,MARVEL_PLAYER_TRY_HEAVY_SWING,0,false,d,&yes)) return false;
    if (!yes) return true;
    if (d.x!=0.f && !flip(b,d.x<0.f)) return false;
    return next(b,18);
}

static bool float_field(MarvelStage01DetachedBody *b,const char *key,float *out)
{
    const MarvelStage01CharacterInfo *c;
    if (!current_character(b,&c)) return false;
    const MarvelCookedRoleField *f=marvel_stage01_character_info_field(c,key);
    if (!f || f->kind!=MARVEL_ROLE_F32 || f->width!=1 || !isfinite(f->value.floatv[0])) return false;
    *out=f->value.floatv[0];return true;
}
/* Actual source Player.HandleMovement(dt,true,true). The nonflying body
 * branch applies retained effective CharacterInfo movement values directly
 * to the true native Character. Controller is read only if original
 * HasControl branch is true. No native neutral substitute. */
static bool grounded_move(MarvelStage01DetachedBody *b,float dt,bool *moved)
{
    if (!usable(b) || !isfinite(dt) || dt<0 || !moved) return false;
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    Character *c=&b->player.c;
    float accel,walk_speed,factor;
    bool ground,control,flight;
    if (!setting(b,"JumpMoveAcceleration",&accel) ||
        !predicate(b,MARVEL_PLAYER_ON_GROUND,&ground)) return false;
    if (ground && !float_field(b,c->state==7?"RunAcceleration":"WalkAcceleration",&accel)) return false;
    if (!active_player(b,&control)) return false;
    MarvelSourceDirection d=zero;
    if (control && c->state!=1 && !direction(b,&d)) return false;
    if (!predicate(b,MARVEL_PLAYER_FLYING,&flight)) return false;
    *moved=d.x!=0.f || d.y!=0.f;
    if (flight) {
        /* Source FlyingHelper.UpdateFlyingMovementSpeeds consumes actual
         * selected acceleration + movement predicate. Original specialized
         * owner, no grounded approximation. */
        if (!o->update_flying_movement ||
            !o->update_flying_movement(o->ctx,b,accel,*moved,dt)) return false;
        /* Original still does facing, cap and reversal below when moving;
         * no duplicate input read. */
    } else {
        c->accel.x=c->accel.y=accel;
    }
    if (!*moved) {
        if (!flight) c->maxSpeed=(Vec3){0,0,c->cls->gravityMaxSpeed};
        return true;
    }
    if (d.x!=0.f) {
        bool want=d.x<0.f;b->player.lastMovementFlip=want;
        if (c->obj.flipped!=want && name_is(b,marvel_stage01_first_live_idle_anim(c))) {
            /* Actual Nova/Spiderman TurnAnim is empty. Character.TurnToFacePosition
             * therefore uses Character.Face; preserve position-addition branch. */
            if (c->cls->turnAnim[0]) return false;
            if (!isfinite(c->obj.pos.x)) return false;
            float target=c->obj.pos.x+d.x;
            if (!c->turningAround && target!=c->obj.pos.x &&
                !flip(b,target<c->obj.pos.x)) return false;
        } else if (!c->turningAround && !flip(b,want)) return false;
    }
    float z=c->maxSpeed.z; /* source reads after reached turn processing */
    if (!float_field(b,"WalkSpeed",&walk_speed) || !o->read_movement_factor(o->ctx,b,&factor) ||
        !isfinite(factor)) return false;
    walk_speed*=factor;
    c->maxSpeed=(Vec3){walk_speed*d.x,walk_speed*d.y,z};
    return isfinite(c->maxSpeed.x) && isfinite(c->maxSpeed.y) && reverse(b);
}
static bool current_run_speed(MarvelStage01DetachedBody *b,float *speed)
{
    const MarvelStage01NativeFirstLiveOps *o=ops(b);float factor,base;
    if (!float_field(b,"RunSpeed",&base) || !o->read_movement_factor(o->ctx,b,&factor) || !isfinite(factor)) return false;
    *speed=base*factor;return isfinite(*speed);
}
static bool sprint_state(MarvelStage01DetachedBody *b,int phase,float dt)
{
    Character *c=&b->player.c;const MarvelStage01NativeFirstLiveOps *o=ops(b);
    bool yes,room_exit,frozen,ground,authority;
    float speed,accel,dir;
    if (phase==STEP_CONSTRUCTOR) {
        if (b->source_attacks.slot[MARVEL_SOURCE_SPRINT_PASSIVE] &&
            !visit(b,MARVEL_PLAYER_START_SPRINT_PASSIVE,0,false,zero,NULL)) return false;
        if (!float_field(b,"RunAcceleration",&accel) || !current_run_speed(b,&speed) ||
            !o->read_sprint_direction(o->ctx,b,&dir) || !isfinite(dir)) return false;
        c->accel.x=c->accel.y=accel;
        c->maxSpeed.x=speed*dir;c->maxSpeed.y=0.f;
        if (c->maxSpeed.x!=0.f && !flip(b,c->maxSpeed.x<0.f)) return false;
        if (!reverse(b) || !start_motion_anim(b,true)) return false;
        c->localTimer=0.f;return true;
    }
    if (phase==STEP_DESTRUCTOR) {
        if (b->source_attacks.slot[MARVEL_SOURCE_SPRINT_PASSIVE] &&
            !visit(b,MARVEL_PLAYER_END_SPRINT_PASSIVE,dt,false,zero,NULL)) return false;
        /* Original Dir=0; AnalogFlickTimer=0 then PlayerSprint.Reset,
         * EndRunning is a verified empty inherited Character method. */
        return visit(b,MARVEL_PLAYER_SPRINT_RESET,0,false,zero,NULL);
    }
    if (phase==STEP_POSTTICK) return true;
    if (phase!=STEP_TICK) return false;
    if (!predicate(b,MARVEL_PLAYER_SPRINT_ROOM_EXIT,&room_exit)) return false;
    if (room_exit) {
        if (!predicate(b,MARVEL_PLAYER_SPRINT_ROOM_EXIT_STOP,&yes)) return false;
        if (yes) return next(b,5);
    }
    if (b->source_attacks.slot[MARVEL_SOURCE_SPRINT_PASSIVE]) {
        if (!predicate(b,MARVEL_PLAYER_SPRINT_PASSIVE_ACTIVE,&yes)) return false;
        /* Source attack phase branch has actual many game/combat effects,
         * pass complete source visit; actual early return reported as result. */
        if (yes) {
            if (!visit(b,MARVEL_PLAYER_UPDATE_SPRINT_PASSIVE,dt,false,zero,&yes)) return false;
            if (yes) return true;
        }
    }
    if (!update_motion_anim(b,true)) return false;
    c->localTimer+=dt;
    if (!current_run_speed(b,&speed)) return false;
    if (speed==0.f && !visit(b,MARVEL_PLAYER_SPRINT_START,0,false,zero,NULL)) return false;
    MarvelSourceDirection d;
    if (!direction(b,&d) || !visit(b,MARVEL_PLAYER_SPRINT_UPDATE,dt,d.x!=0.f||d.y!=0.f,zero,NULL)) return false;
    if (!predicate(b,MARVEL_PLAYER_KO,&yes)) return false;
    if (yes) return next(b,30);
    if (!predicate(b,MARVEL_PLAYER_SWAP,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_RISE,&yes)) return false;
    if (yes) return next(b,13);
    if (!predicate(b,MARVEL_PLAYER_LAUNCH,&yes)) return false;
    if (yes) return next(b,14);
    if (!predicate(b,MARVEL_PLAYER_JUMP,&yes)) return false;
    if (yes) return next(b,8);
    if (!predicate(b,MARVEL_PLAYER_ATTACK,&yes)) return false;
    if (yes) {
        if (!visit(b,MARVEL_PLAYER_TRY_TACKLE,0,false,zero,&yes)) return false;
        if (yes) return next(b,17);
    }
    if (!predicate(b,MARVEL_PLAYER_DODGE_BLOCK_PARRY,&yes)) return false;
    if (yes) return defense(b,zero,false);
    if (!predicate(b,MARVEL_PLAYER_POWER_ATTACK,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_SPECIAL_ATTACK,&yes)) return false;
    if (yes) return true;
    if (!predicate(b,MARVEL_PLAYER_SPRINT_ROOM_EXIT,&room_exit)) return false;
    if (room_exit) {
        if (!predicate(b,MARVEL_PLAYER_JUMP,&yes)) return false;
        if (yes) return next(b,8);
    }
    if (!predicate(b,MARVEL_PLAYER_FROZEN,&frozen) ||
        (!frozen&&!predicate(b,MARVEL_PLAYER_ON_GROUND,&ground))) return false;
    if (!frozen&&!ground) return next(b,9);
    if (!b->plan->source->read_original_authority(b->plan->source->ctx,b,&authority)) return false;
    if (authority) {
        /* Source camera/playfield X collision or duration expiry, actual
         * Stage.IsSwitchingScene and room exit guards are owner reads. */
        if (!predicate(b,MARVEL_PLAYER_SPRINT_DURATION_STOP,&yes)) return false;
        if (yes) return next(b,5);
    }
    if (!direction(b,&d)) return false;
    if (d.x==0.f && d.y==0.f) {
        bool flick;
        if (!predicate(b,MARVEL_PLAYER_SPRINT_ANALOG_FLICK,&flick)) return false;
        if (!flick) {
            if (!b->plan->source->read_original_authority(b->plan->source->ctx,b,&authority)) return false;
            if (authority) {
                float minimum;
                if (!setting(b,"SprintMinimumDuration",&minimum)) return false;
                return c->localTimer<minimum || next(b,5);
            }
        }
    }
    if (fabsf(d.x)>=fabsf(d.y) && d.x!=0.f) {
        if (!o->read_sprint_direction(o->ctx,b,&dir)) return false;
        if ((float)((d.x>0)-(d.x<0))!=dir) {
            if (!predicate(b,MARVEL_PLAYER_SPRINT_ROOM_EXIT,&room_exit)) return false;
            if (!room_exit) return next(b,6);
        }
    }
    float vertical;
    if (!setting(b,"SprintMaxVerticalSpeed",&vertical)) return false;
    /* Source calls Clamp but pops its return: use unclamped d.y. */
    c->maxSpeed.y=vertical*d.y;
    if (!predicate(b,MARVEL_PLAYER_FLYING,&yes)) return false;
    return !yes || visit(b,MARVEL_PLAYER_UPDATE_FLYING,dt,d.x!=0.f||d.y!=0.f,d,NULL);
}

static bool land_state(MarvelStage01DetachedBody *b,int phase,float dt)
{
    Character *c=&b->player.c;
    if (phase==STEP_CONSTRUCTOR) {
        c->speed=(Vec3){0,0,0};
        c->accel=(Vec3){0,0,c->cls->gravityAcceleration};
        c->maxSpeed=(Vec3){0,0,c->cls->gravityMaxSpeed};
        c->localTimer=0.f;
        char key[128];
        if (!info_clip(b,"LandAnimation",key,sizeof key)) return false;
        if (*key) {
            int id=animFind(c->anim.set,key);
            if (id<0 || !anim_play(b,key,false)) return false;
            c->localTimer=animDurationOf(&c->anim,id);
            if (!isfinite(c->localTimer) || c->localTimer<0.f) return false;
        }
        /* WebUsingPlayer.StateLand calls Player base first then reaches
         * actual same WebSwing.AlreadyActivated=false, PreventActivate=false. */
        return !b->has_web || visit(b,MARVEL_PLAYER_WEB_LAND_RESET,0,false,zero,NULL);
    }
    if (phase==STEP_TICK) {
        bool yes,moved;
        c->localTimer-=dt;
        if (!idle_input(b,dt)) return false;
        if (c->stateChanged || !(c->localTimer<0.f)) return true;
        MarvelSourceDirection d;
        if (!direction(b,&d)) return false;
        moved=d.x!=0.f||d.y!=0.f;
        if (!visit(b,MARVEL_PLAYER_SPRINT_UPDATE,dt,moved,zero,NULL) ||
            !visit(b,MARVEL_PLAYER_DO_SPRINT_CHECK,0,moved,zero,&yes)) return false;
        if (yes) return true;
        /* Source SelectMovementState(dt,true), actual control and caps. */
        if (!grounded_move(b,dt,&moved)) return false;
        return moved?(c->state==6||next(b,6)):(c->state==5||next(b,5));
    }
    return phase==STEP_DESTRUCTOR || phase==STEP_POSTTICK;
}
bool marvel_stage01_first_live_state(MarvelStage01DetachedBody *b,Scene *s,unsigned state,int phase,float dt)
{
    if (!source_actor_live(b,s) || !ops(b) || b->player.c.state!=state ||
        (phase==STEP_TICK && (!isfinite(dt)||dt<0))) return false;
    const MarvelStage01NativeFirstLiveOps *o=ops(b);
    Character *c=&b->player.c;
    switch (state) {
    case 3:
        if (phase==STEP_CONSTRUCTOR && b->player_info) {
            unsigned index;
            if (!o->read_current_hero_index(o->ctx,b,&index)) return false;
            if (index!=b->player.marvelPlayerIndex) return active(b,false);
        }
        return phase==STEP_CONSTRUCTOR||phase==STEP_TICK||phase==STEP_DESTRUCTOR||phase==STEP_POSTTICK;
    case 4: /* actual source separate Player.DelayActivation timer */
        if (phase==STEP_CONSTRUCTOR || phase==STEP_DESTRUCTOR) {
            /* Source only RigidBody.Enabled; not GameObject2d.Active. */
            if (!marvel_stage01_native_body_set_enabled(b,phase==STEP_DESTRUCTOR) ||
                !b->plan->source->invalidate_original_game_object(b->plan->source->ctx,b)) return false;
            return phase==STEP_DESTRUCTOR || anim_play(b,marvel_stage01_first_live_idle_anim(c),false);
        }
        if (phase==STEP_TICK) {
            b->source_delay_activation_timer-=dt;
            return b->source_delay_activation_timer>=0.f || next(b,b->source_delay_next_state);
        }
        return phase==STEP_POSTTICK;
    case 5:return idle_state(b,phase,dt);
    case 6:return walk_state(b,phase,dt);
    case 7:return sprint_state(b,phase,dt);
    case 10:return land_state(b,phase,dt);
    default:return false;
    }
}
