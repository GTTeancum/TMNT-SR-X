#include "marvel_game_loaded_death_animation.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>
enum {MGD_MAX_COLORS=4096};
static const float step=.01f;
typedef struct Field {const char*name;MarvelCookedGlobalKind kind;size_t offset;} Field;
#define C(member,name) {#name,MARVEL_GLOBAL_RGBA,offsetof(MarvelGameLoadedDeathSettings,member)}
#define F(member,name) {#name,MARVEL_GLOBAL_F32,offsetof(MarvelGameLoadedDeathSettings,member)}
#define I(member,name) {#name,MARVEL_GLOBAL_I32,offsetof(MarvelGameLoadedDeathSettings,member)}
static const Field fields[]={
 C(pre,EnemyDeathFlashPreFlashColor),C(start,EnemyDeathFlashFlashStartColor),C(end,EnemyDeathFlashFlashEndColor),C(dim_start,EnemyDeathDimStartColor),C(dim_end,EnemyDeathDimEndColor),
 F(start_time,EnemyDeathFlashStartDuration),F(blend_time,EnemyDeathFlashBlendDuration),F(hold_time,EnemyDeathFlashHoldDuration),F(end_time,EnemyDeathFlashEndDuration),F(dim_time,EnemyDeathDimFadeInDuration),
 I(start_steps,EnemyDeathFlashStartStepCount),I(blend_steps,EnemyDeathFlashBlendStepCount),I(end_steps,EnemyDeathFlashEndStepCount)
};
#undef C
#undef F
#undef I
typedef struct Read {MarvelGameLoadedDeathSettings settings;unsigned mask;} Read;
static bool visit(void*u,const MarvelCookedGlobalField*f){
 Read*r=u;
 if(f->list)return true;
 for(unsigned i=0;i<sizeof fields/sizeof fields[0];i++)if(!strcmp(f->name,fields[i].name)){
  if(r->mask&(1u<<i)||f->kind!=fields[i].kind)return false;
  uint8_t*p=(uint8_t*)&r->settings+fields[i].offset;
  if(f->kind==MARVEL_GLOBAL_RGBA){if(f->width!=4)return false;memcpy(p,f->u.rgba,4);}
  else if(f->kind==MARVEL_GLOBAL_F32){if(f->width!=1||!isfinite(f->u.floats[0]))return false;memcpy(p,&f->u.floats[0],sizeof(float));}
  else if(f->kind==MARVEL_GLOBAL_I32){if(f->width!=1)return false;memcpy(p,&f->u.ints[0],sizeof(int32_t));}
  else return false;
  r->mask|=1u<<i;return true;
 }
 return true;
}
bool marvel_game_loaded_death_settings(MarvelCookedBytes bytes,MarvelGameLoadedDeathSettings*out){
 if(!out)return false;
 Read r={0};MarvelCookedGameSettingsOps ops={.ctx=&r,.field=visit};
 if(marvel_cooked_game_settings_read(bytes,&ops,NULL,NULL)!=MARVEL_GAME_SETTINGS_OK||r.mask!=((1u<<13)-1))return false;
 *out=r.settings;return true;
}
/* Preserve source IL single-precision operations and explicit final conv.r8
 * before Math.Ceiling/Math.Round; prevent extended intermediates/FMA. */
static float f32(float v){volatile float f=v;return f;}
static float clamp(float v){return v<0.f?0.f:v>1.f?1.f:v;}
static float pos(float v){return fmaxf(v,0.f);}
static float fraction(float value,int32_t n){
 if(n<1)n=1;
 float scale=(float)n;
 /* ParisMath #12394 exact Math.Round(double, MidpointRounding.AwayFromZero=1). */
 return f32((float)round((double)f32(value*scale))/scale);
}
static void lerp(uint8_t out[4],const uint8_t a[4],const uint8_t b[4],float r){
 float t=clamp(r);
 for(unsigned i=0;i<4;i++){
  /* Actual FNA #1380 Clamp01, #1784 a+(b-a)*t, conv.i4,
   * Color(int,int,int,int) #1374 clamps each to 0..255. */
  float v=f32((float)a[i]+f32(f32((float)b[i]-(float)a[i])*t));
  int n=(int)v;out[i]=(uint8_t)(n<0?0:n>255?255:n);
 }
}
static bool count(float seconds,unsigned*out){
 if(!out||!isfinite(seconds)||seconds<0.f)return false;
 double n=ceil((double)f32(seconds/step));
 if(!isfinite(n)||n<0||n>MGD_MAX_COLORS)return false;
 *out=(unsigned)n;return true;
}
bool marvel_game_loaded_death_counts(const MarvelGameLoadedDeathSettings*s,unsigned*smooth,unsigned*dim){
 if(!s||!smooth||!dim||!isfinite(s->start_time)||!isfinite(s->blend_time)||!isfinite(s->hold_time)||!isfinite(s->end_time)||!isfinite(s->dim_time))return false;
 float a=pos(s->start_time),b=pos(s->blend_time),c=pos(s->hold_time),d=pos(s->end_time);
 unsigned x=0,y=0;
 if(!count(f32(f32(f32(a+b)+c)+f32(d*1.f)),&x)||!count(f32(f32(0.f+pos(s->dim_time))+0.f),&y)||
    !x||!y||x+y>MGD_MAX_COLORS)return false;
 *smooth=x;*dim=y;return true;
}
static void smooth_at(const MarvelGameLoadedDeathSettings*s,unsigned i,unsigned n,uint8_t out[4]){
 float a=pos(s->start_time),b=pos(s->blend_time),c=pos(s->hold_time),d=pos(s->end_time),ab=f32(a+b),before=f32(ab+c);
 float t=f32((float)i*step),f;
 if(t<a){f=a==0.f?1.f:fraction(clamp(f32(t/a)),s->start_steps);lerp(out,s->pre,s->start,f);}
 else if(t<before){f=b==0.f?1.f:fraction(clamp(f32(f32(t-a)/b)),s->blend_steps);lerp(out,s->start,s->end,f);}
 else{
  f=1.f;
  if(d!=0.f&&i<n-1){float elapsed=f32(f32(f32(t-a)-b)-c);f=fraction(f32(fmodf(elapsed,d)/d),s->end_steps);}
  lerp(out,s->end,s->dim_start,f);
 }
}
static void dim_at(const MarvelGameLoadedDeathSettings*s,unsigned i,uint8_t out[4]){
 float fade=pos(s->dim_time),t=f32((float)i*step);
 lerp(out,s->dim_start,s->dim_end,fade==0.f?0.f:clamp(f32(f32(t-0.f)/fade)));
}
bool marvel_game_loaded_death_smooth(const MarvelGameLoadedDeathSettings*s,uint8_t(*out)[4],unsigned n){
 unsigned smooth,dim;
 if(!out||!marvel_game_loaded_death_counts(s,&smooth,&dim)||n!=smooth)return false;
 for(unsigned i=0;i<n;i++)smooth_at(s,i,n,out[i]);
 return true;
}
bool marvel_game_loaded_death_dim(const MarvelGameLoadedDeathSettings*s,uint8_t(*out)[4],unsigned n){
 unsigned smooth,dim;
 if(!out||!marvel_game_loaded_death_counts(s,&smooth,&dim)||n!=dim)return false;
 for(unsigned i=0;i<n;i++)dim_at(s,i,out[i]);
 return true;
}
static bool alloc_owns(const MarvelGameLoadedDeathOwner*o,MarvelDeathAllocation k,const void*p,size_t bytes,uint64_t id){
 return o&&o->ops&&p&&bytes&&id&&id!=o->game_identity&&o->ops->owns_allocation(o->ops->ctx,o,k,p,bytes,id);
}
static bool distinct(const MarvelGameLoadedDeathOwner*o,uint64_t id){
 return id&&id!=o->game_identity&&id!=o->smooth_colors.identity&&id!=o->dim_colors.identity&&id!=o->appended_colors.identity&&
 (!o->smooth||id!=o->smooth->identity)&&(!o->dim||id!=o->dim->identity);
}
static bool alloc_array(MarvelGameLoadedDeathOwner*o,MarvelDeathArray*a,MarvelDeathAllocation k,unsigned n){
 if(!n||n>MGD_MAX_COLORS||a->colors||a->identity)return false;
 a->colors=calloc(n,sizeof *a->colors);a->count=n;uint64_t id=0;
 if(!a->colors||!o->ops->register_allocation(o->ops->ctx,o,k,a->colors,n*sizeof*a->colors,&id)||!distinct(o,id))return false;
 a->identity=id;return alloc_owns(o,k,a->colors,n*sizeof*a->colors,id);
}
static bool alloc_animation(MarvelGameLoadedDeathOwner*o,MarvelDeathAnimation**out,MarvelDeathAllocation k,const MarvelDeathArray*a){
 if(*out||!a->colors||!a->count||!a->identity)return false;
 MarvelDeathAnimation*x=calloc(1,sizeof*x);if(!x)return false;*out=x;uint64_t id=0;
 if(!o->ops->register_allocation(o->ops->ctx,o,k,x,sizeof*x,&id)||!distinct(o,id))return false;
 x->identity=id;x->current=a;x->native=(FlashAnim){.delay=step,.mode=FLASH_MODE_ALPHA_BLEND,.count=(int)a->count,.colors=a->colors};
 return alloc_owns(o,k,x,sizeof*x,id);
}
static bool array_owns(const MarvelGameLoadedDeathOwner*o,const MarvelDeathArray*a,MarvelDeathAllocation k){
 return a&&a->count&&a->count<=MGD_MAX_COLORS&&alloc_owns(o,k,a->colors,a->count*sizeof*a->colors,a->identity);
}
static bool animation_owns(const MarvelGameLoadedDeathOwner*o,const MarvelDeathAnimation*x,MarvelDeathAllocation k,const MarvelDeathArray*a){
 return x&&a&&x->current==a&&x->native.mode==FLASH_MODE_ALPHA_BLEND&&x->native.delay==step&&x->native.count==(int)a->count&&x->native.colors==a->colors&&alloc_owns(o,k,x,sizeof*x,x->identity);
}
bool marvel_game_loaded_death_owns(const MarvelGameLoadedDeathOwner*o){
 if(!o||!o->ready||o->failed||!o->ops||!o->settings||!o->game_identity||!o->generation||!o->base_visited||!o->field_stored||!o->appended||
    !o->ops->owns_settings(o->ops->ctx,o,o->settings,o->source,o->game_identity,o->generation))return false;
 MarvelGameLoadedDeathSettings s;unsigned a,b;
 if(!marvel_game_loaded_death_settings(o->source,&s)||memcmp(&s,&o->fields,sizeof s)||!marvel_game_loaded_death_counts(&s,&a,&b)||a!=o->smooth_count||b!=o->dim_count||
    o->smooth_colors.count!=a||o->dim_colors.count!=b||o->appended_colors.count!=a+b||
    !array_owns(o,&o->smooth_colors,MGD_SMOOTH_COLORS)||!array_owns(o,&o->dim_colors,MGD_DIM_COLORS)||!array_owns(o,&o->appended_colors,MGD_APPENDED_COLORS)||
    !animation_owns(o,o->smooth,MGD_SMOOTH_OBJECT,&o->appended_colors)||!animation_owns(o,o->dim,MGD_DIM_OBJECT,&o->dim_colors)||
    o->enemy_death!=o->smooth||!o->ops->owns_enemy_animation(o->ops->ctx,o,o->settings,o->smooth))return false;
 const uint64_t ids[]={o->smooth_colors.identity,o->smooth->identity,o->dim_colors.identity,o->dim->identity,o->appended_colors.identity};
 for(unsigned i=0;i<5;i++)for(unsigned j=0;j<i;j++)if(ids[i]==ids[j])return false;
 for(unsigned i=0;i<a;i++){uint8_t c[4];smooth_at(&s,i,a,c);if(memcmp(c,o->smooth_colors.colors[i],4)||memcmp(c,o->appended_colors.colors[i],4))return false;}
 for(unsigned i=0;i<b;i++){uint8_t c[4];dim_at(&s,i,c);if(memcmp(c,o->dim_colors.colors[i],4)||memcmp(c,o->appended_colors.colors[a+i],4))return false;}
 return true;
}
bool marvel_game_loaded_death_build(MarvelGameLoadedDeathOwner*o,const MarvelGameLoadedDeathOps*ops,const void*settings,MarvelCookedBytes source,uint64_t game,uint64_t gen){
 if(!o||o->ops||o->ready||o->failed||!ops||!settings||!source.data||!source.size||!game||!gen||
    !ops->owns_settings||!ops->owns_game_loaded_visit||!ops->visit_base_game_loaded||!ops->register_allocation||!ops->owns_allocation||
    !ops->store_enemy_animation||!ops->owns_enemy_animation||!ops->owns_settings(ops->ctx,o,settings,source,game,gen)||
    !ops->owns_game_loaded_visit(ops->ctx,o,settings,game))return false;
 o->ops=ops;o->settings=settings;o->source=source;o->game_identity=game;o->generation=gen;
 if(!ops->visit_base_game_loaded(ops->ctx,o,settings))goto fail;
 o->base_visited=true;
 if(!marvel_game_loaded_death_settings(source,&o->fields)||!marvel_game_loaded_death_counts(&o->fields,&o->smooth_count,&o->dim_count))goto fail;
 /* #17975 actual Color[] allocation then fill then source new animation. */
 if(!alloc_array(o,&o->smooth_colors,MGD_SMOOTH_COLORS,o->smooth_count)||
    !marvel_game_loaded_death_smooth(&o->fields,o->smooth_colors.colors,o->smooth_count)||
    !alloc_animation(o,&o->smooth,MGD_SMOOTH_OBJECT,&o->smooth_colors))goto fail;
 /* #3649 actual retained source field store BEFORE temporary CreateLerp. */
 o->enemy_death=o->smooth;
 if(!ops->store_enemy_animation(ops->ctx,o,settings,o->smooth)||!ops->owns_enemy_animation(ops->ctx,o,settings,o->smooth))goto fail;
 o->field_stored=true;
 if(!alloc_array(o,&o->dim_colors,MGD_DIM_COLORS,o->dim_count)||
    !marvel_game_loaded_death_dim(&o->fields,o->dim_colors.colors,o->dim_count)||
    !alloc_animation(o,&o->dim,MGD_DIM_OBJECT,&o->dim_colors))goto fail;
 /* #17973 same mode, new Color[] and forward copies, set Colors on SAME
  * smooth source object. Old input arrays/temporary object kept as exact
  * native provenance, no fabricated CLR GC or extra global animation. */
 if(o->smooth->native.mode!=o->dim->native.mode||
    !alloc_array(o,&o->appended_colors,MGD_APPENDED_COLORS,o->smooth_count+o->dim_count))goto fail;
 memcpy(o->appended_colors.colors,o->smooth_colors.colors,o->smooth_count*4u);
 memcpy(o->appended_colors.colors+o->smooth_count,o->dim_colors.colors,o->dim_count*4u);
 o->smooth->current=&o->appended_colors;o->smooth->native.colors=o->appended_colors.colors;o->smooth->native.count=(int)o->appended_colors.count;
 o->appended=true;o->ready=true;
 if(marvel_game_loaded_death_owns(o))return true;
fail:o->ready=false;o->failed=true;return false;
}
const FlashAnim *marvel_game_loaded_death_get(const MarvelGameLoadedDeathOwner*o){return marvel_game_loaded_death_owns(o)?&o->smooth->native:NULL;}
#endif
