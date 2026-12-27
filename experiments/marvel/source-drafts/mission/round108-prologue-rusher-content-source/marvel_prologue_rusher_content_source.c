#include "marvel_prologue_rusher_content_source.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include <string.h>
#include <math.h>
#include <SDL_timer.h>
static const char key[]="animations/enemies/swarmerbiter/swarmerbiter";
static bool same(MarvelProductContentContext a,MarvelProductContentContext b){return a.manager==b.manager&&a.context==b.context&&a.global==b.global;}
static bool live(const MarvelPrologueRusherContent*s){
 const MarvelPrologueDiagnosticEnemyRoot*o=s?s->enemy:NULL;
 const MarvelPrologueProcessSceneRoot*r=o?o->scene_root:NULL;
 const MarvelPrologueSceneContentLoad*c=r?r->content:NULL;
 if(!s||!s->prepared||s->failed||!s->ops||!o||!o->prepared||o->failed||!c||!c->locked||c->phase!=MPC_SCENE_READ||
 !c->process||c->process->thread!=SDL_ThreadID()||!r->binary_readers||r->binary_readers->process!=c->process||r->binary_readers->monitor!=c->content_lock||
 !marvel_prologue_scene_content_owns_read(c,c->scene,c->file.decoded)||!s->scene_item||s->scene_item->object||s->scene_item->object_identity||
 strcmp(s->scene_item->key,"level/scene2d/levelprologue/levelprologue")||!s->ops->owns_scene_item(s->ops->ctx,s,s->scene_item,c->cache_item))return false;
 MarvelSourceObjectCache*cache=NULL;
 return marvel_product_frontend_disc_typed_cache(c->disc,c->manager,&cache)&&marvel_source_object_cache_owns_item(cache,s->scene_item)&&s->ops->owns_coverage(s->ops->ctx,s,c->manager,cache);
}
static bool actor(const MarvelPrologueRusherContent*s,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d){
 return live(s)&&r&&d&&s->enemy->native==r&&d==&r->read&&d->ops==&s->enemy->read_ops&&
 s->enemy->scene_root->reader.rusher_prefix==r&&r->phase==RDR_ANIMATION_SET&&d->phase==MDRR_LOAD_RELOADABLE&&
 r->base_ctor_done&&r->base_read_done&&d->color_done&&d->load_requested&&!r->failed&&!d->failed&&
 r->data&&!r->data->game_object&&!r->data->character&&!r->native.c.obj.initialized&&!r->native.c.scene&&
 d->ops->owns(d->ops->ctx,r,d,MDRR_LOAD_RELOADABLE);
}
bool marvel_prologue_rusher_content_prepare(MarvelPrologueRusherContent*s,const MarvelRusherContentOps*ops,MarvelPrologueDiagnosticEnemyRoot*o,const MarvelSourceObjectCacheItem*i){
 if(!s||s->prepared||!ops||!ops->owns_coverage||!ops->owns_scene_item||!ops->visit||!o||!i)return false;
 *s=(MarvelPrologueRusherContent){.ops=ops,.enemy=o,.scene_item=i,.prepared=true};if(!live(s)){s->failed=true;return false;}return true;
}
static bool identity(MarvelPrologueRusherContent*s,uint64_t*out){
 MarvelProductGlobalServices*g=s->enemy->scene_root->globals;
 const MarvelPrologueSceneContentLoad*c=s->enemy->scene_root->content;
 const MarvelDiagnosticRusher*r=s->rusher;const MarvelDiagnosticRusherRead*d=s->read;
 /* #10502 temporarily changes actual ParisObject scope. Do not
    call outer read guard expecting3 or fabricate/restamp scope3. */
 if(!s->locked||s->visit!=MRC_READ||!r||!d||r!=s->enemy->native||d!=&r->read||
 !marvel_prologue_scene_content_owns_nested_read(c,c->scene,c->file.decoded,s->saved_scope)||
 !s->item||!s->cache||!marvel_source_object_cache_owns_item(s->cache,s->item)||s->item->object||
 s->item->object_identity||!s->reader||!marvel_original_binary_readers_owns_registered(s->enemy->scene_root->binary_readers,s->reader)||
 !out||*out||!marvel_product_global_services_identity_begin(g))return false;
 bool ok=*g->serial<UINT64_MAX;if(ok)*out=++*g->serial;
 return marvel_product_global_services_identity_end(g)&&ok;
}
static bool ids(MarvelPrologueRusherContent*s,uint64_t*v,unsigned n){for(unsigned i=0;i<n;++i)if(!identity(s,v+i))return false;return true;}
static bool begin_clip(void*u,size_t c){
 MarvelPrologueRusherContent*s=u;MarvelRusherSourceAnimator*a=&s->data;
 if(c>=8||c!=a->clip_count||c!=a->clip_ctor||!identity(s,&a->clips[c].id)||!identity(s,&a->clips[c].frames_id))return false;
 a->clips[c].first_frame=a->frame_count;++a->clip_ctor;return true;
}
static bool begin_frame(void*u,size_t c,size_t f){
 MarvelPrologueRusherContent*s=u;MarvelRusherSourceAnimator*a=&s->data;
 if(c!=a->clip_count||c>=8||a->clip_ctor!=c+1||f!=a->clips[c].frame_count||a->frame_ctor!=a->frame_count||a->frame_count>=65)return false;
 MarvelRusherSourceFrame*q=a->frames+a->frame_count;
 if(!identity(s,&q->id)||!ids(s,q->lists,4)||!ids(s,q->dicts,3))return false;
 ++a->frame_ctor;return true;
}
static MarvelRusherSourceFrame*frame(MarvelPrologueRusherContent*s,size_t c,size_t f){
 MarvelRusherSourceAnimator*a=&s->data;
 if(c>=8||c!=a->clip_count||f!=a->clips[c].frame_count||a->frame_count>=65||a->frame_ctor!=a->frame_count+1)return NULL;
 return a->frames+a->frame_count;
}
static bool anchor(void*u,size_t c,size_t f,size_t i,MarvelCookedBytes n,float x,float y){
 MarvelRusherSourceFrame*q=frame(u,c,f);if(!q||i!=q->anchor_count||i>=16||!isfinite(x)||!isfinite(y))return false;
 q->anchors[i]=(MarvelRusherSourceAnchor){n,x,y};++q->anchor_count;return true;
}
static bool box(void*u,size_t c,size_t f,size_t i,bool attack,MarvelCookedRect b,MarvelCookedBytes n){
 MarvelRusherSourceFrame*q=frame(u,c,f);if(!q||i!=q->box_count[attack]||i>=16)return false;
 q->boxes[attack][i]=(MarvelRusherSourceBox){b,n};++q->box_count[attack];return true;
}
static bool begin_message(void*u,size_t c,size_t f,size_t i,MarvelCookedBytes t){
 MarvelPrologueRusherContent*s=u;MarvelRusherSourceFrame*q=frame(s,c,f);
 if(!q||i>=5||i!=q->message_count||i!=q->message_ctor||s->data.messages>=5)return false;
 const MarvelOriginalBinaryReaders*b=s->enemy->scene_root->binary_readers;
 /* Exact Reader lookup occurs before original constructor and fields. */
 unsigned td=marvel_cooked_string_equals(t,"ParisSerializer.AnimationAudioMessageReadWriter")?340:
 marvel_cooked_string_equals(t,"ParisSerializer.AnimationCustomMessageReadWriter")?341:0;
 const MarvelOriginalBinaryReader*r=marvel_original_binary_readers_retained(b,t);
 if(!td||!r||r->source->type_def!=td||!marvel_original_binary_readers_owns_registered(b,r)||!identity(s,&q->message_ids[i]))return false;
 q->message_readers[i]=r;
 /* #17071 Audio ctor new SoundID #20431 -> indexed string #9166.
    Its initial string/id remains empty, index=-1. #17077 Custom
    ctor type8/empty Value before base #17064. */
 if(td==340){if(!identity(s,&q->sound_ids[i]))return false;q->sound_id_index[i]=-1;}
 else q->custom_ctor_type[i]=8;
 ++q->message_ctor;return true;
}
static bool msg(void*u,size_t c,size_t f,size_t i,const MarvelCookedFrameMessage*m){
 MarvelPrologueRusherContent*s=u;MarvelRusherSourceFrame*q=frame(s,c,f);
 if(!q||i>=5||i!=q->message_count||q->message_ctor!=i+1||!q->message_ids[i]||s->data.messages>=5||!m)return false;
 /* Preserve exact same source typed message identity and actual
    SoundFilename #17069 writes the same source SoundID string. No event
    lookup or emission until actual later frame activation. */
 const MarvelOriginalBinaryReader*r=q->message_readers[i];
 if(!r)return false;
 if(m->kind==MARVEL_COOKED_FRAME_SOUND){if(r->source->type_def!=340||!q->sound_ids[i]||q->sound_id_index[i]!=-1)return false;q->sound_id_value[i]=m->value;}
 else if(m->kind!=MARVEL_COOKED_FRAME_CUSTOM||r->source->type_def!=341||q->custom_ctor_type[i]!=8)return false;
 q->messages[i]=*m;++q->message_count;++s->data.messages;return true;
}
static bool frame_read(void*u,size_t c,size_t f,const MarvelCookedFrame*v){
 MarvelPrologueRusherContent*s=u;MarvelRusherSourceFrame*q=frame(s,c,f);
 if(!q||!v||v->texture_id||!isfinite(v->duration)||v->duration<=0||!isfinite(v->x)||!isfinite(v->y)||
 v->atlas_rect.x<0||v->atlas_rect.y<0||v->atlas_rect.w<0||v->atlas_rect.h<0||
 v->atlas_rect.x+v->atlas_rect.w>379||v->atlas_rect.y+v->atlas_rect.h>379)return false;
 q->value=*v;q->read=true;++s->data.frame_count;++s->data.clips[c].frame_count;return true;
}
static bool clip_read(void*u,size_t c,const MarvelCookedClip*v){
 MarvelPrologueRusherContent*s=u;MarvelRusherSourceAnimator*a=&s->data;
 static const char*names[]={"Attack1","Idle","Kd","Walk","Fall","Land","Down","Downbounce"};
 if(!v||c>=8||c!=a->clip_count||a->clip_ctor!=c+1||v->frame_count!=a->clips[c].frame_count||
 !marvel_cooked_string_equals(v->name,names[c]))return false;
 a->clips[c].value=*v;a->clips[c].read=true;++a->clip_count;return true;
}
static bool palette(void*u,size_t i,MarvelCookedBytes t){(void)u;(void)i;(void)t;return false;}
static bool texture(void*u,size_t i,MarvelCookedBytes t){
 MarvelRusherSourceAnimator*a=&((MarvelPrologueRusherContent*)u)->data;
 if(i||a->filename.data||!marvel_cooked_string_equals(t,"SwarmerBiterTexture"))return false;
 a->filename=t;return true;
}
static bool read_source(MarvelPrologueRusherContent*s){
 MarvelRusherSourceAnimator*a=&s->data;
 if(!identity(s,&a->id)||!ids(s,a->collections,5))return false;
 a->shader_palette_enabled=true;
 MarvelCookedAnimatorOps o={.ctx=s,.anchor=anchor,.hitbox=box,.message=msg,.frame=frame_read,.clip=clip_read,.palette=palette,.texture=texture};
 MarvelCookedAnimatorCtorOps ctor={s,begin_clip,begin_frame,begin_message};
 if(!marvel_cooked_animator_constructed(s->file.decoded,&o,&ctor,&a->meta)||a->clip_count!=8||a->frame_count!=65||a->messages!=5||
 a->meta.clips!=8||a->meta.base_texture_count!=1||a->meta.texture_count!=1||a->meta.palette_count||a->meta.shader_palette.size||
 !marvel_cooked_animator_palette_source_read(s->file.decoded,&a->palette))return false;
 a->read=true;return true;
}
static bool visit(MarvelPrologueRusherContent*s,MarvelRusherContentVisit p){
 if(!actor(s,s->rusher,s->read))return false;s->visit=p;return s->ops->visit(s->ops->ctx,s,p);
}
bool marvel_prologue_rusher_content_load(MarvelPrologueRusherContent*s,const MarvelDiagnosticRusher*r,MarvelDiagnosticRusherRead*d,MarvelCookedBytes path,bool global,bool force,MarvelDiagnosticRusherAnimatorData*out){
 if(!actor(s,r,d)||s->locked||s->rusher||!out||out->object||force||global!=d->load_context.use_global_content||
 !marvel_cooked_string_equals(path,"Animations\\Enemies\\SwarmerBiter\\SwarmerBiter"))return false;
 s->rusher=r;s->read=d;
 MarvelPrologueSceneContentLoad*c=s->enemy->scene_root->content;MarvelProductProcessCtor*p=c->process;
 MarvelProductContentContext g={.manager=c->disc->global_manager,.global=true};MarvelSourceObjectCache*z=NULL;const MarvelSourceObjectCacheItem*hit=NULL;
 uint64_t names=0;
 bool ok=false;
 if(!marvel_product_source_preloaded_names_owns(p->globals->source_singletons,&names)||names!=c->names||
 c->disc->source->owns_current_global_worker(c->disc->source->ctx,c->generation)||
 !marvel_product_frontend_disc_typed_cache(c->disc,g,&z)||!s->ops->owns_coverage(s->ops->ctx,s,g,z)||
 !marvel_source_object_cache_lookup(z,key,&hit))goto done;
 /* Actual #20055 default selection: existing global wins, else live flag.
    This first diagnostic supports genuine actual miss only, no fake hit. */
 s->manager=(global||hit)?g:c->consumer;
 if(hit||!marvel_product_frontend_disc_typed_cache(c->disc,s->manager,&s->cache)||!s->ops->owns_coverage(s->ops->ctx,s,s->manager,s->cache)||
 !visit(s,MRC_SELECT)||SDL_TryLockMutex(c->content_lock))goto done;
 s->locked=true;
 if(!marvel_source_object_cache_lookup(s->cache,key,&hit)||hit||!visit(s,MRC_REPLACEMENT)||!visit(s,MRC_NOTICE)||
 !marvel_source_object_cache_begin(s->cache,key,"SwarmerBiter",SDL_GetTicks(),&s->item)||!visit(s,MRC_DLC)||!visit(s,MRC_BINARY)||
 !marvel_prologue_named_content_open(&s->file,MARVEL_PROLOGUE_NAMED_SWARMER_ANIMATOR))goto done;
 /* Actual recursive BinaryContentManager #10502 saved scope3 ->2. */
 if(p->paris_object_scope!=3)goto done;
 s->saved_scope=p->paris_object_scope;p->paris_object_scope=2;
 MarvelCookedReader raw={.bytes=s->file.decoded};MarvelCookedBytes tag={0};const MarvelOriginalBinaryReaders*b=s->enemy->scene_root->binary_readers;
 if(!marvel_cooked_string(&raw,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.Animator2dDataReadWriter")||
 !(s->reader=marvel_original_binary_readers_retained(b,tag))||s->reader->source->type_def!=336||s->reader->linked_assembly!=2||s->reader->linked_type_def!=2841||
 !marvel_original_binary_readers_owns_registered(b,s->reader))goto done;
 s->visit=MRC_READ;if(!marvel_prologue_scene_content_owns_nested_read(c,c->scene,c->file.decoded,s->saved_scope)||!s->ops->visit(s->ops->ctx,s,MRC_READ)||!read_source(s))goto done;
 p->paris_object_scope=s->saved_scope;
 if(!marvel_source_object_cache_publish(s->cache,s->item,&s->data,s->data.id,s->item->started_ms+(uint32_t)(SDL_GetTicks()-(uint32_t)s->item->started_ms))||!visit(s,MRC_DONE))goto done;
 ok=true;
done:
 if(s->locked&&SDL_UnlockMutex(c->content_lock))ok=false;s->locked=false;
 if(!ok){s->failed=true;return false;}
 s->complete=true;*out=(MarvelDiagnosticRusherAnimatorData){s->cache,s->item,&s->data,s->data.id,s->file.decoded,&s->data.palette};return true;
}
bool marvel_prologue_rusher_content_owns(const MarvelPrologueRusherContent*s,const MarvelDiagnosticRusher*r,const MarvelDiagnosticRusherRead*d,const MarvelDiagnosticRusherAnimatorData*x){
 const MarvelSourceObjectCacheItem*cached=NULL;
 return actor(s,r,d)&&s->complete&&!s->locked&&s->rusher==r&&s->read==d&&x&&x->cache==s->cache&&x->item==s->item&&x->object==&s->data&&x->object_identity==s->data.id&&x->metadata==&s->data.palette&&
 marvel_prologue_named_content_owns(&s->file,MARVEL_PROLOGUE_NAMED_SWARMER_ANIMATOR,x->source)&&
 marvel_source_object_cache_lookup(s->cache,key,&cached)&&cached==s->item&&cached->object==x->object&&cached->object_identity==x->object_identity&&s->data.read;
}
#endif
