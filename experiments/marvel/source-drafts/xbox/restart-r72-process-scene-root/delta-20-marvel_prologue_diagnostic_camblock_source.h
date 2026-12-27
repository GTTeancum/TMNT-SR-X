#ifndef MARVEL_PROLOGUE_DIAGNOSTIC_CAMBLOCK_SOURCE_H
#define MARVEL_PROLOGUE_DIAGNOSTIC_CAMBLOCK_SOURCE_H
#include "cooked_stage01_catalog.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
/* Exact authored next row only, derived constructor/Read, no Init.
   Complete flat field order from original #1187, nested #1223/#1895.
   Never resolves authored GroupID against an active Scene. */
static inline bool marvel_prologue_diagnostic_camblock_row(const MarvelStage01TypedCatalog*c,const MarvelStage01TypedActor*a){
 if(!c||!c->objects||c->object_count!=67||a!=c->objects+5||a->is_texture||a->type!=MARVEL_COOKED_STAGE_CAMERA_BLOCK||
    !marvel_cooked_string_equals(a->common.reader_name,"ParisSerializer.CameraBlockTriggerReadWriter")||
    !marvel_cooked_string_equals(a->common.name,"CameraBlockTrigger")||a->common.render_priority.size||
    !marvel_cooked_string_equals(a->common.instance_properties,"Position,Name,InstanceProperties,NeverUnlockCamera")||
    a->common.x!=2280.f||a->common.y!=8.f||a->common.z||!a->common.starts_active||
    a->field_count!=25||!c->fields||a->first_field>c->field_count||a->field_count>c->field_count-a->first_field)return false;
 static const char*const names[]={"CameoToFreeHandle","DelayStart","EndOfBlockActivation","HasSurvivalBoss","InstanceZone","IsManagedManually","MaxFlightDelay","MaxInFlight","MinFlightDelay","NeverUnlockCamera","TriggerPoint","WanderScreenOffsetPositionBottom","WanderScreenOffsetPositionMiddle","WanderScreenOffsetPositionTop","Waves","AvailableDifficulty","DelayToNextWave","EnemyThresholdToNextWave","Group","StartActive"};
 static const MarvelCookedRoleValueKind kinds[]={MARVEL_ROLE_GUID,MARVEL_ROLE_F32,MARVEL_ROLE_LIST_COUNT,MARVEL_ROLE_BOOL,MARVEL_ROLE_I32,MARVEL_ROLE_BOOL,MARVEL_ROLE_F32,MARVEL_ROLE_I32,MARVEL_ROLE_F32,MARVEL_ROLE_BOOL,MARVEL_ROLE_I32,MARVEL_ROLE_F32,MARVEL_ROLE_F32,MARVEL_ROLE_F32,MARVEL_ROLE_LIST_COUNT,MARVEL_ROLE_I32,MARVEL_ROLE_F32,MARVEL_ROLE_I32,MARVEL_ROLE_STRING,MARVEL_ROLE_BOOL};
 const MarvelCookedRoleField*f=c->fields+a->first_field;
 for(size_t i=0;i<25;++i){
  size_t j=i<15?i:15+(i-15)%5,k=i<15?0:(i-15)/5;
  if(!f[i].owner||!f[i].name||strcmp(f[i].owner,i<15?"CameraBlockTrigger":"WaveInfo")||strcmp(f[i].name,names[j])||f[i].kind!=kinds[j]||
    f[i].depth!=(i<15?0:1)||f[i].width!=(j==4?4:((j==2||j==14)?0:1))||
    (i>=15&&(!f[i].list[0]||strcmp(f[i].list[0],"Waves")||f[i].index[0]!=k)))return false;
  switch(kinds[j]){
   case MARVEL_ROLE_GUID: for(unsigned n=0;n<16;++n)if(f[i].value.guid[0].identity[n])return false;break;
   case MARVEL_ROLE_F32: if(f[i].value.floatv[0]!=(j==16&&!k?1.f:0.f))return false;break;
   case MARVEL_ROLE_LIST_COUNT: if(f[i].value.count!=(j==14?2u:0u))return false;break;
   case MARVEL_ROLE_BOOL: if(f[i].value.flag!=(j==9))return false;break;
   case MARVEL_ROLE_I32: for(unsigned n=0;n<f[i].width;++n)if(f[i].value.intv[n]!=(j==15?7:0))return false;break;
   case MARVEL_ROLE_STRING: if(!marvel_cooked_string_equals(f[i].wire_type,"ParisSerializer.GroupIDReadWriter")||
       !marvel_cooked_string_equals(f[i].value.text[0],k?"#CameraBlockTrigger_Wave_1":"#CameraBlockTrigger_Wave_0"))return false;break;
   default:return false;
  }
 }
 return true;
}
#endif
#endif
