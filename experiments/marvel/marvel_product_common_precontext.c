#include "marvel_product_common_precontext.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_product_source_singletons.h"
#include <string.h>
static bool span(MarvelCookedBytes a,MarvelCookedBytes b)
{return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool live(const MarvelProductCommonPrecontext*p)
{
 return p&&p->prepared&&p->globals&&p->globals->prepared&&p->globals->constructed&&!p->globals->failed&&p->globals->data&&
    p->workers&&p->boot&&p->context&&p->context->ready&&p->context->boot==p->boot&&p->context->globals==p->globals&&
    p->context->generation==p->generation&&p->globals->generation==p->generation&&p->collision&&p->collision->prepared&&
    p->collision->globals==p->globals&&p->collision->generation==p->generation&&p->network&&p->common;
}
bool marvel_product_common_precontext_prepare(MarvelProductCommonPrecontext*p,MarvelProductGlobalServices*g,
    MarvelProductBootWorkerOwner*w,MarvelStage01NativeBootRuntime*b,MarvelProductContextState*c,
    MarvelProductCollisionFlagOwner*f,MarvelProductLocalNetwork*n,MarvelStage01ProductCommonOwner*a)
{
 if(!p||p->prepared||!g||!g->prepared||!g->constructed||g->failed||!w||!b||!c||!f||!n||!a||
    a->prepared||a->class_only||a->room||a->active||f->globals!=g||!marvel_product_context_state_owns_boot(c,b,g))return false;
 *p=(MarvelProductCommonPrecontext){.globals=g,.workers=w,.boot=b,.context=c,.collision=f,.network=n,.common=a,
    .generation=g->generation,.prepared=true};
 return live(p);
}
bool marvel_product_common_precontext_owns_globals(void*u,MarvelCookedBytes e,MarvelCookedBytes g,uint64_t gen)
{
 MarvelProductCommonPrecontext*p=u;
 if(!live(p)||gen!=p->generation)return false;
 const MarvelStage01ProductGlobalData*d=p->globals->data;
 return d->prepared&&!d->failed&&d->generation==gen&&span(e,d->engine_source)&&span(g,d->game_source)&&
    span(e,p->globals->engine)&&span(g,p->globals->game)&&
    marvel_stage01_product_global_content_owns(d->content,(MarvelCookedBytes){(const uint8_t*)"Global/EngineSettings",21},e,gen)&&
    marvel_stage01_product_global_content_owns(d->content,(MarvelCookedBytes){(const uint8_t*)"Global/GameSettings",19},g,gen);
}
bool marvel_product_common_precontext_owns_worker(void*u)
{
 MarvelProductCommonPrecontext*p=u;
 return live(p)&&p->workers->prepared&&!p->workers->failed&&p->workers->globals==p->globals&&
    p->workers->manager==p->context->manager&&p->workers->generation==p->generation&&
    p->globals->preload==&p->workers->source&&marvel_product_boot_worker_owner_current_role(p->workers,MARVEL_PRELOAD_CHARACTER_MANAGER);
}
static bool snapshot(MarvelProductCommonPrecontext*p,MarvelProductContextSnapshot*v)
{
 if(!live(p)||!v||p->common->class_only||p->common->room||p->common->active||!marvel_product_context_state_read(p->context,v)||
    v->manager!=p->context->manager||v->generation!=p->generation||v->handed_off||v->editor)return false;
 /* This is the actual source top ContextInfo receipt synchronized
  * with real install/retire under ContextState's mutex. The original
  * Logo/OpenVideo/MainMenu source classes have no Scene2d.Active. */
 if(!v->context)return !v->ticket&&!v->actual_source_object;
 if(!v->ticket||!v->actual_source_object)return false;
 if(v->kind==MARVEL_BOOT_LOGO)return v->actual_source_object==&p->boot->session.logo;
 if(v->kind==MARVEL_BOOT_VIDEO)return v->actual_source_object==&p->boot->session.opening;
 return v->kind==MARVEL_BOOT_MAIN&&v->actual_source_object!=&p->boot->session.logo&&v->actual_source_object!=&p->boot->session.opening;
}
bool marvel_product_common_precontext_read_flags(void*u,MarvelProductEngineFlags*out)
{
 MarvelProductCommonPrecontext*p=u;MarvelProductContextSnapshot v;bool network,editor;
 if(!out||!snapshot(p,&v)||!marvel_product_common_precontext_owns_worker(p)||
    !marvel_product_local_network_connected(p->network,&network)||p->network->generation!=p->generation)return false;
 MarvelProductSourceSingletons*s=p->globals->source_singletons;
 if(!s||!s->prepared||s->failed||s->globals!=p->globals||s->generation!=p->generation||!s->ops||
    !s->ops->read_actual_editor_mode(s->ops->ctx,&editor)||editor!=v.editor)return false;
 *out=(MarvelProductEngineFlags){.context=v.context,.editor=v.editor,.network_connected=network,.loading=v.loading,.use_global_content=v.use_global_content};
 return true;
}
bool marvel_product_common_precontext_owns_frontend(void*u,uint64_t id)
{
 MarvelProductCommonPrecontext*p=u;MarvelProductContextSnapshot v;
 return id&&snapshot(p,&v)&&v.context==id;
}
bool marvel_product_common_precontext_owns_global_write(void*u,bool value)
{
 (void)value;
 MarvelProductCommonPrecontext*p=u;
 /* Original CharacterManager.Setup writes before/after the AddPool
  * dictionary scope. Original every actual pool allocation writes while
  * owning its source recursive pool lock, even before common actor. */
 return live(p)&&(marvel_product_common_precontext_owns_worker(p)||
    marvel_product_collision_flags_owns_pool_scope(p->collision));
}
bool marvel_product_common_precontext_set_global(void*u,bool value)
{
 MarvelProductCommonPrecontext*p=u;
 return live(p)&&marvel_product_common_precontext_owns_global_write(p,value)&&marvel_product_context_state_use_global(p->context,value);
}
bool marvel_product_common_precontext_read_collision(void*u,bool*out)
{
 MarvelProductCommonPrecontext*p=u;return live(p)&&marvel_product_collision_flags_read(p->collision,out);
}
bool marvel_product_common_precontext_set_collision(void*u,bool value)
{
 MarvelProductCommonPrecontext*p=u;return live(p)&&marvel_product_collision_flags_set(p->collision,value);
}
