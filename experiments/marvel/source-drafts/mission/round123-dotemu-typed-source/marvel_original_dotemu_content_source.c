#include "marvel_original_dotemu_content_source.h"
#if defined(TMNX_MARVEL_DOTEMU_SOURCE) && defined(TMNX_MARVEL_TRIBUTE_CONTENT_SOURCE)
#include "marvel_dotemu_source_files.h"
#include "marvel_stage01_product_boot_renderer.h"
#include <SDL_timer.h>
#include <stdio.h>
#include <string.h>
static const char key[]="animations/global/dotemu/dotemu";
static bool fail(MarvelOriginalDotemuContentSource*s){if(s)s->failed=true;return false;}
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.context==b.context&&a.manager==b.manager&&a.global==b.global;}
static bool live(const MarvelOriginalDotemuContentSource*s){
 MarvelOriginalTributeLogoBinding*f=s?s->first:NULL;MarvelProductFrontendDiscProvider*d=s?s->disc:NULL;
 if(!s||!s->entered||s->failed||s->complete||!f||!f->bound||!f->loaded||f->failed||!d||d!=f->disc||!d->process||!d->boot||
    s->thread!=SDL_ThreadID()||s->thread!=d->process->thread||s->fixed!=f->session->last_visit||!s->fixed)return false;
 const MarvelStage01NativeBootContextInfo*c=d->boot->registry.current;MarvelProductContextSnapshot q={0};
 const MarvelProductRegisteredLogoContent*z=&d->logo_source;
 return c&&c->id==s->context&&c->ticket==s->ticket&&c->kind==MARVEL_BOOT_LOGO&&c->registered&&c->loaded&&!c->retired&&!c->base_uninit&&
    c->actual_source_object==&f->session->logo&&f->session==&d->boot->session&&f->session->logo.logo==1&&
    f->session->logo.live&&!f->session->logo.failed&&!f->session->logo.transition_requested&&
    d->boot->manager.ticking&&!d->boot->manager.worker&&!d->boot->manager.request_pending&&d->boot->manager.current==s->context&&
    z->prepared&&z->inflight==marvel_source_original_logos+1&&z->next==1&&same(z->consumer,s->manager)&&z->ticket==s->ticket&&
    marvel_product_context_state_read(&d->process->source_context_state,&q)&&q.context==s->context&&q.ticket==s->ticket&&q.kind==MARVEL_BOOT_LOGO&&
    !q.worker&&!q.worker_alive&&!q.serializing&&!q.use_global_content&&q.actual_source_object==c->actual_source_object&&
    f->renderer&&marvel_product_boot_renderer_owns_texture_update((void*)f->renderer,s->context)&&
    marvel_product_frontend_disc_no_uncovered_local_route(d,s->manager);
}
static bool visit(MarvelOriginalDotemuContentSource*s,MarvelDotemuPhase p){
 if(!live(s))return fail(s);s->phase=p;return s->ops->owns_actual_call(s->ops->ctx,s,p)||fail(s);
}
static bool original_id(void*u,uint64_t*out){
 MarvelOriginalDotemuContentSource*s=u;MarvelProductGlobalServices*g=s->disc->process->globals;
 if(!out||*out||!s->locked||s->phase!=MDS_READER||!live(s)||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;return marvel_product_global_services_identity_end(g)&&ok;
}
static bool raw(MarvelOriginalDotemuContentSource*s){
 extern FILE*tmnx_fopen(const char*,const char*);FILE*f=tmnx_fopen("D:/Marvel/Animations/Global/Dotemu/Dotemu.zpbn","rb");if(!f)return false;
 bool ok=fread(s->raw,1,sizeof s->raw,f)==sizeof s->raw&&fgetc(f)==EOF&&feof(f)&&!ferror(f);if(fclose(f))ok=false;
 return ok&&marvel_dotemu_animator_file_decode((MarvelCookedBytes){s->raw,sizeof s->raw},s->decoded,sizeof s->decoded,&s->source);
}
static bool debug(MarvelOriginalDotemuContentSource*s,MarvelDotemuPhase p){
 bool enabled=true;if(!visit(s,p)||!s->ops->read_actual_debug_enabled(s->ops->ctx,s,&enabled)||enabled)return fail(s);
 ++s->first->animator.debug_reads;return true;
}
static bool data_set(MarvelOriginalDotemuContentSource*s){
 MarvelOriginalLogoAnimatorState*a=&s->first->animator;MarvelDotemuSourceAnimator*d=&s->data;
 if(!visit(s,MDS_DATA)||a->data!=&s->first->content.animator.data||a->dotemu_data||d->initialized||!d->read||d->texture_count!=1||d->textures[0]!=s->plain_texture)return fail(s);
 /* Same original logical Animator backing switches to the distinct source
    Data object, old source cache object remains retained. */
 a->data=NULL;a->dotemu_data=d;a->frame=0;a->time=0;a->animation_id=-1;
 a->paused=false;a->visible=true;if(!debug(s,MDS_DEBUG_FIRST))return false;
 a->animation_id=0;a->reversed=false;a->frame=0;a->looped_once=false;a->looping_sound=NULL;a->time=0;a->finished=false;
 a->cycle_last=d->clip.cycle_last;a->freeze_allowed=d->clip.freeze_allowed_only;a->loop_frame=d->clip.loop_frame;a->delay=d->frames[0].source.duration;
 a->changed=true;if(a->animation_messages){
  const void*active=NULL;bool editor=true;
  if(!visit(s,MDS_FRAME_ACTIVE)||!s->ops->read_actual_scene_active(s->ops->ctx,s,&active)||active)return fail(s);++a->active_reads;
  if(!visit(s,MDS_FRAME_EDITOR)||!s->ops->read_actual_editor(s->ops->ctx,s,&editor)||editor)return fail(s);++a->editor_reads;++a->message_lists;
 }
 if(!debug(s,MDS_DEBUG_SECOND))return false;
 /* One real Texture, source Default palette name but null shader
    palette texture: shader palette setter has NO write. */
 a->texture_id=0;a->delay=0;a->finished=false;
 if(!visit(s,MDS_DELEGATE)||a->animation_data_changed||!visit(s,MDS_RESTORE_AUDIO))return fail(s);
 a->audio_messages=a->old_audio_messages;
 if(!visit(s,MDS_EXPLICIT_ID))return false;a->paused=false;a->visible=true;
 if(!debug(s,MDS_DEBUG_FIRST)||!visit(s,MDS_POSITION))return false;
 const MarvelSourceLogoInfo*l=marvel_source_original_logos+1;
 a->x=l->position[0];a->y=l->position[1]; /* #16904 literal vector store, no Scale setter */
 return a->x==145&&a->y==23&&a->scale==1.f&&!d->initialized;
}
bool marvel_original_dotemu_content_load(MarvelOriginalDotemuContentSource*s,const MarvelOriginalDotemuContentOps*o,MarvelOriginalTributeLogoBinding*f,uint64_t fixed){
 if(!s||s->entered||s->failed||!o||!o->owns_actual_call||!o->owns_actual_cache_history||!o->load_actual_plain_texture||
    !o->owns_actual_plain_texture||!o->read_actual_debug_enabled||!o->read_actual_scene_active||!o->read_actual_editor||!f||!f->disc||!fixed)return false;
 MarvelProductFrontendDiscProvider*d=f->disc;MarvelProductProcessCtor*p=d->process;MarvelOriginalLogoAnimatorState*a=&f->animator;
 if(!p||!f->content.complete||f->content.failed||!a->done||a->failed||a->data!=&f->content.animator.data||a->animation_id!=0||a->dotemu_data||
    a->x!=112||a->y!=95||a->scale!=1.f)return false;
 *s=(MarvelOriginalDotemuContentSource){.ops=o,.first=f,.disc=d,.manager=f->content.manager,.cache=f->content.cache,
 .context=f->context,.ticket=f->ticket,.fixed=fixed,.thread=SDL_ThreadID(),.entered=true};
 if(!visit(s,MDS_PATH))return false;
 const char*path=marvel_source_original_logos[1].path;a->old_audio_messages=a->audio_messages;a->audio_messages=false;a->path=(MarvelCookedBytes){(const uint8_t*)path,strlen(path)};
 MarvelSourceObjectCache*g=NULL;const MarvelSourceObjectCacheItem*hit=NULL;
 MarvelProductContentContext global={.manager=d->global_manager,.global=true};
 if(!visit(s,MDS_SELECT)||p->paris_object_scope!=3||!s->cache||s->cache->stack.count!=2||s->cache->loaded.count!=2||
    s->cache->stack.rows[0]!=f->content.item||s->cache->stack.rows[1]!=f->content.texture.item||
    !o->owns_actual_cache_history(o->ctx,s,s->manager,s->cache)||!marvel_product_frontend_disc_typed_cache(d,global,&g)||
    !o->owns_actual_cache_history(o->ctx,s,global,g)||!marvel_source_object_cache_lookup(g,key,&hit)||hit||
    SDL_LockMutex(p->paris_content_monitor))goto bad;
 s->locked=true;
 if(!marvel_source_object_cache_lookup(s->cache,key,&hit)||hit||!visit(s,MDS_REPLACE))goto bad;
 uint32_t started=SDL_GetTicks();
 if(!visit(s,MDS_NOTICE)||!marvel_source_object_cache_begin(s->cache,key,"Dotemu",started,&s->item)||s->item->parent!=f->content.texture.item||
    !visit(s,MDS_DLC)||!visit(s,MDS_BINARY)||!visit(s,MDS_RAW)||!raw(s))goto bad;
 p->paris_object_scope=2;
 MarvelCookedReader rd={.bytes=s->source};MarvelCookedBytes tag={0};
 if(!marvel_cooked_string(&rd,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.Animator2dDataReadWriter")||
    !(s->reader=marvel_original_binary_readers_retained(f->binary,tag))||!s->reader->source||s->reader->source->type_def!=336||
    s->reader->linked_type_def!=2841||s->reader->linked_assembly!=2||!marvel_original_binary_readers_owns_registered(f->binary,s->reader)||
    !visit(s,MDS_READER)||!marvel_dotemu_source_animator_read_fields(&s->data,s->source,s,original_id)||!visit(s,MDS_END_READ))goto bad;
 p->paris_object_scope=3;if(!visit(s,MDS_PUBLISH))goto bad;
 uint32_t elapsed=(uint32_t)(SDL_GetTicks()-(uint32_t)s->item->started_ms);
 if(!marvel_source_object_cache_publish(s->cache,s->item,&s->data,s->data.identity,s->item->started_ms+elapsed))goto bad;
 s->published=true;if(!visit(s,MDS_DONE))goto bad; /* actual #9777 DONE source occurrence */
 if(SDL_UnlockMutex(p->paris_content_monitor)){s->locked=false;goto bad;}s->locked=false;
 /* Original LoadTextures stores exact folder Path and asks real same
    plain Texture source owner. No source texture from derived atlas. */
 if(!visit(s,MDS_TEXTURES_GATE))goto bad; /* second actual Singleton.Serializing */
 static const uint8_t folder[]="Animations\\Global\\Dotemu\\";
 s->data.path=(MarvelCookedBytes){folder,sizeof folder-1};
 if(!visit(s,MDS_TEXTURES)||!o->load_actual_plain_texture(o->ctx,s,&s->plain_texture,&s->plain_identity)||!s->plain_texture||!s->plain_identity||
    !o->owns_actual_plain_texture(o->ctx,s,s->plain_texture,s->plain_identity)||s->cache->stack.count!=4||s->cache->loaded.count!=4)goto bad;
 const MarvelSourceObjectCacheItem*texture=NULL;
 if(!marvel_source_object_cache_lookup(s->cache,"animations/global/dotemu/dotemutexture",&texture)||!texture||texture->parent!=s->item||
    texture->object!=s->plain_texture||texture->object_identity!=s->plain_identity||
    s->plain_texture==&f->content.texture.texture||s->plain_identity==f->content.texture.texture.identity||
    !f->content.texture.fna_cache||!marvel_source_fna_owns(f->content.texture.fna_cache,"Animations\\Global\\Dotemu\\DotemuTexture",s->plain_texture,s->plain_identity,MFNA_TEXTURE2D)||
    s->data.texture_count||s->data.textures[0])goto bad;
 s->data.textures[0]=s->plain_texture;s->data.texture_count=1;
 if(!data_set(s)||!visit(s,MDS_COMPLETE))goto bad;
 s->complete=true;return true;
bad:if(s->locked){(void)SDL_UnlockMutex(p->paris_content_monitor);s->locked=false;}return fail(s);
}
#endif
