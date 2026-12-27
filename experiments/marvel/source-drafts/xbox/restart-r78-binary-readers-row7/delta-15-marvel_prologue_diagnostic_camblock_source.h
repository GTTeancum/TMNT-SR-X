#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_CAMBLOCK_SOURCE_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_CAMBLOCK_SOURCE_H
#include "cooked_stage01_catalog.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
/* Three separately qualified actual authored rows, not a generic class
   fallback. Original #1187 and nested #1223/#1895, no Init/Group lookup. */
typedef struct MarvelPrologueDiagnosticBlockProfile {
 size_t ordinal,wave_count,property_count;
 const char*name,*properties;
 float x;bool never_unlock;int trigger_point;
 float delays[6];const char*groups[6];int thresholds[6];
} MarvelPrologueDiagnosticBlockProfile;
static inline const MarvelPrologueDiagnosticBlockProfile*marvel_prologue_diagnostic_camblock_profile(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a){
 static const MarvelPrologueDiagnosticBlockProfile profiles[]={
  {5,2,4,"CameraBlockTrigger","Position,Name,InstanceProperties,NeverUnlockCamera",2280.f,true,0,
   {1.f,0.f},{"#CameraBlockTrigger_Wave_0","#CameraBlockTrigger_Wave_1"}},
  {6,6,3,"CameraBlockTrigger_001","Position,Name,InstanceProperties",320.f,false,0,
   {1.f,1.5f,0.f,1.5f,3.f,0.f},{"#CameraBlockTrigger_001_Wave_6","#CameraBlockTrigger_001_Wave_3",
    "#CameraBlockTrigger_001_Wave_0","#CameraBlockTrigger_001_Wave_5","#CameraBlockTrigger_001_Wave_1","#CameraBlockTrigger_001_Wave_4"}},
  {7,4,4,"CameraBlockTrigger_002","Position,Name,InstanceProperties,TriggerPoint",944.f,false,1,
   {2.5f,0.f,0.f,1.5f},{"#CameraBlockTrigger_002_Wave_0","#CameraBlockTrigger_002_Wave_1",
    "#CameraBlockTrigger_002_Wave_3","#CameraBlockTrigger_002_Wave_2"},{0,1,0,0}}
 };
 if(!c||!c->objects||c->object_count!=67||(a!=c->objects+5&&a!=c->objects+6&&a!=c->objects+7)||a->is_texture||a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK)return NULL;
 const MarvelPrologueDiagnosticBlockProfile*p=profiles+(a-c->objects-5);
 if(!marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.CameraBlockTriggerReadWriter")||
    !marvel_cooked_string_equals(a->common.name,p->name)||a->common.render_priority.size||
    !marvel_cooked_string_equals(a->common.instance_properties,p->properties)||
    a->common.x!=p->x||a->common.y!=8.f||a->common.z||!a->common.starts_active||
    a->field_count!=15+5*p->wave_count||!c->fields||a->first_field>c->field_count||a->field_count>c->field_count-a->first_field)return NULL;
 static const char*const names[]={"CameoToFreeHandle","DelayStart","EndOfBlockActivation","HasSurvivalBoss","InstanceZone","IsManagedManually","MaxFlightDelay","MaxInFlight","MinFlightDelay","NeverUnlockCamera","TriggerPoint","WanderScreenOffsetPositionBottom","WanderScreenOffsetPositionMiddle","WanderScreenOffsetPositionTop","Waves","AvailableDifficulty","DelayToNextWave","EnemyThresholdToNextWave","Group","StartActive"};
 static const MarvelCookedRoleValueKind kinds[]={MARVEL_ROLE_GUID,MARVEL_ROLE_F32,MARVEL_ROLE_LIST_COUNT,MARVEL_ROLE_BOOL,MARVEL_ROLE_I32,MARVEL_ROLE_BOOL,MARVEL_ROLE_F32,MARVEL_ROLE_I32,MARVEL_ROLE_F32,MARVEL_ROLE_BOOL,MARVEL_ROLE_I32,MARVEL_ROLE_F32,MARVEL_ROLE_F32,MARVEL_ROLE_F32,MARVEL_ROLE_LIST_COUNT,MARVEL_ROLE_I32,MARVEL_ROLE_F32,MARVEL_ROLE_I32,MARVEL_ROLE_STRING,MARVEL_ROLE_BOOL};
 const MarvelCookedRoleField*f=c->fields+a->first_field;
 for(size_t i=0;i<a->field_count;++i){
  size_t j=i<15?i:15+(i-15)%5,k=i<15?0:(i-15)/5;
  if(!f[i].owner||!f[i].name||strcmp(f[i].owner,i<15?"CameraBlockTrigger":"WaveInfo")||strcmp(f[i].name,names[j])||f[i].kind!=kinds[j]||
    f[i].depth!=(i<15?0:1)||f[i].width!=(j==4?4:((j==2||j==14)?0:1))||
    (i>=15&&(!f[i].list[0]||strcmp(f[i].list[0],"Waves")||f[i].index[0]!=k)))return NULL;
  switch(kinds[j]){
   case MARVEL_ROLE_GUID: for(unsigned n=0;n<16;++n)if(f[i].value.guid[0].identity[n])return NULL;break;
   case MARVEL_ROLE_F32: if(f[i].value.floatv[0]!=(j==16?p->delays[k]:0.f))return NULL;break;
   case MARVEL_ROLE_LIST_COUNT: if(f[i].value.count!=(j==14?p->wave_count:0u))return NULL;break;
   case MARVEL_ROLE_BOOL: if(f[i].value.flag!=(j==9&&p->never_unlock))return NULL;break;
   case MARVEL_ROLE_I32: for(unsigned n=0;n<f[i].width;++n)if(f[i].value.intv[n]!=(j==15?7:j==10?p->trigger_point:j==17?p->thresholds[k]:0))return NULL;break;
   case MARVEL_ROLE_STRING: if(!marvel_cooked_string_equals(f[i].wire_type,"ParisSerializer.GroupIDReadWriter")||
       !marvel_cooked_string_equals(f[i].value.text[0],p->groups[k]))return NULL;break;
   default:return NULL;
  }
 }
 return p;
}
/* Earlier explicit row predicates remain exact. */
static inline bool marvel_prologue_diagnostic_camblock_row(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a){
 const MarvelPrologueDiagnosticBlockProfile*p=marvel_prologue_diagnostic_camblock_profile(c,a);return p&&p->ordinal==5;
}
static inline bool marvel_prologue_diagnostic_camblock_row6(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a){
 const MarvelPrologueDiagnosticBlockProfile*p=marvel_prologue_diagnostic_camblock_profile(c,a);return p&&p->ordinal==6;
}
static inline bool marvel_prologue_diagnostic_camblock_row7(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a){
 const MarvelPrologueDiagnosticBlockProfile*p=marvel_prologue_diagnostic_camblock_profile(c,a);return p&&p->ordinal==7;
}
#endif
#endif
