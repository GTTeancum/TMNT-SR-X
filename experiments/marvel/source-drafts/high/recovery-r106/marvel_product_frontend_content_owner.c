#include "marvel_product_frontend_content_owner.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_product_button_texture_source.h"
#endif
#include "marvel_source_sha256.h"
#include <stdlib.h>
#include <string.h>
#define KEY(s) (MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.size&&a.data==b.data&&a.size==b.size;}
static bool normalized(MarvelCookedBytes a,const char*b){
 if(!a.data||!b||a.size!=strlen(b))return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(uint8_t)b[i])return false;
 return true;
}
static bool context_equal(MarvelProductContentContext a,MarvelProductContentContext b){
 return a.context==b.context&&a.manager==b.manager&&a.global==b.global;
}
static bool context_valid(MarvelProductContentContext a){return a.manager&&(a.global||a.context);}
static bool manifest(MarvelCookedBytes b,const uint8_t want[32]){
 uint8_t got[32];if(!b.data||!b.size||!want)return false;
 marvel_source_sha256(b.data,b.size,got);return !memcmp(got,want,32);
}
static bool live(const MarvelProductFrontendContentOwner*o){
 return o&&o->prepared&&!o->failed&&o->ops&&o->generation&&o->serial&&o->master&&o->master->accepted_manifest&&
    o->ops->owns_epoch(o->ops->ctx,o->generation)&&o->ops->owns_native_manifest(o->ops->ctx,o->master,o->generation);
}
static bool fail(MarvelProductFrontendContentOwner*o){if(o)o->failed=true;return false;}
static bool receipt(MarvelProductFrontendContentOwner*o,uint64_t *stored,uint64_t*out){
 if(!out||!stored||*stored||*o->serial==UINT64_MAX)return fail(o);
 *out=*stored=++*o->serial;return true;
}
static bool loc_source(void*u,const char*k,MarvelCookedBytes b,uint64_t g){
 MarvelProductFrontendContentOwner*o=u;
 return live(o)&&g==o->generation&&o->ops->owns_cooked(o->ops->ctx,k,b,g);
}
static bool loc_jp(void*u,bool b){
 MarvelProductFrontendContentOwner*o=u;return live(o)&&o->ops->set_actual_japanese(o->ops->ctx,b);
}
static bool loc_notice(void*u){
 MarvelProductFrontendContentOwner*o=u;return live(o)&&o->ops->send_actual_language_changed(o->ops->ctx);
}
static MarvelProductAnimatorRecord*record(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key){
 if(!o||!o->assets)return NULL;
 for(size_t i=0;i<o->asset_count;i++){
  MarvelRetainedAnimAsset*a=o->master->assets+i;
  if(normalized(key,a->source_key))return o->assets+i;
 }
 return NULL;
}
static bool source_equal(const MarvelProductAnimatorSource*a,const MarvelProductAnimatorSource*b){
 return a&&b&&equal(a->key,b->key)&&same(a->decoded,b->decoded)&&context_equal(a->owner,b->owner)&&a->source_generation==b->source_generation;
}
static bool owns_asset(void*u,MarvelCookedBytes key,MarvelCookedBytes b,uint64_t gen){
 MarvelProductFrontendContentOwner*o=u;MarvelProductAnimatorRecord*r=live(o)?record(o,key):NULL;
 return r&&r->live&&r->asset&&r->asset->source_generation==gen&&r->source.source_generation==gen&&
   same(b,r->source.decoded)&&same(b,r->asset->source_data)&&normalized(key,r->asset->source_key)&&
   o->ops->owns_animator(o->ops->ctx,&r->source);
}
bool marvel_product_frontend_content_prepare(MarvelProductFrontendContentOwner*o,const MarvelProductFrontendContentOps*s,
 uint64_t gen,uint64_t*serial,const char*root,MarvelRetainedAnimOwner*m,size_t cap,MarvelCookedBytes controller,const uint8_t sha[32]){
 if(!o||o->prepared||o->failed||!s||!gen||!serial||!root||strcmp(root,"D:/Marvel")||
    !m||!m->accepted_manifest||!m->count||m->count>256||!cap||cap>8192||
    !s->owns_epoch||!s->owns_reached_resource_step||!s->read_cooked||!s->owns_cooked||!s->read_actual_os_locale||!s->owns_actual_language_change||
    !s->set_actual_japanese||!s->send_actual_language_changed||!s->owns_native_manifest||!s->read_actual_context||
    !s->resolve_animator||!s->owns_animator||!s->owns_adopted_master||!s->owns_native_load_boundary||!s->owns_context||!s->owns_view_release||!s->owns_context_retired||
    !s->owns_completed_frame||!s->owns_promotion||!s->owns_global_retired||
    !s->owns_epoch(s->ctx,gen)||!s->owns_native_manifest(s->ctx,m,gen)||!manifest(controller,sha))return false;
 o->assets=calloc(m->count,sizeof *o->assets);o->leases=calloc(cap,sizeof *o->leases);
 if(!o->assets||!o->leases)goto fail_prepare;
 if(!marvel_native_controller_prepare(&o->controllers,controller,gen)||
    !marvel_frontend_raw_content_prepare(&o->raw_buttons,&o->controllers,NULL,root,gen)||
    !marvel_frontend_retained_anim_prepare(&o->views,m,o,owns_asset,cap))goto fail_prepare;
 o->ops=s;o->generation=gen;o->serial=serial;o->original_root=root;o->master=m;o->asset_count=m->count;o->lease_count=cap;
 o->loc_ops=(MarvelOriginalLocRuntimeOps){o,loc_source,loc_jp,loc_notice};o->prepared=true;return live(o);
fail_prepare:
 if(o->views.ready)marvel_frontend_retained_anim_finish(&o->views);
 if(o->raw_buttons.ready)marvel_frontend_raw_content_release(&o->raw_buttons);
 if(o->controllers.prepared)marvel_native_controller_release_unloaded(&o->controllers);
 free(o->assets);free(o->leases);memset(o,0,sizeof *o);return false;
}
bool marvel_product_frontend_loc_init(MarvelProductFrontendContentOwner*o,uint64_t*out){
 if(!live(o)||o->loc_ready||o->loc.loaded||!out||!o->ops->owns_reached_resource_step(o->ops->ctx,MARVEL_PRODUCT_RESOURCE_LOC_INIT))return false;
 for(size_t i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++){
  const char*k=marvel_original_loc_languages[i].source_key;MarvelCookedBytes b;uint64_t g;
  if(!o->ops->read_cooked(o->ops->ctx,k,&b,&g)||!loc_source(o,k,b,g)||!marvel_original_loc_load(&o->loc,i,b,g))return fail(o);
 }
 MarvelCookedBytes os;
 if(!o->ops->read_actual_os_locale(o->ops->ctx,&os))return fail(o);
 int index=marvel_original_loc_os_index(os);
 if(index<0||!marvel_original_loc_select(&o->loc,index,&o->loc_ops)||!marvel_original_loc_live(&o->loc,&o->loc_ops))return fail(o);
 o->loc_ready=true;return receipt(o,&o->loc_receipt,out);
}
bool marvel_product_frontend_loc_change(MarvelProductFrontendContentOwner*o,int index){
 if(!live(o)||!o->loc_ready||!o->ops->owns_actual_language_change(o->ops->ctx,index))return false;
 return marvel_original_loc_select(&o->loc,index,&o->loc_ops)||fail(o);
}
bool marvel_product_frontend_bind_font_source_route(MarvelProductFrontendContentOwner*o,const MarvelFrontendFontSourceRoute*r){
 return live(o)&&!o->fonts_ready&&marvel_frontend_font_stream_bind_source_route(&o->fonts,r);
}
bool marvel_product_frontend_fonts_init_with_debug(MarvelProductFrontendContentOwner*o,const MarvelFrontendFontManifestSpec*s,size_t n,const MarvelFrontendFontManifestSpec*debug,size_t budget,uint64_t*out){
 if(!live(o)||o->fonts_ready||!o->fonts.source_route||!debug||!out||!o->ops->owns_reached_resource_step(o->ops->ctx,MARVEL_PRODUCT_RESOURCE_RENDERER_LOAD_FONTS))return false;
 if(!marvel_frontend_font_stream_prepare(&o->fonts,KEY("Global\\Fonts"),o->generation,s,n,budget)||
    !marvel_frontend_font_stream_live(&o->fonts)||
    !marvel_frontend_font_stream_add_debug(&o->fonts,debug)||
    !marvel_frontend_font_stream_live(&o->fonts))return fail(o);
 o->fonts_ready=true;return receipt(o,&o->font_receipt,out);
}
/* Old product caller cannot claim original Renderer.LoadFonts completion
 * without the distinct source explicit Debug AddGameFont operation. */
bool marvel_product_frontend_fonts_init(MarvelProductFrontendContentOwner*o,const MarvelFrontendFontManifestSpec*s,size_t n,size_t budget,uint64_t*out){
 (void)o;(void)s;(void)n;(void)budget;(void)out;return false;
}
bool marvel_product_frontend_buttons_init(MarvelProductFrontendContentOwner*o,uint64_t*out){
 if(!live(o)||o->buttons_ready||!out||!o->ops->owns_reached_resource_step(o->ops->ctx,MARVEL_PRODUCT_RESOURCE_BUTTON_RENDER_INIT))return false;
 bool ok;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(o->source_buttons)ok=marvel_native_controller_init_source(&o->controllers,&o->raw_buttons.content,o->source_buttons);
 else
#endif
 ok=marvel_native_controller_init(&o->controllers,&o->raw_buttons.content);
 if(!ok||
    !marvel_native_controller_live(&o->controllers,&o->raw_buttons.content))return fail(o);
 o->buttons_ready=true;return receipt(o,&o->button_receipt,out);
}
bool marvel_product_frontend_loc_owns(const MarvelProductFrontendContentOwner*o,uint64_t r){
 return live(o)&&o->loc_ready&&r&&r==o->loc_receipt&&marvel_original_loc_live(&o->loc,&o->loc_ops);
}
bool marvel_product_frontend_fonts_owns(const MarvelProductFrontendContentOwner*o,uint64_t r){
 return live(o)&&o->fonts_ready&&o->fonts.manager.debug_added&&r&&r==o->font_receipt&&o->fonts.generation==o->generation&&marvel_frontend_font_stream_live(&o->fonts);
}
bool marvel_product_frontend_buttons_owns(const MarvelProductFrontendContentOwner*o,uint64_t r){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 if(o&&o->source_buttons&&!marvel_product_button_texture_owns_complete(o->button_source_owner))return false;
#endif
 return live(o)&&o->buttons_ready&&r&&r==o->button_receipt&&o->raw_buttons.generation==o->generation&&
  marvel_native_controller_live(&o->controllers,&o->raw_buttons.content);
}
bool marvel_product_frontend_read_loc(void*u,MarvelCookedBytes id,MarvelCookedBytes*out){
 MarvelProductFrontendContentOwner*o=u;
 if(!live(o))return false;
 bool ready=marvel_product_frontend_loc_owns(o,o->loc_receipt);
 int selected=-1;uint64_t occurrence=0;
 if(!ready&&marvel_original_loc_notification_current(&o->loc,&o->loc_ops,&selected,&occurrence)){
   /* Source setter's real synchronous Message0 before Loc.Init completes.
    * Later actual source language selections remain same retained owner. */
   ready=o->loc_ready?o->ops->owns_actual_language_change(o->ops->ctx,selected):
      o->ops->owns_reached_resource_step(o->ops->ctx,MARVEL_PRODUCT_RESOURCE_LOC_INIT);
 }
 return ready&&marvel_original_loc_read(&o->loc,&o->loc_ops,id,o->missing_loc,sizeof o->missing_loc,out);
}
MarvelNativePagedFont*marvel_product_frontend_read_font(void*u,MarvelCookedBytes id){
 MarvelProductFrontendContentOwner*o=u;
 return o&&marvel_product_frontend_fonts_owns(o,o->font_receipt)?marvel_frontend_font_stream_read(&o->fonts,id):NULL;
}
const MarvelControllerOriginalContent*marvel_product_frontend_button_source(const MarvelProductFrontendContentOwner*o){
 return o&&marvel_product_frontend_buttons_owns(o,o->button_receipt)?&o->raw_buttons.content:NULL;
}
static bool current(MarvelProductFrontendContentOwner*o,MarvelProductContentContext*c){
 return live(o)&&c&&o->ops->read_actual_context(o->ops->ctx,c)&&context_valid(*c)&&o->ops->owns_context(o->ops->ctx,c);
}
static MarvelProductAnimatorRecord*resolve(MarvelProductFrontendContentOwner*o,const MarvelProductContentContext*c,MarvelCookedBytes key,bool paged){
 MarvelProductAnimatorRecord*r=live(o)?record(o,key):NULL;MarvelProductAnimatorSource s={0};
 if(!r||!c||!o->ops->resolve_animator(o->ops->ctx,c,key,&s)||!s.decoded.data||!s.decoded.size||
    !s.source_generation||!context_valid(s.owner)||(!s.owner.global&&!context_equal(s.owner,*c))||
    !normalized(s.key,o->master->assets[r-o->assets].source_key)||!o->ops->owns_animator(o->ops->ctx,&s))return NULL;
 MarvelRetainedAnimAsset*a=o->master->assets+(r-o->assets);
 if(r->live){
  if(r->asset!=a||!source_equal(&r->source,&s)||!owns_asset(o,key,a->source_data,a->source_generation))return NULL;
  return r;
 }
 /* If the actual room/source ContentManager already loaded this
  * shared canonical master, require independently proven identical
  * retained original source bytes, source generation and manager route.
  * Path equality or a class diagnostic alone is not ownership. */
 uint8_t*owned=malloc(s.key.size);if(!owned)return NULL;
 memcpy(owned,s.key.data,s.key.size);
 if(a->live){
  if(!same(a->source_data,s.decoded)||a->source_generation!=s.source_generation||
     !o->ops->owns_adopted_master(o->ops->ctx,&s,a)||
     !(a->paged?marvel_retained_anim_owns_paged(o->master,a):marvel_retained_anim_owns(o->master,a))){free(owned);return NULL;}
 }else if(!o->ops->owns_native_load_boundary(o->ops->ctx,&s,paged)||
    !(paged?marvel_retained_anim_load_paged(o->master,key,s.decoded,s.source_generation):
    marvel_retained_anim_load(o->master,key,s.decoded,s.source_generation))){free(owned);return NULL;}
 r->asset=a;r->source=s;r->owned_key=owned;r->source.key.data=owned;r->live=true;
 return owns_asset(o,key,a->source_data,a->source_generation)?r:NULL;
}
static MarvelProductFrontendLeaseRecord*lease(MarvelProductFrontendContentOwner*o,const MarvelFrontendAnimLease*l){
 if(!live(o)||!l||!l->view)return NULL;
 for(size_t i=0;i<o->lease_count;i++){
  MarvelProductFrontendLeaseRecord*r=o->leases+i;
  if(r->live&&r->lease.view==l->view&&r->lease.lease==l->lease&&r->lease.resource==l->resource&&
     r->lease.source_generation==l->source_generation&&r->lease.palette==l->palette&&r->lease.texture_variant==l->texture_variant)return r;
 }
 return NULL;
}
static bool marvel_product_frontend_anim_acquire_locked(void*u,MarvelCookedBytes key,MarvelCookedBytes texture,int32_t palette,MarvelFrontendAnimLease*out){
 MarvelProductFrontendContentOwner*o=u;MarvelProductContentContext c;
 if(!out||!current(o,&c))return false;
 MarvelProductFrontendLeaseRecord*r=NULL;for(size_t i=0;i<o->lease_count;i++)if(!o->leases[i].live){r=o->leases+i;break;}
 if(!r||!resolve(o,&c,key,true)||!marvel_frontend_retained_anim_acquire(&o->views,key,texture,palette,out))return false;
 r->lease=*out;r->consumer=c;r->live=true;return true;
}
static bool marvel_product_frontend_anim_owns_locked(void*u,MarvelCookedBytes key,const MarvelFrontendAnimLease*l){
 MarvelProductFrontendContentOwner*o=u;MarvelProductFrontendLeaseRecord*r=lease(o,l);
 return r&&o->ops->owns_context(o->ops->ctx,&r->consumer)&&marvel_frontend_retained_anim_owns(&o->views,key,l);
}
static bool marvel_product_frontend_anim_prepare_clip_locked(void*u,const MarvelFrontendAnimLease*l,unsigned clip){
 MarvelProductFrontendContentOwner*o=u;MarvelProductFrontendLeaseRecord*r=lease(o,l);
 return r&&o->ops->owns_context(o->ops->ctx,&r->consumer)&&marvel_frontend_retained_anim_prepare_clip(&o->views,l,clip);
}
static bool marvel_product_frontend_anim_release_locked(void*u,const MarvelFrontendAnimLease*l){
 MarvelProductFrontendContentOwner*o=u;MarvelProductFrontendLeaseRecord*r=lease(o,l);
 if(!r||!o->ops->owns_view_release(o->ops->ctx,&r->consumer,l)||!marvel_frontend_retained_anim_release(&o->views,l))return false;
 memset(r,0,sizeof *r);return true;
}
static bool completed(void*u,uint64_t f){
 MarvelProductFrontendContentOwner*o=u;return live(o)&&f&&o->ops->owns_completed_frame(o->ops->ctx,f);
}
static bool promotion(void*u,const MarvelRetainedAnimAsset*a,MarvelCookedBytes b,uint64_t g){
 MarvelProductFrontendContentOwner*o=u;MarvelProductAnimatorRecord*r=live(o)?record(o,(MarvelCookedBytes){(const uint8_t*)a->source_key,strlen(a->source_key)}):NULL;
 return r&&r->live&&r->asset==a&&same(r->source.decoded,b)&&r->source.source_generation==g&&
   o->ops->owns_animator(o->ops->ctx,&r->source)&&o->ops->owns_promotion(o->ops->ctx,&r->source,a);
}
static MarvelProductAnimatorRecord*owned_metadata(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key,const MarvelRetainedAnimAsset*a){
 MarvelProductAnimatorRecord*r=live(o)?record(o,key):NULL;
 if(!r||!r->live||r->asset!=a||!a||!a->base.hdr||!a->base.anims||!a->parse_generation||!a->native_artifact||!a->lease||
   !owns_asset(o,key,a->source_data,a->source_generation)||
   !(a->paged?marvel_retained_anim_owns_paged(o->master,a):marvel_retained_anim_owns(o->master,a)))return NULL;
 return r;
}
static bool marvel_product_frontend_anim_owns_metadata_identity_locked(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key,const MarvelRetainedAnimAsset*a){
 MarvelProductAnimatorRecord*r=owned_metadata(o,key,a);
 return r&&r->metadata_parse==a->parse_generation&&r->metadata_artifact==a->native_artifact&&r->metadata_lease==a->lease&&
   r->metadata_hdr==a->base.hdr&&r->metadata_anims==a->base.anims;
}
static bool marvel_product_frontend_anim_owns_metadata_locked(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key,const MarvelRetainedAnimAsset*a){
 MarvelProductAnimatorRecord*r=owned_metadata(o,key,a);if(!r)return false;
 /* Original Animator2dData.Init builds complete case-insensitive name
  * index in authored Animation.Init order, not texture residency. The
  * same strictly retained immutable parse can subsequently prove live
  * body resource identity without repeating linear name lookups. */
 r->metadata_parse=r->metadata_artifact=r->metadata_lease=0;r->metadata_hdr=r->metadata_anims=NULL;
 for(size_t i=0;i<a->base.hdr->animCount;i++)if(animFind(&a->base,animString(&a->base,a->base.anims[i].name))!=(int)i)return false;
 if(owned_metadata(o,key,a)!=r)return false;
 r->metadata_parse=a->parse_generation;r->metadata_artifact=a->native_artifact;r->metadata_lease=a->lease;
 r->metadata_hdr=a->base.hdr;r->metadata_anims=a->base.anims;
 return true;
}
static const MarvelRetainedAnimAsset* marvel_product_frontend_anim_require_paged_metadata_locked(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key){
 MarvelProductContentContext c;if(!current(o,&c))return NULL;
 MarvelProductAnimatorRecord*r=resolve(o,&c,key,true);
 return r&&marvel_product_frontend_anim_owns_metadata(o,key,r->asset)?r->asset:NULL;
}
static const MarvelRetainedAnimAsset* marvel_product_frontend_anim_require_strict_locked(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key,uint64_t frame){
 MarvelProductContentContext c;if(!current(o,&c))return NULL;
 MarvelProductAnimatorRecord*r=resolve(o,&c,key,false);if(!r)return NULL;
 if(r->asset->paged&&(!completed(o,frame)||!marvel_retained_anim_promote_paged(o->master,key,r->source.decoded,r->source.source_generation,o,promotion,o,frame,completed)))return NULL;
 return owns_asset(o,key,r->asset->source_data,r->asset->source_generation)&&marvel_retained_anim_owns(o->master,r->asset)?r->asset:NULL;
}
static bool retired(void*u,const MarvelRetainedAnimAsset*a){
 MarvelProductFrontendContentOwner*o=u;MarvelProductAnimatorRecord*r=a&&live(o)?record(o,(MarvelCookedBytes){(const uint8_t*)a->source_key,strlen(a->source_key)}):NULL;
 return r&&r->live&&r->asset==a&&o->ops->owns_context_retired(o->ops->ctx,&r->source.owner,a);
}
static bool marvel_product_frontend_retire_context_locked(MarvelProductFrontendContentOwner*o,const MarvelProductContentContext*c,uint64_t frame){
 if(!live(o)||!c||!context_valid(*c)||c->global||!completed(o,frame))return false;
 for(size_t i=0;i<o->lease_count;i++)if(o->leases[i].live&&context_equal(o->leases[i].consumer,*c))return false;
 for(size_t i=0;i<o->asset_count;i++){
  MarvelProductAnimatorRecord*r=o->assets+i;
  if(r->live&&!r->source.owner.global&&context_equal(r->source.owner,*c)&&(!retired(o,r->asset)||r->asset->active_views))return false;
 }
 for(size_t i=0;i<o->asset_count;i++){
  MarvelProductAnimatorRecord*r=o->assets+i;
  if(!r->live||r->source.owner.global||!context_equal(r->source.owner,*c))continue;
  if(!completed(o,frame)||!marvel_retained_anim_unload_retired(o->master,(MarvelCookedBytes){(const uint8_t*)r->asset->source_key,strlen(r->asset->source_key)},o,retired))return fail(o);
  free(r->owned_key);memset(r,0,sizeof *r);
 }
 return true;
}
static bool marvel_product_frontend_trim_completed_locked(MarvelProductFrontendContentOwner*o,uint64_t frame){
 if(!live(o)||!completed(o,frame))return false;
 /* Retain real global/font metadata. Native paged art/cache bytes retire
  * only after actual completed render fence; strict room art never trimmed. */
 return (!o->fonts_ready||marvel_frontend_font_stream_trim_completed(&o->fonts,o,frame,completed))&&
  marvel_retained_anim_trim_paged_after_frame(o->master,0,o,frame,completed);
}
static bool marvel_product_frontend_content_release_locked(MarvelProductFrontendContentOwner*o,uint64_t frame){
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
 /* Actual global typed source owner may not be silently retired by the
    earlier physical-only path. Original global Unload still unbound. */
 if(o&&o->source_buttons)return false;
#endif
 if(!live(o)||!completed(o,frame)||!o->ops->owns_global_retired(o->ops->ctx,o->generation))return false;
 for(size_t i=0;i<o->lease_count;i++)if(o->leases[i].live)return false;
 for(size_t i=0;i<o->asset_count;i++)if(o->assets[i].live&&(!retired(o,o->assets[i].asset)||o->assets[i].asset->active_views))return false;
 for(size_t i=0;i<o->asset_count;i++)if(o->assets[i].live){
  MarvelProductAnimatorRecord*r=o->assets+i;
  if(!completed(o,frame)||!marvel_retained_anim_unload_retired(o->master,(MarvelCookedBytes){(const uint8_t*)r->asset->source_key,strlen(r->asset->source_key)},o,retired))return fail(o);
  free(r->owned_key);memset(r,0,sizeof *r);
 }
 if(!marvel_frontend_retained_anim_finish(&o->views)||!marvel_frontend_font_stream_release(&o->fonts))return fail(o);
 marvel_native_controller_release(&o->controllers);
 if(!marvel_frontend_raw_content_release(&o->raw_buttons))return fail(o);
 marvel_original_loc_release(&o->loc);free(o->assets);free(o->leases);memset(o,0,sizeof *o);return true;
}
static bool menu_texture_prepare(MarvelProductMenuTextureContent*o,MarvelProductFrontendContentOwner*g,const MarvelProductContentContext*c,MarvelCookedBytes m,const uint8_t sha[32],bool global){
 if(!o||o->prepared||!live(g)||!c||c->global!=global||!context_valid(*c)||!g->ops->owns_context(g->ops->ctx,c)||!manifest(m,sha))return false;
 if(!marvel_native_menu_texture_prepare(&o->textures,m,g->generation))return false;
 if(!marvel_frontend_raw_content_prepare(&o->raw,NULL,&o->textures,g->original_root,g->generation)){
  marvel_native_menu_texture_release_unloaded(&o->textures);return false;
 }
 o->global=g;o->context=*c;o->global_lifetime=global;o->prepared=true;return true;
}
static bool marvel_product_menu_texture_prepare_locked(MarvelProductMenuTextureContent*o,MarvelProductFrontendContentOwner*g,const MarvelProductContentContext*c,MarvelCookedBytes m,const uint8_t sha[32]){
 return menu_texture_prepare(o,g,c,m,sha,false);
}
static bool marvel_product_menu_texture_prepare_global_locked(MarvelProductMenuTextureContent*o,MarvelProductFrontendContentOwner*g,const MarvelProductContentContext*c,MarvelCookedBytes m,const uint8_t sha[32],void*u,bool(*owns)(void*,const MarvelProductContentContext*,MarvelCookedBytes)){
 if(!owns||!c||!c->global||c->context||!menu_texture_prepare(o,g,c,m,sha,true))return false;
 o->source_route_ctx=u;o->owns_reached_global_raw=owns;return true;
}
static bool marvel_product_menu_texture_load_locked(MarvelProductMenuTextureContent*o,MarvelCookedBytes k,const MarvelNativeControllerTexture**out){
 return o&&o->prepared&&!o->failed&&live(o->global)&&o->global->ops->owns_context(o->global->ops->ctx,&o->context)&&
  (!o->global_lifetime||(o->owns_reached_global_raw&&o->owns_reached_global_raw(o->source_route_ctx,&o->context,k)))&&
  marvel_native_menu_texture_load(&o->textures,&o->raw.content,k,out);
}
static bool marvel_product_menu_texture_retire_locked(MarvelProductMenuTextureContent*o,uint64_t frame){
 if(!o||!o->prepared||o->failed||o->global_lifetime||!live(o->global)||!completed(o->global,frame)||
    !o->global->ops->owns_context_retired(o->global->ops->ctx,&o->context,NULL))return false;
 marvel_native_menu_texture_release(&o->textures);
 if(!marvel_frontend_raw_content_release(&o->raw)){o->failed=true;return false;}
 memset(o,0,sizeof *o);return true;
}

static bool marvel_product_menu_texture_retire_global_locked(MarvelProductMenuTextureContent*o,uint64_t frame){
 if(!o||!o->prepared||o->failed||!o->global_lifetime||!o->context.global||!live(o->global)||!completed(o->global,frame)||
    !o->global->ops->owns_global_retired(o->global->ops->ctx,o->global->generation))return false;
 marvel_native_menu_texture_release(&o->textures);
 if(!marvel_frontend_raw_content_release(&o->raw)){o->failed=true;return false;}
 memset(o,0,sizeof *o);return true;
}

/* Product source shared master and record operations are one actual
 * recursive asset registry scope across source read, parser, native lease,
 * promotion and retirement. Scoped host tests may leave lock unbound.
 * Process-global identity allocation is never performed in these paths. */
bool marvel_product_frontend_bind_shared_lock(MarvelProductFrontendContentOwner*o,const MarvelProductFrontendSharedLock*l){
 if(!live(o)||o->shared_lock||!l||!l->begin||!l->end)return false;
 for(size_t i=0;i<o->asset_count;i++)if(o->assets[i].live)return false;
 for(size_t i=0;i<o->lease_count;i++)if(o->leases[i].live)return false;
 o->shared_lock=l;return true;
}
static bool take_lock(MarvelProductFrontendContentOwner*o,const MarvelProductFrontendSharedLock**out){
 if(!o||!out)return false;
 *out=o->shared_lock;return !*out||(*out)->begin((*out)->ctx);
}
static bool drop_lock(const MarvelProductFrontendSharedLock*l){return !l||l->end(l->ctx);}

bool marvel_product_frontend_anim_acquire(void*u,MarvelCookedBytes key,MarvelCookedBytes texture,int32_t palette,MarvelFrontendAnimLease*out){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(u,&scope))return false;
 bool result=marvel_product_frontend_anim_acquire_locked(u,key,texture,palette,out);
 return drop_lock(scope)?result:false;
}

bool marvel_product_frontend_anim_owns(void*u,MarvelCookedBytes key,const MarvelFrontendAnimLease*l){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(u,&scope))return false;
 bool result=marvel_product_frontend_anim_owns_locked(u,key,l);
 return drop_lock(scope)?result:false;
}

bool marvel_product_frontend_anim_prepare_clip(void*u,const MarvelFrontendAnimLease*l,unsigned clip){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(u,&scope))return false;
 bool result=marvel_product_frontend_anim_prepare_clip_locked(u,l,clip);
 return drop_lock(scope)?result:false;
}

bool marvel_product_frontend_anim_release(void*u,const MarvelFrontendAnimLease*l){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(u,&scope))return false;
 bool result=marvel_product_frontend_anim_release_locked(u,l);
 return drop_lock(scope)?result:false;
}

bool marvel_product_frontend_anim_owns_metadata_identity(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key,const MarvelRetainedAnimAsset*a){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o,&scope))return false;
 bool result=marvel_product_frontend_anim_owns_metadata_identity_locked(o,key,a);
 return drop_lock(scope)?result:false;
}

bool marvel_product_frontend_anim_owns_metadata(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key,const MarvelRetainedAnimAsset*a){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o,&scope))return false;
 bool result=marvel_product_frontend_anim_owns_metadata_locked(o,key,a);
 return drop_lock(scope)?result:false;
}

const MarvelRetainedAnimAsset* marvel_product_frontend_anim_require_paged_metadata(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o,&scope))return NULL;
 const MarvelRetainedAnimAsset* result=marvel_product_frontend_anim_require_paged_metadata_locked(o,key);
 return drop_lock(scope)?result:NULL;
}

const MarvelRetainedAnimAsset* marvel_product_frontend_anim_require_strict(MarvelProductFrontendContentOwner*o,MarvelCookedBytes key,uint64_t frame){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o,&scope))return NULL;
 const MarvelRetainedAnimAsset* result=marvel_product_frontend_anim_require_strict_locked(o,key,frame);
 return drop_lock(scope)?result:NULL;
}

bool marvel_product_frontend_retire_context(MarvelProductFrontendContentOwner*o,const MarvelProductContentContext*c,uint64_t frame){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o,&scope))return false;
 bool result=marvel_product_frontend_retire_context_locked(o,c,frame);
 return drop_lock(scope)?result:false;
}

bool marvel_product_frontend_trim_completed(MarvelProductFrontendContentOwner*o,uint64_t frame){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o,&scope))return false;
 bool result=marvel_product_frontend_trim_completed_locked(o,frame);
 return drop_lock(scope)?result:false;
}

bool marvel_product_frontend_content_release(MarvelProductFrontendContentOwner*o,uint64_t frame){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o,&scope))return false;
 bool result=marvel_product_frontend_content_release_locked(o,frame);
 return drop_lock(scope)?result:false;
}

bool marvel_product_menu_texture_prepare(MarvelProductMenuTextureContent*o,MarvelProductFrontendContentOwner*g,const MarvelProductContentContext*c,MarvelCookedBytes m,const uint8_t sha[32]){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(g,&scope))return false;
 bool result=marvel_product_menu_texture_prepare_locked(o,g,c,m,sha);
 return drop_lock(scope)?result:false;
}

bool marvel_product_menu_texture_prepare_global(MarvelProductMenuTextureContent*o,MarvelProductFrontendContentOwner*g,const MarvelProductContentContext*c,MarvelCookedBytes m,const uint8_t sha[32],void*u,bool(*owns)(void*,const MarvelProductContentContext*,MarvelCookedBytes)){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(g,&scope))return false;
 bool result=marvel_product_menu_texture_prepare_global_locked(o,g,c,m,sha,u,owns);
 return drop_lock(scope)?result:false;
}

bool marvel_product_menu_texture_load(MarvelProductMenuTextureContent*o,MarvelCookedBytes k,const MarvelNativeControllerTexture**out){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o?o->global:NULL,&scope))return false;
 bool result=marvel_product_menu_texture_load_locked(o,k,out);
 return drop_lock(scope)?result:false;
}

#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
static const char warning_key[]="Menu\\Window\\CountdownNinePatch";
static bool warning_raw_scope(MarvelProductMenuTextureContent*o){
 return o&&o->prepared&&!o->failed&&o->global_lifetime&&o->context.global&&!o->context.context&&live(o->global)&&
 o->global->shared_lock&&o->global->ops->owns_context(o->global->ops->ctx,&o->context)&&
 o->owns_reached_global_raw&&o->owns_reached_global_raw(o->source_route_ctx,&o->context,
 (MarvelCookedBytes){(const uint8_t*)warning_key,sizeof warning_key-1})&&
 o->raw.ready&&!o->raw.failed&&o->raw.menu==&o->textures&&o->raw.generation==o->global->generation&&
 o->textures.prepared&&!o->textures.loaded_count;
}
bool marvel_product_menu_texture_read_warning_raw(MarvelProductMenuTextureContent*o,MarvelCookedBytes*out,uint64_t*gen){
 if(!o||!out||out->data||out->size||!gen||*gen)return false;
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o->global,&scope))return false;
 bool ok=warning_raw_scope(o)&&!o->raw.loaded&&!o->raw.visits&&
 marvel_frontend_raw_content_read(&o->raw,warning_key,out,gen)&&out->size==111&&*gen==o->global->generation&&
 o->raw.loaded==1&&o->raw.visits==1&&marvel_frontend_raw_content_owns(&o->raw,warning_key,*out,*gen);
 return drop_lock(scope)&&ok;
}
bool marvel_product_menu_texture_load_retained_warning(MarvelProductMenuTextureContent*o,MarvelCookedBytes raw,uint64_t gen,const MarvelNativeControllerTexture**out){
 if(!o||!out||*out||!raw.data||raw.size!=111)return false;
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o->global,&scope))return false;
 bool ok=warning_raw_scope(o)&&o->raw.loaded==1&&o->raw.visits==1&&gen==o->global->generation&&
 marvel_frontend_raw_content_owns(&o->raw,warning_key,raw,gen)&&
 marvel_native_menu_texture_load_retained_warning(&o->textures,&o->raw.content,raw,gen,out)&&
 o->textures.loaded_count==1&&o->raw.loaded==1&&o->raw.visits==1;
 return drop_lock(scope)&&ok;
}
static const char info_key[]="Menu\\Window\\DarkNinePatch";
static bool info_raw_scope(MarvelProductMenuTextureContent*o){
 return o&&o->prepared&&!o->failed&&o->global_lifetime&&o->context.global&&!o->context.context&&live(o->global)&&
 o->global->shared_lock&&o->global->ops->owns_context(o->global->ops->ctx,&o->context)&&
 o->owns_reached_global_raw&&o->owns_reached_global_raw(o->source_route_ctx,&o->context,
 (MarvelCookedBytes){(const uint8_t*)info_key,sizeof info_key-1})&&
 o->raw.ready&&!o->raw.failed&&o->raw.menu==&o->textures&&o->raw.generation==o->global->generation&&
 o->textures.prepared&&o->textures.loaded_count==1&&o->textures.entries[3].live;
}
bool marvel_product_menu_texture_read_info_raw(MarvelProductMenuTextureContent*o,MarvelCookedBytes*out,uint64_t*gen){
 if(!o||!out||out->data||out->size||!gen||*gen)return false;
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o->global,&scope))return false;
 bool ok=info_raw_scope(o)&&o->raw.loaded==1&&o->raw.visits==1&&
 marvel_frontend_raw_content_read(&o->raw,info_key,out,gen)&&out->size==146&&*gen==o->global->generation&&
 o->raw.loaded==2&&o->raw.visits==2&&marvel_frontend_raw_content_owns(&o->raw,info_key,*out,*gen);
 return drop_lock(scope)&&ok;
}
bool marvel_product_menu_texture_load_retained_info(MarvelProductMenuTextureContent*o,MarvelCookedBytes raw,uint64_t gen,const MarvelNativeControllerTexture**out){
 if(!o||!out||*out||!raw.data||raw.size!=146)return false;
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o->global,&scope))return false;
 bool ok=info_raw_scope(o)&&o->raw.loaded==2&&o->raw.visits==2&&gen==o->global->generation&&
 marvel_frontend_raw_content_owns(&o->raw,info_key,raw,gen)&&
 marvel_native_menu_texture_load_retained_info(&o->textures,&o->raw.content,raw,gen,out)&&
 o->textures.loaded_count==2&&o->raw.loaded==2&&o->raw.visits==2;
 return drop_lock(scope)&&ok;
}
#endif

bool marvel_product_menu_texture_retire(MarvelProductMenuTextureContent*o,uint64_t frame){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o?o->global:NULL,&scope))return false;
 bool result=marvel_product_menu_texture_retire_locked(o,frame);
 return drop_lock(scope)?result:false;
}

bool marvel_product_menu_texture_retire_global(MarvelProductMenuTextureContent*o,uint64_t frame){
 const MarvelProductFrontendSharedLock*scope=NULL;if(!take_lock(o?o->global:NULL,&scope))return false;
 bool result=marvel_product_menu_texture_retire_global_locked(o,frame);
 return drop_lock(scope)?result:false;
}
