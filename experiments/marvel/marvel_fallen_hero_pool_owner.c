#include "marvel_fallen_hero_pool_owner.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
static const char fallen_key[]="FX\\FallenHero";
static const char dummy_key[]="Animations\\Dummy\\Dummy";
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&b.data&&a.size==b.size&&!memcmp(a.data,b.data,a.size);}
static bool finite3(Vec3 p){return isfinite(p.x)&&isfinite(p.y)&&isfinite(p.z);}
static bool collect(void*u,const MarvelCookedRoleField*f)
{MarvelFallenHeroInput*s=u;if(!s||!f||s->field_count>=11||f->depth)return false;s->fields[s->field_count++]=*f;return true;}
static const MarvelCookedRoleField*field(const MarvelFallenHeroInput*s,const char*owner,const char*name,MarvelCookedRoleValueKind kind,size_t width)
{
    const MarvelCookedRoleField*out=NULL;
    for(size_t i=0;i<s->field_count;i++){const MarvelCookedRoleField*f=s->fields+i;
      if(strcmp(f->owner,owner)||strcmp(f->name,name))continue;
      if(out||f->kind!=kind||f->width!=width)return NULL;out=f;}
    return out;
}
bool marvel_fallen_hero_input_read(MarvelCookedBytes raw,MarvelFallenHeroInput*out)
{
    if(!out||out->accepted||!raw.data||!raw.size)return false;
    MarvelFallenHeroInput s={.source=raw};
    if(!marvel_cooked_fallen_hero_template_read(raw,&s.prefix,collect,&s)||s.field_count!=11||
       !finite3((Vec3){s.prefix.x,s.prefix.y,s.prefix.z}))return false;
    const char*a="AnimatedGameObject",*b="Actor2d";
    const MarvelCookedRoleField*color=field(&s,a,"AnimationColor",MARVEL_ROLE_RGBA,4),
      *anim=field(&s,a,"AnimationSet",MARVEL_ROLE_STRING,1),*orientation=field(&s,a,"AnimatorOrientation",MARVEL_ROLE_I32,1),
      *zone=field(&s,a,"AudibilityZone",MARVEL_ROLE_I32,4),*enable=field(&s,a,"EnableAnimationMessagesOnStart",MARVEL_ROLE_BOOL,1),
      *face=field(&s,a,"FaceRightOnStart",MARVEL_ROLE_BOOL,1),*reenable=field(&s,a,"ReenableAnimationMessagesOnPlayAnimation",MARVEL_ROLE_BOOL,1),
      *box=field(&s,b,"CollisionBox",MARVEL_ROLE_I32,4),*cx=field(&s,b,"CollisionCameraBoundsOffsetHorizontal",MARVEL_ROLE_I32,1),
      *cy=field(&s,b,"CollisionCameraBoundsOffsetVertical",MARVEL_ROLE_I32,1),*pal=field(&s,"FallenHero","ShaderPaletteIndex",MARVEL_ROLE_I32,1);
    if(!color||!anim||!orientation||!zone||!enable||!face||!reenable||!box||!cx||!cy||!pal||!same(anim->value.text[0],key(dummy_key))||
       box->value.intv[2]<=0||box->value.intv[3]<=0)return false;
    s.animator_key=anim->value.text[0];s.orientation=orientation->value.intv[0];s.enable_messages=enable->value.flag;
    s.face_right=face->value.flag;s.reenable_messages=reenable->value.flag;s.camera_x=cx->value.intv[0];s.camera_y=cy->value.intv[0];
    s.shader_palette=pal->value.intv[0];memcpy(s.rgba,color->value.rgba,4);memcpy(s.audibility,zone->value.intv,sizeof s.audibility);
    s.collision_box=(Rect){box->value.intv[0],box->value.intv[1],box->value.intv[2],box->value.intv[3]};
    s.accepted=true;*out=s;return true;
}
static bool fail(MarvelFallenHeroPoolOwner*o,const char*why)
{if(o&&!o->failed){o->failed=true;if(o->ops&&o->ops->fault)o->ops->fault(o->ops->ctx,why);}return false;}
static bool live(const MarvelFallenHeroPoolOwner*o)
{
    return o&&o->prepared&&!o->failed&&o->ops&&o->global&&o->global->prepared&&
      o->global->dictionary.initialized&&!o->global->dictionary.failed&&o->global->dictionary.source_generation==o->source_generation&&
      o->source.accepted&&o->animations;
}
static bool source_live(const MarvelFallenHeroPoolOwner*o)
{
    return live(o)&&o->ops->owns_asset&&o->asset&&o->asset->source_data.data&&
      o->ops->owns_asset(o->ops->ctx,key(fallen_key),o->source.source,o->source_generation)&&
      o->ops->owns_asset(o->ops->ctx,o->source.animator_key,o->asset->source_data,o->asset->source_generation)&&
      marvel_retained_anim_owns(o->animations,o->asset);
}
static bool context(const MarvelFallenHeroPoolOwner*o,MarvelFallenHeroContext*c)
{return live(o)&&c&&o->ops->read_context&&o->ops->read_context(o->ops->ctx,c)&&c->global_generation==o->source_generation&&
    !c->editor&&!c->network_connected;}
static bool detached_scope(const MarvelFallenHeroPoolOwner*o)
{MarvelFallenHeroContext c;return context(o,&c)&&o->scope_active&&!c.active_scene&&c.use_global_content&&c.disable_invalidate;}
static MarvelFallenHeroBody*from_base(MarvelFallenHeroPoolOwner*o,const MarvelStage01NativeAnimatedBase*b)
{
    if(!live(o)||!b)return NULL;
    for(size_t i=0;i<MARVEL_FALLEN_HERO_POOL_SIZE;i++)if(&o->bodies[i].animated==b&&o->bodies[i].allocated)return &o->bodies[i];
    return NULL;
}
static bool owns_subject(void*u,const MarvelStage01NativeAnimatedBase*b)
{
    MarvelFallenHeroPoolOwner*o=u;MarvelFallenHeroBody*x=from_base(o,b);
    return x&&source_live(o)&&!x->failed&&x->owner==o&&x->allocation&&x->obj.kind==OBJ_MARVEL_FALLEN_HERO&&
       x->obj.pooled&&x->obj.index==-1&&x->rigid.owner==&x->obj&&x->rigid.constructed&&x->rigid.reset&&x->fsm_constructed&&x->fsm_initialized&&
       !memcmp(x->guid.identity,o->source.prefix.id.identity,16)&&marvel_retained_anim_owns_view(o->animations,&x->view)&&
       x->view.asset==o->asset&&b->object==&x->obj&&b->animator==&x->anim&&b->input==&x->input&&b->ops==&o->animated_ops&&
       x->input.source_descriptor==&o->source&&x->input.source_generation==o->source_generation&&x->input.source_lease==x->view.lease&&
       x->input.allocation_generation==x->allocation&&x->input.anim_data==&x->view.native_view&&same(x->input.animator_key,o->source.animator_key);
}
static bool read_editor(void*u,bool*out){MarvelFallenHeroContext c;if(!out||!context(u,&c))return false;*out=c.editor;return true;}
static bool read_group(void*u,const MarvelStage01NativeAnimatedBase*b,bool*out)
{if(!out||!owns_subject(u,b)||!detached_scope(u))return false;*out=false;return true;}
static bool collision(void*u,bool*out){MarvelFallenHeroContext c;if(!out||!context(u,&c))return false;*out=c.active_scene!=NULL;return true;}
static bool invalidate(void*u,SceneObject*b)
{
    MarvelFallenHeroPoolOwner*o=u;MarvelFallenHeroContext c;
    if(!context(o,&c)||!b)return false;
    for(size_t i=0;i<MARVEL_FALLEN_HERO_POOL_SIZE;i++)if(&o->bodies[i].obj==b)
        return owns_subject(o,&o->bodies[i].animated)&&(!c.active_scene||c.disable_invalidate);
    return false;
}
static bool set_active(void*u,MarvelStage01NativeAnimatedBase*b,bool v)
{
    MarvelFallenHeroPoolOwner*o=u;MarvelFallenHeroBody*x=from_base(o,b);
    if(!x||!owns_subject(o,b)||!detached_scope(o)||v)return false;
    /* Original Actor2d.set_Active(false): actual RigidBody.set_Enabled
     * clears playfield correction and CleanupLinkedChildren; actual
     * Scene2d.Active null, so neither invalidation call is reached. */
    if(x->rigid.linked_children||x->rigid.link_parent)return false;
    x->rigid.correction=(Vec3){0};x->rigid.enabled=false;
    return marvel_stage01_native_animated_set_active(b,false);
}
static bool set_position(void*u,MarvelStage01NativeAnimatedBase*b,Vec3 p)
{
    MarvelFallenHeroBody*x=from_base(u,b);
    if(!x||!owns_subject(u,b)||!finite3(p)||!marvel_stage01_native_animated_set_position(b,p))return false;
    if(fabsf(p.x-x->rigid.position.x)>0x1p-149f||fabsf(p.y-x->rigid.position.y)>0x1p-149f)x->rigid.invalid_quadrant=true;
    x->rigid.position=p;return true;
}
static bool set_flip(void*u,MarvelStage01NativeAnimatedBase*b,bool v)
{return owns_subject(u,b)&&marvel_stage01_native_animated_set_flipped(b,v);}
static bool set_sync(void*u,MarvelStage01NativeAnimatedBase*b,bool v)
{if(!owns_subject(u,b))return false;b->force_sync=v;return true;}
static bool visit(void*u,MarvelStage01NativeAnimatedBase*b,MarvelStage01AnimatedVisit k,float dt)
{
    (void)dt;MarvelFallenHeroBody*x=from_base(u,b);
    if(!x||!owns_subject(u,b)||!detached_scope(u))return false;
    if(k==MARVEL_ANIM_INIT_DEFAULT_PROPERTIES)return true; /* original empty */
    if(k!=MARVEL_ANIM_ANIMATOR_DATA_INIT||x->anim.set!=x->input.anim_data)return false;
    const AnimSet*s=x->anim.set;
    if(!s||!s->hdr||!s->anims||!s->hdr->animCount)return false;
    for(size_t i=0;i<s->hdr->animCount;i++){
        const char*n=animString(s,s->anims[i].name);if(!n||!*n||animFind(s,n)!=(int)i)return false;
    }
    return true;
}
static bool gate(void*u,const MarvelStage01NativeAnimatedBase*b,bool*out)
{
    /* Actual detached initialized/disposed body has no active source
     * Scene and no animation playback. Unexpected future event is
     * unavailable until actual spawned source class owner exists. */
    MarvelFallenHeroContext c;
    if(!out||!owns_subject(u,b)||!context(u,&c)||c.active_scene||b->object->active||!b->object->disposed)return false;
    *out=false;return true;
}
static bool can_message(void*u,const MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{(void)u;(void)b;(void)a;(void)s;(void)k;(void)t;(void)d;return false;} /* later genuine spawn owner only */
static bool deliver_message(void*u,MarvelStage01NativeAnimatedBase*b,const Animator*a,const AnimSet*s,uint32_t k,int32_t t,const char*d)
{(void)u;(void)b;(void)a;(void)s;(void)k;(void)t;(void)d;return false;}
static void anim_fault(void*u,MarvelStage01NativeAnimatedBase*b,const char*why)
{MarvelFallenHeroBody*x=from_base(u,b);if(x)x->failed=true;(void)fail(u,why);}
static void unavailable(SceneObject*b,Scene*s)
{(void)s;MarvelFallenHeroBody*x=(MarvelFallenHeroBody*)b;if(x){x->failed=true;(void)fail(x->owner,"FallenHero original spawned source owner unavailable");}}
static void unavailable_tick(SceneObject*b,Scene*s,float dt){(void)dt;unavailable(b,s);}
static void unavailable_message(SceneObject*b,Scene*s,SceneObject*sender,int id,const void*p)
{(void)sender;(void)id;(void)p;unavailable(b,s);}
static const ObjectVT vt={.reset=unavailable,.postReset=unavailable,.preTick=unavailable,.tick=unavailable_tick,
    .postTick=unavailable_tick,.message=unavailable_message};
static bool dispose_source(MarvelFallenHeroPoolOwner*o,MarvelFallenHeroBody*x,int64_t*out)
{
    if(!detached_scope(o)||!x||x->owner!=o||!x->allocation||x->obj.index!=-1||x->obj.link||!out||
       x->unlink_visits==SIZE_MAX)return false;
    x->obj.disposed=true;
    /* Original GameObject2d.set_Disposed(true) calls UnlinkAllMessages,
     * set_Scene(NULL), set_Creator(NULL), DateTime.Now. Actual freshly
     * allocated nonmember Scene/Creator already null, no fake registry row. */
    if(!o->ops->unlink_original(o->ops->ctx,&x->obj,x->allocation))return false;
    ++x->unlink_visits;
    return marvel_source_local_datetime_ticks(NULL,out);
}
static bool construct(MarvelFallenHeroPoolOwner*o,size_t i)
{
    if(!source_live(o)||!detached_scope(o)||i>=MARVEL_FALLEN_HERO_POOL_SIZE||i!=o->count||*o->serial==UINT64_MAX)return false;
    MarvelFallenHeroBody*x=o->bodies+i;
    if(x->allocated)return false;
    const MarvelCookedObjectPrefix*p=&o->source.prefix;Vec3 pose={p->x,p->y,p->z};
    x->owner=o;x->allocation=++*o->serial;
    if(!o->ops->new_original_guid(o->ops->ctx,&x->ctor_guid))return false;
    x->allocated=true;x->guid=x->ctor_guid;
    /* Source FallenHero ctor _shaderPaletteIndex=1; Actor2d ctor
     * constructs empty FSM state list and 255 sentinels. GameObject2d
     * ctor _active/_startActive true, actual two DateTime.Now writes via
     * constructor field then set_Disposed(true), no actual Scene yet. */
    x->shader_palette=1;x->fsm_constructed=true;x->fsm_current=x->fsm_next=x->fsm_previous=255;
    x->obj=(SceneObject){.vt=&vt,.kind=OBJ_MARVEL_FALLEN_HERO,.index=-1,.active=true,.startActive=true};
    if(!marvel_source_local_datetime_ticks(NULL,&x->ctor_disposed_time)||!dispose_source(o,x,&x->ctor_set_disposed_time))return false;
    int n=snprintf(x->name,sizeof x->name,"POOLED_FallenHero_%03u",(unsigned)i);
    if(n<0||(size_t)n>=sizeof x->name)return false;
    /* Original typed deserializer overwrites actual initial pose/active
     * default and concrete shader index; true source pool name and
     * PoolObject=true assigned before virtual Init. Source raw palette
     * setter is retained distinct from effective native draw row. */
    x->guid=p->id; /* actual cooked source overwrites constructor GUID */
    x->obj.name=x->name;x->obj.pos=x->obj.initialPos=pose;x->obj.startActive=p->starts_active;x->obj.pooled=true;
    x->shader_palette=o->source.shader_palette;
    if(!marvel_retained_anim_create_view(o->animations,o->asset,x->shader_palette,0,&x->view))return false;
    /* Original Actor2d.CreateBody: RigidBody(owner, CollisionBox),
     * camera bounds offsets, set Position, then RigidBody.Reset. No
     * Character fields, DamageTaker, stock Player or fake zero box. */
    Rect r=o->source.collision_box;
    x->rigid=(MarvelFallenHeroRigidBody){.owner=&x->obj,.box={r.x,r.y,r.w,r.h},.position=pose,.previous=pose,.intermediate=pose,
        .accel_factor={1,1,1},.max_factor={1,1,1},.previous_gravity_accel_factor={1,1,1},.previous_gravity_max_factor={1,1,1},
        .camera_x=o->source.camera_x,.camera_y=o->source.camera_y,.collision_mask=65535u,.collide_with_tiles=65535u,
        .displacement_factor=1.f,.constructed=true,.reset=true,.enabled=true,.invalid_quadrant=true,.moved_by_tick=true,
        .affected_by_passive=true,.can_go_up_through_fallthrough=true,.boundary_x=true,.boundary_y=true,.camera_top=true,.camera_bottom=true,
        .extend_x=false,.extend_y=true,.displacement_enabled=true,.network_prediction=true};
    /* FSM.Init sets current255 and hasChanged=false. Inherited Actor2d
     * AddStates empty. No FallenHero.Init override or premature Reset. */
    x->fsm_current=255;x->fsm_has_changed=false;x->fsm_initialized=true;
    x->input=(MarvelStage01NativeAnimatedInput){.source_descriptor=&o->source,.source_generation=o->source_generation,.source_lease=x->view.lease,
        .allocation_generation=x->allocation,.prefix=*p,.animator_key=o->source.animator_key,.anim_data=&x->view.native_view,
        .orientation=o->source.orientation,.enable_messages_on_start=o->source.enable_messages,.reenable_messages_on_play=o->source.reenable_messages,
        .face_right_on_start=o->source.face_right};
    x->input.prefix.name=key(x->name);memcpy(x->input.rgba,o->source.rgba,4);memcpy(x->input.audibility_zone,o->source.audibility,sizeof o->source.audibility);
    if(!marvel_stage01_native_animated_bind(&x->animated,&x->obj,&x->anim,&x->input,&o->animated_ops)||
       !marvel_stage01_native_animated_init(&x->animated))return false;
    x->original_init=true;++o->actual_init_count;
    if(!dispose_source(o,x,&x->disposed_time)||!set_active(o,&x->animated,false))return false;
    x->retirement_observed=true;++o->actual_disposed_count;
    o->members[i]=&x->obj;++o->count;o->pool.count=(int)o->count;return true;
}
bool marvel_fallen_hero_pool_prepare(MarvelFallenHeroPoolOwner*o,MarvelOriginalGlobalPoolRuntime*g,MarvelRetainedAnimOwner*a,
    MarvelCookedBytes raw,uint64_t gen,const MarvelFallenHeroPoolSourceOps*ops,uint64_t*serial)
{
    if(!o||o->prepared||!g||!g->prepared||g->dictionary.source_generation!=gen||!gen||!a||!a->accepted_manifest||!ops||
       !ops->ctx||!ops->owns_asset||!ops->read_context||!ops->begin_add_scope||!ops->end_add_scope||!ops->unlink_original||!ops->new_original_guid||!ops->fault||!serial||
       !ops->owns_asset(ops->ctx,key(fallen_key),raw,gen)||!marvel_fallen_hero_input_read(raw,&o->source))return false;
    o->global=g;o->animations=a;o->ops=ops;o->source_generation=gen;o->serial=serial;
    o->asset=marvel_retained_anim_read(a,o->source.animator_key);
    if(!o->asset)return false;
    o->pool=(ScenePool){.key=fallen_key,.objects=o->members,.sceneObject=-1};
    o->animated_ops=(MarvelStage01NativeAnimatedOps){.ctx=o,.owns_subject=owns_subject,.set_active=set_active,.set_position=set_position,.set_flipped=set_flip,
       .set_force_sync=set_sync,.read_editor=read_editor,.read_visibility_group=read_group,.active_collision_manager=collision,.invalidate_game_object=invalidate,
       .visit=visit,.animation_gate=gate,.animation_can_deliver=can_message,.animation_deliver=deliver_message,.fault=anim_fault};
    o->prepared=true;return source_live(o)||fail(o,"FallenHero actual source assets");
}
bool marvel_fallen_hero_pool_owns_class(void*u,const ScenePool*p,uint64_t gen)
{
    MarvelFallenHeroPoolOwner*o=u;
    if(!source_live(o)||(!o->registered&&!o->registering)||!gen||gen!=o->pool_generation||p!=&o->pool||p->key!=fallen_key||
       p->objects!=o->members||p->ownsObjects||p->sceneObject!=-1||p->count!=MARVEL_FALLEN_HERO_POOL_SIZE||
       o->count!=MARVEL_FALLEN_HERO_POOL_SIZE||o->actual_init_count!=o->count||o->actual_disposed_count!=o->count)return false;
    for(size_t i=0;i<o->count;i++){
        MarvelFallenHeroBody*x=o->bodies+i;
        if(o->members[i]!=&x->obj||!owns_subject(o,&x->animated)||!x->original_init||!x->retirement_observed||!x->animated.initialized||
           !x->obj.initialized||!x->obj.disposed||x->obj.active||x->rigid.enabled||x->unlink_visits!=2||
           x->rigid.collision_type||x->rigid.collision_mask!=65535u||x->rigid.playfield_type||x->rigid.collide_with_tiles!=65535u||
           x->fsm_states||x->fsm_current!=255||x->fsm_next!=255||x->fsm_previous!=255||x->fsm_has_changed||x->anim.set!=&x->view.native_view)return false;
        for(size_t j=0;j<i;j++)if(o->bodies[j].allocation==x->allocation)return false;
    }
    return true;
}
bool marvel_fallen_hero_pool_add_original(MarvelFallenHeroPoolOwner*o,const char*k,int32_t n,bool persistent)
{
    if(!source_live(o)||!k||strcmp(k,fallen_key)||n!=MARVEL_FALLEN_HERO_POOL_SIZE||!persistent||o->scope_active||
       !o->global->dictionary.scope_depth||!marvel_original_global_pool_runtime_begin(o->global))return false;
    const MarvelOriginalGlobalPoolEntry*existing=marvel_original_global_pool_find(&o->global->dictionary,key(fallen_key));
    if(o->registered){
        bool ok=existing&&existing->actual_pool==&o->pool&&existing->generation==o->pool_generation&&
            existing->persistent&&marvel_original_global_pool_runtime_owns(o->global,&o->pool,o->pool_generation);
        bool ended=marvel_original_global_pool_runtime_end(o->global);return ok&&ended;
    }
    bool ok=!existing&&!o->count&&o->ops->begin_add_scope(o->ops->ctx,fallen_key,true);
    if(ok)o->scope_active=true;
    bool ended=marvel_original_global_pool_runtime_end(o->global);
    if(!ok||!ended){
        if(o->scope_active){(void)o->ops->end_add_scope(o->ops->ctx,fallen_key);o->scope_active=false;}
        return fail(o,"FallenHero original AddPool scope");
    }
    /* Actual source releases its inner lock while original Init runs;
     * outer original GameInfo worker lock remains held reentrantly. */
    for(size_t i=0;i<MARVEL_FALLEN_HERO_POOL_SIZE&&ok;i++)ok=construct(o,i);
    if(!marvel_original_global_pool_runtime_begin(o->global)){
        (void)o->ops->end_add_scope(o->ops->ctx,fallen_key);o->scope_active=false;
        return fail(o,"FallenHero final source dictionary lock");
    }
    if(ok&&*o->serial!=UINT64_MAX){
        o->pool_generation=++*o->serial;o->registering=true;
        ok=marvel_original_global_pool_runtime_register(o->global,&o->pool,o->pool_generation);
        o->registering=false;o->registered=ok;
    }else ok=false;
    bool restored=o->ops->end_add_scope(o->ops->ctx,fallen_key);o->scope_active=false;
    ended=marvel_original_global_pool_runtime_end(o->global);
    return (ok&&restored&&ended)||fail(o,"FallenHero original AddPool Init/registration");
}
bool marvel_fallen_hero_pool_guid_exists(void*u,MarvelCookedGuid id,bool*out)
{
    MarvelFallenHeroPoolOwner*o=u;if(!out||!source_live(o))return false;
    bool found=false;
    for(size_t i=0;i<MARVEL_FALLEN_HERO_POOL_SIZE;i++){
        const MarvelFallenHeroBody*x=o->bodies+i;if(!x->allocated)continue;
        if(!x->allocation||x->owner!=o||memcmp(x->guid.identity,o->source.prefix.id.identity,16))return false;
        found|=!memcmp(x->guid.identity,id.identity,16);
    }
    *out=found;return true;
}
