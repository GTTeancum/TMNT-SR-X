#include "marvel_stage01_class_cinematic_batch.h"
#include <string.h>
static bool fail(MarvelStage01ClassCinematicBatch*b){if(b)b->failed=true;return false;}
static bool efail(MarvelStage01ClassCinematicEntry*e){if(e){e->failed=true;fail(e->owner);}return false;}
static bool live(const MarvelStage01ClassCinematicBatch*b)
{
    const MarvelStage01ClassLocalScope*s=b?b->scope:NULL;
    const MarvelStage01ClassAdmissionProof*p=s?s->proof:NULL;
    return b&&b->prepared&&!b->failed&&s&&s->prepared&&!s->failed&&p&&p->prepared&&!p->failed&&
        p->room.phase==MARVEL_STAGE01_ROOM_CLASS_PROOF&&!p->room.scene_id&&p->room.scene&&!p->room.scene->started&&
        p->room.scene->nativeMembership==&p->room.membership&&!p->room.membership.fault&&
        b->writer&&!b->writer->failed&&b->writer->catalog==p->plan.catalog&&b->programs&&
        b->program_count==MARVEL_STAGE01_CLASS_CINEMATICS&&b->count==MARVEL_STAGE01_CLASS_CINEMATICS&&b->expected>0&&b->expected<=30;
}
static const LvlObject *row(const MarvelStage01ClassAdmissionProof*p,size_t emitted)
{return (const LvlObject*)((const uint8_t*)p->profile.header+p->profile.header->objectsOffset)+emitted;}
static bool section(const MarvelStage01ClassCinematicBatch*b,const MarvelStage01ClassCinematicEntry*e)
{
    const MarvelStage01ClassAdmissionProof*p=b->scope->proof;
    const LvlHeader*h=p->profile.header; const LvlObject*r=e->native_row;
    if(!e||e->owner!=b||e->emitted>=412||r!=row(p,e->emitted)||
       r->kind!=LVL_OBJ_CUTSCENE_PLAYER||r->data<0||(size_t)r->data>=b->count||
       e!=b->entries+r->data||p->joins[e->emitted].native_kind!=OBJ_CUTSCENE||
       p->joins[e->emitted].source_ordinal>=p->plan.catalog->object_count||
       e->source!=b->writer->sections+r->data||e->program!=b->programs+r->data||
       e->source->source.room!=p->plan.catalog||e->source->source.program!=e->program||
       e->source->source.actor_ordinal!=p->joins[e->emitted].source_ordinal||
       memcmp(e->source->source.actor_guid.identity,p->joins[e->emitted].source_guid.identity,16)||
       e->source->cutscene_index!=r->data||p->plan.catalog->objects[e->source->source.actor_ordinal].type!=MARVEL_COOKED_STAGE_CUTSCENE_PLAYER||
       !e->program->prepared||e->program->failed||!e->source->accepted)return false;
    const LvlCutscenePlayer*controllers=(const LvlCutscenePlayer*)((const uint8_t*)h+h->cutscenePlayersOffset);
    const LvlCutscenePlayer*d=controllers+r->data;
    if(d->cutscene!=r->data||d->cutscene<0||(uint32_t)d->cutscene>=h->cutsceneCount)return false;
    const LvlCutscene*c=b->library.cutscenes+d->cutscene;
    if(c->firstCast<0||c->castCount<0||(uint32_t)c->firstCast>h->cutsceneCastCount||
       (uint32_t)c->castCount>h->cutsceneCastCount-(uint32_t)c->firstCast||
       c->firstAction<0||c->actionCount<0||(uint32_t)c->firstAction>h->cutsceneActionCount||
       (uint32_t)c->actionCount>h->cutsceneActionCount-(uint32_t)c->firstAction||
       e->source->first_vo>h->cutsceneVOCount||e->source->vo_count>h->cutsceneVOCount-e->source->first_vo)return false;
    return marvel_stage01_native_cinematic_matches_complete(e->source,c,d,
        b->library.casts+c->firstCast,c->castCount,b->library.actions+c->firstAction,c->actionCount,
        b->library.vos+e->source->first_vo,e->source->vo_count);
}
static bool prepare(MarvelStage01ClassCinematicBatch*b,MarvelStage01ClassLocalScope*s,
    const MarvelStage01CinematicWriter*w,MarvelNYCutProgram*programs,size_t count,const MarvelStage01ClassCinematicOps*ops,const bool*mask,size_t expected)
{
    MarvelStage01ClassAdmissionProof*p=s?s->proof:NULL;
    if(!b||b->prepared||b->failed||!s||!s->prepared||s->failed||!p||!p->prepared||p->failed||p->constructed||
       !p->profile.header||!w||w->failed||!w->conversion||w->catalog!=p->plan.catalog||!w->sections||
       w->count!=30||!programs||count!=30||!ops||!ops->owns_selected_program||!ops->bind_original_operations||
       !ops->owns_original_operations||!ops->retire_original_operations)return fail(b);
    const LvlHeader*h=p->profile.header;
    if(h->cutsceneCount!=30||h->cutscenePlayerCount!=30||h->cutsceneCastCount!=w->cast_count||
       h->cutsceneActionCount!=w->action_count||h->cutsceneVOCount!=w->vo_count||
       h->cutsceneVOCount!=13)return fail(b);
    b->scope=s;b->writer=w;b->programs=programs;b->program_count=count;b->ops=ops;b->count=count;
    b->library=(CutsceneLibrary){.cutscenes=(const LvlCutscene*)((const uint8_t*)h+h->cutscenesOffset),
        .casts=(const LvlCutsceneCast*)((const uint8_t*)h+h->cutsceneCastsOffset),
        .actions=(const LvlCutsceneAction*)((const uint8_t*)h+h->cutsceneActionsOffset),
        .vos=(const LvlCutsceneVO*)((const uint8_t*)h+h->cutsceneVOsOffset)};
    size_t n=0,selected=0;
    for(size_t i=0;i<412;++i){
        const MarvelStage01ActorJoin*j=p->joins+i;
        if(j->native_kind!=OBJ_CUTSCENE){if(mask&&mask[i])return fail(b);continue;}
        const LvlObject*r=row(p,i);
        if(n>=30||r->data!=(int32_t)n||j->packed_data!=r->data||programs[n].initialized||
           programs[n].owner||programs[n].begun||b->entries[n].owner)return fail(b);
        MarvelStage01ClassCinematicEntry*e=b->entries+n;
        e->owner=b;e->source=w->sections+n;e->program=programs+n;e->emitted=i;e->native_row=r;
        b->include_emitted[i]=!mask||mask[i];if(b->include_emitted[i])++selected;
        if(!section(b,e)||!ops->owns_selected_program(ops->ctx,b,e))return fail(b);
        ++n;
    }
    if(n!=30||!expected||expected>30||selected!=expected)return fail(b);
    b->expected=expected;b->explicit_subset=mask!=NULL;b->prepared=true;
    return live(b);
}
bool marvel_stage01_class_cinematics_prepare(MarvelStage01ClassCinematicBatch*b,MarvelStage01ClassLocalScope*s,
    const MarvelStage01CinematicWriter*w,MarvelNYCutProgram*programs,size_t count,const MarvelStage01ClassCinematicOps*ops)
{return prepare(b,s,w,programs,count,ops,NULL,30);}
bool marvel_stage01_class_cinematics_prepare_subset(MarvelStage01ClassCinematicBatch*b,MarvelStage01ClassLocalScope*s,
    const MarvelStage01CinematicWriter*w,MarvelNYCutProgram*programs,size_t count,const MarvelStage01ClassCinematicOps*ops,const bool mask[412],size_t expected)
{return mask&&expected<30&&prepare(b,s,w,programs,count,ops,mask,expected);}
static MarvelStage01ClassCinematicEntry *entry(MarvelStage01ClassCinematicBatch*b,const SceneObject*m)
{
    if(!live(b)||!m)return NULL;
    for(size_t i=0;i<b->count;++i)if(&b->entries[i].controller.proxy.obj==m)return b->entries+i;
    return NULL;
}
bool marvel_stage01_class_cinematic_construct(void*ctx,MarvelStage01ClassAdmissionProof*p,size_t i,const LvlObject*r,SceneObject**out)
{
    MarvelStage01ClassCinematicBatch*b=ctx;
    if(!live(b)||p!=b->scope->proof||!out||i>=412||!b->include_emitted[i]||r!=row(p,i)||
       r->data<0||(size_t)r->data>=b->count)return fail(b);
    MarvelStage01ClassCinematicEntry*e=b->entries+r->data;
    if(e->constructed||e->emitted!=i||!section(b,e)||!b->ops->owns_selected_program(b->ops->ctx,b,e))return efail(e);
    const LvlHeader*h=p->profile.header;
    const LvlCutscenePlayer*controllers=(const LvlCutscenePlayer*)((const uint8_t*)h+h->cutscenePlayersOffset);
    if(!cutscenePlayerSourceShell(&e->controller,controllers+r->data,&b->library,r,p->room.scene))return efail(e);
    e->controller.proxy.blocking=e->source->flags.block_wave_completion;
    e->constructed=true;++b->constructed;*out=&e->controller.proxy.obj;return true;
}
bool marvel_stage01_class_cinematic_owns_shell(void*ctx,const MarvelStage01ClassAdmissionProof*p,
    const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*r,const SceneObject*m)
{
    MarvelStage01ClassCinematicBatch*b=ctx;MarvelStage01ClassCinematicEntry*e=entry(b,m);
    return e&&p==b->scope->proof&&j==p->joins+e->emitted&&a==p->plan.catalog->objects+j->source_ordinal&&
       e->constructed&&!e->failed&&!e->init_attempted&&section(b,e)&&e->native_row==r&&
       e->controller.sourceClassShell&&!e->controller.authoredDriver&&!m->initialized&&m->kind==OBJ_CUTSCENE&&
       e->controller.scene==p->room.scene&&m->index>=0&&m->index<p->room.scene->objectCount&&
       p->room.scene->objects[m->index]==m;
}
static bool actual_member(const MarvelStage01ClassCinematicEntry*e)
{
    const MarvelStage01ClassCinematicBatch*b=e?e->owner:NULL;
    if(!live(b)||e->failed||e->retired||!e->constructed||!section(b,e)||!b->scope->init_active||
       !marvel_stage01_source_registry_class_ready(&b->scope->registry))return false;
    const MarvelStage01ClassAdmissionProof*p=b->scope->proof;
    const MarvelStage01ActorReceipt*r=p->receipts+e->emitted;
    SceneObject*m=NULL;
    return r->actor_id&&(!e->member||e->member==r->actor_id)&&r->admitted_row==e->native_row&&
       marvel_scene_identity_resolve(&p->room.identities,r->actor_id,&m)&&m==&e->controller.proxy.obj&&
       marvel_stage01_class_local_scope_verify_actor_join(b->scope,p->room.scene,e->emitted,e->native_row,m);
}
bool marvel_stage01_class_cinematic_owns_init(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*m)
{
    MarvelStage01ClassCinematicBatch*b=ctx;MarvelStage01ClassCinematicEntry*e=entry(b,m);
    return e&&p==b->scope->proof&&!e->init_attempted&&actual_member(e)&&
        b->ops->owns_selected_program(b->ops->ctx,b,e);
}
static bool find_marker(MarvelStage01ClassCinematicEntry*e)
{
    MarvelStage01ClassCinematicBatch*b=e->owner;const MarvelStage01SourceRegistry*r=&b->scope->registry;
    const MarvelStage01TypedActor*a=b->writer->catalog->objects+e->source->source.actor_ordinal;
    if(!marvel_cooked_string_equals(a->common.name,"IntroCutscene"))return true;
    for(size_t i=0;i<r->count;++i){
        const MarvelStage01SourceRegistryRow*v=r->rows+i;
        if(!v->source||v->source->type!=MARVEL_COOKED_STAGE_CUTSCENE_NODE||
           !marvel_cooked_string_equals(v->source->common.name,"Player0Spawn"))continue;
        const MarvelStage01SourceRegistryRow*again=NULL;
        if(e->marker||!v->body||v->body->kind!=OBJ_MARVEL_CUTSCENE_NODE||!v->member_id||
           !marvel_stage01_source_registry_find_body(r,v->body,&again)||again!=v)return false;
        e->marker=v->member_id;
    }
    return e->marker&&marvel_ny_cut_require_stage01_first_spawn(e->program,e->member,e->marker);
}
static bool operations(const MarvelStage01ClassCinematicEntry*e,const CutscenePlayer*cp)
{
    return e&&cp==&e->controller&&actual_member(e)&&e->member&&e->init_attempted&&
        e->owner->ops->owns_selected_program(e->owner->ops->ctx,e->owner,e)&&
        e->owner->ops->owns_original_operations(e->owner->ops->ctx,e);
}
static bool resolve(void*ctx,CutscenePlayer*cp)
{
    MarvelStage01ClassCinematicEntry*e=ctx;
    if(!operations(e,cp)||e->initialized||!find_marker(e)||
       !marvel_ny_cut_program_init_class_reset(e->program,&e->inner,e->member))return efail(e);
    e->bridge=(MarvelNYCutPlayerBridge){.program=e->program,.inner=&e->inner,.outer=&e->outer};
    e->initialized=true;return true;
}
static bool reset_driver(void*ctx,CutscenePlayer*cp,Scene*s)
{
    MarvelStage01ClassCinematicEntry*e=ctx;
    return (operations(e,cp)&&e->initialized&&e->reset_attempted&&s==cp->scene&&
        e->owner->scope->reset_active&&marvel_ny_cut_player_reset_class_scope(&e->bridge))||efail(e);
}
static bool tick(void*ctx,CutscenePlayer*cp,Scene*s,float dt)
{
    /* This bounded owner never claims a gameplay clock. */
    (void)cp;(void)s;(void)dt;return efail(ctx);
}
static bool start(void*ctx,CutscenePlayer*cp)
{
    (void)cp;return efail(ctx); /* no fabricated source gameplay Start in class scope */
}
static bool playing(void*ctx,const CutscenePlayer*cp)
{
    MarvelStage01ClassCinematicEntry*e=ctx;
    return operations(e,cp)&&e->initialized&&cp->state==MARVEL_NY_CUT_PLAYER_PLAYING&&
        e->program->begun&&!e->program->exhausted;
}
static bool done(void*ctx,const CutscenePlayer*cp)
{
    MarvelStage01ClassCinematicEntry*e=ctx;
    return operations(e,cp)&&e->initialized&&cp->state==MARVEL_NY_CUT_PLAYER_FINISHED;
}
static void retire(void*ctx,CutscenePlayer*cp)
{
    MarvelStage01ClassCinematicEntry*e=ctx;
    if(!e||cp!=&e->controller||e->retired)return;
    e->retired=true;
    e->owner->ops->retire_original_operations(e->owner->ops->ctx,e);
}
bool marvel_stage01_class_cinematic_init(void*ctx,const MarvelStage01ClassAdmissionProof*p,SceneObject*m)
{
    static const CutscenePlayerDriver driver={resolve,reset_driver,tick,start,playing,done,retire};
    MarvelStage01ClassCinematicBatch*b=ctx;MarvelStage01ClassCinematicEntry*e=entry(b,m);
    if(!e||!marvel_stage01_class_cinematic_owns_init(ctx,p,m))return fail(b);
    e->member=p->receipts[e->emitted].actor_id;e->init_attempted=true;
    if(!b->ops->bind_original_operations(b->ops->ctx,e,&e->inner,&e->outer)||
       !b->ops->owns_original_operations(b->ops->ctx,e))return efail(e);
    /* Source ParisObject.Init HasFocus=true, GameObject2d placed/nonpool
     * original AddMessageLinks is empty. Real cast Init follows. */
    e->has_focus=true;
    if(!cutscenePlayerSourceInit(&e->controller,&driver,e)||!e->initialized)return efail(e);
    ++b->initialized;return true;
}
bool marvel_stage01_class_cinematic_verify_init(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*m)
{
    MarvelStage01ClassCinematicBatch*b=ctx;MarvelStage01ClassCinematicEntry*e=entry(b,m);
    return e&&p==b->scope->proof&&operations(e,&e->controller)&&e->has_focus&&e->initialized&&
      m->initialized&&!m->disposed&&e->controller.authoredResolveCount==1&&
      e->controller.authoredOwner==e&&!cutscenePlayerAuthoredFailed(&e->controller)&&
      e->program->initialized&&e->program->owner==e->member;
}
bool marvel_stage01_class_cinematic_reset(void*ctx,const MarvelStage01ClassAdmissionProof*p,SceneObject*m)
{
    MarvelStage01ClassCinematicBatch*b=ctx;MarvelStage01ClassCinematicEntry*e=entry(b,m);
    if(!e||e->reset_attempted||!b->scope->reset_active||!marvel_stage01_class_cinematic_verify_init(ctx,p,m)||
       !m->vt||!m->vt->reset)return fail(b);
    e->reset_attempted=true;m->vt->reset(m,p->room.scene);
    if(cutscenePlayerAuthoredFailed(&e->controller)||!e->bridge.reset_done||e->controller.authoredResetCount!=1)return efail(e);
    e->reset=true;++b->reset;return true;
}
bool marvel_stage01_class_cinematic_verify_reset(void*ctx,const MarvelStage01ClassAdmissionProof*p,const SceneObject*m)
{
    MarvelStage01ClassCinematicBatch*b=ctx;MarvelStage01ClassCinematicEntry*e=entry(b,m);
    return e&&marvel_stage01_class_cinematic_verify_init(ctx,p,m)&&e->reset&&e->bridge.reset_done&&
        !e->bridge.failed&&e->controller.authoredResetCount==1;
}
bool marvel_stage01_class_cinematics_verify(const MarvelStage01ClassCinematicBatch*b)
{
    if(!live(b)||b->constructed!=b->expected||b->initialized!=b->expected||b->reset!=b->expected)return false;
    for(size_t i=0;i<30;++i){
        const MarvelStage01ClassCinematicEntry*e=b->entries+i;
        if(b->include_emitted[e->emitted]){
            if(!marvel_stage01_class_cinematic_verify_reset((void*)b,b->scope->proof,&e->controller.proxy.obj))return false;
        }else if(e->constructed||e->member||e->initialized||e->reset||e->program->initialized||e->program->owner)return false;
    }
    return true;
}

bool marvel_stage01_class_cinematic_set_active(MarvelStage01ClassCinematicBatch*b,SceneObject*m,bool value)
{
    MarvelStage01ClassCinematicEntry*e=entry(b,m);MarvelCommonContext context={0};
    if(!e||!operations(e,&e->controller)||
       !marvel_stage01_product_common_read_context(b->scope->common,&context)||context.editor||
       context.active_scene!=e->controller.scene||context.collision_invalidation_disabled)return fail(b);
    sceneInvalidate(context.active_scene,m); /* original #9421 first */
    m->active=value;return true;
}
bool marvel_stage01_class_cinematic_message35(MarvelStage01ClassCinematicBatch*b,SceneObject*m,int32_t source_message)
{
    MarvelStage01ClassCinematicEntry*e=entry(b,m);
    /* Source #19780 -> #9453 -> #9715; only #11 activates and #18
     * remote pooled despawn, neither reached here. */
    return (e&&source_message==35&&operations(e,&e->controller)&&e->initialized)||fail(b);
}
