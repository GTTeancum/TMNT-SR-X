#include "marvel_product_postboot_frontend.h"
#include <stdlib.h>
#include <string.h>
static bool fail(MarvelProductPostbootFrontend*f){if(f)f->failed=true;return false;}
static bool kind(MarvelNYNativeContextKind k){return k==MARVEL_NY_NATIVE_MISSION_SELECT||k==MARVEL_NY_NATIVE_CHARACTER_SELECT;}
static const char*key(MarvelNYNativeContextKind k){
 return k==MARVEL_NY_NATIVE_MISSION_SELECT?"Menu\\Project\\MissionSelect":"Menu\\Project\\CharacterSelect";
}
static const char*nested_key(MarvelNYNativeContextKind k){
 return k==MARVEL_NY_NATIVE_MISSION_SELECT?"Menu\\Project\\MissionSelectItem":"Menu\\Project\\CharacterSelectPanel";
}
static bool live(const MarvelProductPostbootFrontend*f){
 return f&&f->prepared&&!f->failed&&kind(f->kind)&&f->binding&&f->binding->bound&&!f->binding->failed&&
    f->binding->app&&f->binding->app->postboot_bound&&!f->binding->app->failed&&f->ops&&
    f->ops->owns_actual_allocation(f->ops->ctx,f);
}
static bool entering(const MarvelProductPostbootFrontend*f){
 return live(f)&&f->info&&f->constructed&&f->info->object==f&&
   marvel_product_postboot_registry_owns_entering(&f->binding->registry,f->info);
}
static bool phase(const MarvelProductPostbootFrontend*f,unsigned n){
 return live(f)&&f->info&&marvel_product_postboot_registry_owns_info(&f->binding->registry,f->info,n);
}
static MarvelCookedBytes string(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
bool marvel_product_postboot_frontend_prepare(MarvelProductPostbootFrontend*f,MarvelProductPostbootRootBinding*b,MarvelNYNativeContextKind k,const MarvelProductPostbootFrontendOps*p,const MarvelProductMenuContextOps*o){
 if(!f||f->prepared||f->failed||!b||!b->bound||b->failed||b->app->handed_off||!kind(k)||!p||!o||
    !p->owns_actual_allocation||!p->construct_subtype_prefix||!p->read_actual_menu||!p->bind_actual_typed_menu||
    !p->art||!p->init_subtype_tail||!p->reset_subtype_tail||!p->owns_subtype_init_reset||!p->owns_nested_load_visit)return false;
 *f=(MarvelProductPostbootFrontend){.binding=b,.ops=p,.menu_ops=o,.kind=k,.prepared=true};
 return live(f)||fail(f);
}
bool marvel_product_postboot_frontend_construct(void*u,const MarvelProductPostbootInfo*i,const void**out){
 MarvelProductPostbootFrontend*f=u;
 if(!live(f)||!i||!out||*out||f->info||f->phase||f->constructed||i->kind!=f->kind||i->object||
   !marvel_product_postboot_registry_owns_info(&f->binding->registry,i,2))return fail(f);
 f->info=i;f->phase=1;
 if(!f->ops->construct_subtype_prefix(f->ops->ctx,f))return fail(f);
 /* Actual #13895 base ctor loads typed GameMenu before source ContextInfo
    publishes the constructed subtype. No synthetic registration. */
 f->phase=2; const char*k=key(i->kind);f->menu_visit=string(k);
 MarvelCookedBytes raw={0};size_t rows=i->kind==MARVEL_NY_NATIVE_MISSION_SELECT?92:39, fields=i->kind==MARVEL_NY_NATIVE_MISSION_SELECT?920:294;
 if(!f->ops->read_actual_menu(f->ops->ctx,i,k,&f->menu_content,&raw)||!f->menu_content||!raw.data||!raw.size)return fail(f);
 f->nodes=calloc(rows,sizeof *f->nodes);f->fields=calloc(fields,sizeof *f->fields);
 if(!f->nodes||!f->fields)return fail(f);
 f->typed=(MarvelFrontendMenu){.nodes=f->nodes,.fields=f->fields,.capacity=rows,.field_capacity=fields};
 if(!marvel_cooked_frontend_menu_read(f->menu_visit,raw,&f->typed)||f->typed.count!=rows||f->typed.field_count!=fields||
   !f->ops->bind_actual_typed_menu(f->ops->ctx,i,f->menu_content,&f->typed))return fail(f);
 const MarvelNativeMenuArtOps*a=f->ops->art(f->ops->ctx,f);
 if(!a||!a->allocate_source_identity||!a->construct_source_control||!marvel_native_menu_tree_construct(&f->tree,&f->typed,f->menu_content,f->binding->app->serial,a))return fail(f);
 if(f->nested_visit||f->nested_key.data)return fail(f);
 f->menu_visit=(MarvelCookedBytes){0};
 f->phase=3;
 if(!marvel_product_menu_context_construct(&f->menu,f->menu_ops,f->binding->app->globals,
   i->kind==MARVEL_NY_NATIVE_MISSION_SELECT?MARVEL_PRODUCT_MENU_MISSION_SELECT:MARVEL_PRODUCT_MENU_CHARACTER_SELECT,
   i->context,&f->tree,a)||!phase(f,2))return fail(f);
 f->phase=0;f->constructed=true;*out=f;return true;
}
bool marvel_product_postboot_frontend_owns_object(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontend*f=u;
 /* Registry calls on worker or synchronized joined main. No recursion into
    registry_read. Exact source row pointer/object and immutable ctor record. */
 return live(f)&&i&&i==f->info&&i->kind==f->kind&&i->object==f&&i->constructed&&f->constructed&&
    f->menu.context==i->context&&f->menu.tree==&f->tree&&f->tree.typed==&f->typed&&
    f->tree.content_owner==f->menu_content&&f->tree.live&&!f->tree.failed;
}
bool marvel_product_postboot_frontend_enter(void*u,MarvelNYNativeContextKind k,uint64_t t,uint64_t id){
 MarvelProductPostbootFrontend*f=u;
 if(!entering(f)||f->entered||f->phase||f->kind!=k||f->info->ticket!=t||f->info->context!=id)return fail(f);
 /* Actual #1881/#1632 call MenuContext.Init first, then subtype Init tail. */
 f->phase=4;
 if(!marvel_product_menu_context_init_prefix(&f->menu)||!marvel_product_menu_context_init_finish(&f->menu)||
    f->info->base_init!=1)return fail(f);
 f->phase=5;
 if(!f->ops->init_subtype_tail(f->ops->ctx,f)||f->nested_visit||f->nested_key.data||f->menu_visit.data)return fail(f);
 /* Actual #1882/#1638 call MenuContext.Reset first, then subtype Reset tail. */
 f->phase=6;
 if(!marvel_product_menu_context_reset(&f->menu)||f->info->base_reset!=1||f->menu.reset_visits!=1)return fail(f);
 f->phase=7;
 if(!f->ops->reset_subtype_tail(f->ops->ctx,f)||f->nested_visit||f->nested_key.data||f->menu_visit.data||
    !f->ops->owns_subtype_init_reset(f->ops->ctx,f)||!marvel_product_menu_context_owns(&f->menu,true))return fail(f);
 f->phase=0;f->entered=true;return true;
}
bool marvel_product_postboot_frontend_owns_menu_context(void*u,const MarvelProductMenuContext*m){
 MarvelProductPostbootFrontend*f=u;MarvelProductContextSnapshot s={0};
 if(!live(f)||!m||m!=&f->menu||!f->info||m->context!=f->info->context||
    m->tree!=&f->tree||m->globals!=f->binding->app->globals)return false;
 if(!f->constructed)return f->phase==3&&phase(f,2)&&!f->info->object;
 const MarvelProductPostbootRegistry*r=&f->binding->registry;
 if(!marvel_product_context_state_read(r->state,&s)||!s.handed_off||!s.postboot_bound||
    s.context!=f->info->context||s.ticket!=f->info->ticket||s.postboot_kind!=f->kind||s.actual_source_object!=f)return false;
 /* A source loader may own mutable native state only on actual TLS.
    Main reads the native row only after source worker pointer cleared. */
 if(s.worker){
    if(!s.worker_alive||!marvel_product_postboot_loader_owns_worker(r->loader,s.ticket,s.worker))return false;
 }else if(SDL_ThreadID()!=r->loader->main_thread||!f->entered||!f->focused)return false;
 return r->current==f->info&&f->info->constructed&&!f->info->retired&&f->info->object==f;
}
bool marvel_product_postboot_frontend_owns_menu_constructor(void*u,const MarvelProductMenuContext*m){
 MarvelProductPostbootFrontend*f=u;return marvel_product_postboot_frontend_owns_menu_context(f,m)&&
    !f->constructed&&f->phase==3&&m->constructor_live&&phase(f,2);
}
bool marvel_product_postboot_frontend_owns_menu_init(void*u,const MarvelProductMenuContext*m){
 MarvelProductPostbootFrontend*f=u;return marvel_product_postboot_frontend_owns_menu_context(f,m)&&
    f->phase==4&&entering(f)&&!m->initialized;
}
bool marvel_product_postboot_frontend_owns_base_visit(void*u,uint64_t id,MarvelNYNativeContextKind k,unsigned v){
 MarvelProductPostbootFrontend*f=u;
 return entering(f)&&f->info->context==id&&f->kind==k&&
   ((v==1&&f->phase==4&&!f->menu.prefix&&!f->info->base_init)||(v==2&&f->phase==6&&f->menu.initialized&&f->info->base_init==1&&!f->info->base_reset));
}
bool marvel_product_postboot_frontend_base_init(void*u,const MarvelProductMenuContext*m){
 MarvelProductPostbootFrontend*f=u;
 return f&&m==&f->menu&&marvel_product_postboot_frontend_owns_base_visit(f,m->context,f->kind,1)&&
   marvel_product_postboot_registry_base_visit(&f->binding->registry,m->context,f->kind,1);
}
bool marvel_product_postboot_frontend_base_reset(void*u,const MarvelProductMenuContext*m){
 MarvelProductPostbootFrontend*f=u;
 return f&&m==&f->menu&&marvel_product_postboot_frontend_owns_base_visit(f,m->context,f->kind,2)&&
   marvel_product_postboot_registry_base_visit(&f->binding->registry,m->context,f->kind,2);
}
bool marvel_product_postboot_frontend_owns_init_reset(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontend*f=u;return marvel_product_postboot_frontend_owns_object(f,i)&&f->entered&&!f->phase&&
   i->base_init==1&&i->base_reset==1&&!i->base_uninit&&f->menu.reset_visits==1&&
   f->ops->owns_subtype_init_reset(f->ops->ctx,f)&&marvel_product_menu_context_owns(&f->menu,true);
}
bool marvel_product_postboot_frontend_load(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontend*f=u;
 /* Neither subtype overrides original Context.Load #19970 literal ret. */
 if(!f||i!=f->info||!phase(f,7)||!marvel_product_postboot_frontend_owns_init_reset(f,i)||f->load_returned||f->focused)return fail(f);
 f->load_returned=true;return true;
}
bool marvel_product_postboot_frontend_regain_focus(void*u,const MarvelProductPostbootInfo*i){
 MarvelProductPostbootFrontend*f=u;
 if(!f||i!=f->info||!phase(f,8)||!f->load_returned||f->focused||!marvel_product_postboot_frontend_owns_init_reset(f,i))return fail(f);
 f->phase=8;
 if(!marvel_product_menu_context_regain_focus(&f->menu))return fail(f);
 f->phase=0;f->focused=true;return true;
}
static bool nested_scope(const MarvelProductPostbootFrontend*f,const void*v,MarvelCookedBytes k){
 if(!live(f)||!v||!marvel_cooked_string_equals(k,nested_key(f->kind))||
    !f->ops->owns_nested_load_visit(f->ops->ctx,f,v,k))return false;
 if(f->kind==MARVEL_NY_NATIVE_CHARACTER_SELECT&&f->phase==2&&phase(f,2)&&f->tree.constructing_source){
    /* #1865 SubMenuControl.Read -> #14406 set_MenuPath, actual
       nonserializing source forced reload (#20055 Unload then Load).
       Authenticate exact physical native panel being constructed. */
    const MarvelNativeMenuControl*c=v;
    for(size_t n=0;n<f->tree.count;++n)if(c==f->tree.node+n){
       if(n!=f->tree.source_constructed||c->ordinal!=n||!c->live||c->typed!=&f->typed||
          c->source!=f->typed.nodes+n||!marvel_cooked_string_equals(c->source->base.reader_name,"ParisSerializer.SubMenuControlReadWriter"))return false;
       const MarvelFrontendField*path=marvel_cooked_frontend_field(&f->typed,n,"MenuPath");
       return path&&path->kind==MARVEL_FRONTEND_STRING&&marvel_cooked_string_equals(path->value.text,nested_key(f->kind));
    }
    return false;
 }
 /* Any Mission item load must be a distinct independently proved actual
    subtype source occurrence; do not infer one per StageData row. */
 return f->kind==MARVEL_NY_NATIVE_MISSION_SELECT&&entering(f)&&(f->phase==5||f->phase==7);
}
bool marvel_product_postboot_frontend_owns_menu_visit(void*u,const MarvelProductPostbootInfo*i,MarvelCookedBytes k){
 MarvelProductPostbootFrontend*f=u;
 if(!live(f)||i!=f->info||!k.data)return false;
 MarvelCookedBytes expected=f->nested_visit?f->nested_key:f->menu_visit;
 if(!expected.data||expected.size!=k.size||memcmp(expected.data,k.data,k.size))return false;
 return f->nested_visit?nested_scope(f,f->nested_visit,k):
    f->phase==2&&phase(f,2)&&marvel_cooked_string_equals(k,key(f->kind));
}
bool marvel_product_postboot_frontend_begin_nested(MarvelProductPostbootFrontend*f,const void*v,MarvelCookedBytes k){
 if(!f||f->nested_visit||f->nested_key.data||!nested_scope(f,v,k))return fail(f);
 f->nested_visit=v;f->nested_key=k;return true;
}
bool marvel_product_postboot_frontend_end_nested(MarvelProductPostbootFrontend*f,const void*v){
 if(!f||!v||v!=f->nested_visit||!marvel_product_postboot_frontend_owns_menu_visit(f,f->info,f->nested_key))return fail(f);
 f->nested_visit=NULL;f->nested_key=(MarvelCookedBytes){0};return true;
}
