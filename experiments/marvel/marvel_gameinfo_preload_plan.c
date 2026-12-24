#include "marvel_gameinfo_preload_plan.h"
#include <string.h>
static const char*const lists[]={"ParticleHitLightVFXPath","ParticleHitBlockedVFXPath","ParticleHitElectricVFXPath","ParticleHitFireFXPath"};
typedef struct Rows {MarvelGameInfoPreloadVisit visit[MARVEL_GAMEINFO_PRELOAD_MAX_VISITS];size_t n,expected;bool seen;} Rows;
typedef struct Gather {Rows damage,hit[4];size_t damage_index;} Gather;
static bool append(Rows*r,MarvelGameInfoPreloadKind k,size_t i,MarvelCookedBytes key,int32_t count){
 if(r->n>=MARVEL_GAMEINFO_PRELOAD_MAX_VISITS||count<=0||(!key.data&&key.size))return false;
 r->visit[r->n++]=(MarvelGameInfoPreloadVisit){k,i,key,count,true};return true;
}
static bool field(void*u,const MarvelCookedGlobalField*f){Gather*g=u;
 for(size_t i=0;i<4;i++){
  Rows*r=g->hit+i;
  if(!f->list&&!strcmp(f->name,lists[i])){if(r->seen||f->kind!=MARVEL_GLOBAL_LIST_COUNT||f->u.count>MARVEL_GAMEINFO_PRELOAD_MAX_VISITS)return false;r->seen=true;r->expected=f->u.count;return true;}
  if(f->list&&!strcmp(f->list,lists[i])){
   if(!r->seen||f->index!=r->n||r->n>=r->expected||f->kind!=MARVEL_GLOBAL_STRING||f->width!=1)return false;
   /* Original foreach does not skip an authored empty string. */
   return append(r,(MarvelGameInfoPreloadKind)(MARVEL_PRELOAD_HIT_LIGHT+i),f->index,f->u.text[0],20);
  }
 }return true;
}
static bool damage(void*u,size_t i,const MarvelCookedDamageType*d){Gather*g=u;
 if(i!=g->damage_index++)return false;
 if(d->slowed_fx.size&&!append(&g->damage,MARVEL_PRELOAD_SLOWED,i,d->slowed_fx,d->slowed_fx_pool))return false;
 if(d->cosmic_hold_fx.size&&!append(&g->damage,MARVEL_PRELOAD_COSMIC_HOLD,i,d->cosmic_hold_fx,d->cosmic_hold_fx_pool))return false;
 return true;
}
bool marvel_gameinfo_preload_plan_read(MarvelCookedBytes e,MarvelCookedBytes b,uint64_t gen,MarvelGameInfoPreloadPlan*out){
 if(!out||!gen)return false;
 MarvelCookedBootEngineSettings engine;MarvelCookedStage01Globals game;
 Gather g={0};MarvelCookedGameSettingsOps ops={.ctx=&g,.field=field,.damage=damage};
 if(!marvel_cooked_boot_engine_settings(e,&engine)||engine.max_players<=0||
    marvel_cooked_game_settings_read(b,&ops,&game,NULL)!=MARVEL_GAME_SETTINGS_OK||g.damage_index!=game.damage_count||
    !game.ko_fallen_hero_path.data||!game.ko_fallen_hero_path.size)return false;
 MarvelGameInfoPreloadPlan p={.engine=e,.game=b,.generation=gen,.count=1};
 p.visits[0]=(MarvelGameInfoPreloadVisit){MARVEL_PRELOAD_FALLEN_HERO,0,game.ko_fallen_hero_path,engine.max_players,true};
 for(size_t r=0;r<5;r++){
  const Rows*x=r?g.hit+r-1:&g.damage;
  if((r&&(!x->seen||x->n!=x->expected))||x->n>MARVEL_GAMEINFO_PRELOAD_MAX_VISITS-p.count)return false;
  memcpy(p.visits+p.count,x->visit,x->n*sizeof *x->visit);p.count+=x->n;
 }
 p.prepared=true;*out=p;return true;
}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.data==b.data&&a.size==b.size;}
static bool same_plan(const MarvelGameInfoPreloadPlan*a,const MarvelGameInfoPreloadPlan*b){
 if(!a||!b||!a->prepared||!b->prepared||a->generation!=b->generation||!eq(a->engine,b->engine)||!eq(a->game,b->game)||a->count!=b->count)return false;
 for(size_t i=0;i<a->count;i++){const MarvelGameInfoPreloadVisit*x=a->visits+i,*y=b->visits+i;
  if(x->kind!=y->kind||x->source_index!=y->source_index||!eq(x->key,y->key)||x->count!=y->count||x->persistent!=y->persistent)return false;
 }return true;
}
static bool source(const MarvelGameInfoPreloadPlan*p,const MarvelGameInfoPreloadOps*o){MarvelGameInfoPreloadPlan actual;
 return p&&p->prepared&&o&&o->owns_settings&&o->owns_settings(o->ctx,p->engine,p->game,p->generation)&&
  marvel_gameinfo_preload_plan_read(p->engine,p->game,p->generation,&actual)&&same_plan(p,&actual);
}
bool marvel_gameinfo_preload_run(MarvelGameInfoPreloadRuntime*r,const MarvelGameInfoPreloadPlan*p,const MarvelGameInfoPreloadOps*o){
 if(!r||r->started||r->failed||!o||!o->owns_worker||!o->add_original_pool||!o->owns_original_pool||!source(p,o)||!o->owns_worker(o->ctx,p))return false;
 r->started=true;r->plan=p;r->ops=o;
 for(size_t i=0;i<p->count;i++){
  if(!o->owns_worker(o->ctx,p)||!o->add_original_pool(o->ctx,p->visits+i)||!o->owns_original_pool(o->ctx,p->visits+i)){r->failed=true;return false;}
  ++r->visits;
 }
 if(!source(p,o)||!o->owns_worker(o->ctx,p)){r->failed=true;return false;}
 r->complete=true;
 if(!marvel_gameinfo_preload_still_live(r)){r->complete=false;r->failed=true;return false;}
 return true;
}
bool marvel_gameinfo_preload_still_live(const MarvelGameInfoPreloadRuntime*r){
 if(!r||!r->started||!r->complete||r->failed||!r->plan||r->visits!=r->plan->count||!source(r->plan,r->ops))return false;
 for(size_t i=0;i<r->visits;i++)if(!r->ops->owns_original_pool(r->ops->ctx,r->plan->visits+i))return false;
 return true;
}
