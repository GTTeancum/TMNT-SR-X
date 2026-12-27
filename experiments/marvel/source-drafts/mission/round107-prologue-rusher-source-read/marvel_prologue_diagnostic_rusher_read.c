#include "marvel_prologue_diagnostic_rusher.h"
#include "marvel_source_sha256.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
static bool bytes(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool guid(MarvelCookedGuid a,MarvelCookedGuid b){return !memcmp(a.identity,b.identity,16);}
static bool reader_type(const MarvelOriginalBinaryReader*r,uint64_t id,unsigned type,unsigned assembly,unsigned target){
 return r&&id&&r->identity==id&&r->constructed&&r->source&&r->source->type_def==type&&
 r->linked_assembly==assembly&&r->linked_type_def==target&&r->linked_type_cached&&
 r->reader_type.assembly==3&&r->reader_type.type_def==type&&r->linked_type.assembly==assembly&&r->linked_type.type_def==target;
}
static bool current(MarvelDiagnosticRusher*r,MarvelDiagnosticRusherReadPhase p){
 if(!r||r->failed||!r->base_ctor_done||!r->ops||!r->read.ops||r->read.failed||r->read.ops!=r->ops->read||
    !r->read.ops->owns||!r->layer||!r->data||r->data->game_object||r->data->character||r->layer->failed||
    r->native.c.obj.initialized||!r->native.c.obj.disposed||r->native.c.scene||r->native.data||
    !r->layer->diagnostic||r->layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT||r->layer->emitted!=10||
    r->layer->constructing_row!=r->typed||r->layer->stage_owner||r->layer->stage_ticket||r->layer->scene_id||
    !reader_type(r->read.actor_reader,r->read.actor_reader_id,56,1,327)||
    !marvel_prologue_diagnostic_enemy_ctor_owns_complete(r)||
    !r->ops->owns(r->ops->ctx,r,r->phase)||!r->ops->owns_native(r->ops->ctx,r,r->data->incarnation))return false;
 r->read.phase=p;return r->read.ops->owns(r->read.ops->ctx,r,&r->read,p);
}
static bool stop(MarvelDiagnosticRusher*r){
 if(r&&!r->read.failed){r->read.blocked=r->read.phase;r->read.failed=true;}return false;
}
static bool part(MarvelDiagnosticRusher*r,MarvelDiagnosticRusherReadPart k,const void*x,size_t n){
 MarvelDiagnosticRusherRead*d=&r->read;
 if(!current(r,d->phase)||k!=(MarvelDiagnosticRusherReadPart)(d->part_count+1)||k>MDRR_PRIORITY_ID||!x||!n||
   !d->ops->retain_part||!d->ops->owns_part||d->ids[k]||
   !d->ops->retain_part(d->ops->ctx,r,d,k,x,n,&d->ids[k])||!d->ids[k]||d->ids[k]==r->data->incarnation||
   !d->ops->owns_part(d->ops->ctx,r,d,k,x,n,d->ids[k]))return false;
 for(unsigned i=1;i<=RDR_EXPLODE_SOUND;++i)if(x==r->part_ptr[i]||d->ids[k]==r->part_ids[i])return false;
 for(unsigned i=1;i<=r->enemy_ctor.part_count;++i)if(x==r->enemy_ctor.parts[i]||d->ids[k]==r->enemy_ctor.ids[i])return false;
 for(unsigned i=1;i<k;++i)if(x==d->parts[i]||d->ids[k]==d->ids[i])return false;
 d->parts[k]=x;d->sizes[k]=n;++d->part_count;return true;
}
static bool held(MarvelDiagnosticRusher*r){
 MarvelDiagnosticRusherRead*d=&r->read;
 if(d->part_count>MDRR_PRIORITY_ID)return false;
 for(unsigned i=1;i<=d->part_count;++i)if(!d->ids[i]||!d->parts[i]||!d->sizes[i]||
    !d->ops->owns_part(d->ops->ctx,r,d,i,d->parts[i],d->sizes[i],d->ids[i]))return false;
 return true;
}
static bool animator(MarvelDiagnosticRusher*r){
 MarvelDiagnosticCharacterCtor*c=&r->enemy_ctor.character;const Animator*a=NULL;uint64_t id=0;
 return c->stored_animator==&c->animator&&c->animator.native==&r->native.c.anim&&
    r->ops->source_animator&&r->ops->source_animator(r->ops->ctx,r,&a,&id)&&a==&r->native.c.anim&&
    id==r->enemy_ctor.ids[MDEC_CHAR_ANIMATOR]&&id&&a==r->animator&&id==r->animator_identity;
}
static bool context(MarvelDiagnosticRusher*r,MarvelDiagnosticRusherReadContextVisit v,MarvelProductContextSnapshot*out){
 MarvelDiagnosticRusherRead*d=&r->read;
 if(!current(r,d->phase)||v!=(MarvelDiagnosticRusherReadContextVisit)(d->context_visits+1)||
   !d->ops->read_context||!d->ops->read_context(d->ops->ctx,r,d,v,out)||!out->manager||!out->generation||
   !out->context||!out->ticket||out->worker||out->worker_alive||out->kind!=MARVEL_BOOT_MAIN||
   out->loading||out->loading_state!=5||!out->actual_source_object||out->exiting)return false;
 ++d->context_visits;return true;
}
static void priority_set(MarvelDiagnosticCharacterPriority*p,MarvelCookedBytes id){
 /* Original #18610 cached/info invalidation, base String setter #9673
    then extra ID; #9158 nonnull ID branch, #9683 literal no-op. */
 p->cached=false;p->info=NULL;p->id=id;++p->visits.set_id;p->visits.id_notices+=2;
 ++p->visits.is_empty_notices;p->visits.literal_tail+=3;
}
bool marvel_prologue_diagnostic_rusher_read_base(MarvelDiagnosticRusher*r){
 if(!r||r->phase!=RDR_GAMEOBJECT_READ||!current(r,MDRR_BEGIN)||!animator(r))return false;
 MarvelDiagnosticRusherRead*d=&r->read;MarvelDiagnosticCharacterCtor*c=&r->enemy_ctor.character;Character*n=&r->native.c;
 const MarvelCookedObjectPrefix*a=&r->typed->common;MarvelCookedReader b={.bytes=r->typed->accepted_tail.bytes};
 uintptr_t raw=(uintptr_t)b.bytes.data,src=(uintptr_t)r->layer->catalog->accepted_scene.data;
 if(d->begin_reads||!d->ops->read_scope||!d->ops->read_scope(d->ops->ctx,r,d,&d->scope)||d->scope!=3||
   raw<src||raw-src<4||raw-src>r->layer->catalog->accepted_scene.size||b.bytes.size>r->layer->catalog->accepted_scene.size-(raw-src))return stop(r);
 /* #2288 invokes actual ParisObject.BeginRead #9723 via #10519.
    Actual serialized length stored with its 4-byte prefix before row payload. */
 MarvelCookedReader length={.bytes={(const uint8_t*)raw-4,4}};int32_t stored=0;
 if(!marvel_cooked_i32(&length,&stored)||stored<4||(size_t)stored!=b.bytes.size+4)return stop(r);
 d->stored_size=(unsigned)stored;c->object.saved_scope=d->scope;++d->begin_reads;
 /* #2285 original InstanceProperties setter #9696 literal comma char[],
    String.Split returns actual array, then actual HashSet replacement.
    Use immutable exact cooked strings, no fake source authored names. */
 MarvelCookedBytes props={0};
 if(!current(r,MDRR_PROPERTIES)||!marvel_cooked_string(&b,&props)||!bytes(props,a->instance_properties)||
    !part(r,MDRR_SPLIT_SEPARATOR,d->separator,sizeof d->separator))return stop(r);
 d->separator[0]=',';
 if(!part(r,MDRR_SPLIT_ARRAY,d->split,sizeof d->split))return stop(r);
 size_t start=0;for(size_t i=0;i<=props.size;++i)if(i==props.size||props.data[i]==','){
  if(i==start||d->split_count>=7)return stop(r);
  d->split[d->split_count++]=(MarvelCookedBytes){props.data+start,i-start};start=i+1;
 }
 if(d->split_count!=7||!part(r,MDRR_PROPERTIES_SET,&d->properties,sizeof d->properties))return stop(r);
 for(unsigned i=0;i<7;++i){
  for(unsigned j=0;j<i;++j)if(bytes(d->split[i],d->split[j]))return stop(r);
  d->properties.values[d->properties.count++]=d->split[i];
 }
 c->object.stored_properties=&d->properties;
 int32_t count=-1;
 if(!current(r,MDRR_CHILDREN)||!marvel_cooked_i32(&b,&count)||count)return stop(r);
 d->children=0; /* no nested child reads/get_Children when original count0 */
 if(!current(r,MDRR_ID)||!marvel_cooked_guid(&b,&d->id)||!guid(d->id,a->id))return stop(r);
 d->source_ctor_id=c->object.ctor_guid;
 /* #9345 Unregister(true) then Register(authored) #9557/#9556.
    Actual Scene=null so no Registry call, explicit empty then two
    authored ID stores. Retain actual ctor GUID proof separately. */
 if(c->object.source_scene||n->scene||!guid(c->object.source_id,d->source_ctor_id))return stop(r);
 ++d->unregister_visits;c->object.source_id=(MarvelCookedGuid){{0}};++d->id_stores;
 ++d->register_visits;c->object.source_id=d->id;++d->id_stores;c->object.source_id=d->id;++d->id_stores;
 if(!current(r,MDRR_NAME)||!marvel_cooked_string(&b,&d->raw_name)||!bytes(d->raw_name,a->name)||d->raw_name.size>=sizeof d->name)return stop(r);
 memcpy(d->name,d->raw_name.data,d->raw_name.size);d->name[d->raw_name.size]=0;n->obj.name=d->name;++d->name_setters;
 float x,y,z;
 if(!current(r,MDRR_POSITION)||!marvel_cooked_f32(&b,&x)||!marvel_cooked_f32(&b,&y)||!marvel_cooked_f32(&b,&z)||
    x!=a->x||y!=a->y||z!=a->z||!animator(r)||c->body_component)return stop(r);
 /* Actual Enemy#7193 -> Character#5173 -> Actor#9030 ->
    Animated#17732 -> source #9385 GameObject2d position/dirty/initial.
    Then same Animator.SetPosition(Position+AnimationOffset), null
    BodyComponent; Character actual Shadow position/floor=0 from null
    body, overlay/equipment sources null. Enemy independent static
    ContextManager.Singleton/EditorMode even if _spawner null. */
 Vec3 p={x,y,z};
 if(n->obj.pos.x!=x||n->obj.pos.y!=y||n->obj.pos.z!=z){n->obj.pos=p;c->object.dirty=true;}
 if(!n->obj.initialized)n->obj.initialPos=p;++d->position_setters;
 c->animator.position[0]=x+c->animation_offset.x;c->animator.position[1]=y+c->animation_offset.y;++d->animator_position_getters;
 ++d->null_body_getters;
 if(c->stored_shadow!=&c->shadow)return stop(r);
 c->shadow.position[0]=x;c->shadow.position[1]=y;c->shadow.position[2]=z;++d->shadow_position_setters;
 ++d->null_body_getters;c->shadow.floor=0;
 if(c->shadow_equipment||c->overlay||c->equipment_overlay)return stop(r);
 MarvelProductContextSnapshot s={0};bool editor=true;
 if(!context(r,MDRRC_POSITION,&s)||!d->ops->read_editor||!d->ops->read_editor(d->ops->ctx,r,d,&editor)||editor||s.editor)return stop(r);
 ++d->editor_visits;
 if(!current(r,MDRR_PRIORITY_READER)||!marvel_cooked_string(&b,&d->priority_tag)||
    !marvel_cooked_string_equals(d->priority_tag,"ParisSerializer.RenderPriorityIDReadWriter")||
    !d->ops->read_priority_reader||!d->ops->read_priority_reader(d->ops->ctx,r,d,d->priority_tag,&d->priority_reader,&d->priority_reader_id)||
    !reader_type(d->priority_reader,d->priority_reader_id,289,2,2955))return stop(r);
 if(!current(r,MDRR_PRIORITY_CTOR)||!part(r,MDRR_PRIORITY_ID,&d->priority,sizeof d->priority))return stop(r);
 static const uint8_t empty[]="";priority_set(&d->priority,(MarvelCookedBytes){empty,0});++d->priority_ctor_visits;
 /* #1715 -> #1913 -> BinaryReadWriter.Read #10519, virtual BeginRead
    base literal no-op for this non-ParisObject type, actual string
    setter and base EndRead then field replacement. */
 ++d->priority_begin_visits;MarvelCookedBytes id={0};
 if(!current(r,MDRR_PRIORITY_VALUE)||!marvel_cooked_string(&b,&id)||!bytes(id,a->render_priority))return stop(r);
 priority_set(&d->priority,id);++d->priority_end_visits;c->object.stored_priority=&d->priority;
 bool active=false;
 if(!current(r,MDRR_START_ACTIVE)||!marvel_cooked_flag(&b,&active)||active!=a->starts_active||
    b.at!=r->typed->accepted_tail.at||!held(r))return stop(r);
 n->obj.startActive=active;d->base_done=true;return true;
}
bool marvel_prologue_diagnostic_rusher_read_color(MarvelDiagnosticRusher*r,const MarvelCookedRoleField*f){
 if(!r||r->phase!=RDR_ANIMATION_COLOR||!current(r,MDRR_COLOR)||!r->read.base_done||r->read.color_done||
   f!=r->layer->catalog->fields+r->typed->first_field||f->kind!=MARVEL_ROLE_RGBA||f->width!=4||!animator(r))return false;
 MarvelDiagnosticCharacterCtor*c=&r->enemy_ctor.character;
 /* #17734 actual backing then first Animator-getter/non-null and
    second Animator-getter, source AnimColor setter literal. */
 memcpy(c->anim_color,f->value.rgba,4);r->read.color_animator_getters=2;
 memcpy(c->animator.color,c->anim_color,4);
 for(unsigned i=0;i<3;++i)r->native.c.animShade[i]=255-c->anim_color[i];
 r->read.color_done=true;return true;
}
static bool typed_data(const MarvelDiagnosticRusherAnimatorData*a){
 static const uint8_t sha[32]={0x1,0x8a,0xb0,0xf0,0x86,0x5d,0x2a,0xef,0xbd,0x51,0x44,0xe7,0xa7,0x17,0xde,0x90,0xd5,0xe8,0x9c,0xc7,0x9b,0x53,0x2c,0x71,0x47,0xc7,0x74,0x14,0xdb,0xc7,0x13,0x55};
 uint8_t actual[32];
 if(!a||!a->cache||!a->item||!a->object||!a->object_identity||!a->source.data||!a->source.size||!a->metadata||
    a->item->object!=a->object||a->item->object_identity!=a->object_identity||
    !marvel_source_object_cache_owns_item(a->cache,a->item)||a->metadata->source.data!=a->source.data||
    a->metadata->source.size!=a->source.size||a->metadata->clip_count!=8||a->metadata->frame_count!=65||
    a->metadata->message_count!=5||a->metadata->base_texture_count!=1||a->metadata->texture_count!=1||
    a->metadata->palette_count||a->metadata->shader_palette.size||!a->metadata->texture_names||
    !marvel_cooked_string_equals(a->metadata->texture_names[0],"SwarmerBiterTexture"))return false;
 marvel_source_sha256(a->source.data,a->source.size,actual);
 return !memcmp(actual,sha,sizeof sha);
}
bool marvel_prologue_diagnostic_rusher_read_animation_prefix(MarvelDiagnosticRusher*r,const MarvelCookedRoleField*f){
 if(!r||r->phase!=RDR_ANIMATION_SET||!current(r,MDRR_ANIMATION_PATH)||!r->read.color_done||!animator(r)||
   f!=r->layer->catalog->fields+r->typed->first_field+1||f->kind!=MARVEL_ROLE_STRING||f->width!=1||
   !marvel_cooked_string_equals(f->value.text[0],"Animations\\Enemies\\SwarmerBiter\\SwarmerBiter"))return stop(r);
 MarvelDiagnosticRusherRead*d=&r->read;MarvelDiagnosticCharacterAnimator*a=&r->enemy_ctor.character.animator;
 /* #17740 first actual nonnull Animator getter (no new object), then
    second getter. #16842 audio property read, actual false setter,
    path field store BEFORE original #16843 LoadAnimationData(false). */
 d->animation_set_getters=2;r->animation_set_getters=2;
 d->initial_audio_enabled=a->audio_message_enabled;++d->audio_getters;
 a->audio_message_enabled=false;r->native.c.anim.audioOff=true;++d->audio_setters;
 d->animation_path=f->value.text[0];a->path=d->animation_path;r->animation_path=d->animation_path;++d->path_stores;
 if(!current(r,MDRR_LOAD_RELOADABLE)||!context(r,MDRRC_LOAD_ANIMATOR,&d->load_context))return stop(r);
 /* #16991 actual ContextManager.Singleton, #20058 actual
    UseGlobalContentManager property, LoadReloadableAsset<Animator2dData>
    path, false. Current real process manager route delegated to actual
    typed cache provider; raw source/native backing alone NOT a lease. */
 d->load_requested=true;
 if(!d->ops->load_reloadable||!d->ops->owns_reloadable||
    !d->ops->load_reloadable(d->ops->ctx,r,d,d->animation_path,d->load_context.use_global_content,false,&d->typed_animation)||
    !d->ops->owns_reloadable(d->ops->ctx,r,d,&d->typed_animation)||!typed_data(&d->typed_animation))return stop(r);
 d->typed_loaded=true;
 if(!current(r,MDRR_LOAD_SERIALIZING)||!context(r,MDRRC_LOAD_SERIALIZING,&d->serializing_context)||
    d->serializing_context.serializing)return stop(r);
 /* #16992 LoadTextures actual source Path/GetFolderSafe, native
    source Texture2D cache and real physical source view still absent.
    Do not assign AnimationData, restore audio, or execute any later
    authored Read until original LoadAnimationData actually returns. */
 (void)current(r,MDRR_LOAD_TEXTURES_UNAVAILABLE);return stop(r);
}
#endif
