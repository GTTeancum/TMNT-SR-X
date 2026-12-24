#include "marvel_stage01_basic_class_frame_preflight.h"
#include "data.h"
#include "marvel_level01_shared_material_owner.h"
#include "marvel_stage01_instanced_group_pool.h"
#ifdef MARVEL_AUTHORED_SCENE_REFRESH_BUILD
#include "marvel_stage01_authored_scene_refresh.h"
#endif
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#ifdef TMNX_XBOX
#include <windows.h>
#endif
#define KEY(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
typedef struct {
    const MarvelStage01BasicClassFrameInput *in;
    MarvelStage01BasicClassFrameRecord *record;
    Scene scene;StageCamera camera;CollisionMap map;
    MarvelStage01ClassAdmissionProof proof;MarvelStage01NativeClassBatch batch;
    MarvelStage01ClassLocalScope local;
    MarvelStage01ProductCommonOwner common;
    MarvelProductCommonHooks common_hooks;
    MarvelStage01CommonRuntimeActor common_storage[64],*extra_common_storage;
    size_t common_capacity;
    MarvelProductCommonLink links[4096];
    MarvelStage01SourceRegistryRow registry_rows[432];
    MarvelOriginalGlobalPoolRuntime pools;MarvelStage01NewspaperProductOwner newspapers;
    MarvelSourceNewGuidOwner guid;MarvelLevel01SourceClassRng rng;
    MarvelLevel01ClassBasicOwner basic;MarvelLevel01ClassBasicOps basic_ops;
    MarvelLevel01ClassDrawReceipts draw;MarvelLevel01ClassDrawReceiptOps draw_ops;
    MarvelParticleFXNative direct[3];
    MarvelLevel01SharedMaterialOwner shared_materials;
    const AnimSet*materials[16],*shadow;
    AnimSet body_views[60],shadow_view;
    StageActor draw_rows[128],*extra_draw_rows;
    size_t draw_capacity;
    MarvelStage01ClassBatchExtra extra;MarvelStage01SoundOps sound;
    uint64_t native_serial,member_serial,thread,source_generation;
    volatile uint32_t newspaper_asset_stage;
    size_t expected_classes,detached_source_clone_capacity,extra_dynamic,extra_dynamic_links;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    MarvelLevel01ClassRendererLease source_renderer;
    MarvelStage01ClassHeroSession hero;
    MarvelLevel01ClassHeroDrawOps hero_draw;
#endif
#if defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD)
    MarvelLevel01TextureResetOwner texture_reset;
#endif
    bool proof_ready,local_ready,unexpected_contact,source_preparing,complete;
} Scope;
static void progress(Scope*s,uint32_t step){s->record->step=step;if(s->in->progress)s->in->progress[0]=step;}
static void actor_progress(Scope*s,uint32_t phase,size_t ordinal)
{if(s&&s->in->progress)s->in->progress[1]=(phase<<16)|(uint32_t)(ordinal+1);}
static bool trouble(Scope*s,const char*why){if(s&&!s->record->failure[0]&&why)snprintf(s->record->failure,sizeof s->record->failure,"%s",why);return false;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool guid_equal(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool class_globals(const void*u,MarvelCookedBytes eng,MarvelCookedBytes game,uint64_t gen)
{
    const Scope*s=u;const MarvelStage01SourceAdmission*a=s?s->in->stage->source:NULL;
    const MarvelNativeAttackOwner*attack=s?marvel_attack_fx_runtime_attack_owner(s->in->attack_fx):NULL;
    return s&&s->source_preparing&&a&&a->admitted&&attack&&marvel_native_attack_owner_still_live(attack)&&
       gen==s->source_generation&&gen==attack->source_generation&&eq(game,attack->settings_source)&&
       a->visits[MARVEL_SOURCE_ENGINE].typed&&a->visits[MARVEL_SOURCE_GAME].typed&&eq(eng,a->visits[MARVEL_SOURCE_ENGINE].decoded)&&eq(game,a->visits[MARVEL_SOURCE_GAME].decoded);
}
static void common_fault(void*u,const SceneObject*b,const char*why){(void)b;(void)trouble(u,why);}
static bool thread(void*u,uint64_t*out)
{
    Scope*s=u;if(!s||!s->source_preparing||!out)return false;
#ifdef TMNX_XBOX
    uint64_t current=(uint64_t)GetCurrentThreadId();if(!current||current!=s->thread)return false;*out=current;return true;
#else
    return false; /* actual guest class proof only, not host fake thread */
#endif
}
static bool guid_exists(void*u,MarvelCookedGuid id,bool*out)
{
    Scope*s=u;if(!s||!out||!marvel_stage01_source_registry_guid_exists(&s->local.registry,id,out))return false;
    if(*out)return true;
    for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++)if(s->newspapers.spawn.members[i].identity&&guid_equal(id,s->newspapers.spawn.members[i].guid)){*out=true;return true;}
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(s->in->joint&&s->in->joint->read_actual_dynamic_guid){
        if(!s->in->joint->read_actual_dynamic_guid(s->in->joint->ctx,id,out))return false;
        if(*out)return true;
    }
#endif
    return !s->in->read_other_source_guid||s->in->read_other_source_guid(s->in->asset_ctx,id,out);
}
static bool sheet_file(void*u,const MarvelNativeArtifactManifest*m,const char*key)
{
    Scope*s=u;if(!s||m!=&s->in->visual->artifacts)return false;
    size_t n=0;void*raw=dataReadFile(key,&n);bool ok=raw&&marvel_native_artifact_verify(m,key,1,raw,n);free(raw);return ok;
}
static bool stage_sheet(void*u,const Stage*stage,size_t i,const char*key,const MarvelNativeArtifactManifest*m)
{
    Scope*s=u;if(!s||!s->in->stage->loaded||stage!=&s->in->stage->stage||i>=s->in->stage->static_sheets||i>=stage->hdr->sheetCount||
       !stage->sheets[i].data||!stage->sheets[i].width||!stage->sheets[i].height||!stage->sheets[i].size||
       strcmp(key,marvel_draw_native_string(stage,stage->sheetNames[i])))return false;
    return sheet_file(s,m,key);
}
static bool static_texture(void*u,const MarvelStage01RoomOwner*r,size_t ordinal,const MarvelStage01TypedActor*a)
{
    Scope*s=u;const MarvelLevel01VisualPackage*k=s?s->in->visual:NULL;
    if(!s||r!=&s->proof.room||!k||!k->accepted||ordinal>=k->catalog->object_count||a!=k->catalog->objects+ordinal||!a->is_texture)return false;
    size_t found=0;for(size_t i=0;i<k->append_count;i++){const MarvelStage01StageAppend*x=k->appends+i;
        if(x->source_ordinal==ordinal){if(x->role!=MARVEL_STAGE_SPRITE||x->index>=s->in->stage->stage.hdr->spriteCount||!guid_equal(x->guid,a->common.id))return false;found++;}}
    return found==1;
}
static bool join(void*u,const Scene*scene,size_t i,const LvlObject*r,const SceneObject*b)
{Scope*s=u;return s&&marvel_stage01_class_local_scope_verify_actor_join(&s->local,scene,i,r,b);}
static bool native_materials(Scope*s)
{
    const MarvelLevel01VisualPackage*k=s->in->visual;
    if(s->in->shared_material_owner){
        if(s->in->resources||!marvel_level01_shared_material_prepare(&s->shared_materials,k,s->in->animations,s->source_generation,sheet_file,s)){
            snprintf(s->record->failure,sizeof s->record->failure,"actual shared material master stage %u index %u",s->shared_materials.stage,s->shared_materials.index);
            return false;
        }
        s->record->shared_materials=(uint32_t)s->shared_materials.material_count+1; /* original Shadow */
        return true;
    }
    if(k->material_count!=16||!s->in->resources||!s->in->resources->admitted)return false;
    for(size_t i=0;i<16;i++){if(s->in->progress)s->in->progress[1]=(uint32_t)(0x100u+i);const MarvelLevel01RetainedMaterial*m=k->materials+i;
        const AnimSet*set=marvel_stage01_native_resource_resolve(s->in->resources,m->key,m->metadata.blob,m->bytes);
        if(!set)return trouble(s,m->key);if(!marvel_native_artifact_verify_anim(&k->artifacts,m->key,set->blob,m->bytes,set,sheet_file,s))return trouble(s,m->key);s->materials[i]=set;}
    if(s->in->progress)s->in->progress[1]=0x200u;const char*shadow="anim/Animations/Shadow/Shadow.anm";size_t n=0;void*raw=dataReadFile(shadow,&n);
    if(!raw||!n){free(raw);return trouble(s,"actual Shadow file read");}
    if(!marvel_native_artifact_verify(&k->artifacts,shadow,0,raw,n)){free(raw);return trouble(s,"actual Shadow file identity");}
    s->shadow=marvel_stage01_native_resource_resolve(s->in->resources,shadow,raw,n);
    if(!s->shadow||memcmp(s->shadow->blob,raw,n)){free(raw);return trouble(s,"actual resident Shadow lookup/extent");}
    free(raw);if(s->in->progress)s->in->progress[1]=0x201u;
    /* Actual independently read source file already authenticated and exact
     * extent/bytes joined to the retained resident native allocation. The
     * native parser's header/view receipt MUST name its own actual blob,
     * not the temporary independent read pointer. */
    if(!marvel_native_artifact_verify_anim(&k->artifacts,shadow,s->shadow->blob,n,s->shadow,sheet_file,s)||s->shadow->hdr->paletteRows)return trouble(s,"actual resident Shadow art/physical sheets");
    s->shadow_view=*s->shadow;s->shadow_view.sharesSheets=true;return animSetPalette(&s->shadow_view,0)||trouble(s,"actual Shadow source palette view");
}
static int material_index(const Scope*s,const MarvelLevel01VisualPackage*k,const MarvelStage01BasicReceipt*r)
{
    if(!s||k!=s->in->visual||!r||r->native_index>=60||r!=k->receipts.basics.receipts+r->native_index)return -1;
    for(size_t i=0;i<16;i++)if(r->material.set==&k->materials[i].metadata&&!strcmp(k->materials[i].key,r->material.canonical_native_key))return (int)i;
    return -1;
}
static int shadow_clip(const AnimSet*a,MarvelCookedBytes n)
{
    if(!a||!a->hdr)return -1;int result=-1;
    for(unsigned i=0;i<a->hdr->animCount;i++){const TanmAnim*x=a->anims+i;
      if(x->name>=a->hdr->stringBytes||!memchr(a->strings+x->name,0,a->hdr->stringBytes-x->name))return -1;
      if(marvel_cooked_string_equals(n,a->strings+x->name)){if(result>=0||x->frameCount!=1)return -1;result=(int)i;}}
    return result;
}
static bool actual_views(void*u,const MarvelLevel01VisualPackage*k,const MarvelStage01BasicReceipt*r,const AnimSet**base,AnimSet**body,AnimSet**blob)
{
    Scope*s=u;int i=material_index(s,k,r);
    if(i<0||!base||!body||!blob||r->clip<0||r->variant<0)return false;
    if(s->in->shared_material_owner){
        bool ok=marvel_level01_shared_material_bind(&s->shared_materials,r,&s->basic.entries[r->native_index].body,base,body,blob);
        s->record->shared_actor_views=(uint32_t)s->shared_materials.view_count;
        if(!ok)snprintf(s->record->failure,sizeof s->record->failure,"actual shared Basic view stage %u index %u",s->shared_materials.stage,s->shared_materials.index);
        return ok;
    }
    if(!s->materials[i])return false;
    const AnimSet*a=s->materials[i];AnimSet*v=s->body_views+r->native_index;
    if(v->blob||r->clip>=a->hdr->animCount||r->variant>=a->hdr->variantCount||
       (r->palette_row<0?a->hdr->paletteRows!=0:r->palette_row>=a->hdr->paletteRows))return false;
    *v=*a;v->sharesSheets=true;if(!animSetPalette(v,r->palette_row<0?0:r->palette_row)||!animRequiredVariantClipReady(v,r->clip,r->variant))return false;
    *base=a;*body=v;*blob=NULL;
    if(k->receipts.basics.records[r->native_index].hasShadow){int c=shadow_clip(&s->shadow_view,r->blob_animation);
       if(c<0||!animRequiredVariantClipReady(&s->shadow_view,(unsigned)c,0))return false;*blob=&s->shadow_view;}
    return true;
}
static bool owns_views(void*u,const MarvelLevel01VisualPackage*k,const MarvelStage01BasicReceipt*r,const AnimSet*base,const AnimSet*body,const AnimSet*blob)
{
    Scope*s=u;int i=material_index(s,k,r);if(i<0)return false;
    if(s->in->shared_material_owner)
        return marvel_level01_shared_material_owns(&s->shared_materials,r,&s->basic.entries[r->native_index].body,base,body,blob);
    if(!base||base!=s->materials[i]||!body||body!=s->body_views+r->native_index||
       body->blob!=base->blob||body->sheets!=base->sheets||!body->sharesSheets||body->paletteRow!=(r->palette_row<0?0:r->palette_row)||
       !animRequiredVariantClipReady((AnimSet*)body,r->clip,r->variant))return false;
    if(k->receipts.basics.records[r->native_index].hasShadow){int c=shadow_clip(blob,r->blob_animation);return blob==&s->shadow_view&&blob->blob==s->shadow->blob&&blob->sheets==s->shadow->sheets&&c>=0&&animRequiredVariantClipReady((AnimSet*)blob,c,0);}
    return !blob;
}
/* Static source sound-ID qualification belongs to the actual accepted
 * original audio catalog, not a fake silent AudioHooks provider. Runtime
 * playback remains native AudioManager-owned and never qualified here. */
static bool source_sound_id(Scope*s,const char*key)
{
    if(!s||!key||!*key||!s->in->audio||!s->in->audio->accepted||
       s->in->audio->generation!=s->source_generation)return false;
    MarvelCookedBytes name={(const uint8_t*)key,strlen(key)};int32_t handle=-1;MarvelOriginalAudioEvent e;
    if(!marvel_original_audio_find_event(s->in->audio,name,false,&handle)||handle<=0||
       !marvel_original_audio_event_by_handle(s->in->audio,handle,&e)||!marvel_cooked_string_equals(e.name,key)||e.kind&1)return false;
    if(gContextLoading&&s->common.class_loading){
        s->record->source_static_sound_id_checks++;
        if(e.plan)s->record->source_static_sound_id_converted++;
    }
    return true;
}
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
static bool common_sound_id(void*u,const MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*origin,const char*key)
{
    Scope*s=u;const MarvelStage01SourceRegistryRow*row=NULL;
    if(!s||!e||!e->character||!a||!origin||a->set!=origin||!gContextLoading||!s->common.class_loading||
       !marvel_stage01_product_common_class_scene_live(&s->common)||
       e!=marvel_stage01_common_runtime_actor(&s->common.common,e->character)||
       !marvel_stage01_source_registry_find_body(&s->local.registry,&e->character->obj,&row)||!row||!row->source||row->pending)
        return false;
    return source_sound_id(s,key);
}
#endif
static bool basic_sound_id(void*u,const BasicAnim*b,const AnimSet*origin,const char*key)
{
    Scope*s=u;if(!s||!b||!origin||b->scene!=&s->scene||b->anim.set!=origin||
       !marvel_stage01_product_common_class_scene_live(&s->common))return false;
    const MarvelStage01SourceRegistryRow*row=NULL;
    return marvel_stage01_source_registry_find_body(&s->local.registry,&b->obj,&row)&&row&&row->source&&!row->pending&&
       (row->source->type==MARVEL_COOKED_STAGE_BASIC_ANIMATED||row->source->type==MARVEL_COOKED_STAGE_BASIC_SHADOW)&&source_sound_id(s,key);
}
static bool owns_rng_scene(void*u,const Scene*scene)
{
    Scope*s=u;MarvelCommonContext c;
    return s&&s->source_preparing&&scene==&s->scene&&s->local.init_active&&
       marvel_stage01_product_common_read_context(&s->common,&c)&&c.active_scene==scene&&
       c.room_generation==s->proof.room.room_generation&&marvel_stage01_source_registry_class_ready(&s->local.registry);
}
static bool owns_rng(void*u,const Scene*scene){Scope*s=u;return s&&marvel_level01_source_class_rng_owns(&s->rng,scene);}
static bool shadow_post(void*u,const Scene*scene,const BasicAnim*b)
{
    Scope*s=u;return s&&s->complete&&s->batch.completed&&scene==&s->scene&&scene->map==&s->map&&!gContextLoading&&!scene->started&&
       b&&b->obj.active&&b->data->hasShadow&&marvel_stage01_source_registry_class_ready(&s->local.registry);
}
static int particle_index(const Scope*s,const SceneObject*b){for(int i=0;i<3;i++)if(b==&s->direct[i].native.obj)return i;return -1;}
static bool particle_live(Scope*s,const SceneObject*b)
{
    int i=particle_index(s,b);SceneObject*found=NULL;
    return i>=0&&marvel_scene_identity_resolve(&s->proof.room.identities,s->proof.receipts[s->in->direct->emitted[i]].actor_id,&found)&&found==b&&
       marvel_stage01_direct_particle_owns(s->in->direct,s->in->direct->rows+i);
}
static bool pending_empty(const MarvelParticleFXNative*p,const Scene*s)
{
    if(!p||!marvel_particle_fx_native_is_live(p)||!p->native.obj.initialized||p->native.obj.disposed||!p->native.systemCount)return false;
    for(size_t i=0;i<p->native.systemCount;i++){const ParticleSystem*x=p->native.systems+i;
       if(x->scene!=s||x->emitterCount||x->particleCount||!x->marvelStartPending)return false;}return true;
}
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
static const MarvelStage01ClassBatchExtra*extra(Scope*s){return s&&s->in->joint?s->in->joint->extra:NULL;}
#endif
static bool construct(void*u,MarvelStage01ClassAdmissionProof*p,size_t emitted,const LvlObject*row,SceneObject**out)
{
    Scope*s=u;if(!s||p!=&s->proof||!row||!out)return false;
    actor_progress(s,3,p->joins[emitted].source_ordinal);
    if(row->kind==LVL_OBJ_BASICANIM)return marvel_level01_class_basic_construct(&s->basic,p,emitted,row,out)||trouble(s,"source Basic shell");
    for(size_t i=0;i<3;i++)if(s->in->direct->emitted[i]==emitted){
      if(!marvel_particle_runtime_prepare_direct_shell(s->in->particles->owner,s->in->direct->rows+i,row->name,s->direct+i))return trouble(s,"source direct particle shell");
      *out=&s->direct[i].native.obj;sceneAdd(p->room.scene,*out);return true;}
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    const MarvelStage01ClassBatchExtra*x=extra(s);
    if(x)return x->construct(x->ctx,p,emitted,row,out)||trouble(s,"actual extra source shell");
#endif
    return trouble(s,"unexpected scoped class constructor");
}
static bool shell(void*u,const MarvelStage01ClassAdmissionProof*p,const MarvelStage01ActorJoin*j,const MarvelStage01TypedActor*a,const LvlObject*row,const SceneObject*b)
{
    Scope*s=u;actor_progress(s,4,j->source_ordinal);if(b->kind==OBJ_BASICANIM)return marvel_level01_class_basic_owns_shell(&s->basic,p,j,a,row,b);
    int i=particle_index(s,b);
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i<0&&extra(s))return extra(s)->owns_shell(extra(s)->ctx,p,j,a,row,b);
#endif
    return i>=0&&p==&s->proof&&j->emitted_index==s->in->direct->emitted[i]&&j->source_ordinal==s->in->direct->ordinal[i]&&
      a==s->in->visual->catalog->objects+j->source_ordinal&&a->type==MARVEL_COOKED_STAGE_PARTICLE_FX&&s->direct[i].source==s->in->direct->rows+i&&
      b->name&&!strcmp(b->name,row->name)&&!b->initialized&&b->index>=0&&b->index<s->scene.objectCount&&s->scene.objects[b->index]==b;
}
static bool init_context(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{Scope*s=u;if(b->kind==OBJ_BASICANIM)return marvel_level01_class_basic_owns_init_context(&s->basic,p,b);
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(particle_index(s,b)<0&&extra(s))return p==&s->proof&&s->local.init_active&&extra(s)->owns_init_context(extra(s)->ctx,p,b);
#endif
    return p==&s->proof&&s->local.init_active&&particle_live(s,b);}
static bool init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    Scope*s=u;const MarvelStage01SourceRegistryRow*r=NULL;if(marvel_stage01_source_registry_find_body(&s->local.registry,b,&r)&&r&&r->source)actor_progress(s,6,(size_t)(r->source-s->in->visual->catalog->objects));
    if(b->kind==OBJ_BASICANIM)return marvel_level01_class_basic_init(&s->basic,p,b)||trouble(s,"source Basic Init/visual receiver");
    int i=particle_index(s,b);
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i<0&&extra(s))return extra(s)->original_init(extra(s)->ctx,p,b)||trouble(s,"actual extra source Init");
#endif
    return (i>=0&&particle_live(s,b)&&marvel_particle_runtime_init_direct(s->in->particles->owner,s->in->direct->rows+i,b->name,&s->scene,s->direct+i))||trouble(s,"source direct ParticleFX.Init");
}
static bool verify_init(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{Scope*s=u;if(b->kind==OBJ_BASICANIM)return marvel_level01_class_basic_verify_init(&s->basic,p,b);int i=particle_index(s,b);
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i<0&&extra(s))return extra(s)->verify_init(extra(s)->ctx,p,b);
#endif
    return i>=0&&p==&s->proof&&particle_live(s,b)&&pending_empty(s->direct+i,&s->scene);}
static void capture_newspaper(Scope*s){s->record->newspaper_asset_stage=s->in->newspaper_progress?*s->in->newspaper_progress:s->newspaper_asset_stage;s->record->newspaper_spawn_step=s->newspapers.spawn.last_step;s->record->newspaper_member=s->newspapers.spawn.last_member;}
static bool reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    Scope*s=u;if(b->kind==OBJ_BASICANIM){actor_progress(s,8,b->marvelSourceOrdinalPlusOne?b->marvelSourceOrdinalPlusOne-1:0);bool ok=marvel_level01_class_basic_reset(&s->basic,p,b);capture_newspaper(s);if(ok)return true;
        for(size_t i=0;i<60;i++){MarvelLevel01ClassBasicEntry*e=s->basic.entries+i;if(&e->body.obj!=b)continue;
            snprintf(s->record->failure,sizeof s->record->failure,"Basic.Reset %u evt%u spawn%u member%u msg%d visual%d clip%d/%d active%d/%d shown%d",e->reset_stage,e->event_stage,s->newspapers.spawn.last_step,(unsigned)s->newspapers.spawn.last_member,animatorMarvelMessageFault(&e->body.anim),e->body.marvelVisualFault,e->body.anim.anim,e->receipt->clip,b->active,b->startActive,e->body.anim.visible);break;}
        return trouble(s,"source Basic.Reset reached event/visual");}
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(particle_index(s,b)<0&&extra(s))return extra(s)->original_reset(extra(s)->ctx,p,b)||trouble(s,"actual extra source Reset");
#endif
    if(!particle_live(s,b)||!b->vt||!b->vt->reset)return trouble(s,"source direct ParticleFX.Reset");b->vt->reset(b,&s->scene);return verify_init(u,p,b);
}
static bool verify_reset(void*u,const MarvelStage01ClassAdmissionProof*p,const SceneObject*b)
{Scope*s=u;if(b->kind==OBJ_BASICANIM)return marvel_level01_class_basic_verify_reset(&s->basic,p,b);
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(particle_index(s,b)<0&&extra(s))return extra(s)->verify_reset(extra(s)->ctx,p,b);
#endif
    return verify_init(u,p,b);}
static void batch_progress(void*u,MarvelStage01ClassBatchPhase phase,size_t emitted,size_t ordinal,bool completed)
{
    Scope*s=u;(void)emitted;
    if(s&&s->in->progress)s->in->progress[1]=((0x10u+(uint32_t)phase)<<16)|(completed?0x8000u:0u)|(ordinal==SIZE_MAX?0u:(uint32_t)(ordinal+1));
}
static bool begin_init(void*u,MarvelStage01ClassAdmissionProof*p)
{
    Scope*s=u;progress(s,3);actor_progress(s,5,0);
    if(!marvel_stage01_class_local_scope_begin_init(&s->local,p))return trouble(s,"source class Active/Loading/registry initial scope");
    if(s->in->progress)s->in->progress[1]=0x50001u;
    if(!marvel_level01_source_class_rng_prepare(&s->rng,&s->scene,&s->guid,s,owns_rng_scene))return trouble(s,"actual source independent class RNG prepare");
    if(s->in->progress)s->in->progress[1]=0x50002u;
#if defined(MARVEL_AUTHORED_TEXTURE_INIT_BUILD) && defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD) && defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD)
    if(s->in->joint&&s->in->joint->run_original_layer_visibility&&
       !marvel_level01_texture_init_begin(&s->texture_reset,&s->local,s->in->visual))
        return trouble(s,"actual forward source Texture.Init begin");
#endif
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(extra(s)){
        /* Every physically admitted selected source class receives its exact
         * authored order only once the true native Scene registry is active.
         * Do not create an ordinal for omitted rows or dynamic members. */
        for(size_t k=0;k<412;k++){
            const MarvelStage01ActorReceipt*r=p->receipts+k;SceneObject*b=NULL;
            if(!r->actor_id)continue;
            if(!marvel_scene_identity_resolve(&p->room.identities,r->actor_id,&b)||!b||
               !marvel_level01_bind_source_actor_order(&s->draw.draw,k,r->admitted_row,b))
                return trouble(s,"actual scoped class original draw order");
        }
        if(extra(s)->begin_init&&!extra(s)->begin_init(extra(s)->ctx,p))return trouble(s,"actual extra source begin Init");
    }
#endif
    return true;
}
static bool begin_reset(void*u,MarvelStage01ClassAdmissionProof*p)
{Scope*s=u;progress(s,4);actor_progress(s,7,0);if(!marvel_stage01_class_local_scope_begin_reset(&s->local,p))return trouble(s,"source class reverse Reset scope");
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(extra(s)&&extra(s)->begin_reset&&!extra(s)->begin_reset(extra(s)->ctx,p))return trouble(s,"actual extra source begin Reset");
#endif
#if defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD) && defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD)
    if(s->in->joint&&s->in->joint->run_original_layer_visibility&&
       !marvel_level01_texture_reset_begin(&s->texture_reset,&s->local,s->in->visual,
          s->in->joint->record_actual_texture_invalidation?(s->in->joint->collision_ctx?s->in->joint->collision_ctx:s->in->joint->ctx):NULL,s->in->joint->record_actual_texture_invalidation))
        return trouble(s,"actual static Texture begin reverse source Reset");
#endif
    return true;}
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
static bool common_animation_can(void*u,const MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*origin,uint32_t kind,int32_t custom,const char*text)
{
    Scope*s=u;const MarvelLevel01JointHeroClassInput*j=s?s->in->joint:NULL;
    return j&&j->animation_can&&j->animation_deliver&&e&&e->runtime==&s->common.common&&
        j->animation_can(j->ctx,e,a,origin,kind,custom,text);
}
static bool common_animation_deliver(void*u,MarvelStage01CommonRuntimeActor*e,const Animator*a,const AnimSet*origin,uint32_t kind,int32_t custom,const char*text)
{
    Scope*s=u;const MarvelLevel01JointHeroClassInput*j=s?s->in->joint:NULL;
    return common_animation_can(u,e,a,origin,kind,custom,text)&&j->animation_deliver(j->ctx,e,a,origin,kind,custom,text);
}
#endif
#ifdef MARVEL_AUTHORED_TEXTURE_INIT_BUILD
static bool before_original_init(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
#if defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD) && defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD)
    Scope*s=u;
    if(s&&s->in->joint&&s->in->joint->run_original_layer_visibility){
        bool ok=marvel_level01_texture_init_before_physical(&s->texture_reset,&s->local,s->in->visual,p,b);
        s->record->original_static_texture_inits=s->texture_reset.init_count;
        return ok||trouble(s,"actual forward source Texture.Init before physical");
    }
#else
    (void)u;(void)p;(void)b;
#endif
    return true;
}
static bool after_original_init(void*u,const MarvelStage01ClassAdmissionProof*p)
{
#if defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD) && defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD)
    Scope*s=u;
    if(s&&s->in->joint&&s->in->joint->run_original_layer_visibility){
        bool ok=marvel_level01_texture_init_finish(&s->texture_reset,&s->local,s->in->visual,p);
        s->record->original_static_texture_inits=s->texture_reset.init_count;
        return ok||trouble(s,"actual source Texture.Init complete");
    }
#else
    (void)u;(void)p;
#endif
    return true;
}
#endif
#ifdef MARVEL_AUTHORED_SCENE_REFRESH_BUILD
static bool before_original_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    Scope*s=u;
#if defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD)
    if(s&&s->in->joint&&s->in->joint->run_original_layer_visibility){
        bool ok=marvel_level01_texture_reset_before_physical(&s->texture_reset,&s->local,s->in->visual,p,b);
        s->record->original_physical_refreshes=s->texture_reset.physical_refreshes;
        s->record->original_static_texture_resets=s->texture_reset.count;
        s->record->original_static_texture_invalidations=s->texture_reset.invalidated_count;
        return ok||trouble(s,"actual reverse source Texture/physical set_Scene and Reset");
    }
#endif
    return (s&&marvel_stage01_class_local_scope_refresh_before_reset(&s->local,p,b))||
       trouble(s,"actual source authored set_Scene before reverse Reset");
}
static bool after_original_reset(void*u,const MarvelStage01ClassAdmissionProof*p)
{
#if defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD)
    Scope*s=u;
    if(s&&s->in->joint&&s->in->joint->run_original_layer_visibility){
        bool ok=marvel_level01_texture_reset_finish(&s->texture_reset,&s->local,s->in->visual,p);
        s->record->original_physical_refreshes=s->texture_reset.physical_refreshes;
        s->record->original_static_texture_resets=s->texture_reset.count;
        s->record->original_static_texture_invalidations=s->texture_reset.invalidated_count;
        return ok||trouble(s,"actual trailing reverse source Texture.Reset");
    }
#else
    (void)u;(void)p;
#endif
    return true;
}
#endif
static bool dynamic(void*u,const MarvelStage01ClassAdmissionProof*p,size_t*out)
{
    Scope*s=u;size_t actual=0,spawned=0;
#ifdef MARVEL_AUTHORED_SCENE_REFRESH_BUILD
    if(s->local.authored_scene_refreshes!=s->expected_classes)return trouble(s,"actual authored source set_Scene refresh census");
#endif
    if(!marvel_stage01_class_local_scope_verify_dynamic(&s->local,p,&actual)||!marvel_stage01_newspaper_product_verify_spawn(&s->newspapers,&spawned)||spawned!=1)return trouble(s,"source dynamic Newspaper Spawn");
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(s->in->joint&&s->in->joint->verify_actual_dynamic&&
       !s->in->joint->verify_actual_dynamic(s->in->joint->ctx,&s->local,&s->extra_dynamic,&s->extra_dynamic_links))
        return trouble(s,"actual extra source dynamic Spawn");
#endif
    if(s->extra_dynamic>432u-s->expected_classes-1u||s->extra_dynamic_links>4095u||
       actual!=spawned+s->extra_dynamic)return trouble(s,"actual dynamic native membership census");
    *out=actual;return true;
}
#if defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD) && defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD)
static bool visibility_actual_postreset(void*u,const MarvelStage01ClassLocalScope*local)
{
    Scope*s=u;const MarvelLevel01JointHeroClassInput*j=s?s->in->joint:NULL;
    return j&&j->run_original_layer_visibility&&local==&s->local&&s->batch.completed&&
      j->owns_original_full_post_reset&&j->owns_original_full_post_reset(j->ctx,local);
}
static bool visibility_actual_particle(void*u,const SceneObject*b,const MarvelParticleFXNative**out)
{
    Scope*s=u;if(!s||!b||!out)return false;
    int index=particle_index(s,b);
    if(index>=0){if(!particle_live(s,b))return false;*out=s->direct+index;return true;}
    const MarvelStage01SourceRegistryRow*r=NULL;
    if(!marvel_stage01_source_registry_find_body(&s->local.registry,b,&r)||!r||!r->external||!r->member_id)return false;
    if(r->external_owner==&s->newspapers.spawn){
        for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){const MarvelStage01NewspaperMember*m=s->newspapers.spawn.members+i;
          if(m->particle&&b==&m->particle->native.obj&&m->spawn_complete&&m->member_id==r->member_id&&
             marvel_particle_fx_native_is_live(m->particle)){*out=m->particle;return true;}}
        return false;
    }
    const MarvelLevel01JointHeroClassInput*j=s->in->joint;
    return j&&j->read_actual_dynamic_particle&&j->read_actual_dynamic_particle(j->ctx,b,out)&&*out&&b==&(*out)->native.obj;
}
#endif
static bool sound_play(void*u,const MarvelStage01SoundTriggerSource*a,int channel)
{Scope*s=u;(void)a;(void)channel;s->unexpected_contact=true;return trouble(s,"unexpected source sound contact during class Reset");}
static bool other_draw(void*u,const Scene*scene,const SceneObject*b,StageActor*out,size_t cap,size_t*written)
{
    Scope*s=u;(void)out;(void)cap;const MarvelStage01SourceRegistryRow*r=NULL;
    if(!s||!s->complete||scene!=&s->scene||!b||!b->active||!b->initialized||b->disposed||!written||
       !marvel_stage01_source_registry_find_body(&s->local.registry,b,&r)||!r)return false;
    *written=0;
    if(r->external){
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
      if(s->in->joint&&s->hero.passed&&s->hero.spawn.body&&b==&s->hero.spawn.body->player.c.obj){
          bool draw=false;if(!cap||!marvel_level01_class_hero_draw_row(&s->hero.spawn,&s->in->stage->stage,scene,b,&s->hero_draw,out,&draw,&s->record->joint_hero_draw))return false;*written=draw?1:0;return true;
      }
#endif
      if(r->external_owner!=&s->newspapers.spawn){
#if defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD) && defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD)
          const MarvelLevel01JointHeroClassInput*j=s->in->joint;const MarvelParticleFXNative*p=NULL;
          if(j&&j->prepare_actual_full_draw&&s->record->original_layer_visibility.completed&&b->kind==OBJ_PARTICLEFX&&
             j->read_actual_dynamic_particle&&j->read_actual_dynamic_particle(j->ctx,b,&p)&&p&&&p->native.obj==b&&pending_empty(p,scene)){
             s->record->pfx_empty_draw++;return true;
          }
#endif
          return false;
      }
      for(size_t i=0;i<MARVEL_NEWSPAPER_POOL_SIZE;i++){const MarvelStage01NewspaperMember*m=s->newspapers.spawn.members+i;
        if(m->particle&&b==&m->particle->native.obj&&m->spawn_complete&&m->member_id==r->member_id&&pending_empty(m->particle,scene)){s->record->pfx_empty_draw++;return true;}}
      return false;
    }
    if(!r->source||!r->native_row||r->pending)return false;
    if(r->source->type==MARVEL_COOKED_STAGE_PARTICLE_FX){int i=particle_index(s,b);if(i<0||!particle_live(s,b)||!pending_empty(s->direct+i,scene))return false;s->record->pfx_empty_draw++;return true;}
    /* Original six plain classes inherit empty GameObject2d.Render,
     * RenderShadow and RenderFlat. WaypointContainer.Render calls base;
     * source editor/debug draw functions are not retail game draw. */
    switch(r->source->type){
      case MARVEL_COOKED_STAGE_PLAYER_SPAWN_POINT:if(b->kind!=OBJ_MARVEL_PLAYER_SPAWN_POINT)return false;break;
      case MARVEL_COOKED_STAGE_ROOM_ENTRANCE:if(b->kind!=OBJ_MARVEL_ROOM_ENTRANCE)return false;break;
      case MARVEL_COOKED_STAGE_WAYPOINTS:if(b->kind!=OBJ_MARVEL_WAYPOINT_CONTAINER)return false;break;
      case MARVEL_COOKED_STAGE_CUTSCENE_NODE:if(b->kind!=OBJ_MARVEL_CUTSCENE_NODE)return false;break;
      case MARVEL_COOKED_STAGE_CURVE:if(b->kind!=OBJ_MARVEL_CURVE_OBJECT)return false;break;
      case MARVEL_COOKED_STAGE_SOUND_TRIGGER:if(b->kind!=OBJ_MARVEL_SOUND_TRIGGER)return false;break;
      default:
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
        if(s->in->joint){
          if(s->in->progress)s->in->progress[1]=0x90000u+(uint32_t)b->marvelSourceOrdinalPlusOne;
          if(s->in->joint->collect_actual_extra_draw(s->in->joint->full_draw_ctx?s->in->joint->full_draw_ctx:s->in->joint->ctx,&s->local,b,out,cap,written))return true;
          snprintf(s->record->failure,sizeof s->record->failure,"actual extra source render ordinal %u kind %u step %u",b->marvelSourceOrdinalPlusOne?b->marvelSourceOrdinalPlusOne-1:UINT32_MAX,(unsigned)b->kind,s->in->joint->extra_draw_progress?*s->in->joint->extra_draw_progress:0);
          return false;
        }
#endif
        return false;
    }
    s->record->plain_no_draw++;return true;
}
static bool owns_draw(void*u,const Scene*scene,const BasicAnim*b,const MarvelStage01BasicReceipt*r)
{Scope*s=u;return s&&marvel_level01_class_basic_owns_draw(&s->basic,scene,b,r);}
static bool prepare(Scope*s)
{
    const MarvelStage01BasicClassFrameInput*i=s->in;const Stage*stage=&i->stage->stage;const MarvelNativeAttackOwner*attack=marvel_attack_fx_runtime_attack_owner(i->attack_fx);
    const MarvelStage01TypedCatalog*c=i->visual->catalog;const MarvelStage01TypedActor*seed=c->objects+15;
    if(!attack||!attack->source_generation||!marvel_native_attack_owner_still_live(attack)||i->particles->owner->source_generation!=attack->source_generation||i->particles->source_generation!=attack->source_generation||seed->type!=MARVEL_COOKED_STAGE_BEATEMUP_CAMERA)return trouble(s,"common original resource generation/camera");
#ifdef TMNX_XBOX
    s->thread=(uint64_t)GetCurrentThreadId();
#endif
    if(!s->thread)return false;
    s->source_generation=attack->source_generation;s->source_preparing=true;s->map=stageCollisionMap(stage);
    cameraInit(&s->camera,stage->path,stage->hdr->pathCount,(float)(stage->hdr->hmWidth*stage->hdr->hmTileSize),(float)(stage->hdr->hmHeight*stage->hdr->hmTileSize),seed->common.x,seed->common.y);
    sceneInit(&s->scene,&s->camera,&s->map,&attack->list);
    const MarvelProductLevelView*v=&i->visual->receipts.profile;
    if(!marvel_stage01_class_proof_prepare(&s->proof,c,&i->stage->source->original,v->header,i->actual_level_extent,stage,i->stage->adopted_bytes,i->stage->static_sheets,&s->scene,attack,i->durable_serial,&s->native_serial,&s->member_serial))return trouble(s,"source native class proof");
    s->proof_ready=true;
    s->expected_classes=121;s->common_capacity=64;s->draw_capacity=128;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint){
        const MarvelLevel01JointHeroClassInput*j=i->joint;const MarvelStage01ClassBatchExtra*x=j->extra;
        if(!j->ctx||!x||!x->construct||!x->owns_shell||!x->owns_init_context||!x->original_init||!x->verify_init||!x->original_reset||!x->verify_reset||
           x->include_basic||x->include_particle||(!x->include_camera&&!x->include_camblocks&&!x->included_count)||
           (!!x->include_emitted!=!!x->included_count)||!j->prepare_actual_classes||!j->finish_actual_classes||
           (!j->lifecycle_only&&!j->collect_actual_extra_draw)||
           (!!j->animation_can!=!!j->animation_deliver)||
           (j->prepare_actual_dynamic&&(!j->verify_actual_dynamic||!j->read_actual_dynamic_guid||(!j->lifecycle_only&&!j->prepare_actual_full_draw)))||
           (j->prepare_actual_full_draw&&(j->lifecycle_only||!j->run_original_layer_visibility||!j->draw_actual_camera_world||!j->collect_actual_extra_draw))||
           (!j->prepare_actual_dynamic&&(j->verify_actual_dynamic||j->read_actual_dynamic_guid||j->animation_can))||
           (!!j->prepare_actual_collision!=!!j->finish_actual_collision)||
           (j->prepare_actual_collision&&(!j->collision_ctx||!j->run_original_layer_visibility||!j->record_actual_texture_invalidation))||
           ((j->bind_actual_attached_hero_collision||j->tick_actual_collision_with_hero)&&
            (!j->attach_hero||!j->prepare_actual_collision||!j->bind_actual_attached_hero_collision))||
           (j->run_original_layer_visibility&&(!j->post_reset_actual_classes||!j->owns_original_full_post_reset||!j->read_actual_dynamic_particle))||
#if !defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) || !defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD) || !defined(MARVEL_AUTHORED_TEXTURE_INIT_BUILD)
           j->run_original_layer_visibility||
#endif
           (j->draw_actual_camera_world&&(j->lifecycle_only||!x->include_camera))||
           (j->present_actual_camera_raw&&!j->draw_actual_camera_world)||
           (j->require_hero_pixels&&(!j->attach_hero||j->lifecycle_only))||
           (j->attach_hero&&(!x->include_camera||!x->included_count||
            (!j->resolve_actual_hero&&(!j->hero_assets||j->hero_assets->animations!=i->animations||!j->canonical_character||!j->actual_template||
             !j->damage||!j->process_generation||!j->durable_allocation||!j->durable_guid||!j->camera)))))
            return trouble(s,"joint actual source provider");
        s->expected_classes+=(x->include_camera?1:0)+x->included_count;
        if(x->include_camblocks)for(size_t k=0;k<c->object_count;k++)if(c->objects[k].type==MARVEL_COOKED_STAGE_CAMERA_BLOCK)s->expected_classes++;
        if(s->expected_classes>412)return false;
        /* Source selected authored masks and actual detached constructor
         * clones have different lifetimes/counts. Boss authored plan
         * supplies the exact 100 real detached templates, not fake Scene
         * members. Optional hero owner adds exactly five source bodies. */
        size_t required=x->included_count+(j->attach_hero?5u:0u),bosses=0;
        for(size_t k=0;k<412;k++)if(x->include_emitted&&x->include_emitted[k]){
            const MarvelStage01TypedActor*a=c->objects+s->proof.joins[k].source_ordinal;
            if(a->type!=MARVEL_COOKED_STAGE_BEETLE)continue;
            MarvelStage01BossPoolPlanRow plan[6];size_t clones=0;
            if(++bosses!=1||!marvel_stage01_boss_pool_plan(c,s->proof.joins[k].source_ordinal,plan,&clones)||clones!=100||
               required>SIZE_MAX-clones)return trouble(s,"actual typed Boss detached pool capacity");
            required+=clones;s->detached_source_clone_capacity+=clones;
        }
        if(required>s->common_capacity){
            s->extra_common_storage=calloc(required,sizeof *s->extra_common_storage);
            if(!s->extra_common_storage)return trouble(s,"actual selected source Character storage");
            s->common_capacity=required;
        }
        /* No physical Scene membership reserved for detached instances.
         * Bounded one-row per actual selected class projection. Future
         * multi-pass source renderer must explicitly satisfy capacity. */
        size_t actor_rows=s->expected_classes+(j->attach_hero?2u:1u);
        if(j->prepare_actual_full_draw){
            /* Source full bounded physical identity count, plus actual
             * nine Pickup flash source passes, no synthetic actors. */
            if(s->expected_classes!=412)return trouble(s,"full draw source authored count");
            actor_rows=432u+9u;
        }
        if(!j->lifecycle_only&&actor_rows>s->draw_capacity){
            s->extra_draw_rows=calloc(actor_rows,sizeof *s->extra_draw_rows);
            if(!s->extra_draw_rows)return trouble(s,"actual selected source render row storage");
            s->draw_capacity=actor_rows;
        }
    }
#endif
    s->common_hooks=(MarvelProductCommonHooks){.ctx=s,.fault=common_fault
#ifdef TMNX_MARVEL_STATIC_SOUND_ID
        ,.animation_sound_qualify=common_sound_id
#endif
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
        ,.animation_can=i->joint&&i->joint->animation_can?common_animation_can:NULL
        ,.animation_deliver=i->joint&&i->joint->animation_deliver?common_animation_deliver:NULL
#endif
    };
    if(!marvel_stage01_product_common_prepare_class_only(&s->common,i->stage->source->visits[MARVEL_SOURCE_ENGINE].decoded,i->stage->source->visits[MARVEL_SOURCE_GAME].decoded,s,class_globals,&s->common_hooks,i->attack_fx,i->particles->owner,i->animations,s->extra_common_storage?s->extra_common_storage:s->common_storage,s->common_capacity,i->durable_serial,s->links,4096))return trouble(s,"actual common source class owner");
    if(!marvel_stage01_class_local_scope_prepare(&s->local,&s->proof,&s->common,s->registry_rows,432,s->expected_classes,i->durable_serial,s,static_texture))return trouble(s,"actual local Scene scope");
    s->local_ready=true;
    if(!marvel_original_global_pool_runtime_prepare(&s->pools,i->attack_fx,i->particles->owner,s->source_generation,s,thread,NULL))return trouble(s,"actual original global pool dictionary");
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint){
        if(i->joint->extra->include_camera){
            if(!i->joint->prepare_actual_renderer||!marvel_level01_class_renderer_prepare(&s->source_renderer,&s->local))
                return trouble(s,"actual original logical Renderer allocation");
        }else if(i->joint->prepare_actual_renderer)return trouble(s,"unexpected unselected source camera Renderer");
        if(!i->joint->prepare_actual_classes(i->joint->ctx,&s->local,&s->pools))return trouble(s,"actual same Scene camera/controller owners");
        if(i->joint->extra->include_camera&&
           !i->joint->prepare_actual_renderer(i->joint->ctx,&s->local,&s->source_renderer))
            return trouble(s,"actual original logical Renderer owner");
    }
#endif
    s->guid=(MarvelSourceNewGuidOwner){s->local.token,i->durable_serial,s,guid_exists};
    if(!marvel_stage01_newspaper_product_prepare(&s->newspapers,&s->local.registry,&s->common,&s->pools,&s->guid,i->animations,i->newspaper_actor,i->newspaper_project,s->source_generation,i->durable_serial,i->asset_ctx,i->owns_newspaper_asset,&s->local,marvel_stage01_class_local_scope_visible_rect))return trouble(s,"original Newspaper product owner");
    s->newspapers.spawn.particles.guest_progress=i->newspaper_progress?i->newspaper_progress:&s->newspaper_asset_stage;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint&&i->joint->prepare_actual_dynamic&&
       !i->joint->prepare_actual_dynamic(i->joint->ctx,&s->local,&s->pools,&s->guid))
        return trouble(s,"actual extra original dynamic source owner");
#endif
    if(!native_materials(s))return trouble(s,"actual native palette/Blob/sheeter resource receipt");
    s->draw_ops=(MarvelLevel01ClassDrawReceiptOps){s,stage_sheet,join};
    s->basic_ops=(MarvelLevel01ClassBasicOps){.ctx=s,.actual_views=actual_views,.owns_actual_views=owns_views,.owns_actual_source_rng=owns_rng,.qualify_actual_sound=basic_sound_id,.owns_source_shadow_posttick=shadow_post};
    if(!marvel_level01_class_draw_receipts_prepare(&s->draw,&s->proof,i->visual,&s->basic,&s->draw_ops)||
       !marvel_level01_class_basic_prepare(&s->basic,&s->proof,i->visual,&s->local.registry,&s->common,&s->draw.draw,&s->basic_ops)||
       !marvel_level01_class_basic_bind_spawn(&s->basic,marvel_stage01_newspaper_product_spawn_ops(&s->newspapers)))return trouble(s,"actual Basic class visual+typed spawn receiver");
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint&&i->joint->prepare_actual_cinematics&&
       !i->joint->prepare_actual_cinematics(i->joint->ctx,&s->local,&s->basic))return trouble(s,"actual same Scene original cinematic cast owner");
#endif
    MarvelStage01DirectParticlePreflight*d=i->direct;
    if(i->particles->owner->direct_count||i->particles->owner->scene_source_owner!=d||d->source!=i->stage->source||d->catalog!=c||*i->durable_serial==UINT64_MAX)return trouble(s,"source exact direct particle authority");
    d->source_owner=++*i->durable_serial;d->profile=&s->proof.profile;d->qualifies=true;
    for(unsigned j=0;j<3;j++){const MarvelStage01TypedActor*a=c->objects+d->ordinal[j];if(!marvel_particle_fx_source_read(&a->common,a->accepted_tail,s->source_generation,d->source_owner,d->rows+j))return trouble(s,"source direct particle rows");}
    for(size_t j=0;j<c->object_count;j++)if(c->objects[j].type==MARVEL_COOKED_STAGE_SOUND_TRIGGER){MarvelStage01SoundTriggerSource sound={0};int32_t handle=-1;if(!marvel_stage01_sound_trigger_source(c,j,&sound)||!marvel_original_audio_find_event(i->audio,sound.sound,false,&handle)||handle<0)return trouble(s,"original SoundID class source");}
    s->sound=(MarvelStage01SoundOps){.ctx=s,.play_original_sound=sound_play};
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint&&i->joint->prepare_actual_collision&&
       !i->joint->prepare_actual_collision(i->joint->collision_ctx,&s->local,&s->sound,&s->newspapers))
        return trouble(s,"actual source CollisionManager logical owner");
#endif
    s->extra=(MarvelStage01ClassBatchExtra){.ctx=s,.include_basic=true,.include_particle=true,.construct=construct,.owns_shell=shell,.owns_init_context=init_context,
       .original_init=init,.verify_init=verify_init,.original_reset=reset,.verify_reset=verify_reset,.begin_init=begin_init,.begin_reset=begin_reset,
#ifdef MARVEL_AUTHORED_TEXTURE_INIT_BUILD
       .before_original_init=before_original_init,.after_original_init=after_original_init,
#endif
#ifdef MARVEL_AUTHORED_SCENE_REFRESH_BUILD
       .before_original_reset=before_original_reset,.after_original_reset=after_original_reset,
#endif
       .verify_dynamic=dynamic,.progress=batch_progress};
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(extra(s)){s->extra.include_camera=extra(s)->include_camera;s->extra.include_camblocks=extra(s)->include_camblocks;
        s->extra.include_emitted=extra(s)->include_emitted;s->extra.included_count=extra(s)->included_count;}
#endif
    return true;
}
bool marvel_stage01_basic_class_frame_preflight(MarvelStage01BasicClassFrameRecord*out,const MarvelStage01BasicClassFrameInput*i)
{
    if(!out||out->step||!i||!i->stage||!i->stage->loaded||!i->stage->source||!i->visual||!i->visual->accepted||i->visual->source!=i->stage->source||
       !i->actual_level_extent||(i->shared_material_owner?i->resources!=NULL:(!i->resources||!i->resources->admitted))||!i->attack_fx||!i->particles||!i->particles->pool_live||!i->direct||!i->direct->accepted||i->direct->qualifies||
       !i->animations||!i->audio||!i->audio->accepted||!i->newspaper_actor.data||!i->newspaper_project.data||!i->asset_ctx||!i->owns_newspaper_asset||!i->durable_serial||!i->target)return false;
    Scope*s=calloc(1,sizeof *s);if(!s)return false;s->in=i;s->record=out;progress(s,1);
    if(!prepare(s))goto fail;progress(s,2);
    bool complete=marvel_stage01_native_class_batch_run(&s->batch,&s->proof,&s->sound,&s->extra);
    out->plain=s->batch.plain_count;out->basics=s->batch.basics;out->particles=s->batch.particles;out->constructed=s->batch.constructed;
    out->initialized=s->batch.initialized;out->reset=s->batch.reset;out->dynamic=s->batch.dynamic;
    out->source_random_draws=(uint32_t)s->rng.draws;out->basic_random_draws=(uint32_t)s->rng.basic_reset_draws;
    if(!complete||s->unexpected_contact||s->batch.basics!=60||s->basic.inits!=60||s->basic.resets!=60||s->rng.basic_reset_draws!=59||
       s->batch.constructed!=s->expected_classes||s->batch.initialized!=s->expected_classes||s->batch.reset!=s->expected_classes||s->batch.dynamic!=1+s->extra_dynamic||s->scene.objectCount!=(int)(s->expected_classes+1+s->extra_dynamic)||s->rng.failed)goto fail;
    for(size_t j=0;j<MARVEL_NEWSPAPER_POOL_SIZE;j++)if(s->newspapers.spawn.members[j].identity)out->newspaper_pool_members++;
    for(size_t j=0;j<s->common.link_count;j++)if(s->common.links[j].message==18&&!s->common.links[j].actor)out->source_message18_links++;
    if(out->newspaper_pool_members!=5||out->source_message18_links!=1+s->extra_dynamic_links)goto fail;
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint&&i->joint->post_reset_actual_classes&&
       !i->joint->post_reset_actual_classes(i->joint->ctx,&s->local)){
        trouble(s,"actual selected source PostReset scope");goto fail;}
#endif
#if defined(MARVEL_JOINT_HERO_CLASS_FRAME_BUILD) && defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD)
    if(i->joint&&i->joint->run_original_layer_visibility){
        out->original_physical_refreshes=s->texture_reset.physical_refreshes;
        out->original_static_texture_resets=s->texture_reset.count;
        out->original_static_texture_invalidations=s->texture_reset.invalidated_count;
        const MarvelLevel01FullVisibilityOps ops={s,visibility_actual_postreset,visibility_actual_particle};
        if(!marvel_level01_full_visibility(&s->local,i->visual,&s->batch,&s->texture_reset,&s->basic,&ops,&out->original_layer_visibility)){
            trouble(s,"original full GameObjectLayer.Reset final visibility");goto fail;
        }
        if(i->joint->finish_actual_collision&&
           !i->joint->finish_actual_collision(i->joint->collision_ctx,&s->local,&out->original_layer_visibility)){
            trouble(s,"actual source CollisionManager.Reset after full layer visibility");goto fail;}
    }
#endif
    if(!marvel_stage01_class_local_scope_restore_loading(&s->local))goto fail;
    out->actual_class_lifecycle=true;s->complete=true;progress(s,5);
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint){
        const MarvelLevel01JointHeroClassInput*j=i->joint;
        out->selected_extra=s->batch.selected_extra+s->batch.cameras+s->batch.camblocks;
        if(!j->finish_actual_classes(j->ctx,&s->local))goto fail;
#if defined(MARVEL_FULL_LAYER_VISIBILITY_BUILD) && defined(MARVEL_AUTHORED_SCENE_REFRESH_BUILD)
        if(j->prepare_actual_full_draw&&(!out->original_layer_visibility.completed||
           !j->prepare_actual_full_draw(j->full_draw_ctx?j->full_draw_ctx:j->ctx,&s->local,&out->original_layer_visibility))){
            trouble(s,"full source draw actual visibility/material owner");goto fail;
        }
#else
        if(j->prepare_actual_full_draw)goto fail;
#endif
        out->detached_source_clone_capacity=s->detached_source_clone_capacity;
        if(j->attach_hero){
            MarvelLevel01JointHeroAttachReceipt receipt={j->hero_assets,j->canonical_character,j->actual_template,
                 j->damage,j->process_generation,j->durable_allocation,j->durable_guid,j->camera,NULL};
            if(j->resolve_actual_hero&&!j->resolve_actual_hero(j->hero_attach_ctx?j->hero_attach_ctx:j->ctx,&s->local,&receipt)){
                trouble(s,"actual late source camera/hero/peer lease");goto fail;
            }
            if(!receipt.assets||receipt.assets->animations!=i->animations||!receipt.canonical_character||!receipt.actual_template||
               !receipt.damage||!receipt.process_generation||!receipt.durable_allocation||!receipt.durable_guid||!receipt.camera||
               (s->detached_source_clone_capacity&&!receipt.peer_guids)){
                trouble(s,"actual same original hero material/peer owner");goto fail;
            }
            s->hero.progress=j->hero_progress;
            bool attached=false;
#ifdef MARVEL_JOINT_HERO_PEER_BUILD
            if(receipt.peer_guids)
                attached=marvel_stage01_class_hero_session_run_with_peers(&s->hero,&s->local,receipt.assets,receipt.canonical_character,receipt.actual_template,
                    receipt.damage,receipt.process_generation,receipt.camera,receipt.peer_guids,receipt.durable_allocation,receipt.durable_guid);
            else
#endif
            if(!receipt.peer_guids)
                attached=marvel_stage01_class_hero_session_run(&s->hero,&s->local,receipt.assets,receipt.canonical_character,receipt.actual_template,
                    receipt.damage,receipt.process_generation,receipt.camera,receipt.durable_allocation,receipt.durable_guid);
            if(!attached||s->scene.objectCount!=(int)(s->expected_classes+2+s->extra_dynamic)){
                trouble(s,s->hero.failure[0]?s->hero.failure:"actual joint source hero SpawnObject");goto fail;
            }
            out->hero_initialized=s->hero.actual_initialized;out->joint_hero_attached=s->hero.spawn.complete;
            if(j->bind_actual_attached_hero_collision&&
               !j->bind_actual_attached_hero_collision(j->collision_ctx,&s->local,&s->hero)){
                trouble(s,"actual attached Player collision lifetime");goto fail;}
            if(j->tick_actual_collision_with_hero&&
               !j->tick_actual_collision_with_hero(j->collision_ctx,&s->local,&s->hero)){
                trouble(s,"actual scoped source CollisionManager.Tick with attached Player");goto fail;}

            /* Explicit zero-time source class observation after actual Reset;
             * genuine Player.PostTick, not direct shadow-only callback. */
            if(!marvel_stage01_class_hero_session_posttick(&s->hero,&s->scene,0.f))goto fail;
            out->hero_posttick_visits=s->hero.actual_hero_posttick_visits;
            s->hero_draw=(MarvelLevel01ClassHeroDrawOps){.ctx=&s->hero,.read_actual_source_render_state=marvel_stage01_class_hero_render_state};
        }
        if(j->lifecycle_only){out->retained_joint=s;out->accepted=true;progress(s,8);return true;}
    }
#endif
    for(size_t j=0;j<60;j++){BasicAnim*b=&s->basic.entries[j].body;if(b->obj.active&&b->data->hasShadow){
        if(!marvel_level01_class_basic_shadow_posttick(&s->basic,b))goto fail;out->shadow_posttick++;}}
    MarvelLevel01ScopedBasicDrawOps draw={.ctx=s,.owns_initialized_source_basic=owns_draw,.collect_actual_other=other_draw};
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint){
      draw.compare_actual_enemies=i->joint->compare_actual_enemies;
      if(i->joint->attach_hero)draw.actual_attached_hero=&s->hero.spawn.body->player.c.obj;
      if(i->joint->attach_hero&&(i->joint->require_hero_pixels||(!i->joint->resolve_actual_hero&&!i->joint->draw_actual_camera_world)))
          draw.required_actual_hero=draw.actual_attached_hero;
      if(i->joint->draw_actual_camera_world){draw.source_camera_renderer=&s->source_renderer;draw.present_source_camera_raw=i->joint->present_actual_camera_raw;}
    }
#endif
    if(!marvel_level01_scoped_basic_draw(&out->draw,&s->draw.draw,(const LvlObject*)((const uint8_t*)s->proof.profile.header+s->proof.profile.header->objectsOffset),412,&draw,i->target,s->extra_draw_rows?s->extra_draw_rows:s->draw_rows,s->draw_capacity))goto fail;
    progress(s,6);
#ifdef MARVEL_JOINT_HERO_CLASS_FRAME_BUILD
    if(i->joint){out->retained_joint=s;out->accepted=true;progress(s,8);return true;}
#endif
    /* Preserve actual guest screenshot. Retire true dynamic Newspaper
     * before physical scene members; no use of stock pooled cleanup. */
    if(!marvel_stage01_newspaper_product_retire_local(&s->newspapers)||!marvel_level01_source_class_rng_retire(&s->rng))goto fail;
    while(s->scene.objectCount>0)sceneRemoveObject(&s->scene,s->scene.objects[s->scene.objectCount-1]);
    for(size_t j=0;j<3;j++)if(s->direct[j].initialized&&!marvel_particle_runtime_release_direct_detached(i->particles->owner,s->direct+j))goto fail;
    if(!marvel_stage01_class_proof_revoke(&s->proof)||i->particles->owner->direct_count)goto fail;
    if(i->shared_material_owner&&(!out->draw.drawn||!marvel_level01_shared_material_retire(&s->shared_materials,&s->scene,&s->proof,true)))goto fail;
    for(size_t j=0;j<60;j++)i->stage->stage.animLive[j]=false;
    i->direct->qualifies=false;i->direct->profile=NULL;s->source_preparing=false;out->retired=true;out->accepted=true;progress(s,7);free(s->extra_draw_rows);free(s->extra_common_storage);free(s);return true;
fail:
    /* A partial real source allocation is not silently reset or freed
     * under still-registered native callbacks; leave inspected diagnostic
     * scope pinned for caller/process to retire, with progress/failure. */
    if(!out->failure[0])trouble(s,"scoped native class frame gate");
    if(s->local.entered_loading)marvel_stage01_class_local_scope_restore_loading(&s->local);
    out->pinned_failure=s;return false;
}
