#include "marvel_info_nine_source_owner.h"
#include "marvel_stage01_product_boot_renderer.h"
#include <string.h>
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
#define STR(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
static const char key[]="Menu\\Window\\DarkNinePatch";
static const char cache_key[]="menu/window/darkninepatch";
static bool source_thread(const MarvelInfoNineSourceOwner*s){
 return s&&s->prepared&&!s->failed&&s->process&&s->boot&&s->boot->process==s->process&&
 s->boot->disc==s->process->typed_disc&&s->process->thread==SDL_ThreadID()&&s->process->generation&&
 s->physical_owner==&s->boot->global_textures&&s->boot->source&&s->boot->globals==s->process->globals;
}
static bool source_getter(MarvelInfoNineSourceOwner*s,uint64_t*out,bool read_serializing){
 if(!source_thread(s)||!out||*out||!s->process->context||s->process->context!=s->boot->overlays->manager||
 !marvel_product_global_services_step_current(s->process->globals,MARVEL_GLOBAL_CONTEXT_MANAGER_INIT)||
 !marvel_product_process_ctor_owns(s->process,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,s->process->context)||
 !marvel_product_context_state_owns_boot(&s->process->source_context_state,s->process->boot,s->process->globals))return false;
 if(read_serializing){
  MarvelProductContextSnapshot state={0};
  if(!marvel_product_context_state_read(&s->process->source_context_state,&state)||state.serializing||state.editor||
   state.context||state.worker||state.worker_alive||state.handed_off||state.use_global_content||state.loading_state)return false;
 }
 *out=s->process->context;return true;
}
static bool actual_warning(const MarvelInfoNineSourceOwner*s){
 const MarvelWarningNineSourceOwner*w=s->warning;
 const MarvelRecursiveMenuReader*r=s->reader;
 if(!w||!r||w->boot!=s->boot||w->process!=s->process||w->reader!=r||w->row!=r->rows+1||
 w->phase!=4||w->bracket||w->failed)return false;
 const MarvelRecursiveMenuRow*q=r->rows+1;
 const MarvelProductMenuControlRuntimeRow*a=r->controls->row+1;
 return q->read_complete&&q->end_read&&q->serialized&&r->root->object_list[1]==q->control&&
 marvel_warning_nine_source_owns(w,r,q,q->texture_path,q->source_texture,q->texture_identity,a->nine,a->nine_owner);
}
static bool actual_row(const MarvelInfoNineSourceOwner*s){
 const MarvelRecursiveMenuReader*r=s?s->reader:NULL;
 const MarvelRecursiveMenuRow*q=s?s->row:NULL;
 const MarvelOriginalMainGameMenu*m=r?r->root:NULL;
 const MarvelNativeEarlyMenuSource*e=s&&s->boot?s->boot->early_source:NULL;
 return source_thread(s)&&e&&m&&q&&r==e->recursive[1]&&m==e->read[1]&&e->active[1]&&!e->ended[1]&&
 m->early_kind==MARVEL_EARLY_MENU_POPUP&&m->early_scope&&m->locked&&m->phase==MMG_READ&&m->thread==s->process->thread&&
 m->monitor==s->process->paris_content_monitor&&m->cache==&s->process->typed_global&&m->generation==s->process->generation&&
 r->running&&!r->failed&&r->current==q&&r->visit==MRMV_NINE_TEXTURE&&q==r->rows+2&&
 r->tree==&s->boot->overlays->rows[1].tree&&r->tree->count==7&&q->control==r->tree->node+2&&
 q->typed==r->tree->typed->nodes+2&&q->type==MRM_NINE&&q->constructed&&q->base_read&&!q->read_complete&&q->field_count==6&&q->disposed&&
 marvel_cooked_string_equals(q->name,"Info")&&marvel_cooked_string_equals(q->texture_path,key)&&
 r->completed==2&&r->constructed==3&&m->root_count==2&&m->object_list&&m->object_list[0]==r->rows[0].control&&
 r->rows[0].type==MRM_BOX&&r->rows[0].read_complete&&r->rows[0].end_read&&r->rows[0].serialized&&
 s->process->paris_object_scope==1&&actual_warning(s);
}
static bool item_scope(const MarvelInfoNineSourceOwner*s,bool published){
 const MarvelProductProcessCtor*p=s->process;const MarvelSourceObjectCache*c=&p->typed_global;
 const MarvelSourceObjectCacheItem*i=s->item;const MarvelSourceObjectCacheItem*found=NULL;
 if(!source_thread(s)||!i||!s->reader||!s->reader->root||c->stack.count<280||!c->stack.rows||
 c->stack.rows[277]!=s->reader->root->item||c->stack.rows[278]!=s->warning->item||c->stack.rows[279]!=i||i->parent!=s->warning->item||
 strcmp(i->key,cache_key)||strcmp(i->name,"DarkNinePatch")||
 !marvel_source_object_cache_owns_item(c,i)||!marvel_source_object_cache_lookup(c,cache_key,&found))return false;
 if(published)return found==i&&i->object==&s->texture&&i->object_identity==s->texture.identity;
 return actual_row(s)&&c->stack.count==280&&c->loaded.count==277&&!found&&!i->object&&!i->object_identity&&!i->elapsed_ms;
}
static bool source_bytes(const MarvelInfoNineSourceOwner*s){
 const MarvelInfoNineTexture2D*t=&s->texture;
 return t->identity&&t->content&&t->identity!=t->content&&t->generation==s->process->generation&&
 t->width==24&&t->height==24&&marvel_cooked_string_equals(t->name,key)&&t->raw.size==146&&t->decoded.size==2389&&
 mrpc_sha(t->raw,"355fdccd27db3f1fc33c9847fd8e01edf4c1d4bf09b750347426fbf0483f611f")&&
 mrpc_sha(t->decoded,"8d3698e433eb9257d63157f8aa7c4d690d60447755e18da3b44e3171e12b4b84")&&
 marvel_frontend_raw_content_owns(&s->physical_owner->raw,key,t->raw,t->generation);
}
static bool source_physical(const MarvelInfoNineSourceOwner*s){
 const MarvelInfoNineTexture2D*t=&s->texture;
 const MarvelNativeControllerTexture*n=t->native;
 return t->physical&&n&&n==s->physical_owner->textures.entries&&n->source_raw.data==t->raw.data&&n->source_raw.size==t->raw.size&&
 n->source_generation==t->generation&&n->width==24&&n->height==24&&n->native_width==32&&n->native_height==32&&
 n->format==GPU_RGBA8&&n->decoded_bytes==4096&&n->file_bytes==4117&&n->resource&&n->lease&&
 marvel_native_menu_texture_owns(&s->physical_owner->textures,&s->physical_owner->raw.content,n);
}
static MarvelSourceGraphicsResources*graphics(const MarvelInfoNineSourceOwner*s){
 return s->process->source_pixel_renderer?s->process->source_pixel_renderer->source_resources:NULL;
}
static bool source_link(const MarvelInfoNineSourceOwner*s){
 MarvelSourceGraphicsResources*g=graphics(s);
 return g&&s->link&&marvel_source_graphics_resources_owns(g,&s->texture,s->texture.identity,s->link);
}
bool marvel_info_nine_source_prepare(MarvelInfoNineSourceOwner*s,MarvelProductNativeOverlayBoot*b,MarvelWarningNineSourceOwner*prior){
 if(!s||s->prepared||!b||!b->prepared||!b->process||!prior||!prior->prepared||prior->boot!=b||prior->process!=b->process||
 !b->global_textures.prepared||!b->global_textures.global_lifetime||b->global_textures.textures.loaded_count||b->global_textures.raw.loaded||
 b->menu_texture_manifest.size!=638||!mrpc_sha(b->menu_texture_manifest,"d452a65782e0cca711e4e74cef628d892ea8f5bec99bb49e670b8120272df79b"))return false;
 *s=(MarvelInfoNineSourceOwner){.boot=b,.process=b->process,.warning=prior,.physical_owner=&b->global_textures,.prepared=true};
 return true;
}
bool marvel_info_nine_source_begin(MarvelInfoNineSourceOwner*s,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k){
 if(!source_thread(s)||s->phase||s->reader||s->row||!r||!q||!marvel_cooked_string_equals(k,key)||q->texture_path.data!=k.data||
 q->texture_path.size!=k.size||q->source_texture||q->texture_identity)return false;
 s->reader=r;s->row=q;
 /* Actually reached #15273 path store exists already. The first source
    Singleton/Serializing and second Singleton are distinct occurrences. */
 if(!actual_row(s)||!marvel_recursive_menu_owns_asset_visit(r,q,MRMV_NINE_TEXTURE,k)||
 !source_getter(s,s->manager_getter,true)||!source_getter(s,s->manager_getter+1,false)||
 s->manager_getter[0]!=s->manager_getter[1]||
 !marvel_product_native_overlay_boot_begin_early_resource(s->boot,r,q,MRMV_NINE_TEXTURE,k)){s->failed=true;return false;}
 s->bracket=true;s->phase=1;return true;
}
bool marvel_info_nine_source_pending(MarvelInfoNineSourceOwner*s,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes raw,MarvelCookedBytes decoded,uint64_t content,const void**object,uint64_t*id){
 if(!source_thread(s)||s->phase!=1||!s->bracket||s->item||!item||!actual_row(s)||!object||*object||!id||*id||
 !content||raw.size!=146||decoded.size!=2389)return false;
 s->item=item;
 MarvelProductProcessCtor*p=s->process;MarvelInfoNineTexture2D*t=&s->texture;
 if(!item_scope(s,false)||p->fna_global.loaded_count!=269||p->fna_global.disposable_count!=269||s->physical_owner->raw.loaded!=2||
 s->physical_owner->raw.visits!=2||s->physical_owner->textures.loaded_count!=1||
 !marvel_product_global_services_identity_begin(p->globals))return false;
 bool ok=p->serial&&*p->serial<UINT64_MAX&&(t->identity=++*p->serial)!=0;
 if(!marvel_product_global_services_identity_end(p->globals)||!ok)return false;
 t->content=content;t->generation=p->generation;t->name=STR("Menu\\Window\\DarkNinePatch");t->raw=raw;t->decoded=decoded;t->width=t->height=24;
 if(!source_bytes(s))return false;
 s->phase=2;*object=t;*id=t->identity;return true;
}
bool marvel_info_nine_source_owns_object(const MarvelInfoNineSourceOwner*s,const MarvelProductProcessCtor*p,const void*object,uint64_t id,bool native_complete){
 if(!source_thread(s)||p!=s->process||object!=&s->texture||id!=s->texture.identity||!id||!s->bracket||!item_scope(s,false)||
 !source_bytes(s)||p->fna_global.loaded_count!=269||p->fna_global.disposable_count!=269)return false;
 const MarvelFnaObjectEntry*f=NULL;size_t count=0;MarvelSourceGraphicsResources*g=graphics(s);
 if(!g||!marvel_source_fna_lookup(&p->fna_global,key,&f)||f||!marvel_source_graphics_resources_count(g,&count))return false;
 if(!native_complete)return s->phase==2&&!s->link&&!s->texture.physical&&!s->texture.native&&count==277;
 return s->phase==3&&count==278&&source_link(s)&&source_physical(s)&&s->physical_owner->raw.visits==2&&s->physical_owner->textures.loaded_count==2;
}
bool marvel_info_nine_source_native(MarvelInfoNineSourceOwner*s,const MarvelSourceGraphicsResourceLink*link){
 if(!source_thread(s)||s->phase!=2||!link||s->link||!item_scope(s,false)||!source_bytes(s))return false;
 s->link=link;size_t count=0;
 if(!source_link(s)||!marvel_source_graphics_resources_count(graphics(s),&count)||count!=278)return false;
 MarvelInfoNineTexture2D*t=&s->texture;
 if(!marvel_product_menu_texture_load_retained_warning(s->physical_owner,t->raw,t->generation,&t->native))return false;
 t->physical=true;s->phase=3;
 return marvel_info_nine_source_owns_object(s,s->process,t,t->identity,true);
}
static bool retained(const MarvelInfoNineSourceOwner*s){
 if(!source_thread(s)||s->phase<3||!item_scope(s,true)||!source_bytes(s)||!source_link(s)||!source_physical(s))return false;
 const MarvelProductProcessCtor*p=s->process;
 return p->typed_global.loaded.count>=278&&p->fna_global.loaded_count>=270&&
 marvel_source_fna_owns(&p->fna_global,key,&s->texture,s->texture.identity,MFNA_TEXTURE2D);
}
bool marvel_info_nine_source_finish(MarvelInfoNineSourceOwner*s,const void**object,uint64_t*id,const MarvelNativeControllerTexture**native,MarvelProductMenuTextureContent**owner){
 if(!source_thread(s)||s->phase!=3||!s->bracket||!object||*object||!id||*id||!native||*native||!owner||*owner||
 !actual_row(s)||!retained(s)||s->process->typed_global.loaded.count!=278||s->process->fna_global.loaded_count!=270||
 !marvel_product_native_overlay_boot_end_early_resource(s->boot,s->reader,s->row))return false;
 s->bracket=false;s->phase=4;*object=&s->texture;*id=s->texture.identity;*native=s->texture.native;*owner=s->physical_owner;return true;
}
bool marvel_info_nine_source_owns(const MarvelInfoNineSourceOwner*s,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*object,uint64_t id,const MarvelNativeControllerTexture*n,const MarvelProductMenuTextureContent*owner){
 return source_thread(s)&&s->phase==4&&!s->bracket&&r==s->reader&&q==s->row&&marvel_cooked_string_equals(k,key)&&
 object==&s->texture&&id==s->texture.identity&&n==s->texture.native&&owner==s->physical_owner&&retained(s);
}
bool marvel_info_nine_source_abort(MarvelInfoNineSourceOwner*s){
 if(!s||!s->prepared||!s->bracket)return false;
 bool ok=marvel_product_native_overlay_boot_end_early_resource(s->boot,s->reader,s->row);
 s->bracket=false;s->failed=true;return ok;
}
#endif
