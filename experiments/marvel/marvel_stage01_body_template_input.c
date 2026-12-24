#include "marvel_stage01_body_template_input.h"
#include <string.h>

#define KEY(s) ((MarvelCookedBytes){(const uint8_t *)(s),sizeof(s)-1u})

typedef struct StageFields {
    MarvelCookedRoleField *data;
    size_t used, capacity;
} StageFields;
static bool stage_field(void *ctx, const MarvelCookedRoleField *f)
{
    StageFields *s=ctx;
    if (s->used>=s->capacity) return false;
    s->data[s->used++]=*f;
    return true;
}
static bool same(MarvelCookedBytes a, MarvelCookedBytes b)
{
    return a.size==b.size && (!a.size || (a.data && b.data && !memcmp(a.data,b.data,a.size)));
}
static bool nonempty(MarvelCookedBytes s) { return s.data && s.size; }

static const MarvelCookedRoleField *field(const StageFields *s,const char *owner,
    const char *name,MarvelCookedRoleValueKind k,size_t width)
{
    const MarvelCookedRoleField *match=NULL;
    for (size_t i=0;i<s->used;++i) {
        const MarvelCookedRoleField *f=&s->data[i];
        if (!f->depth&&!strcmp(f->owner,owner)&&!strcmp(f->name,name)) {
            if (match||f->kind!=k||f->width!=width) return NULL;
            match=f;
        }
    }
    return match;
}
static bool string(const StageFields*s,const char*o,const char*n,MarvelCookedBytes *out)
{
    const MarvelCookedRoleField *f=field(s,o,n,MARVEL_ROLE_STRING,1);
    if(!f||f->wire_type.size)return false;
    *out=f->value.text[0]; return true;
}
static bool clip(const StageFields*s,const char*o,const char*n,MarvelCookedBytes *out)
{
    const MarvelCookedRoleField *f=field(s,o,n,MARVEL_ROLE_STRING,1);
    if(!f||!marvel_cooked_string_equals(f->wire_type,"ParisSerializer.AnimationIDReadWriter"))return false;
    *out=f->value.text[0];return true;
}
static bool integer(const StageFields*s,const char*o,const char*n,int32_t *out,size_t count)
{
    const MarvelCookedRoleField *f=field(s,o,n,MARVEL_ROLE_I32,count);
    if(!f)return false;
    for(size_t i=0;i<count;++i)out[i]=f->value.intv[i];
    return true;
}
static bool floating(const StageFields*s,const char*o,const char*n,float *out)
{
    const MarvelCookedRoleField *f=field(s,o,n,MARVEL_ROLE_F32,1);
    if(!f)return false;
    *out=f->value.floatv[0];return true;
}
static bool flag(const StageFields*s,const char*o,const char*n,bool *out)
{
    const MarvelCookedRoleField *f=field(s,o,n,MARVEL_ROLE_BOOL,1);
    if(!f)return false;
    *out=f->value.flag;return true;
}

/* Exact source Character.Init (#5363) binds these original AnimationID
 * fields to the actor's actual primary Animator2d, in this order; other
 * typed fields remain in the full accepted visitors. */
static const char *const init_clip_names[MARVEL_STAGE01_CHARACTER_INIT_CLIPS]={
    "IdleAnim","RunAnim","TurnAnim","JumpApexAnim","JumpDownAnim","JumpUpAnim",
    "LandAnim","HitstunAnim","HitstunFlyingAnim","StaggerAnim","KnockdownAscendingAnim",
    "KnockdownDescendingAnim","KnockdownBounceAnim","GetUpAnim","DownAnim","KOAnim"
};

bool marvel_stage01_body_input_decode(const MarvelStage01BodySource *src,
    MarvelCookedRoleField *scratch,size_t capacity,MarvelStage01BodyInput *out)
{
    if (!src||!scratch||!capacity||!out||!nonempty(src->payload)||
        !nonempty(src->actor_template_key)||!nonempty(src->character_animator_key))
        return false;
    MarvelStage01BodyInput r={.source=*src};
    StageFields staged={scratch,0,capacity};
    static const struct {const char*key,*reader;MarvelStage01BodyClass type;} classes[]={
        {"Player\\Nova","ParisSerializer.NovaReadWriter",MARVEL_BODY_TEMPLATE_NOVA},
        {"Player\\Spiderman","ParisSerializer.SpidermanReadWriter",MARVEL_BODY_TEMPLATE_SPIDERMAN},
        {"Player\\BetaRayBill","ParisSerializer.BetaRayBillReadWriter",MARVEL_BODY_TEMPLATE_BETA_RAY_BILL},
        {"Player\\BlackPanther","ParisSerializer.BlackPantherReadWriter",MARVEL_BODY_TEMPLATE_BLACK_PANTHER},
        {"Player\\CaptainAmerica","ParisSerializer.CaptainAmericaReadWriter",MARVEL_BODY_TEMPLATE_CAPTAIN_AMERICA},
        {"Player\\CosmicGhostRider","ParisSerializer.CosmicGhostRiderReadWriter",MARVEL_BODY_TEMPLATE_COSMIC_GHOST_RIDER},
        {"Player\\Ironman","ParisSerializer.IronmanReadWriter",MARVEL_BODY_TEMPLATE_IRONMAN},
        {"Player\\Phoenix","ParisSerializer.PhoenixReadWriter",MARVEL_BODY_TEMPLATE_PHOENIX},
        {"Player\\PhylaVell","ParisSerializer.PhylaVellReadWriter",MARVEL_BODY_TEMPLATE_PHYLA_VELL},
        {"Player\\Rocket","ParisSerializer.RocketRacoonReadWriter",MARVEL_BODY_TEMPLATE_ROCKET_RACOON},
        {"Player\\SheHulk","ParisSerializer.SheHulkReadWriter",MARVEL_BODY_TEMPLATE_SHE_HULK},
        {"Player\\SilverSurfer","ParisSerializer.SilverSurferReadWriter",MARVEL_BODY_TEMPLATE_SILVER_SURFER},
        {"Player\\Storm","ParisSerializer.StormReadWriter",MARVEL_BODY_TEMPLATE_STORM},
        {"Player\\Venom","ParisSerializer.VenomReadWriter",MARVEL_BODY_TEMPLATE_VENOM},
        {"Player\\Wolverine","ParisSerializer.WolverineReadWriter",MARVEL_BODY_TEMPLATE_WOLVERINE}
    };
    bool decoded=false;
    for(size_t i=0;i<sizeof classes/sizeof classes[0];i++)if(marvel_cooked_string_equals(src->actor_template_key,classes[i].key)){
        r.type=classes[i].type;
        decoded=marvel_cooked_player_template_read(src->payload,&r.prefix,stage_field,&staged)&&
            marvel_cooked_string_equals(r.prefix.reader_name,classes[i].reader);break;
    }
    if (!decoded ||
        !string(&staged,"AnimatedGameObject","AnimationSet",&r.animator_key) ||
        !same(r.animator_key,src->character_animator_key) ||
        !string(&staged,"Character","EquipmentAnimationSet",&r.equipment_key) ||
        r.equipment_key.size || /* all fifteen actual source bodies use no gear set */
        !clip(&staged,"Character","BlobAnimation",&r.blob_clip) ||
        !string(&staged,"Character","HealthRegenFXPath",&r.regen_fx) ||
        !string(&staged,"Character","StaggerVFXPath",&r.stagger_fx) ||
        !integer(&staged,"Actor2d","CollisionBox",r.collision_box,4) ||
        r.collision_box[2]<=0 || r.collision_box[3]<=0 ||
        !integer(&staged,"Actor2d","CollisionCameraBoundsOffsetHorizontal",&r.camera_offset_horizontal,1) ||
        !integer(&staged,"Actor2d","CollisionCameraBoundsOffsetVertical",&r.camera_offset_vertical,1) ||
        !integer(&staged,"Character","ShadowType",&r.shadow_type,1) ||
        !floating(&staged,"Character","WalkSpeed",&r.walk_speed) ||
        !floating(&staged,"Character","WalkAcceleration",&r.walk_acceleration) ||
        !floating(&staged,"Character","RunSpeed",&r.run_speed) ||
        !floating(&staged,"Character","RunAcceleration",&r.run_acceleration) ||
        !flag(&staged,"AnimatedGameObject","FaceRightOnStart",&r.face_right_on_start) ||
        !flag(&staged,"AnimatedGameObject","EnableAnimationMessagesOnStart",&r.animation_messages_on_start) ||
        !flag(&staged,"Character","HasShadow",&r.has_shadow)) return false;
    for (size_t i=0;i<MARVEL_STAGE01_CHARACTER_INIT_CLIPS;++i)
        if(!clip(&staged,"Character",init_clip_names[i],r.character_clips+i))return false;
    r.is_web_using=r.type==MARVEL_BODY_TEMPLATE_SPIDERMAN||r.type==MARVEL_BODY_TEMPLATE_VENOM;
    if(r.is_web_using||r.type==MARVEL_BODY_TEMPLATE_COSMIC_GHOST_RIDER){
        const char*owner=r.is_web_using?"WebUsingPlayer":"CosmicGhostRider";
        if(!flag(&staged,owner,"WebPullCanActivate",&r.web_pull_can_activate)||
           !string(&staged,owner,"WebPullRopeAnimationSetPath",&r.web_rope_key)||
           !clip(&staged,owner,"WebPullRopeTipGrazedAnimation",&r.web_grazed_clip)||
           !clip(&staged,owner,"WebPullRopeTipIdleAnimation",&r.web_idle_clip))return false;
        /* WebUsingPlayer.Init creates its original rope animator independent
         * of flag; CGR concrete Init enters actual chain setup if enabled. */
        r.has_web_rope=r.is_web_using||r.web_pull_can_activate;
        if(r.has_web_rope&&!nonempty(r.web_rope_key))return false;
    }
    if(r.type==MARVEL_BODY_TEMPLATE_ROCKET_RACOON&&
       (!string(&staged,"RocketRacoon","RocketFXAttachedPath",&r.rocket_attached_fx)||
        !string(&staged,"RocketRacoon","RocketFXDetachedPath",&r.rocket_detached_fx)))return false;
    /* Original AnimationID.Source assignment preserves authored empty
     * optional clips; class-specific actual reached Play determines need. */
    r.fields=scratch; r.field_count=staged.used;r.decoded=true;
    *out=r;return true;
}
static bool dependency(MarvelStage01BodyLease *l,MarvelStage01BodyResourceRole role,
    MarvelCookedBytes key,uint64_t parent,uint64_t *identity)
{
    if(!nonempty(key)||l->dependency_count>=MARVEL_STAGE01_BODY_RESOURCES)return false;
    MarvelStage01BodyDependency r={0};
    if(!l->ops->read_resource(l->ops->ctx,l->input,role,key,parent,&r) ||
       r.role!=role || r.parent_resource!=parent || !same(r.requested_key,key) ||
       (!r.resource&&role!=MARVEL_BODY_RES_GRAB_DETECTION_ATTACK) || !r.retained_lease ||
       (role==MARVEL_BODY_RES_SILHOUETTE_PALETTE&&r.palette_index<0))
        return false;
    l->dependencies[l->dependency_count++]=r;
    if(identity)*identity=r.resource;
    return true;
}

/* These distinct source roles may share immutable texture/data backing,
 * never a fake live Animator or its run/reset state. Exact constants are
 * original Player.Init #9592 / WebUsingPlayer.Init #9966 / shadow Setup
 * #2382; actual clip resolution uses each data owner's original lookup.
 * CharacterInfo and actor/pool layout are not inferred from names. */
bool marvel_stage01_body_input_bind_lease(const MarvelStage01BodyInput *d,
    const MarvelStage01BodyResourceOps *ops,uint64_t lease,MarvelStage01BodyLease *out)
{
    if(!d||!d->decoded||!d->fields||!d->field_count||!d->source.template_id||
       !d->source.character_info||!d->source.content_owner||!ops||!lease||!out||
       !ops->owns_source||!ops->read_original_globals||!ops->read_resource||
       !ops->owns_live_template_lease||!ops->owns_source(ops->ctx,d))return false;
    MarvelStage01BodyLease l={.input=d,.ops=ops,.template_lease=lease};
    if(!ops->read_original_globals(ops->ctx,d,&l.globals)||!l.globals.game_settings_owner||
       !l.globals.ordinary_non_editor||!nonempty(l.globals.special_hud_key))return false;
    uint64_t main=0,swap=0,menu=0,shadow=0,web=0;
#define DEP(role,key,parent,target) dependency(&l,MARVEL_BODY_RES_##role,(key),(parent),(target))
    if(!DEP(PRIMARY_DATA,d->animator_key,0,&main))return false;
    for(size_t i=0;i<MARVEL_STAGE01_CHARACTER_INIT_CLIPS;++i) {
        /* An authored empty AnimationID survives the typed visitor; it
         * does not fabricate an animation lookup or native clip. */
        if(nonempty(d->character_clips[i])&&
           !DEP(PRIMARY_CLIP,d->character_clips[i],main,NULL))return false;
    }
    if(!DEP(SILHOUETTE_PALETTE,KEY("Silhouette"),main,NULL) ||
       !DEP(SPECIAL_HUD_DATA,l.globals.special_hud_key,0,NULL) ||
       !DEP(PLAYERS_HUD_DATA,KEY("Animations\\HUD\\Players\\Players"),0,NULL) ||
       !DEP(SWAP_DATA,KEY("Animations\\FX\\Swap\\Swap"),0,&swap) ||
       !DEP(SWAP_CLIP,KEY("SparkSwap"),swap,NULL) ||
       !DEP(SWAP_CLIP,KEY("SparkAssist"),swap,NULL) ||
       !DEP(GRAB_MENU,KEY("Menu\\Project\\GrabReaction"),0,&menu) ||
       !DEP(GRAB_CONTROL,KEY("ButtonToPress"),menu,NULL) ||
       !DEP(THROWN_ATTACK,KEY("PlayerThrownOnOthers"),0,NULL) ||
       !DEP(GRAB_DETECTION_ATTACK,KEY("PlayerGrabDetection"),0,NULL))return false;
    if(l.globals.effective_shadow_type==2 &&
       (!DEP(SHADOW_DATA,KEY("Animations\\Shadow\\Shadow"),0,&shadow) ||
        (nonempty(d->blob_clip)&&!DEP(SHADOW_CLIP,d->blob_clip,shadow,NULL))))return false;
    if(d->has_web_rope) {
        if(!DEP(WEB_ROPE_DATA,d->web_rope_key,0,&web) ||
           (d->web_pull_can_activate&&
            (!DEP(WEB_ROPE_CLIP,d->web_grazed_clip,web,NULL)||
             !DEP(WEB_ROPE_CLIP,d->web_idle_clip,web,NULL))))return false;
    }
#undef DEP
    if(!ops->owns_source(ops->ctx,d)||
       !ops->owns_live_template_lease(ops->ctx,d,&l.globals,l.dependencies,
                                     l.dependency_count,lease))return false;
    *out=l;return true;
}
bool marvel_stage01_body_input_lease_matches(const MarvelStage01BodyLease *l,
    const void *d,uint64_t id,uint64_t lease,MarvelCookedBytes key)
{
    if(!l||!l->input||l->input!=d||!l->ops||
       l->input->source.template_id!=id||l->template_lease!=lease||
       !same(l->input->source.actor_template_key,key))return false;
    MarvelStage01BodyLease fresh={0};
    if(!marvel_stage01_body_input_bind_lease(l->input,l->ops,lease,&fresh)||
       fresh.dependency_count!=l->dependency_count||
       fresh.globals.game_settings_owner!=l->globals.game_settings_owner||
       fresh.globals.effective_shadow_type!=l->globals.effective_shadow_type||
       !same(fresh.globals.special_hud_key,l->globals.special_hud_key))return false;
    for(size_t i=0;i<fresh.dependency_count;++i) {
        const MarvelStage01BodyDependency *a=&fresh.dependencies[i],*b=&l->dependencies[i];
        if(a->role!=b->role||a->resource!=b->resource||a->retained_lease!=b->retained_lease||
           a->parent_resource!=b->parent_resource||a->palette_index!=b->palette_index||
           !same(a->requested_key,b->requested_key))return false;
    }
    return true;
}
