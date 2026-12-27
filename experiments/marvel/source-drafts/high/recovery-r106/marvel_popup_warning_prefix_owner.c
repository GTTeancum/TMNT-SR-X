#include "marvel_popup_warning_prefix_owner.h"
#include <string.h>
#if defined(TMNX_MARVEL_MAIN_GAMEMENU_SOURCE) && defined(TMNX_MARVEL_PROLOGUE_PROCESS_SCENE_STATIC)
static bool live(const MarvelPopupWarningPrefixOwner*p){
 const MarvelProductNativeOverlayBoot*b=p?p->boot:NULL;
 return p&&p->prepared&&!p->failed&&b&&b->process&&b->globals==b->process->globals&&
 b->process->thread==SDL_ThreadID()&&p->scene&&p->scene->process==b->process&&
 b->globals->binary_process==b->process&&b->early_source&&b->early_source->prepared&&
 marvel_product_global_services_step_current(b->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT);
}
static bool empty_registry(const MarvelPopupWarningPrefixOwner*p){
 const MarvelPrologueProcessSceneRoot*s=p->scene;
 if(!marvel_prologue_process_scene_static_owns(s)||s->open.count||s->open.constructed_count||
 !s->common||s->common->active||s->common->room||s->common->link_count)return false;
 const MarvelStage01CommonRuntime*c=&s->common->common;
 for(size_t i=0;i<c->capacity;i++)if(!c->actors||c->actors[i].registered)return false;
 return true;
}
static bool prefix_row(const MarvelRecursiveMenuReader*r,size_t n){
 const MarvelRecursiveMenuRow*q=r->rows+n;
 static const char*names[]={"ColoredBoxControl","Warning","Info","TitleText"};
 static const MarvelRecursiveMenuType types[]={MRM_BOX,MRM_NINE,MRM_NINE,MRM_DIALOG};
 return n<4&&q->typed==r->tree->typed->nodes+n&&q->type==types[n]&&q->control==r->tree->node+n&&
 q->control->ordinal==n&&q->control->id&&q->control->live&&
 marvel_cooked_string_equals(q->typed->base.name,names[n]);
}
static bool prior(const MarvelRecursiveMenuReader*r,size_t n){
 if(r->root->root_count!=n||r->completed!=n||r->tree->source_constructed!=n||!r->root->object_list)return false;
 for(size_t i=0;i<n;i++){
  const MarvelRecursiveMenuRow*q=r->rows+i;
  if(!prefix_row(r,i)||!q->constructed||!q->base_read||!q->read_complete||!q->end_read||!q->serialized||
  !q->disposed||r->root->object_list[i]!=q->control)return false;
 }
 return true;
}
bool marvel_popup_warning_prefix_owns_recursive(const MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r){
 const MarvelProductNativeOverlayBoot*b=p?p->boot:NULL;
 return live(p)&&p->getter_complete&&r&&r==b->early_source->recursive[1]&&r->root&&
 r->root->early_kind==MARVEL_EARLY_MENU_POPUP&&r->root->disc==b->disc&&r->root->binary==b->early_source->binary&&
 r->tree==&b->overlays->rows[1].tree&&r->tree->count==7&&r->root->root_capacity==6&&
 b->early_source->popup.getter_complete&&b->process->paris_object_scope==1&&
 marvel_product_native_overlay_boot_owns_early_recursive(b,r);
}
static bool row_scope(const MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelRecursiveMenuVisit v){
 return marvel_popup_warning_prefix_owns_recursive(p,r)&&r->running&&r->current==q&&q&&r->visit==v&&
 q>=r->rows&&q<r->rows+(p->info_enabled?4:3)&&prefix_row(r,q-r->rows)&&prior(r,q-r->rows);
}
static bool guid_scope(const MarvelPopupWarningPrefixOwner*p){
 return p->guid_reader&&p->guid_row&&row_scope(p,p->guid_reader,p->guid_row,MRMV_CTOR)&&
 !p->guid_row->constructed&&p->guid_visits==(unsigned)(p->guid_row-p->guid_reader->rows)&&empty_registry(p);
}
static bool guid_serial(void*u,uint64_t*out){
 MarvelPopupWarningPrefixOwner*p=u;if(!out||!guid_scope(p)||!marvel_product_global_services_identity_begin(p->boot->globals))return false;
 bool ok=*p->boot->globals->serial<UINT64_MAX;if(ok)*out=++*p->boot->globals->serial;
 return marvel_product_global_services_identity_end(p->boot->globals)&&ok;
}
static bool guid_peer(void*u,MarvelCookedGuid g,bool*out){
 MarvelPopupWarningPrefixOwner*p=u;if(!out||!guid_scope(p))return false;
 const MarvelRecursiveMenuReader*r=p->guid_reader;
 const MarvelRecursiveMenuRow*save=p->boot->early_source->recursive[0]->rows;
 *out=!memcmp(g.identity,save->ctor_guid.identity,16)||!memcmp(g.identity,save->id.identity,16);
 for(size_t i=0;i<r->tree->count;i++)if(!memcmp(g.identity,r->tree->typed->nodes[i].base.id.identity,16))*out=true;
 for(unsigned i=0;i<p->guid_visits;i++)if(!memcmp(g.identity,p->ctor[i].identity,16))*out=true;
 return true;
}
bool marvel_popup_warning_prefix_prepare(MarvelPopupWarningPrefixOwner*p,MarvelProductNativeOverlayBoot*b,MarvelSavingSourceOwner*s,MarvelPrologueProcessSceneRoot*scene,MarvelOriginalProductMessageSystem*m,const MarvelPopupWarningProcessOps*o){
 if(!p||p->prepared||!b||!s||!scene||scene->process!=b->process||!m||!o||!o->begin||!o->read||!o->register_texture||!o->publish||!o->abort||
 !marvel_warning_nine_source_prepare(&p->warning,b,s))return false;
 p->boot=b;p->saving=s;p->scene=scene;p->messages=m;p->process_ops=o;
 p->guid=(MarvelSourceNewGuidOwner){.source_session=b->globals->generation,.durable_serial=b->globals->serial,.ctx=p,.guid_exists=guid_peer,.next_source_serial=guid_serial};
 p->prepared=true;return true;
}
bool marvel_popup_warning_prefix_enable_info(MarvelPopupWarningPrefixOwner*p,const MarvelPopupWarningProcessOps*o){
 if(!p||!p->prepared||p->info_enabled||p->getter_complete||!o||!o->begin||!o->read||!o->register_texture||!o->publish||!o->abort||
 !marvel_info_nine_source_prepare(&p->info,p->boot,&p->warning))return false;
 p->info_ops=o;p->info_enabled=true;return true;
}
bool marvel_popup_warning_prefix_getter(MarvelPopupWarningPrefixOwner*p,const MarvelProductNativeOverlayBoot*b,const MarvelOriginalEarlyPopupCtor*q){
 if(!live(p)||b!=p->boot||p->getter_complete||!q||!marvel_product_native_overlay_boot_owns_popup_getter(b,q,q->manager_identity)||
 !p->saving->complete||!empty_registry(p)||b->process->saving_cache.phase!=10||b->process->early_menu_phase!=4||
 b->process->typed_global.loaded.count!=276||b->process->typed_global.stack.count!=277||
 !marvel_product_process_saving_owns_anim(b->process,&p->saving->animator,p->saving->animator.identity)||
 !marvel_product_process_saving_owns_texture(b->process,&p->saving->texture,p->saving->texture.identity))return false;
 p->getter_complete=true;return true;
}
bool marvel_popup_warning_prefix_new_guid(MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedGuid*out){
 if(!out||!row_scope(p,r,q,MRMV_CTOR)||p->guid_reader||p->guid_row||q->constructed||q->child_count||q->field_count)return false;
 p->guid_reader=r;p->guid_row=q;
 bool ok=guid_scope(p)&&marvel_source_new_guid(&p->guid,out);
 p->guid_reader=NULL;p->guid_row=NULL;
 if(ok)p->ctor[p->guid_visits++]=*out;return ok;
}
static bool unlink_subject(void*u,const void*o,uint64_t id){
 MarvelPopupWarningPrefixOwner*p=u;const MarvelRecursiveMenuReader*r=p->boot->early_source->recursive[1];
 const MarvelRecursiveMenuRow*q=r?r->current:NULL;
 return row_scope(p,r,q,MRMV_UNLINK)&&q->disposed&&!q->constructed&&q->control==o&&q->control->id==id&&
 p->guid_visits==p->unlink_visits+1&&p->guid_visits==(unsigned)(q-r->rows+1)&&
 !memcmp(q->ctor_guid.identity,p->ctor[p->unlink_visits].identity,16);
}
bool marvel_popup_warning_prefix_unlink(MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q){
 if(!row_scope(p,r,q,MRMV_UNLINK)||!marvel_original_product_messages_unlink_all(p->messages,q->control,q->control->id,true,p,unlink_subject))return false;
 ++p->unlink_visits;return true;
}
bool marvel_popup_warning_prefix_write_reader(MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,const MarvelOriginalBinaryReader*x){
 if(!row_scope(p,r,q,MRMV_END_WRITE)||q-r->rows>=(p->info_enabled?3:2)||p->writer_visits!=(unsigned)(q-r->rows)||
 !q->read_complete||q->end_read||p->boot->process->paris_object_scope!=q->saved_scope||!x||x!=q->reader||
 !marvel_original_binary_readers_owns_registered(p->boot->early_source->binary,x)||
 marvel_original_binary_readers_linked_type(p->boot->early_source->binary,x->linked_type.assembly,x->linked_type.type_def)!=&x->linked_type)return false;
 ++p->writer_visits;return true;
}
bool marvel_popup_warning_prefix_owns_info_gate(const MarvelPopupWarningPrefixOwner*p){
 const MarvelRecursiveMenuReader*r=p&&p->boot&&p->boot->early_source?p->boot->early_source->recursive[1]:NULL;
 const MarvelRecursiveMenuRow*q=r?r->current:NULL;
 if(!row_scope(p,r,q,MRMV_NINE_TEXTURE)||q!=r->rows+2||!q->constructed||!q->base_read||q->field_count!=6||q->read_complete||
 !marvel_cooked_string_equals(q->texture_path,"Menu\\Window\\DarkNinePatch")||q->source_texture||q->texture_identity||
 p->guid_visits!=3||p->unlink_visits!=3||p->writer_visits!=2||p->warning.phase!=4||p->warning.bracket)return false;
 const MarvelRecursiveMenuRow*w=r->rows+1;const MarvelProductMenuControlRuntimeRow*a=r->controls->row+1;
 return marvel_warning_nine_source_owns(&p->warning,r,w,w->texture_path,w->source_texture,w->texture_identity,a->nine,a->nine_owner);
}
bool marvel_popup_warning_prefix_owns_titletext_gate(const MarvelPopupWarningPrefixOwner*p){
 const MarvelRecursiveMenuReader*r=p&&p->boot&&p->boot->early_source?p->boot->early_source->recursive[1]:NULL;
 const MarvelRecursiveMenuRow*q=r?r->current:NULL;
 if(!p||!p->info_enabled||!row_scope(p,r,q,MRMV_DIALOG_RESET)||q!=r->rows+3||q->constructed||q->base_read||
 !q->dialog_inner_initialized||!q->dialog_identity||!q->dialog_font||!q->disposed||q->dialog_reset_phase!=1||
 !marvel_recursive_menu_owns_dialog_visit(r,q,1)||p->guid_visits!=4||p->unlink_visits!=4||p->writer_visits!=3||
 p->warning.phase!=4||p->info.phase!=4||p->info.bracket)return false;
 const MarvelRecursiveMenuRow*w=r->rows+1,*i=r->rows+2;const MarvelProductMenuControlRuntimeRow*a=r->controls->row;
 return marvel_warning_nine_source_owns(&p->warning,r,w,w->texture_path,w->source_texture,w->texture_identity,a[1].nine,a[1].nine_owner)&&
 marvel_info_nine_source_owns(&p->info,r,i,i->texture_path,i->source_texture,i->texture_identity,a[2].nine,a[2].nine_owner);
}
bool marvel_popup_warning_prefix_block_titletext(MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,bool*out){
 if(out&&p&&r&&q&&r->current==q&&q==r->rows+3&&marvel_popup_warning_prefix_owns_titletext_gate(p))p->blocked_titletext=true;
 /* Exact first unsupported original #14726 ContextManager.EditorMode
    getter, not a completed TitleText ctor or a guessed controller. */
 return false;
}
static bool load_info(MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**object,uint64_t*id,const MarvelNativeControllerTexture**native,MarvelProductMenuTextureContent**owner){
 if(!object||*object||!id||*id||!native||*native||!owner||*owner||!marvel_info_nine_source_begin(&p->info,r,q,k))return false;
 const MarvelPopupWarningProcessOps*o=p->info_ops;MarvelSourceObjectCacheItem*i=NULL;
 MarvelCookedBytes raw={0},decoded={0};uint64_t content=0,typed_id=0;const void*typed=NULL;
 const MarvelSourceGraphicsResourceLink*link=NULL;
 bool ok=o->begin(o->ctx,p,r,q,k,&i)&&i&&o->read(o->ctx,p,i,&raw,&decoded,&content)&&
 marvel_info_nine_source_pending(&p->info,i,raw,decoded,content,&typed,&typed_id)&&
 o->register_texture(o->ctx,p,i,typed,typed_id,&link)&&marvel_info_nine_source_native(&p->info,link)&&
 o->publish(o->ctx,p,i,typed,typed_id)&&marvel_info_nine_source_finish(&p->info,object,id,native,owner);
 if(!ok){o->abort(o->ctx,p);if(p->info.bracket)marvel_info_nine_source_abort(&p->info);p->failed=true;}
 return ok;
}
bool marvel_popup_warning_prefix_load_nine(MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**object,uint64_t*id,const MarvelNativeControllerTexture**native,MarvelProductMenuTextureContent**owner){
 if(!row_scope(p,r,q,MRMV_NINE_TEXTURE))return false;
 if(q==r->rows+2){if(p->info_enabled)return load_info(p,r,q,k,object,id,native,owner);p->blocked_info=marvel_popup_warning_prefix_owns_info_gate(p);return false;}
 if(q!=r->rows+1||!object||*object||!id||*id||!native||*native||!owner||*owner||
 !marvel_warning_nine_source_begin(&p->warning,r,q,k))return false;
 const MarvelPopupWarningProcessOps*o=p->process_ops;MarvelSourceObjectCacheItem*i=NULL;
 MarvelCookedBytes raw={0},decoded={0};uint64_t content=0,typed_id=0;const void*typed=NULL;
 const MarvelSourceGraphicsResourceLink*link=NULL;
 bool ok=o->begin(o->ctx,p,r,q,k,&i)&&i&&o->read(o->ctx,p,i,&raw,&decoded,&content)&&
 marvel_warning_nine_source_pending(&p->warning,i,raw,decoded,content,&typed,&typed_id)&&
 o->register_texture(o->ctx,p,i,typed,typed_id,&link)&&
 marvel_warning_nine_source_native(&p->warning,link)&&o->publish(o->ctx,p,i,typed,typed_id)&&
 marvel_warning_nine_source_finish(&p->warning,object,id,native,owner);
 if(!ok){o->abort(o->ctx,p);if(p->warning.bracket)marvel_warning_nine_source_abort(&p->warning);p->failed=true;}
 return ok;
}
bool marvel_popup_warning_prefix_owns_nine(const MarvelPopupWarningPrefixOwner*p,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*o,uint64_t id,const MarvelNativeControllerTexture*n,const MarvelProductMenuTextureContent*c){
 return row_scope(p,r,q,MRMV_NINE_TEXTURE)&&((q==r->rows+1&&marvel_warning_nine_source_owns(&p->warning,r,q,k,o,id,n,c))||(p->info_enabled&&q==r->rows+2&&marvel_info_nine_source_owns(&p->info,r,q,k,o,id,n,c)));
}
#endif
