#include "marvel_cooked_spawn_sequences.h"
#include <math.h>
#include <string.h>
#define TAG(s) "ParisSerializer." s "ReadWriter"
typedef struct Spec {const char*tag,*wire;const char*fields[12];} Spec;
/* Exact ordered source serializer methods #377–#533. Numeric vector fields
 * retained individual axes; ColorShift repeated step pair retained ordinal. */
static const Spec specs[]={
 {TAG("SpawnTriggerAction"),"",{0}},
 {TAG("OverrideRenderPrioritySpawnAction"),"p",{"Priority"}},
 {TAG("SpawnDisablePhysics"),"",{0}},{TAG("SpawnEnablePhysics"),"",{0}},
 {TAG("SpawnInvulnerabilityAction"),"f",{"Duration"}},
 {TAG("SetPositionSpawnAction"),"fff",{"Offset.X","Offset.Y","Offset.Z"}},
 {TAG("AnimationSetRandomFrameSpawnAction"),"",{0}},{TAG("FallFromDropPositionSpawnAction"),"",{0}},
 {TAG("AttackSpawnAction"),"fbifff",{"AdditionalOffset","AlignWithTarget","AttackStartPosition","Offset.X","Offset.Y","Offset.Z"}},
 {TAG("PlayAnimationSpawnAction"),"s",{"Anim"}},{TAG("PlayCustomSpawnAnimationSpawnAction"),"",{0}},
 {TAG("SetAnimationSpeedSpawnAction"),"f",{"Speed"}},{TAG("PauseAnimationSpawnAction"),"",{0}},{TAG("ResumeAnimationSpawnAction"),"",{0}},
 {TAG("WaitTimeSpawnAction"),"f",{"Duration"}},{TAG("WaitAnimationSpawnAction"),"",{0}},
 {TAG("SetVisibilitySpawnAction"),"bb",{"ApplyToShadow","IsVisible"}},{TAG("SetShadowVisibilitySpawnAction"),"b",{"IsVisible"}},
 {TAG("FacePlayersSpawnAction"),"",{0}},
 {TAG("JumpToPositionSpawnAction"),"ffbf",{"AngleHorizontal","AngleVertical","EndAtPeak","Speed"}},
 {TAG("WaitForJumpToFinishAction"),"",{0}},
 {TAG("RunInSpawnAction"),"sbbffbbbff",{"AnimOverride","FlyInFromTop","ForceWalkSpeed","GravityAcceleration","GravityMaxSpeed","IsFlyIn","IsLanding","IsWalk","OffscreenDistance","RunInDistance"}},
 {TAG("CameraShakeSpawnAction"),"bffffff",{"CanRumble","PlaybackDuration","ShakeDelayInitial","ShakeDelayRepeat","ShakeDuration","ShakeIntensity.X","ShakeIntensity.Y"}},
 {TAG("ColorShiftSpawnAction"),"bfic",{"FireAndForget","FrameInterval","Mode","Steps"}},
 {TAG("DropAttackAnticSpawnAction"),"ffsff",{"Duration","FXDuration","GroundFX","TargetArea.X","TargetArea.Y"}},
 {TAG("DropAttackSpawnAction"),"bsaaff",{"DespawnActorOnImpact","DropActor","DropAttack","ImpactAttack","ImpactRadius","Speed"}}
};
static bool tag(MarvelCookedReader*r,const char*k){MarvelCookedBytes s;return marvel_cooked_string(r,&s)&&marvel_cooked_string_equals(s,k);}
static bool field(MarvelCookedReader*r,MarvelCookedSpawnSequences*o,const char*n,char k,unsigned idx){
 if(o->field_count>=o->field_capacity)return false;
 MarvelSpawnField f={.name=n,.index=idx};MarvelCookedBytes b;
 switch(k){case 'f':f.kind=MARVEL_SPAWN_F32;if(!marvel_cooked_f32(r,&f.value.f)||!isfinite(f.value.f))return false;break;
 case 'i':f.kind=MARVEL_SPAWN_I32;if(!marvel_cooked_i32(r,&f.value.i))return false;break;
 case 'b':f.kind=MARVEL_SPAWN_FLAG;if(!marvel_cooked_flag(r,&f.value.flag))return false;break;
 case 's':f.kind=MARVEL_SPAWN_STRING;if(!marvel_cooked_string(r,&f.value.text))return false;break;
 case 'p':f.kind=MARVEL_SPAWN_PRIORITY;if(!tag(r,TAG("RenderPriorityID"))||!marvel_cooked_string(r,&f.value.text))return false;break;
 case 'a':f.kind=MARVEL_SPAWN_ATTACK;if(!tag(r,TAG("AttackID"))||!marvel_cooked_guid(r,&f.value.guid[0])||!marvel_cooked_guid(r,&f.value.guid[1]))return false;break;
 case 'r':f.kind=MARVEL_SPAWN_RGBA;if(!marvel_cooked_read_bytes(r,4,&b))return false;memcpy(f.value.rgba,b.data,4);break;
 default:return false;}
 if(o->fields)o->fields[o->field_count]=f;
 o->field_count++;return true;
}
static bool action(MarvelCookedReader*r,MarvelCookedSpawnSequences*o){
 if(o->action_count>=o->action_capacity)return false;
 size_t start=r->at;MarvelSpawnActionSource a={.first_field=o->field_count};if(!marvel_cooked_string(r,&a.tag))return false;
 const Spec*s=NULL;for(size_t i=0;i<sizeof specs/sizeof*specs;i++)if(marvel_cooked_string_equals(a.tag,specs[i].tag)){s=specs+i;break;}if(!s)return false;
 for(size_t i=0;s->wire[i];i++){char k=s->wire[i];if(k=='c'){
  int32_t n;if(!marvel_cooked_i32(r,&n)||n<0||n>65535)return false;
  for(int32_t j=0;j<n;j++)if(!field(r,o,"Steps.Color",'r',(unsigned)j)||!field(r,o,"Steps.Duration",'f',(unsigned)j))return false;
 }else if(!field(r,o,s->fields[i],k,0))return false;}
 a.accepted=(MarvelCookedBytes){r->bytes.data+start,r->at-start};a.field_count=o->field_count-a.first_field;if(o->actions)o->actions[o->action_count]=a;
 o->action_count++;return true;
}
static bool parse(MarvelCookedBytes b,MarvelCookedSpawnSequences*o){
 if(!o||o->row_count||o->action_count||o->field_count||o->source.data)return false;
 MarvelCookedReader r={.bytes=b};int32_t n;if(!tag(&r,TAG("SpawnSequenceList"))||!marvel_cooked_i32(&r,&n)||n<0||(size_t)n>o->row_capacity)goto fail;
 for(int32_t i=0;i<n;i++){
  size_t start=r.at;int32_t count;MarvelSpawnSequenceSource s={.first_action=o->action_count};
  if(!tag(&r,TAG("SpawnSequence"))||!marvel_cooked_i32(&r,&count)||count<0||(size_t)count>o->action_capacity-o->action_count)goto fail;
  for(int32_t j=0;j<count;j++)if(!action(&r,o))goto fail;
  if(!marvel_cooked_guid(&r,&s.id)||!marvel_cooked_string(&r,&s.name))goto fail;
  s.action_count=(size_t)count;s.accepted=(MarvelCookedBytes){b.data+start,r.at-start};if(o->rows)o->rows[o->row_count]=s;
  o->row_count++;
 }
 if(r.at!=b.size)goto fail;
 o->source=b;return true;
fail:o->row_count=o->action_count=o->field_count=0;return false;
}
bool marvel_cooked_spawn_sequence_catalog_extent(MarvelCookedBytes b,size_t*r,size_t*a,size_t*f){
 if(!r||!a||!f)return false;
 MarvelCookedSpawnSequences o={.row_capacity=SIZE_MAX,.action_capacity=SIZE_MAX,.field_capacity=SIZE_MAX};
 if(!parse(b,&o))return false;
 *r=o.row_count;*a=o.action_count;*f=o.field_count;return true;
}
bool marvel_cooked_spawn_sequence_catalog_read(MarvelCookedBytes b,MarvelCookedSpawnSequences*o){
 return o&&o->rows&&o->actions&&o->fields&&parse(b,o);
}
const MarvelSpawnSequenceSource*marvel_cooked_spawn_sequence_catalog_find(const MarvelCookedSpawnSequences*o,const MarvelCookedGuid*g){
 if(!o||!o->source.data||!g)return NULL;
 for(size_t i=0;i<o->row_count;i++)if(!memcmp(&o->rows[i].id,g,sizeof*g))return o->rows+i;
 return NULL;
}
