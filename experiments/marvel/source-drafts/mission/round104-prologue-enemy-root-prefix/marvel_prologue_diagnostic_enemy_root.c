#include "marvel_prologue_diagnostic_enemy_root.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
/* Real R57 same original process, same current ContentManager Monitor,
 * Scene2d source lifetime, and typed reader. No owner claim from row count. */
static bool root(const MarvelPrologueDiagnosticEnemyRoot*o){
 const MarvelPrologueProcessSceneRoot*s=o?o->scene_root:NULL;
 const MarvelPrologueDiagnosticReader*d=s?&s->reader:NULL;
 const MarvelPrologueSceneContentLoad*c=s?s->content:NULL;
 const MarvelProductProcessCtor*p=s?s->process:NULL;
 return o&&o->prepared&&!o->failed&&s&&s->prepared&&!s->failed&&s->static_complete&&p&&
 p->prepared&&!p->failed&&p->globals==s->globals&&p->generation==s->globals->generation&&
 p->thread==SDL_ThreadID()&&d&&d->prepared&&!d->failed&&d->scene==&s->scene&&d->content==c&&
 s->scene.diagnostic&&s->scene.diagnostic_prefix_read&&s->scene.diagnostic_content==c&&s->scene.scene==s->native_scene&&
 s->source_lifetime&&s->native_lifetime&&s->scene.source_lifetime==s->source_lifetime&&s->scene.native_lifetime==s->native_lifetime&&
 !s->scene.stage_owner&&!s->scene.ticket&&!s->scene.scene_id&&c&&c->process==p&&c->thread==SDL_ThreadID()&&
 c->entered&&c->locked&&c->phase==MPC_SCENE_READ&&p->paris_object_scope==3&&c->scene==&s->scene&&
 d->catalog&&marvel_prologue_scene_content_owns_read(c,&s->scene,d->catalog->accepted_scene)&&
 d->ops&&d->ops->owns_reader(d->ops->ctx,d)&&
 d->camblock_005_enabled&&o->settings&&o->settings->globals==s->globals&&o->settings->generation==p->generation&&
 o->settings->serial==p->serial&&marvel_product_settings_ctor_owns((void*)o->settings,MARVEL_CTOR_GAME_SETTINGS,o->settings->game_id);
}
static bool source(const MarvelPrologueDiagnosticEnemyRoot*o,const MarvelDiagnosticRusher*r){
 if(!root(o)||!r)return false;
 const MarvelPrologueDiagnosticReader*d=&o->scene_root->reader;
 const MarvelDiagnosticBlockSource*b=&d->block_005;
 MarvelPrologueLayerItem prior={0};
 return d->entered&&d->rusher_root==&o->rusher_ops&&d->rusher_prefix==r&&r->ops==&o->rusher_ops&&
 r->layer==&d->layer&&r->data==d->wrappers[10]&&r->typed==d->catalog->objects+10&&
 r->layer->diagnostic&&r->layer->phase==MARVEL_PROLOGUE_LAYER_EMIT&&r->layer->emitted==10&&
 r->layer->constructing_row==r->typed&&d->wrapper_count==11&&r->data->typed==r->typed&&
 d->ops->owns_gameobjectdata(d->ops->ctx,d,r->data)&&!r->data->game_object&&!r->data->character&&
 d->block_count==5&&b->data==d->wrappers[9]&&b->block&&b->block->appended&&
 marvel_prologue_scene_read_item(d->scene,&d->layer,9,&prior)&&prior.data==b->data&&
 prior.body==&b->block->native.obj&&prior.typed==b->block->typed&&prior.member==b->data->member&&
 prior.incarnation==b->data->incarnation&&marvel_product_prologue_camblock_owns(b->block,&prior)&&
 r->native.c.obj.kind==OBJ_ENEMY&&!r->native.c.obj.vt&&!r->native.c.obj.initialized&&!r->native.c.scene&&!r->native.data;
}
static bool new_id(MarvelPrologueDiagnosticEnemyRoot*o,const MarvelDiagnosticRusher*r,uint64_t*out){
 if(!source(o,r)||!out||*out||!marvel_product_global_services_identity_begin(o->scene_root->globals))return false;
 uint64_t*serial=o->scene_root->globals->serial;bool ok=*serial<UINT64_MAX;
 if(ok)*out=++*serial;
 return marvel_product_global_services_identity_end(o->scene_root->globals)&&ok;
}
static bool rusher_scope(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase p){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 return source(o,r)&&r->phase==p&&(p==RDR_ALLOCATE||p==RDR_DERIVED_CTOR||p==RDR_ENEMY_BASE_CTOR)&&
 (!o->native||o->native==r);
}
static bool retain_native(void*u,MarvelDiagnosticRusher*r,uint64_t id){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 if(!rusher_scope(u,r,RDR_ALLOCATE)||o->native||o->native_incarnation||!id||id!=r->data->incarnation||
 r->native.c.obj.index!=-1||r->native.c.obj.name||r->native.c.obj.active||r->native.c.obj.disposed)return false;
 o->native=r;o->native_incarnation=id;return true;
}
static bool owns_native(void*u,const MarvelDiagnosticRusher*r,uint64_t id){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 return source(o,r)&&o->native==r&&id&&o->native_incarnation==id&&r->data->incarnation==id;
}
static bool retain_derived(void*u,MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPart k,const void*x,uint64_t*out){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 if(!rusher_scope(u,r,RDR_DERIVED_CTOR)||k<1||k>RDR_EXPLODE_SOUND||k!=o->derived_count+1||!x||o->derived[k]||!new_id(o,r,out))return false;
 o->derived[k]=x;o->derived_id[k]=*out;++o->derived_count;return true;
}
static bool owns_derived(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPart k,const void*x,uint64_t id){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 return source(o,r)&&k>=1&&k<=o->derived_count&&k<=RDR_EXPLODE_SOUND&&x&&o->derived[k]==x&&id&&o->derived_id[k]==id;
}
static bool enemy_scope(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPhase p){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 return rusher_scope(u,r,RDR_ENEMY_BASE_CTOR)&&e==&r->enemy_ctor&&e->ops==&o->enemy_ops&&e->phase==p&&
 p>=MDEC_PREFIX&&p<=MDEC_REMAINDER_UNAVAILABLE&&o->derived_count==RDR_EXPLODE_SOUND&&o->native==r;
}
static bool retain_enemy(void*u,const MarvelDiagnosticRusher*r,MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPart k,const void*x,size_t n,uint64_t*out){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 if(!enemy_scope(u,r,e,e->phase)||k<1||k>MDEC_GRUDGE_FLOAT_VALUES||k!=o->enemy_count+1||!x||!n||o->enemy[k]||!new_id(o,r,out))return false;
 o->enemy[k]=x;o->enemy_size[k]=n;o->enemy_id[k]=*out;++o->enemy_count;return true;
}
static bool owns_enemy(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelDiagnosticEnemyCtorPart k,const void*x,size_t n,uint64_t id){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 return enemy_scope(u,r,e,e->phase)&&k>=1&&k<=o->enemy_count&&k<=MDEC_GRUDGE_FLOAT_VALUES&&x&&o->enemy[k]==x&&n&&o->enemy_size[k]==n&&id&&o->enemy_id[k]==id;
}
static bool settings_singleton(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,MarvelEnemyCtorSettingVisit v,const MarvelProductSettingsCtor**out,const void**obj,uint64_t*id){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 if(!enemy_scope(u,r,e,e->phase)||!e->prefix_complete||v<MECS_ARMOR_COLOR||v>MECS_BURN_END_TIME||
 v!=e->settings_reads+1||v!=o->singleton_visits+1||e->blocked_getter!=v||!out||*out||!obj||*obj||!id||*id)return false;
 MarvelDiagnosticEnemyCtorPhase wanted=v<=MECS_ARMOR_DURATION?MDEC_FIRST_SETTINGS:v<=MECS_REINFORCED_DURATION?MDEC_REINFORCED_SETTINGS:v<=MECS_BREAK_DURATION?MDEC_BREAK_SETTINGS:MDEC_BURN_SETTINGS;
 unsigned prior=v<=MECS_ARMOR_DURATION?0:v<=MECS_REINFORCED_DURATION?1:v<=MECS_BREAK_DURATION?2:3;
 const MarvelProductSettingsCtor*s=o->settings;
 const MarvelProductProcessCtor*p=o->scene_root->process;
 if(e->phase!=wanted||e->flash_count!=prior||o->enemy_count!=5+prior*2||
 !p->game_create_or_load_complete||!p->game_cache_item||!p->game_cache_item->object||
 p->game_cache_item->object!=&p->globals->data->game||p->game_cache_item->object_identity!=s->game_id)return false;
 /* #3647 actual backing read. R103 separately calls the property getter
    on this same actual typed GameSettings object. Do not query a property
    before the source singleton call or accept a supplied literal value. */
 *out=s;*obj=p->game_cache_item->object;*id=s->game_id;++o->singleton_visits;return true;
}
static bool engine_singleton(void*u,const MarvelDiagnosticRusher*r,const MarvelDiagnosticEnemyCtor*e,unsigned occurrence,const MarvelProductSettingsCtor**out,const void**obj,uint64_t*id){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 if(!enemy_scope(u,r,e,e->phase)||!e->tail_before_grudge||e->flash_count!=4||e->settings_reads!=14||
 occurrence<1||occurrence>2||occurrence!=e->engine_reads+1||occurrence!=o->engine_visits+1||
 !out||*out||!obj||*obj||!id||*id)return false;
 const MarvelProductSettingsCtor*s=o->settings;
 const MarvelProductProcessCtor*p=o->scene_root->process;
 const MarvelSourceObjectCacheItem*item=NULL;
 if(e->phase!=(occurrence==1?MDEC_GRUDGE_INT:MDEC_GRUDGE_FLOAT)||
 o->enemy_count!=(unsigned)(occurrence==1?MDEC_GRUDGE_INT_OBJECT:MDEC_GRUDGE_FLOAT_OBJECT)||
 !p->engine_create_or_load_complete||!p->engine_binary_complete||!p->engine_cache_item||
 !p->engine_cache_item->object||p->engine_cache_item->object!=&s->engine||
 p->engine_cache_item->object_identity!=s->engine_id||p->engine_binary_identity!=s->engine_id||
 !marvel_source_object_cache_lookup(&p->typed_global,"global/enginesettings",&item)||item!=p->engine_cache_item||
 !s->engine_game_loaded||!marvel_product_settings_ctor_owns((void*)s,MARVEL_CTOR_ENGINE_SETTINGS,s->engine_id))return false;
 /* Actual #18582 static field read; caller then reads current
    EngineSettings.MaxPlayers backing through #18480. */
 *out=s;*obj=p->engine_cache_item->object;*id=s->engine_id;++o->engine_visits;return true;
}
static void blocked(void*u,MarvelDiagnosticRusher*r,MarvelDiagnosticRusherPhase p){
 MarvelPrologueDiagnosticEnemyRoot*o=u;
 if(o&&o->native==r&&r->failed&&r->blocked_phase==p&&!o->blocked){o->blocked=p;o->failed=true;}
}
bool marvel_prologue_diagnostic_enemy_root_bind(MarvelPrologueDiagnosticEnemyRoot*o,MarvelPrologueProcessSceneRoot*s,const MarvelProductSettingsCtor*settings){
 if(!o||o->prepared||o->scene_root||!s||!settings||s->reader.entered||s->reader.rusher_root)return false;
 o->scene_root=s;o->settings=settings;o->prepared=true;
 if(!root(o)){o->failed=true;return false;}
 o->enemy_ops=(MarvelDiagnosticEnemyCtorOps){.ctx=o,.owns=enemy_scope,.retain_part=retain_enemy,.owns_part=owns_enemy,.read_settings_singleton=settings_singleton,.read_engine_singleton=engine_singleton};
 o->rusher_ops=(MarvelDiagnosticRusherOps){.ctx=o,.owns=rusher_scope,.retain_native=retain_native,.owns_native=owns_native,
 .retain_part=retain_derived,.owns_part=owns_derived,.blocked=blocked,.enemy_ctor=&o->enemy_ops};
 if(!marvel_prologue_diagnostic_reader_bind_rusher_prefix(&s->reader,&o->rusher_ops)){o->failed=true;return false;}
 return true;
}
#endif
