#include "marvel_saving_source_owner.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
#define STR(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1})
static const char key[]="Animations\\Menu\\Saving\\Saving";
static const char native_key[]="ui/Animations/Menu/Saving/SavingTexture.t3x";
static bool hash(MarvelCookedBytes b,size_t n,const char*hex){
 uint8_t h[32];char out[65];static const char digits[]="0123456789abcdef";
 if(!b.data||b.size!=n)return false;marvel_source_sha256(b.data,b.size,h);
 for(unsigned i=0;i<32;i++){out[2*i]=digits[h[i]>>4];out[2*i+1]=digits[h[i]&15];}out[64]=0;
 return !strcmp(out,hex);
}
static bool same_key(MarvelCookedBytes b){
 return marvel_cooked_string_equals(b,key)||marvel_cooked_string_equals(b,"Animations/Menu/Saving/Saving");
}
static bool ident(MarvelSavingSourceOwner*s,uint64_t*out){
 if(!s||!out||*out||!s->process||SDL_ThreadID()!=s->process->thread||!s->process->serial||
 !marvel_product_global_services_identity_begin(s->process->globals))return false;
 bool ok=*s->process->serial<UINT64_MAX&&(*out=++*s->process->serial)!=0;
 return marvel_product_global_services_identity_end(s->process->globals)&&ok;
}
static bool ids(MarvelSavingSourceOwner*s,uint64_t*v,unsigned n){for(unsigned i=0;i<n;i++)if(!ident(s,v+i))return false;return true;}
static bool begin_clip(void*u,size_t c){MarvelSavingSourceOwner*s=u;return c==0&&!s->animator.clip_identity&&ident(s,&s->animator.clip_identity)&&ident(s,&s->animator.frame_list);}
static bool begin_frame(void*u,size_t c,size_t f){
 MarvelSavingSourceOwner*s=u;MarvelSavingSourceAnimator*a=&s->animator;
 if(c||!a->clip_identity||f>=28||f!=a->frame_ctor||f!=a->frame_count)return false;
 MarvelSavingSourceFrame*q=a->frame+f;
 if(!ident(s,&q->identity)||!ids(s,q->lists,4)||!ids(s,q->dicts,3))return false;
 ++a->frame_ctor;return true;
}
static bool no_anchor(void*u,size_t c,size_t f,size_t i,MarvelCookedBytes n,float x,float y){return false;}
static bool no_box(void*u,size_t c,size_t f,size_t i,bool a,MarvelCookedRect r,MarvelCookedBytes n){return false;}
static bool no_message(void*u,size_t c,size_t f,size_t i,const MarvelCookedFrameMessage*m){return false;}
static bool read_frame(void*u,size_t c,size_t f,const MarvelCookedFrame*x){
 MarvelSavingSourceAnimator*a=&((MarvelSavingSourceOwner*)u)->animator;
 if(c||f>=28||f!=a->frame_count||a->frame_ctor!=f+1||!x||x->texture_id||!isfinite(x->duration)||x->duration<=0||
 !isfinite(x->x)||!isfinite(x->y)||x->atlas_rect.x<0||x->atlas_rect.y<0||x->atlas_rect.w<0||x->atlas_rect.h<0||
 x->atlas_rect.x+x->atlas_rect.w>126||x->atlas_rect.y+x->atlas_rect.h>51)return false;
 a->frame[f].source=*x;a->frame[f].read=true;++a->frame_count;return true;
}
static bool read_clip(void*u,size_t c,const MarvelCookedClip*x){
 MarvelSavingSourceAnimator*a=&((MarvelSavingSourceOwner*)u)->animator;
 if(c||a->clip_read||a->frame_count!=28||!x||!marvel_cooked_string_equals(x->name,"Saving")||x->frame_count!=28||x->loop_frame||x->cycle_last||x->freeze_allowed_only)return false;
 a->clip=*x;a->clip_read=true;return true;
}
static bool no_palette(void*u,size_t i,MarvelCookedBytes n){return false;}
static bool read_filename(void*u,size_t i,MarvelCookedBytes n){
 MarvelSavingSourceAnimator*a=&((MarvelSavingSourceOwner*)u)->animator;
 if(i||a->filename.data||!marvel_cooked_string_equals(n,"SavingTexture"))return false;
 a->filename=n;return true;
}
static bool read_source(MarvelSavingSourceOwner*s){
 MarvelSavingSourceAnimator*a=&s->animator;
 if(!hash(a->decoded,1377,"8fad53c08387b04d78c86ec8cfbf8aa79d5b762da0e53f819b22e4b5a340c816")||!ident(s,&a->identity)||!ids(s,a->collections,5))return false;
 a->shader_palette_enabled=true;
 MarvelCookedAnimatorOps o={.ctx=s,.anchor=no_anchor,.hitbox=no_box,.message=no_message,.frame=read_frame,.clip=read_clip,.palette=no_palette,.texture=read_filename};
 MarvelCookedAnimatorCtorOps ctor={s,begin_clip,begin_frame};
 if(!marvel_cooked_animator_constructed(a->decoded,&o,&ctor,&a->meta)||!a->clip_read||a->meta.clips!=1||a->meta.texture_count!=1||a->meta.base_texture_count!=1||a->meta.palette_count||a->meta.shader_palette.size||!a->filename.data)return false;
 a->read=true;return true;
}
static bool texture_native(const MarvelSavingSourceTexture*t){
 return t&&t->live&&t->registered&&t->resource&&t->lease&&t->width==126&&t->height==51&&t->native.data&&
 t->native.width==128&&t->native.height==64&&t->native.fmt==GPU_RGBA8&&t->native.size==32768;
}
bool marvel_saving_source_owns_object(const MarvelSavingSourceOwner*s,const MarvelProductProcessCtor*p,unsigned kind,const void*object,uint64_t id,bool native){
 if(!s||!s->prepared||s->failed||p!=s->process||SDL_ThreadID()!=p->thread||!s->reader||!s->row||!id)return false;
 const MarvelSourceSavingCache*c=&p->saving_cache;
 if(c->recursive!=s->reader||c->row!=s->row||c->failed||!c->nested_locked||
 !s->reader->running||s->reader->current!=s->row||s->reader->visit!=MRMV_ANIMATION_PATH)return false;
 if(kind==0)return native&&object==&s->animator&&id==s->animator.identity&&s->phase==2&&c->phase==3&&
  s->animator.read&&s->animator.frame_count==28&&s->animator.content==c->anim_content&&
  s->anim_item==c->anim_item&&s->animator.decoded.data==c->anim_source.data&&s->animator.decoded.size==c->anim_source.size&&p->paris_object_scope==2;
 if(kind!=1||object!=&s->texture||id!=s->texture.identity||s->texture.content!=c->texture_content||
 s->texture_item!=c->texture_item||s->texture.width!=126||s->texture.height!=51||p->paris_object_scope!=1||
 s->texture.raw.data!=c->texture_raw.data||s->texture.raw.size!=c->texture_raw.size||
 s->texture.decoded.data!=c->texture_decoded.data||s->texture.decoded.size!=c->texture_decoded.size||
 !marvel_cooked_string_equals(s->texture.name,"Animations\\Menu\\Saving\\SavingTexture"))return false;
 if(!native)return s->phase==4&&c->phase==8&&!s->texture.registered&&!s->texture.live;
 return s->phase==5&&c->phase==9&&texture_native(&s->texture)&&c->texture==object&&c->texture_identity==id;
}
static bool original_asset(void*u,MarvelCookedBytes k,MarvelCookedBytes b,uint64_t gen){
 MarvelSavingSourceOwner*s=u;MarvelSavingSourceAnimator*a=&s->animator;
 return s->phase>=6&&!s->failed&&same_key(k)&&a->decoded.data==b.data&&a->decoded.size==b.size&&gen==s->process->generation&&
 a->texture_count==1&&a->textures[0]==&s->texture&&texture_native(&s->texture)&&
 marvel_product_process_saving_owns_anim(s->process,a,a->identity)&&marvel_product_process_saving_owns_texture(s->process,&s->texture,s->texture.identity);
}
static bool acquire(void*u,MarvelCookedBytes k,MarvelCookedBytes t,int32_t p,MarvelFrontendAnimLease*l){
 MarvelSavingSourceOwner*s=u;return same_key(k)&&!t.size&&!p&&marvel_frontend_retained_anim_acquire(&s->views,k,t,p,l);
}
static bool owns(void*u,MarvelCookedBytes k,const MarvelFrontendAnimLease*l){
 MarvelSavingSourceOwner*s=u;return same_key(k)&&marvel_frontend_retained_anim_owns(&s->views,k,l);
}
static bool release(void*u,const MarvelFrontendAnimLease*l){MarvelSavingSourceOwner*s=u;return marvel_frontend_retained_anim_release(&s->views,l);}
static bool clip(void*u,const MarvelFrontendAnimLease*l,unsigned c){MarvelSavingSourceOwner*s=u;return c==0&&marvel_frontend_retained_anim_prepare_clip(&s->views,l,c);}
bool marvel_saving_source_prepare(MarvelSavingSourceOwner*s,MarvelProductProcessCtor*p,MarvelProductNativeOverlayBoot*b,const MarvelRetainedAnimSharedLock*lock,MarvelCookedBytes manifest){
 if(!s||s->prepared||!p||!b||b->process!=p||!b->disc||lock!=&b->disc->master_lock||lock->ctx!=b->disc||!lock->ctx||!lock->begin||!lock->end||
 !hash(manifest,267,"61fffc636a991324598764ba3712e2813fe16543ffe1b2fd52ab3471a0d9428c"))return false;
 memset(s,0,sizeof *s);s->process=p;s->boot=b;s->lock=lock;
 if(!marvel_retained_anim_manifest_read(&s->master,manifest)||!marvel_retained_anim_bind_shared_lock(&s->master,lock)||s->master.count!=1||
 !same_key((MarvelCookedBytes){(const uint8_t*)s->master.assets[0].source_key,strlen(s->master.assets[0].source_key)})||
 !marvel_frontend_retained_anim_prepare(&s->views,&s->master,s,original_asset,1))return false;
 s->route=(MarvelProductSavingAnimRoute){s,acquire,owns,release,clip};s->prepared=true;return true;
}
static bool read_texture(MarvelSavingSourceOwner*s){
 MarvelSavingSourceTexture*t=&s->texture;
 if(!hash(t->raw,713,"a311660a97e66fbce8421acec22cb5df32f159d24acf9f10618962c8f8062bb4")||
 !hash(t->decoded,25789,"372d7f2fcbc6a528617d7041680831c6395a688df02a97961f90d2acfac2da73")||
 !ident(s,&t->identity))return false;
 t->width=126;t->height=51;t->name=STR("Animations\\Menu\\Saving\\SavingTexture");s->phase=4;
 if(!marvel_product_process_saving_texture_register(s->process,s->texture_item,t,t->identity))return false;
 t->registered=true;
 size_t n=0;void*bytes=dataReadFile(native_key,&n);
 bool ok=hash((MarvelCookedBytes){bytes,n},32789,"85526bd8ceb7d7551f324a3aab2b8242f269f2b31ae980a2264df1399aa8faec");free(bytes);
 if(!ok||!dataLoadTexture(native_key,&t->native))return false;
 dataDecodeFinish();
 n=0;bytes=dataReadFile(native_key,&n);ok=hash((MarvelCookedBytes){bytes,n},32789,"85526bd8ceb7d7551f324a3aab2b8242f269f2b31ae980a2264df1399aa8faec");free(bytes);
 if(!ok)return false;
 if(!ident(s,&t->resource)||!ident(s,&t->lease))return false;
 t->live=true;
 return texture_native(t);
}
bool marvel_saving_source_load(MarvelSavingSourceOwner*s,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void**object,uint64_t*id,MarvelFrontendAnimLease*l){
 if(!s||!s->prepared||s->failed||s->phase||!r||!q||!object||!id||!l||!r->root||r->root->early_kind!=MARVEL_EARLY_MENU_SAVING||
 q!=r->rows||q->control!=r->tree->node||r->tree->count!=1||q->type!=MRM_ANIM||!marvel_cooked_string_equals(q->name,"SaveIcon")||!marvel_cooked_string_equals(k,key)||
 !marvel_product_native_overlay_boot_begin_early_resource(s->boot,r,q,MRMV_ANIMATION_PATH,k))return false;
 s->reader=r;s->row=q;s->phase=1;
 MarvelSavingSourceAnimator*a=&s->animator;MarvelSavingSourceTexture*t=&s->texture;
 bool ok=marvel_product_process_saving_anim_begin(s->process,r,q,k,&s->anim_item)&&marvel_product_process_saving_anim_read(s->process,s->anim_item,r->root->binary,&a->decoded,&a->content)&&read_source(s);
 if(ok){s->phase=2;ok=marvel_product_process_saving_anim_publish(s->process,s->anim_item,a,a->identity);}
 if(ok){s->phase=3;a->path=STR("Animations\\Menu\\Saving\\");ok=marvel_product_process_saving_texture_begin(s->process,a,a->identity,&s->texture_item)&&
 marvel_product_process_saving_texture_read(s->process,s->texture_item,&t->raw,&t->decoded,&t->content)&&read_texture(s);}
 if(ok){s->phase=5;ok=marvel_product_process_saving_texture_publish(s->process,s->texture_item,t,t->identity);}
 if(ok){a->textures[0]=t;a->texture_count=1;s->phase=6;
 ok=original_asset(s,k,a->decoded,s->process->generation)&&marvel_retained_anim_load_paged(&s->master,k,a->decoded,s->process->generation)&&
 marvel_product_menu_presenter_bind_saving_route(r->presenter,&s->route)&&acquire(s,k,(MarvelCookedBytes){0},0,&s->lease);}
 if(!marvel_product_native_overlay_boot_end_early_resource(s->boot,r,q))ok=false;
 if(!ok){marvel_product_process_saving_abort(s->process);s->failed=true;return false;}
 *object=a;*id=a->identity;*l=s->lease;s->complete=true;return true;
}
bool marvel_saving_source_owns(MarvelSavingSourceOwner*s,const MarvelRecursiveMenuReader*r,const MarvelRecursiveMenuRow*q,MarvelCookedBytes k,const void*object,uint64_t id,const MarvelFrontendAnimLease*l){
 return s&&s->complete&&!s->failed&&r==s->reader&&q==s->row&&object==&s->animator&&id==s->animator.identity&&owns(s,k,l);
}
bool marvel_saving_source_init_data(MarvelSavingSourceOwner*s,const MarvelRecursiveMenuReader*r,MarvelRecursiveMenuRow*q,const void*object,uint64_t id,const MarvelFrontendAnimLease*l){
 if(!s||!q||!marvel_recursive_menu_owns_asset_visit(r,q,MRMV_ANIMATOR_INIT,q->animation_path)||
 !marvel_saving_source_owns(s,r,q,q->animation_path,object,id,l))return false;
 MarvelSavingSourceAnimator*a=&s->animator;if(a->initialized)return a->clip_initialized&&a->name_count==1;
 a->initialized=true;a->name_count=0;
 a->clip_initialized=true;
 for(unsigned i=0;i<28;i++){MarvelSavingSourceFrame*f=a->frame+i;if(!f->read||!f->identity||f->initialized)return false;f->initialized=true;}
 a->name_key=a->clip.name;a->name_index=0;a->name_count=1;return true;
}
bool marvel_saving_source_owns_initialized(MarvelSavingSourceOwner*s,const MarvelRecursiveMenuRow*q,const MarvelFrontendPresentedControl*p){
 if(!s||!q||!p||q!=s->row||p->node!=q->control||!s->animator.initialized||!s->animator.clip_initialized||s->animator.name_count!=1||s->animator.name_index!=0||!marvel_cooked_string_equals(s->animator.name_key,"Saving")||
 !marvel_saving_source_owns(s,s->reader,q,q->animation_path,q->source_animation,q->animation_identity,&p->animation))return false;
 for(unsigned i=0;i<28;i++)if(!s->animator.frame[i].initialized)return false;return true;
}
bool marvel_saving_source_owns_menu_return(MarvelSavingSourceOwner*s,const MarvelSourceObjectCacheItem*item,MarvelCookedBytes source,uint64_t content){
 if(!s||!s->complete||s->failed||!s->reader||!s->row||!s->boot->early_source)return false;
 const MarvelRecursiveMenuReader*r=s->reader;const MarvelRecursiveMenuRow*q=s->row;
 const MarvelOriginalMainGameMenu*m=r->root;const MarvelFrontendPresentedControl*p=r->presenter->presenter.nodes;
 return m&&m->early_kind==MARVEL_EARLY_MENU_SAVING&&m->root_count==1&&m->root_capacity==1&&m->object_list&&m->object_list[0]==q->control&&
  r->completed==1&&r->constructed==1&&r->tree->count==1&&q->read_complete&&q->end_read&&q->serialized&&q->written&&
  q->anim_data_initialized&&marvel_saving_source_owns_initialized(s,q,p)&&
  marvel_product_native_overlay_boot_early_source_return(s->boot,MARVEL_EARLY_MENU_SAVING,item,source,content);
}
#endif
