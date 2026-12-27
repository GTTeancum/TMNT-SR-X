#include "marvel_product_character_init_owner.h"
#include <math.h>
#include <string.h>
#define T(x) "ParisSerializer." #x "ReadWriter"
static bool fail(MarvelProductCharacterInitOwner*r){if(r)r->failed=true;return false;}
static bool live(const MarvelProductCharacterInitOwner*r)
{
 if(!r||!r->prepared||r->failed||!r->ops||!r->frontend||!r->panels||!r->receipt)return false;
 const MarvelProductPostbootFrontend*f=r->frontend;const MarvelProductMissionCharacterReceipt*c=r->receipt;
 return f->prepared&&!f->failed&&f->kind==MARVEL_NY_NATIVE_CHARACTER_SELECT&&f->binding&&f->binding->bound&&!f->binding->main_only&&
    r->panels->owner==f&&c->prepared&&!c->failed&&c->reset_complete&&!c->preworker_object&&c->worker&&c->ticket&&
    c->binding==f->binding&&f->binding->loader.character_receipt==c&&r->ops->owns_actual_owner(r->ops->ctx,r);
}
static bool worker(const MarvelProductCharacterInitOwner*r)
{
 if(!live(r))return false;
 const MarvelProductPostbootFrontend*f=r->frontend;
 return f->info&&f->info->ticket==r->receipt->ticket&&f->info->context&&f->info->context!=r->receipt->old_context&&
    marvel_product_postboot_loader_owns_worker(&f->binding->loader,r->receipt->ticket,r->receipt->worker);
}
static bool init_phase(const MarvelProductCharacterInitOwner*r)
{
 if(!worker(r)||!r->ctor_prefix||r->init_complete)return false;
 const MarvelProductPostbootFrontend*f=r->frontend;
 return f->phase==5&&f->info->base_init==1&&!f->info->base_reset&&f->menu.initialized&&
    marvel_product_postboot_registry_owns_entering(&f->binding->registry,f->info)&&
    marvel_product_postboot_frontend_owns_menu_context((void*)f,&f->menu);
}
bool marvel_product_character_init_prepare(MarvelProductCharacterInitOwner*r,MarvelProductPostbootFrontend*f,const MarvelProductPostbootCharacterPanels*p,
 const MarvelProductMissionCharacterReceipt*c,const MarvelProductCharacterInitOps*h)
{
 if(!r||r->prepared||!f||!p||!c||!h||!h->ctx||!h->owns_actual_owner||!h->construct_actual_container||!h->owns_actual_container||
    !h->lookup_actual||!h->read_actual_selection_zone||!h->read_actual_position||!h->set_actual_position||!h->read_actual_first_child||
    !h->clear_actual_children||!h->construct_actual_icon||!h->set_actual_icon_path||!h->play_actual_icon||!h->append_actual_icon||
    !h->set_actual_icon_position||!h->init_actual_icon||!h->set_actual_icon_name||!h->set_actual_icon_palette||!h->owns_actual_icon||
    !h->add_actual_option||!h->owns_actual_option)return false;
 *r=(MarvelProductCharacterInitOwner){.ops=h,.frontend=f,.panels=p,.receipt=c,.prepared=true};
 return live(r)||fail(r);
}
bool marvel_product_character_init_ctor_prefix(MarvelProductCharacterInitOwner*r,MarvelProductPostbootFrontend*f)
{
 if(!worker(r)||f!=r->frontend||r->ctor_prefix||f->phase!=1||f->constructed||f->info->object||
    !marvel_product_postboot_registry_owns_info(&f->binding->registry,f->info,2))return fail(r);
 /* #1628 Vector3.Zero, then actual inherited constructor33. */
 r->dash_start[0]=r->dash_start[1]=r->dash_start[2]=0.0f;r->ctor_prefix=true;return true;
}
static bool tree(const MarvelProductCharacterInitOwner*r)
{
 const MarvelProductPostbootFrontend*f=r->frontend;const MarvelNativeMenuTree*t=&f->tree;
 if(!t->live||t->failed||!t->source_initialized||t->typed!=&f->typed||t->count!=39||f->typed.field_count!=294||f->typed.roots!=9||
    !marvel_cooked_string_equals(f->typed.key,"Menu\\Project\\CharacterSelect")||!f->menu.art||!f->menu.art->owns_control||
    !marvel_product_postboot_character_panels_owns(r->panels,true,false))return false;
 for(size_t i=0;i<t->count;i++){
    const MarvelNativeMenuControl*n=t->node+i;const MarvelFrontendNode*s=f->typed.nodes+i;
    if(n->source!=s||n->typed!=t->typed||n->ordinal!=i||!n->id||!n->live||n->menu!=t->id||
       (s->parent!=SIZE_MAX&&s->parent>=i)||n->parent!=(s->parent==SIZE_MAX?0:t->node[s->parent].id)||
       !f->menu.art->owns_control(f->menu.art->ctx,n))return false;
 }
 return true;
}
bool marvel_product_character_init_owns_occurrence(const MarvelProductCharacterInitOwner*r,MarvelCharacterInitOccurrence v)
{return init_phase(r)&&v&&r->occurrence==v;}
static MarvelNativeMenuControl*lookup(MarvelProductCharacterInitOwner*r,const MarvelNativeMenuControl*p,const char*name,const char*type,size_t ordinal)
{
 MarvelNativeMenuControl*n=NULL;r->lookup_parent=p;r->lookup_name=name;r->occurrence=MARVEL_CHARACTER_INIT_LOOKUP;
 bool ok=r->ops->lookup_actual(r->ops->ctx,r,p,name,&n);r->occurrence=0;r->lookup_parent=NULL;r->lookup_name=NULL;
 return ok&&n==r->frontend->tree.node+ordinal&&marvel_cooked_string_equals(n->source->base.name,name)&&
    marvel_cooked_string_equals(n->source->base.reader_name,type)?n:NULL;
}
static bool unique(const MarvelProductCharacterInitOwner*r,const void*p)
{
 if(!p||p==r->container||p==r->unlock_template)return false;
 for(size_t i=0;i<r->unlock_count;i++)if(p==r->icons[i])return false;
 for(size_t i=0;i<r->option_count;i++)if(p==r->options[i])return false;
 return true;
}
static bool icon(MarvelProductCharacterInitOwner*r,const MarvelStage01CharacterInfo*c)
{
 const MarvelProductCharacterInitOps*h=r->ops;const void*v=NULL;float pos[3];bool ok=false;
 if(r->pending_icon||r->pending_character||r->unlock_count>=15||!c||!c->animator.size||!c->internal_name.size)return false;
 r->pending_character=c;
#define STEP(n,call) do{r->occurrence=MARVEL_CHARACTER_INIT_##n;if(!(call))goto end;}while(0)
 STEP(ICON_NEW,h->construct_actual_icon(h->ctx,r,&v)&&unique(r,v));
 r->pending_icon=v;
 STEP(ICON_PATH,h->set_actual_icon_path(h->ctx,r,v,c->animator));
 STEP(ICON_PLAY,h->play_actual_icon(h->ctx,r,v,"Selectscreenstart"));
 STEP(ICON_APPEND,h->append_actual_icon(h->ctx,r,r->unlock_group,v));
 STEP(ICON_POSITION,h->read_actual_position(h->ctx,r->unlock_template,pos)&&isfinite(pos[0])&&isfinite(pos[1])&&isfinite(pos[2])&&h->set_actual_icon_position(h->ctx,r,v,pos));
 STEP(ICON_INIT,h->init_actual_icon(h->ctx,r,v));
 STEP(ICON_NAME,h->set_actual_icon_name(h->ctx,r,v,c->internal_name));
 STEP(ICON_PALETTE,h->set_actual_icon_palette(h->ctx,r,v,1));
 ok=h->owns_actual_icon(h->ctx,r,v,c,r->unlock_count);
 if(ok){r->icons[r->unlock_count]=v;r->icon_characters[r->unlock_count++]=c;}
end:r->occurrence=0;r->pending_icon=NULL;r->pending_character=NULL;return ok;
#undef STEP
}
bool marvel_product_character_init_tail(MarvelProductCharacterInitOwner*r,MarvelProductPostbootFrontend*f)
{
 if(!init_phase(r)||f!=r->frontend||r->occurrence||r->container||!tree(r))return fail(r);
 const MarvelProductCharacterInitOps*h=r->ops;MarvelProductMenuContext*m=&f->menu;
 /* #1632 first real CharacterSelectionContainer(menu, 0), including
    four actual panel ctor+Init and shared hero-grid. */
 r->occurrence=MARVEL_CHARACTER_INIT_CONTAINER;
 bool ok=h->construct_actual_container(h->ctx,r,&f->tree,0,&r->container)&&r->container&&h->owns_actual_container(h->ctx,r,r->container);
 r->occurrence=0;if(!ok)return fail(r);
#define GET(dst,parent,name,cls,ord) do{r->dst=lookup(r,parent,name,T(cls),ord);if(!r->dst)return fail(r);}while(0)
#define HIDE(dst) do{if(!marvel_product_menu_context_set_visible(m,r->dst,false))return fail(r);}while(0)
 GET(everyone_ready,NULL,"EveryoneReady",MenuTextControl,22);HIDE(everyone_ready);
 GET(title,NULL,"Title",MenuTextControl,28);GET(custom_group,NULL,"CustomArcadeSettings",GroupControl,23);HIDE(custom_group);
 GET(custom_bg,r->custom_group,"BG",AnimatedObjectControl,26);int32_t zone[4];float pos[3];
 r->occurrence=MARVEL_CHARACTER_INIT_LAYOUT;
 ok=h->read_actual_selection_zone(h->ctx,r->custom_bg,zone)&&zone[2]>0&&h->read_actual_position(h->ctx,r->custom_bg,pos)&&isfinite(pos[1])&&isfinite(pos[2]);
 if(ok){r->custom_width=pos[0]=(float)zone[2];ok=h->set_actual_position(h->ctx,r->custom_bg,pos);}
 r->occurrence=0;if(!ok)return fail(r);
 GET(custom_button,r->custom_group,"ButtonShowOptions",ButtonControl,24);GET(custom_selection,r->custom_group,"ArcadeOptionsSelection",GameSelectionMenuControl,31);
 GET(unlock_popup,NULL,"UnlockPopup",NinePatchControl,35);HIDE(unlock_popup);
 GET(unlock_group,NULL,"UnlockHeroIcon",GroupControl,36);
 r->occurrence=MARVEL_CHARACTER_INIT_UNLOCK_FIRST;
 ok=h->read_actual_first_child(h->ctx,r->unlock_group,&r->unlock_template)&&r->unlock_template==f->tree.node+37&&
    marvel_cooked_string_equals(r->unlock_template->source->base.reader_name,T(AnimatedObjectControl));
 r->occurrence=0;if(!ok)return fail(r);
 r->occurrence=MARVEL_CHARACTER_INIT_UNLOCK_CLEAR;ok=h->clear_actual_children(h->ctx,r,r->unlock_group);r->occurrence=0;if(!ok)return fail(r);
 MarvelProductGlobalServices*g=m->globals;
 r->occurrence=MARVEL_CHARACTER_INIT_CHARACTER_GETTER;ok=marvel_product_global_services_character_singleton(g);r->occurrence=0;
 if(!ok||!g->data||!g->data->characters_loaded||g->data->character_count!=15||
    !marvel_stage01_product_global_owns_catalog(g->data,&g->data->catalog))return fail(r);
 for(size_t i=0;i<g->data->character_count;i++){
    const MarvelStage01CharacterInfo*c=g->data->ordered[i];if(!c||g->data->catalog.rows[i]!=c)return fail(r);
    const MarvelCookedRoleField*u=marvel_stage01_character_info_field(c,"UnlockCondition");
    if(!u||u->kind!=MARVEL_ROLE_STRING||u->width!=1)return fail(r);
    if(u->value.text[0].size&&!icon(r,c))return fail(r);
 }
 if(r->unlock_count!=4)return fail(r);
 GET(unlock_message,NULL,"UnlockMessage",DialogControl,38);
 static const char*const label[]={"customGameDifficulty","customGameFreeplay","customGameConcentration","customGameSameCharacterPicks","customGameOldSchoolSuper","customGameHardFocus","customGameFasterEnemies","customGameDoubleHPEnemies","customGameNoRefill","customGameVampire","customGameLayoutChange"};
 for(unsigned i=0;i<11;i++){
    const void*v=NULL;r->occurrence=MARVEL_CHARACTER_INIT_OPTION;
    ok=h->add_actual_option(h->ctx,r,r->custom_selection,i,label[i],80,124,0xff515151u,&v)&&unique(r,v)&&h->owns_actual_option(h->ctx,r,v,i);
    r->occurrence=0;if(!ok)return fail(r);r->options[r->option_count++]=v;
 }
 GET(description,r->custom_group,"ArcadeOptionsDescription",DialogControl,30);
 if(r->description->parent!=f->tree.node[29].id||!marvel_product_menu_context_set_visible(m,f->tree.node+29,false))return fail(r);
 GET(palette_button,NULL,"PaletteButtonControl",ButtonControl,19);
#undef GET
#undef HIDE
 /* Only genuine Story-mode branch supported. Arcade mode needs actual
    independent GameInfo getter and original ResetArcade, not no-op. */
 MarvelProductSourceSingletons*s=g->source_singletons;uint64_t id=0;r->occurrence=MARVEL_CHARACTER_INIT_MODE;
 ok=s&&marvel_product_source_game_info_get(s,&id)&&id==s->game_info&&s->game_mode==0;r->occurrence=0;
 if(!ok)return fail(r);
 r->init_complete=true;return marvel_product_character_init_owns_completed(r)||fail(r);
}
bool marvel_product_character_init_owns_completed(const MarvelProductCharacterInitOwner*r)
{
 if(!live(r)||!r->ctor_prefix||!r->init_complete||r->occurrence||r->pending_icon||r->pending_character||
    !r->container||!r->ops->owns_actual_container(r->ops->ctx,r,r->container)||r->unlock_count!=4||r->option_count!=11)return false;
 for(size_t i=0;i<r->unlock_count;i++)if(!r->ops->owns_actual_icon(r->ops->ctx,r,r->icons[i],r->icon_characters[i],i))return false;
 for(unsigned i=0;i<r->option_count;i++)if(!r->ops->owns_actual_option(r->ops->ctx,r,r->options[i],i))return false;
 return true;
}
