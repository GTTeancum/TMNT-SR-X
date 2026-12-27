#include "marvel_enemy_ctor_settings.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <math.h>
#include <stddef.h>
#include <string.h>
typedef struct {const char *name;MarvelCookedGlobalKind kind;size_t offset;} Field;
#define C(m,n) {#n,MARVEL_GLOBAL_RGBA,offsetof(MarvelEnemyCtorSettings,m)}
#define F(m,n) {#n,MARVEL_GLOBAL_F32,offsetof(MarvelEnemyCtorSettings,m)}
static const Field fields[]={
 C(armor,ArmorFlashColor),F(armor_out,ArmorFadeOutDuration),
 C(reinforced,ReinforcedFlashColor),F(reinforced_out,ReinforcedFlashFadeOutDuration),
 C(reinforced_break,ReinforcedBreakFlashColor),F(reinforced_break_out,ReinforcedBreakFlashFadeOutDuration),
 C(burn_start,BurningFlashStartColor),C(burn_end,BurningFlashEndColor),
 F(burn_start_time,BurningFlashStartDuration),F(burn_blend,BurningFlashBlendDuration),
 F(burn_hold,BurningFlashHoldDuration),F(burn_end_time,BurningFlashEndDuration)
};
#undef C
#undef F
typedef struct {MarvelEnemyCtorSettings s;unsigned seen;} Read;
static bool project(void*u,const MarvelCookedGlobalField*f){
 Read*r=u;
 if(f->list)return true;
 for(unsigned i=0;i<sizeof fields/sizeof fields[0];++i)if(!strcmp(f->name,fields[i].name)){
  if(strcmp(f->owner,"GameSettings")||(r->seen&(1u<<i))||f->kind!=fields[i].kind)return false;
  uint8_t*p=(uint8_t*)&r->s+fields[i].offset;
  if(f->kind==MARVEL_GLOBAL_RGBA){if(f->width!=4)return false;memcpy(p,f->u.rgba,4);}
  else{if(f->width!=1||!isfinite(f->u.floats[0]))return false;memcpy(p,f->u.floats,sizeof(float));}
  r->seen|=1u<<i;return true;
 }
 return true;
}
bool marvel_enemy_ctor_settings_read(MarvelCookedBytes src,MarvelEnemyCtorSettings*out){
 if(!out||out->prepared||!src.data||!src.size)return false;
 Read r={0};MarvelCookedGameSettingsOps o={.ctx=&r,.field=project};
 if(marvel_cooked_game_settings_read(src,&o,NULL,NULL)!=MARVEL_GAME_SETTINGS_OK||r.seen!=0xfffu)return false;
 r.s.prepared=true;*out=r.s;return true;
}
bool marvel_enemy_ctor_settings_value(const MarvelEnemyCtorSettings*s,MarvelEnemyCtorSettingVisit visit,MarvelEnemyCtorSettingValue*out){
 if(!s||!s->prepared||!out)return false;
 const uint8_t*c=NULL;float seconds=0;
 switch(visit){
  case MECS_ARMOR_COLOR:c=s->armor;break;case MECS_ARMOR_DURATION:seconds=s->armor_out;break;
  case MECS_REINFORCED_COLOR:c=s->reinforced;break;case MECS_REINFORCED_DURATION:seconds=s->reinforced_out;break;
  case MECS_BREAK_COLOR:c=s->reinforced_break;break;case MECS_BREAK_DURATION:seconds=s->reinforced_break_out;break;
  case MECS_BURN_START1:case MECS_BURN_START2:c=s->burn_start;break;
  case MECS_BURN_END1:case MECS_BURN_END2:c=s->burn_end;break;
  case MECS_BURN_START_TIME:seconds=s->burn_start_time;break;
  case MECS_BURN_BLEND:seconds=s->burn_blend;break;
  case MECS_BURN_HOLD:seconds=s->burn_hold;break;
  case MECS_BURN_END_TIME:seconds=s->burn_end_time;break;
  default:return false;
 }
 if(!c&&!isfinite(seconds))return false;
 *out=(MarvelEnemyCtorSettingValue){.color=c!=NULL,.seconds=seconds};if(c)memcpy(out->rgba,c,4);return true;
}
static float f32(float x){volatile float f=x;return f;}
static float positive(float x){return fmaxf(x,0.f);}
static float clamp(float t){return t<0?0:t>1?1:t;}
static void lerp(uint8_t*out,const uint8_t*a,const uint8_t*b,float r){
 float t=clamp(r);
 for(unsigned i=0;i<4;++i){int n=(int)f32((float)a[i]+f32(f32((float)b[i]-(float)a[i])*t));out[i]=(uint8_t)(n<0?0:n>255?255:n);}
}
static bool valid(const MarvelEnemyCtorSettings*s){
 return s&&s->prepared&&isfinite(s->armor_out)&&isfinite(s->reinforced_out)&&isfinite(s->reinforced_break_out)&&
 isfinite(s->burn_start_time)&&isfinite(s->burn_blend)&&isfinite(s->burn_hold)&&isfinite(s->burn_end_time);
}
bool marvel_enemy_ctor_flash_count(const MarvelEnemyCtorSettings*s,unsigned slot,unsigned*out){
 if(!valid(s)||!out||slot>=4)return false;
 const float t=slot==0?positive(s->armor_out):slot==1?positive(s->reinforced_out):slot==2?positive(s->reinforced_break_out):
 f32(f32(f32(positive(s->burn_start_time)+positive(s->burn_blend))+positive(s->burn_hold))+positive(s->burn_end_time));
 double n=ceil((double)f32(t/.01f));
 /* Port capacity guard; original authored source fits. No source clamp. */
 if(!isfinite(n)||n<0||n>4096)return false;*out=(unsigned)n;return true;
}
bool marvel_enemy_ctor_flash_colors(const MarvelEnemyCtorSettings*s,unsigned slot,uint8_t(*out)[4],unsigned n){
 unsigned expected;if(!marvel_enemy_ctor_flash_count(s,slot,&expected)||expected!=n||(!out&&n))return false;
 static const uint8_t transparent[4]={0};
 const uint8_t*start=slot==0?s->armor:slot==1?s->reinforced:slot==2?s->reinforced_break:s->burn_start;
 float a=positive(s->burn_start_time),b=positive(s->burn_blend),c=positive(s->burn_hold),prior=f32(f32(a+b)+c);
 float fade=slot==0?positive(s->armor_out):slot==1?positive(s->reinforced_out):positive(s->reinforced_break_out);
 for(unsigned i=0;i<n;++i){
  float t=f32((float)i*.01f);
  if(slot<3){lerp(out[i],start,transparent,fade==0?0:clamp(f32(t/fade)));continue;}
  /* #17975 arguments duplicate start and end colors; therefore only
     the actual middle interpolation varies (SnapToFraction step count1,
     MidpointRounding.AwayFromZero). Last end segment remains end color. */
  if(t<a)memcpy(out[i],start,4);
  else if(t<prior){float f=b==0?1:clamp(f32(f32(t-a)/b));lerp(out[i],start,s->burn_end,(float)round((double)f));}
  else memcpy(out[i],s->burn_end,4);
 }
 return true;
}
#endif
