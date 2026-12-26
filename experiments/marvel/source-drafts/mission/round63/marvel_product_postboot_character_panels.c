#include "marvel_product_postboot_character_panels.h"
#include <string.h>
static const char path[]="Menu\\Project\\CharacterSelectPanel";
static const unsigned ordinals[]={3,7,11,15};
static const char*const names[]={"Panel0","Panel1","Panel2","Panel3"};
static bool fail(MarvelProductPostbootCharacterPanels*p){if(p)p->failed=true;return false;}
static bool live(const MarvelProductPostbootCharacterPanels*p){
 return p&&p->prepared&&!p->failed&&p->owner&&p->owner->prepared&&!p->owner->failed&&
    p->owner->kind==MARVEL_NY_NATIVE_CHARACTER_SELECT&&p->owner->binding&&p->owner->binding->bound&&
    p->disc&&p->disc->postboot==&p->owner->binding->registry&&p->ops;
}
static int index_of(const MarvelProductPostbootCharacterPanels*p,const MarvelNativeMenuControl*c){
 if(!live(p)||!c)return -1;
 const MarvelNativeMenuTree*t=&p->owner->tree;
 for(unsigned i=0;i<4;i++)if(c==t->node+ordinals[i]){
    if(c->ordinal!=ordinals[i]||c->typed!=&p->owner->typed||c->source!=c->typed->nodes+c->ordinal||
       !c->live||!marvel_cooked_string_equals(c->source->base.reader_name,"ParisSerializer.SubMenuControlReadWriter")||
       !marvel_cooked_string_equals(c->source->base.name,names[i]))return -1;
    const MarvelFrontendField*f=marvel_cooked_frontend_field(c->typed,c->ordinal,"MenuPath");
    return f&&f->kind==MARVEL_FRONTEND_STRING&&marvel_cooked_string_equals(f->value.text,path)?(int)i:-1;
 }
 return -1;
}
bool marvel_product_postboot_character_panels_prepare(MarvelProductPostbootCharacterPanels*p,MarvelProductPostbootFrontend*f,MarvelProductFrontendDiscProvider*d,const MarvelProductCharacterPanelOps*o){
 if(!p||p->prepared||p->failed||!f||!f->prepared||f->constructed||f->info||!d||!o||!o->owns_actual_set_menu_path||
    !o->actual_art||!o->assign_actual_submenu||!o->owns_actual_submenu||!o->owns_actual_init_visit||!o->owns_actual_reset_visit||
    !o->reset_actual_nested_menu)return false;
 *p=(MarvelProductPostbootCharacterPanels){.owner=f,.disc=d,.ops=o,.prepared=true};return live(p)||fail(p);
}
bool marvel_product_postboot_character_panel_owns_nested_visit(void*u,const MarvelProductPostbootFrontend*f,const void*v,MarvelCookedBytes k){
 MarvelProductPostbootCharacterPanels*p=u;const MarvelNativeMenuControl*c=v;int n=index_of(p,c);
 return n>=0&&f==p->owner&&p->count==(size_t)n&&!p->panel[n].constructed&&
    f->phase==2&&f->tree.constructing_source&&f->tree.source_constructed==c->ordinal&&
    marvel_cooked_string_equals(k,path)&&p->ops->owns_actual_set_menu_path(p->ops->ctx,p,c);
}
bool marvel_product_postboot_character_panel_construct(MarvelProductPostbootCharacterPanels*p,const MarvelNativeMenuControl*c){
 int n=index_of(p,c);MarvelCookedBytes key={(const uint8_t*)path,sizeof path-1};
 if(n<0||!marvel_product_postboot_character_panel_owns_nested_visit(p,p->owner,c,key))return fail(p);
 MarvelProductCharacterPanelMenu*m=p->panel+n;
 if(m->parent||m->content||!marvel_product_postboot_frontend_begin_nested(p->owner,c,key))return fail(p);
 m->parent=c;MarvelCookedBytes raw={0};
 /* Actual #20055 ForceReload #9776 removes only cached dictionary row,
    original old GameMenu persists in other Panel._menu fields. */
 if(!marvel_product_frontend_disc_read_postboot_menu_forced(p->disc,p->owner->info,path,c,&m->content,&raw)||
    !m->content||!raw.data||!raw.size)return fail(p);
 m->typed=(MarvelFrontendMenu){.nodes=m->nodes,.fields=m->fields,.capacity=18,.field_capacity=150};
 if(!marvel_cooked_frontend_menu_read(key,raw,&m->typed)||m->typed.count!=18||m->typed.field_count!=150||
    !marvel_product_frontend_disc_bind_postboot_typed(p->disc,p->owner->info,m->content,&m->typed))return fail(p);
 for(size_t j=0;j<p->count;j++)if(p->panel[j].content==m->content||p->panel[j].typed.source.data==m->typed.source.data)return fail(p);
 m->art=p->ops->actual_art(p->ops->ctx,p,m);
 if(!m->art||!m->art->allocate_source_identity||!m->art->construct_source_control||
    !marvel_native_menu_tree_construct(&m->tree,&m->typed,m->content,p->owner->binding->app->serial,m->art)||
    !marvel_product_frontend_disc_end_postboot_forced_menu(p->disc,p->owner->info,m->content,c)||
    !p->ops->assign_actual_submenu(p->ops->ctx,c,&m->tree)||
    !p->ops->owns_actual_submenu(p->ops->ctx,c,&m->tree)||
    !marvel_product_postboot_frontend_end_nested(p->owner,c))return fail(p);
 for(size_t j=0;j<p->count;j++)if(p->panel[j].tree.id==m->tree.id)return fail(p);
 m->constructed=true;++p->count;return true;
}
bool marvel_product_postboot_character_panel_init(MarvelProductPostbootCharacterPanels*p,const MarvelNativeMenuControl*c){
 int n=index_of(p,c);
 if(n<0||p->count!=4||p->initializations!=(size_t)n||p->owner->phase!=4||
    !marvel_product_postboot_registry_owns_entering(&p->owner->binding->registry,p->owner->info))return fail(p);
 MarvelProductCharacterPanelMenu*m=p->panel+n;
 if(!m->constructed||m->initialized||m->parent!=c||!p->ops->owns_actual_submenu(p->ops->ctx,c,&m->tree)||
    !p->ops->owns_actual_init_visit(p->ops->ctx,c)||!marvel_native_menu_tree_source_init(&m->tree,m->art))return fail(p);
 m->initialized=true;++p->initializations;return true;
}
bool marvel_product_postboot_character_panel_reset(MarvelProductPostbootCharacterPanels*p,const MarvelNativeMenuControl*c){
 int n=index_of(p,c);
 if(n<0||p->count!=4||p->initializations!=4||p->resets!=(size_t)n||p->owner->phase!=6||
    !marvel_product_postboot_registry_owns_entering(&p->owner->binding->registry,p->owner->info))return fail(p);
 MarvelProductCharacterPanelMenu*m=p->panel+n;
 if(!m->initialized||m->resets||m->parent!=c||!p->ops->owns_actual_submenu(p->ops->ctx,c,&m->tree)||
    !p->ops->owns_actual_reset_visit(p->ops->ctx,c)||!p->ops->reset_actual_nested_menu(p->ops->ctx,m))return fail(p);
 ++m->resets;++p->resets;return true;
}
bool marvel_product_postboot_character_panels_owns(const MarvelProductPostbootCharacterPanels*p,bool initialized,bool reset){
 if(!live(p)||p->count!=4||(initialized&&p->initializations!=4)||(reset&&p->resets!=4))return false;
 for(size_t n=0;n<4;n++){
    const MarvelProductCharacterPanelMenu*m=p->panel+n;
    if(!m->constructed||!m->parent||index_of(p,m->parent)!=(int)n||!m->tree.live||m->tree.failed||
       m->tree.typed!=&m->typed||m->tree.content_owner!=m->content||m->tree.count!=18||
       (initialized&&(!m->initialized||!m->tree.source_initialized))||(reset&&m->resets!=1)||
       !p->ops->owns_actual_submenu(p->ops->ctx,m->parent,&m->tree))return false;
 }
 return true;
}
