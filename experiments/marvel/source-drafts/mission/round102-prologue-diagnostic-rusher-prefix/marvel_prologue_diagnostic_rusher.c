#include "marvel_prologue_diagnostic_rusher.h"
#include "marvel_source_sha256.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
_Static_assert(offsetof(MarvelDiagnosticRusher,native)==0&&offsetof(Enemy,c)==0&&offsetof(Character,obj)==0,"actual native Enemy body");
static bool bytes_equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool text_equal(const char*a,const char*b){return a==b||(a&&b&&!strcmp(a,b));}
static bool same_field(const MarvelCookedRoleField*a,const MarvelCookedRoleField*b){
 if(!a||!b||a->kind!=b->kind||a->width!=b->width||a->depth!=b->depth||a->depth>2||
   !text_equal(a->owner,b->owner)||!text_equal(a->name,b->name)||!bytes_equal(a->wire_type,b->wire_type))return false;
 for(size_t i=0;i<a->depth;++i)if(!text_equal(a->list[i],b->list[i])||a->index[i]!=b->index[i])return false;
 switch(a->kind){
 case MARVEL_ROLE_BOOL:return a->value.flag==b->value.flag;
 case MARVEL_ROLE_I32:return a->width<=4&&!memcmp(a->value.intv,b->value.intv,a->width*sizeof(int32_t));
 case MARVEL_ROLE_F32:return a->width<=3&&!memcmp(a->value.floatv,b->value.floatv,a->width*sizeof(float));
 case MARVEL_ROLE_RGBA:return !memcmp(a->value.rgba,b->value.rgba,4);
 case MARVEL_ROLE_STRING:
  if(a->width>2)return false;for(size_t i=0;i<a->width;++i)if(!bytes_equal(a->value.text[i],b->value.text[i]))return false;return true;
 case MARVEL_ROLE_GUID:return a->width<=3&&!memcmp(a->value.guid,b->value.guid,a->width*sizeof(MarvelCookedGuid));
 case MARVEL_ROLE_LIST_COUNT:return a->value.count==b->value.count;
 case MARVEL_ROLE_NESTED_OBJECT:return true;
 default:return false;
 }
}
typedef struct {const MarvelCookedRoleField*fields;size_t count,at;} Compare;
static bool verify_field(void*u,const MarvelCookedRoleField*f){Compare*c=u;return c->at<c->count&&same_field(c->fields+c->at++,f);}
bool marvel_prologue_diagnostic_rusher_row(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a){
 static const uint8_t guid[]={0xbb,0xe2,0xa3,0x65,0xf0,0x0e,0x48,0xaf,0xaf,0x75,0x40,0x19,0x4a,0x06,0x13,0xd4};
 static const uint8_t sha[]={0x18,0x4b,0x1c,0x40,0x11,0xb8,0x31,0xcc,0xb2,0xb8,0xd3,0xf4,0xc3,0x2f,0xf1,0xb6,0xaa,0xfd,0x86,0xd4,0x2b,0x7b,0x7b,0x58,0x27,0xae,0x4f,0xbf,0xcd,0x2d,0x71,0xd1};
 if(!c||!c->objects||c->object_count!=67||a!=c->objects+10||a->type!=MARVEL_COOKED_STAGE_ENEMY_RUSHER||a->is_texture||
   memcmp(a->common.id.identity,guid,16)||!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.EnemyRusherReadWriter")||
   !marvel_cooked_string_equals(a->common.name,"SwarmerBiterRusher")||a->common.render_priority.size||
   !marvel_cooked_string_equals(a->common.instance_properties,"Position,Name,FaceRightOnStart,InstanceProperties,DamageElementalResistance,DamageElementalWeakness,TriggerEventSupport")||
   a->common.x!=1790.f||a->common.y!=224.f||a->common.z||!a->common.starts_active||a->field_count!=244||
   !c->fields||a->first_field>c->field_count||a->field_count>c->field_count-a->first_field||
   !c->accepted_scene.data||c->accepted_scene.size!=220321)return false;
 MarvelCookedReader tail=a->accepted_tail;uintptr_t source=(uintptr_t)c->accepted_scene.data,raw=(uintptr_t)tail.bytes.data;
 if(raw<source||raw-source!=6120||tail.at!=237||tail.bytes.size!=5574||tail.bytes.size>c->accepted_scene.size-(raw-source))return false;
 uint8_t actual[32];marvel_source_sha256(tail.bytes.data+tail.at,tail.bytes.size-tail.at,actual);
 if(memcmp(actual,sha,sizeof sha))return false;
 Compare cmp={c->fields+a->first_field,a->field_count,0};
 return marvel_cooked_stage01_role_read(&tail,a->type,verify_field,&cmp)&&tail.at==tail.bytes.size&&cmp.at==cmp.count;
}
static bool scope(MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase phase){
 if(!r||!r->ops||r->failed||!r->layer||!r->layer->prepared||r->layer->failed||!r->layer->scene||!r->layer->diagnostic||r->layer->phase!=MARVEL_PROLOGUE_LAYER_EMIT||
   r->layer->stage_owner||r->layer->stage_ticket||r->layer->scene_id||r->layer->emitted!=10||r->layer->constructing_row!=r->typed||
   !r->data||r->data->typed!=r->typed||r->data->game_object||r->data->character||!r->data->member||!r->data->incarnation||!r->data->saveable||r->data->pool_object||
   !r->data->game_object_template||*r->data->game_object_template||!r->data->scene_owner||*r->data->scene_owner)return false;
 r->phase=phase;return r->ops->owns(r->ops->ctx,r,phase)&&(!r->allocated||r->ops->owns_native(r->ops->ctx,r,r->data->incarnation));
}
static bool stop(MarvelDiagnosticRusher*r){
 if(r&&!r->failed){r->blocked_phase=r->phase;r->failed=true;r->ops->blocked(r->ops->ctx,r,r->phase);}return false;
}
static bool part(MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPart k,const void*p){
 if(!scope(r,RDR_DERIVED_CTOR)||k!=r->parts+1||!p||r->part_ids[k]||
   !r->ops->retain_part(r->ops->ctx,r,k,p,&r->part_ids[k])||!r->part_ids[k]||
   !r->ops->owns_part(r->ops->ctx,r,k,p,r->part_ids[k]))return false;
 for(unsigned i=1;i<k;++i)if(r->part_ids[i]==r->part_ids[k]||r->part_ptr[i]==p)return false;
 r->part_ptr[k]=p;++r->parts;return true;
}
static bool derived_ctor(MarvelDiagnosticRusher*r){
 /* #7932 exact actual nonreference defaults and separate ctor
    reference objects in original order. Range/DifficultyFloat/nullable
    are original value types, not invented allocation identities. */
 static const uint8_t empty[]="";
 if(!scope(r,RDR_DERIVED_CTOR))return false;
 r->delay_present=true;r->delay_override=0;
 if(!part(r,RDR_RIDER_GUID_LIST,&r->rider_guids))return false;
 r->cooldown_factor=1.f;r->can_rusher_attack=true;r->sliding_radius=72.f;
 r->dust_offset=(Vec3){0,.1f,0};r->sliding_deceleration=250;r->start_offset=50;r->rider_drop_max=1;
 r->rider_path=(MarvelCookedBytes){empty,0};r->rider_offset=(Vec3){0,0,32};r->rider_hspeed=r->rider_vspeed=150;
 r->attack_delay=.15f;r->extra_speed_max=100;r->cooldown_range[0]=1;r->cooldown_range[1]=3;
 r->bounds_y[0]=r->bounds_y[1]=0;
 if(!part(r,RDR_LANES_LIST,&r->rush_lanes))return false;
 r->rush_ignore_token=true;r->close_width=80;r->close_depth[0]=-12;r->close_depth[1]=12;
 r->close_id.index=-1;if(!part(r,RDR_CLOSE_ID,&r->close_id))return false;
 r->close_cooldown[0]=2;r->close_cooldown[1]=1;r->close_cooldown[2]=.5f;
 r->counter_cooldown[0]=r->counter_cooldown[1]=r->counter_cooldown[2]=.2f;
 r->rush_id.index=-1;if(!part(r,RDR_RUSH_ID,&r->rush_id))return false;
 r->explode_id.index=-1;r->explode_id.melee=true;if(!part(r,RDR_EXPLODE_ID,&r->explode_id))return false;
 r->counter_id.index=-1;if(!part(r,RDR_COUNTER_ID,&r->counter_id))return false;
 r->creator_id.index=-1;r->creator_id.melee=true;if(!part(r,RDR_CREATOR_ID,&r->creator_id))return false;
 r->loop_sound.id=(MarvelCookedBytes){empty,0};r->loop_sound.index=-1;
 if(!part(r,RDR_LOOP_SOUND,&r->loop_sound))return false;
 r->explode_sound.id=(MarvelCookedBytes){empty,0};r->explode_sound.index=-1;
 if(!part(r,RDR_EXPLODE_SOUND,&r->explode_sound))return false;
 r->show_warning=true;r->hidden_warning_delay=1.1f;r->can_get_up=true;r->derived_ctor_done=true;return true;
}
static bool all_parts(const MarvelDiagnosticRusher*r){
 if(r->parts!=RDR_EXPLODE_SOUND)return false;
 for(unsigned i=1;i<=RDR_EXPLODE_SOUND;++i)
  if(!r->part_ids[i]||!r->part_ptr[i]||!r->ops->owns_part(r->ops->ctx,r,i,r->part_ptr[i],r->part_ids[i]))return false;
 return true;
}
static bool same_animator(MarvelDiagnosticRusher*r,bool first){
 const Animator*a=NULL;uint64_t identity=0;
 if(!r->ops->source_animator||!r->ops->source_animator(r->ops->ctx,r,&a,&identity)||a!=&r->native.c.anim||!identity)return false;
 if(first){for(unsigned i=1;i<=RDR_EXPLODE_SOUND;++i)if(identity==r->part_ids[i])return false;r->animator=a;r->animator_identity=identity;return true;}
 return a==r->animator&&identity==r->animator_identity;
}
bool marvel_prologue_diagnostic_rusher_prefix(MarvelDiagnosticRusher**out,MarvelProductPrologueLayer*l,MarvelProloguePhysicalData*d,const MarvelDiagnosticRusherOps*o){
 if(!out||*out||!l||!l->diagnostic||l->phase!=MARVEL_PROLOGUE_LAYER_EMIT||l->emitted!=10||!d||d->typed!=l->constructing_row||
   !marvel_prologue_diagnostic_rusher_row(l->catalog,d->typed)||!o||!o->owns||!o->retain_native||!o->owns_native||!o->retain_part||!o->owns_part||!o->blocked)return false;
 MarvelDiagnosticRusher*r=sceneObjectsAlloc(1,sizeof *r);if(!r)return false;*out=r;r->layer=l;r->data=d;r->typed=d->typed;r->ops=o;
 r->native.c.obj.kind=OBJ_ENEMY;r->native.c.obj.index=-1;
 if(!scope(r,RDR_ALLOCATE)||!o->retain_native(o->ctx,r,d->incarnation)||!o->owns_native(o->ctx,r,d->incarnation))return stop(r);r->allocated=true;
 if(!derived_ctor(r)||!all_parts(r))return stop(r);
 /* Actual original #7932 base call; this is intentionally not stock
    EnemyInit or the selected Stage class PreparedShell. */
 if(!scope(r,RDR_ENEMY_BASE_CTOR)||!o->construct_enemy_base||!o->owns_enemy_base||
    !o->construct_enemy_base(o->ctx,r)||!o->owns_enemy_base(o->ctx,r)||!r->native.c.obj.disposed||r->native.c.obj.initialized||
    r->native.data||r->native.c.scene||!all_parts(r)||!same_animator(r,true))return stop(r);
 r->base_ctor_done=true;
 if(!scope(r,RDR_INHERITED_CTOR)||!o->inherited_ctor_setter)return stop(r);
 for(unsigned i=1;i<=3;++i){
  if(!o->inherited_ctor_setter(o->ctx,r,i,false,i==3?250.f:0.f))return stop(r);++r->inherited_visits;
 }
 if(!scope(r,RDR_GAMEOBJECT_READ)||!o->read_gameobject_base||!o->read_gameobject_base(o->ctx,r)||
    !o->owns_enemy_base(o->ctx,r)||!r->native.c.obj.name||strcmp(r->native.c.obj.name,"SwarmerBiterRusher")||
    r->native.c.obj.pos.x!=1790||r->native.c.obj.pos.y!=224||r->native.c.obj.pos.z||
    r->native.c.obj.initialPos.x!=1790||r->native.c.obj.initialPos.y!=224||r->native.c.obj.initialPos.z||!r->native.c.obj.startActive||
    !r->native.c.obj.disposed||r->native.c.obj.initialized||r->native.c.scene||r->native.data||!all_parts(r)||!same_animator(r,false))return stop(r);
 r->base_read_done=true;
 const MarvelCookedRoleField*f=l->catalog->fields+r->typed->first_field;
 if(!scope(r,RDR_ANIMATION_COLOR)||!o->animation_color||!o->animation_color(o->ctx,r,f)||!same_animator(r,false))return stop(r);
 ++r->animated_reads;
 if(!scope(r,RDR_ANIMATION_SET))return stop(r);
 /* Actual #17740 two separate Animator getters; genuine ctor has
    already allocated it, do not reconstruct missing Animator here. */
 for(unsigned i=1;i<=2;++i){
  const Animator*a=NULL;uint64_t id=0;
  if(!o->read_animation_set_animator||!o->read_animation_set_animator(o->ctx,r,i,&a,&id)||
     a!=r->animator||id!=r->animator_identity)return stop(r);
  ++r->animation_set_getters;
 }
 bool audio,editor;
 if(!o->read_audio_message_enabled||!o->read_audio_message_enabled(o->ctx,r,&audio)||
    !o->set_audio_message_enabled||!o->set_audio_message_enabled(o->ctx,r,false)||
    !o->store_animation_path||!o->store_animation_path(o->ctx,r,f[1].value.text[0]))return stop(r);
 r->animation_path=f[1].value.text[0];
 if(!o->load_animation_data||!o->load_animation_data(o->ctx,r,r->animation_path,false,&r->animation_data,&r->native_animation,&r->animation_lease)||
    !r->animation_data||!r->native_animation||!r->animation_lease||
    !o->owns_animation_data||!o->owns_animation_data(o->ctx,r,r->animation_data,r->native_animation,r->animation_lease))return stop(r);
 r->animation_loaded=true;
 if(!o->set_animation_data||!o->set_animation_data(o->ctx,r,r->animation_data,r->native_animation,true)||
    !same_animator(r,false)||!o->owns_animation_data(o->ctx,r,r->animation_data,r->native_animation,r->animation_lease)||
    !o->set_audio_message_enabled(o->ctx,r,audio)||!o->read_editor_mode||!o->read_editor_mode(o->ctx,r,&editor)||editor)return stop(r);
 r->animation_set_done=true;++r->animated_reads;
 /* Actual source #1973 remaining setters in order, then #1235 Actor2d.
    No constructor/read callback is allowed to stand in for Init. */
 if(!scope(r,RDR_ANIMATED_REMAINDER)||!o->read_animated_field)return stop(r);
 for(size_t i=2;i<7;++i){if(!o->read_animated_field(o->ctx,r,i,f+i)||!same_animator(r,false))return stop(r);++r->animated_reads;}
 if(!scope(r,RDR_ACTOR_READ)||!o->read_actor_field)return stop(r);
 for(size_t i=7;i<10;++i){if(!o->read_actor_field(o->ctx,r,i,f+i))return stop(r);++r->actor_reads;}
 /* Exact next original Character reader #155 is NOT implemented here.
    244 typed source fields verified above, not fake applied here.
    Never publish GameObjectData, native sceneAdd, Init or AttackGet. */
 (void)scope(r,RDR_CHARACTER_READ_UNAVAILABLE);return stop(r);
}
#endif
