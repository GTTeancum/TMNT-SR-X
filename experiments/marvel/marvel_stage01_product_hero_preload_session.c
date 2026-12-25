#include "marvel_stage01_product_hero_preload_session.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static MarvelCookedBytes bytes(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static void mark(MarvelProductHeroPreloadSession*s,uint32_t step,size_t i){if(s&&s->progress){s->progress[0]=step;s->progress[1]=(uint32_t)i;}}
/* Optional guest mailbox, read only by external native observation. The
 * normal source worker writes actual attempted operations. Neither this
 * marker nor a missing diagnostic sink ever qualifies source success.
 * Existing isolated H60 marker behavior is unchanged. */
static void trace_normal(MarvelProductHeroPreloadSession*s,uint32_t step,size_t row,uint32_t detail)
{if(s&&s->catalog_only&&s->progress){s->progress[6]=detail;mark(s,step,row);}}

static bool fail(MarvelProductHeroPreloadSession*s,const char*why){if(s&&!s->failed){s->failed=true;if(s->ops&&s->ops->fault)s->ops->fault(s->ops->ctx,why);}return false;}
static bool source_manager(const MarvelProductHeroPreloadSession*s)
{
 if(!s||!s->data)return false;
 const MarvelStage01ProductGlobalData*d=s->data;
 return d->players_ready&&d->players.catalog==&d->catalog&&!d->players.class_empty_only&&!d->players.failed;
}
static bool live(const MarvelProductHeroPreloadSession*s)
{return s&&s->prepared&&!s->failed&&s->ops&&s->data&&s->data->prepared&&!s->data->failed&&s->data->characters_loaded&&
 s->data->catalog.count==15&&s->data->catalog.sealed&&!s->data->catalog.failed&&
 (s->catalog_only?(s->player_manager_attached?(source_manager(s)&&s->assets.players==&s->data->players&&s->runtime.roster.players==&s->data->players):
    s->binding_player_manager?(source_manager(s)&&s->finished&&(!s->assets.players||s->assets.players==&s->data->players)&&
       (!s->runtime.roster.players||s->runtime.roster.players==&s->data->players)):
    (!s->assets.players&&!s->runtime.roster.players)):source_manager(s))&&
 s->frontend&&s->frontend->prepared&&!s->frontend->failed&&s->frontend->generation==s->data->generation&&s->common&&!s->common->failed&&!s->common->class_only&&
 (s->common->prepared?(s->common->source_generation==s->data->generation&&s->common->common.animations==s->frontend->master):
   (s->catalog_only&&!s->body_owners_ready&&!s->finished&&s->ops->worker_common_hooks&&!s->common->room&&!s->common->active))&&
 s->global&&s->global->prepared&&s->global->source_product_mode&&
 s->global->dictionary.source_generation==s->data->generation&&s->serial==s->data->serial;}
static const MarvelProductCommonHooks*worker_hooks(const MarvelProductHeroPreloadSession*s)
{return s&&s->common?(s->common->prepared?s->common->hooks:s->ops->worker_common_hooks):NULL;}
static bool worker_flags(const MarvelProductHeroPreloadSession*s,MarvelProductEngineFlags*f)
{
 if(!s||!s->common||!f)return false;
 if(s->common->prepared)return marvel_stage01_product_common_precontext_engine_flags(s->common,f);
 const MarvelProductCommonHooks*h=worker_hooks(s);
 /* The actual global CharacterManager metadata pass can precede original
  * AttackList.Load; retain authentic worker/global/current frontend source
  * flags, never create a fictitious CommonRuntime or null Context. */
 return s->catalog_only&&!s->body_owners_ready&&h&&h->owns_precontext_globals&&
    h->owns_precontext_globals(h->ctx,s->data->engine_source,s->data->game_source,s->data->generation)&&
    marvel_stage01_product_common_read_precontext_hook_flags(h,f);
}
static bool worker(const MarvelProductHeroPreloadSession*s)
{
 const MarvelSourcePreloadWorker*w=s?s->worker:NULL;MarvelCommonContext c;MarvelProductEngineFlags f;
 return live(s)&&!s->finished&&w&&w->owner&&w->owner->prepared&&w->role==MARVEL_PRELOAD_CHARACTER_MANAGER&&
  w==&w->owner->workers[MARVEL_PRELOAD_CHARACTER_MANAGER]&&w->owner->generation==s->data->generation&&w->id&&w->native_thread==SDL_ThreadID()&&
  SDL_AtomicGet((SDL_atomic_t*)&w->started)&&!SDL_AtomicGet((SDL_atomic_t*)&w->failed)&&!SDL_AtomicGet((SDL_atomic_t*)&w->finished)&&
  w->owner->ops&&w->owner->ops->owns_worker&&w->owner->ops->owns_worker(w->owner->ops->ctx,w)&&s->ops->owns_actual_character_worker&&
  s->ops->owns_actual_character_worker(s->ops->ctx,w,s->data)&&worker_flags(s,&f)&&
  (!s->common->prepared||(marvel_stage01_product_common_read_context(s->common,&c)&&!c.active_scene));
}
static bool thread(void*u){MarvelProductHeroPreloadSession*s=u;return live(s)&&(s->common->pre_context?worker(s):(s->ops->owns_actual_game_thread&&s->ops->owns_actual_game_thread(s->ops->ctx)));}
static bool owns_worker(void*u,uint64_t manager){MarvelProductHeroPreloadSession*s=u;return worker(s)&&s->data->character_manager==manager;}
static bool owns_catalog(void*u,const MarvelSourceCharacterCatalog*c){MarvelProductHeroPreloadSession*s=u;return live(s)&&marvel_stage01_product_global_owns_catalog(s->data,c);}
static bool owns_asset(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
static bool owns_character(void*u,const MarvelStage01CharacterInfo*c)
{
 MarvelProductHeroPreloadSession*s=u;if(!live(s)||!c||!s->data->catalog.sealed||s->data->catalog.failed||
    s->data->catalog.manager!=s->data->character_manager||s->data->catalog.content_owner!=s->data->generation||
    !s->data->inventory_complete||s->data->character_count!=15||c->content_owner!=s->data->generation)return false;
 /* Actual specific canonical row and independently retained raw source.
  * Full catalog owner is checked at Setup/BodyOwner outer boundaries;
  * don't repeat the unrelated other14 ContentManager mutex visits for
  * every exact native resource row. No persistent cached positive proof. */
 size_t count=0;for(size_t i=0;i<15;i++)if(s->data->catalog.rows[i]==c)++count;if(count!=1)return false;
 for(size_t i=0;i<15;i++)if(c==s->data->character+i)return s->data->ordered[i]==c&&same(c->source,s->data->character_source[i])&&
    owns_asset(s,bytes(s->data->character_keys[i]),c->source,s->data->generation);
 return false;
}
static bool owns_catalog_character(void*u,const MarvelSourceCharacterCatalog*c,const MarvelStage01CharacterInfo*r)
{
 MarvelProductHeroPreloadSession*s=u;
 return s&&c==&s->data->catalog&&owns_character(u,r);
}
static size_t ordinal(const MarvelProductHeroPreloadSession*s,const MarvelStage01CharacterInfo*c)
{if(!s||!c)return 15;for(size_t i=0;i<15;i++)if(s->data->catalog.rows[i]==c)return i;return 15;}
static bool read_global(MarvelProductHeroPreloadSession*s,MarvelCookedBytes k,size_t cap,MarvelCookedBytes*out)
{
 if(!worker(s)||s->reached_asset_key.data||!k.data||!k.size)return false;
 if(s->catalog_only){
    MarvelProductEngineFlags f={0};if(!worker_flags(s,&f))return false;
    /* Actual root original Setup/outer AddPool sets UseGlobal. If
     * another source operation has genuinely restored it false while
     * a frontend Context is current, do not prepopulate global cache
     * and thereby alter the original default-overload manager choice.
     * A genuinely already-loaded global asset is still selected by
     * actual PreloadedGlobalAssetsNames dictionary's IsAssetLoaded. */
    if(!f.use_global_content&&f.context){
       MarvelStage01ProductGlobalContent*c=s->data->content;bool present=false;
       if(!c||!c->lock||SDL_LockMutex(c->lock))return false;
       for(size_t i=0;i<c->count;i++){
          const char*name=c->files[i].key;size_t n=strlen(name);if(n!=k.size)continue;
          bool same=true;for(size_t j=0;j<n;j++)if(name[j]!=(k.data[j]=='\\'?'/':k.data[j])){same=false;break;}
          if(same&&c->files[i].bytes.data&&c->files[i].bytes.size){present=true;break;}
       }
       if(SDL_UnlockMutex(c->lock)||!present)return false;
    }
 }

 s->reached_asset_key=k;s->reached_asset_mode=1;
 bool ok=marvel_stage01_product_global_content_read(s->data->content,k,cap,out)&&marvel_stage01_product_global_content_owns(s->data->content,k,*out,s->data->generation);
 s->reached_asset_key=(MarvelCookedBytes){0};s->reached_asset_mode=0;return ok;
}
static bool owns_asset(void*u,MarvelCookedBytes k,MarvelCookedBytes raw,uint64_t gen)
{MarvelProductHeroPreloadSession*s=u;return live(s)&&gen==s->data->generation&&marvel_stage01_product_global_content_owns(s->data->content,k,raw,gen);}
static bool begin_global(void*u)
{
 MarvelProductHeroPreloadSession*s=u;MarvelProductEngineFlags f;
 const MarvelProductCommonHooks*h=worker_hooks(s);
 if(!worker(s)||s->content_scope||!h||!h->set_use_global_content||!worker_flags(s,&f))return false;
 s->old_global=f.use_global_content;if(!h->set_use_global_content(h->ctx,true))return false;s->content_scope=true;return true;
}
static bool end_global(void*u)
{MarvelProductHeroPreloadSession*s=u;const MarvelProductCommonHooks*h=worker_hooks(s);if(!s||!s->content_scope||!h||!h->set_use_global_content)return false;bool ok=h->set_use_global_content(h->ctx,s->old_global);s->content_scope=false;return ok;}
static bool resolve_animator(void*u,const MarvelStage01CharacterInfo*c,MarvelCookedBytes*out,uint64_t*gen)
{
 MarvelProductHeroPreloadSession*s=u;trace_normal(s,11,ordinal(s,c),1);
 /* Independent original Animator census: max decoded 54,526 bytes
  * across actual shared master99, all15 Player primary total 520,122.
  * Normal exact source inputs fit this bounded read; changed/truncated
  * files still fail closed. Do not reserve a transient 4MiB scratch for
  * each small original CharacterInfo.Animator source read. */
 size_t cap=s&&s->catalog_only?65536u:4u*1024u*1024u;
 if(!out||!gen||!owns_character(s,c)||!s->content_scope||!read_global(s,c->animator,cap,out))return false;
 *gen=s->data->generation;return true;
}
static bool metadata(const MarvelProductHeroPreloadSession*s,const MarvelCharacterPaletteSourceRow*p,const MarvelRetainedAnimAsset*a)
{
 if(!s||!p||!p->live||!p->character||!a||!a->base.hdr||!a->base.anims||p->source_generation!=s->data->generation||
    !same(p->animator.source,a->source_data)||p->animator.clip_count!=a->base.hdr->animCount||p->animator.palette_count!=a->source_palette_name_count||
    !marvel_product_frontend_anim_owns_metadata_identity(s->frontend,p->character->animator,a))return false;
 /* The actual frontend metadata owner just validated every exact
  * original case-insensitive native clip binding; do not repeat it here. */
 return true;
}
static bool initialize_animator(void*u,const MarvelCharacterPaletteSourceRow*p,const AnimSet**out)
{
 MarvelProductHeroPreloadSession*s=u;size_t i=p?ordinal(s,p->character):15;trace_normal(s,12,i,0);
 if(!worker(s)||i>=15||!out||s->records[i].native_initialized||!s->content_scope)return false;
 /* Actual CharacterSetup row just performed original source metadata
  * load and full native name-index verification. Recheck exact qualified
  * same registry/source asset, no duplicate data-load/Init walk. */
 const MarvelRetainedAnimAsset*a=s->setup.rows[i].native_asset;
 if(s->setup.rows[i].character!=p->character||!metadata(s,p,a))return false;
 s->records[i]=(MarvelNativeHeroCharacterRecord){.character=p->character,.palette=p,.native_asset=a,.native_initialized=true};*out=&a->base;return true;
}
static bool owns_animator(void*u,const MarvelCharacterPaletteSourceRow*p,const AnimSet*a)
{MarvelProductHeroPreloadSession*s=u;size_t i=p?ordinal(s,p->character):15;return live(s)&&i<15&&s->records[i].native_initialized&&s->records[i].palette==p&&s->records[i].native_asset&&a==&s->records[i].native_asset->base&&metadata(s,p,s->records[i].native_asset);}
static bool assign_id(void*u,const MarvelProductCharacterRow*r,unsigned j,const MarvelProductCharacterBinding*b)
{
 MarvelProductHeroPreloadSession*s=u;size_t i=r?ordinal(s,r->character):15;trace_normal(s,13,i,j);
 if(!worker(s)||i>=15||j>=MARVEL_CHARACTER_SOURCE_ANIM_IDS||!b||b!=r->animation+j||!b->typed_id||b->source_data!=r->animator||b->native_metadata!=r->native_metadata||
    !owns_animator(s,r->animator,r->native_metadata)||s->records[i].animation[j].source_assigned)return false;
 /* Original BaseAnimationCollectionID.set_SourceData on fresh typed ID:
  * store actual Animator2dData, PropertyChanged (no subscribed instance on
  * fresh object), clear previous instance, invalidate cached clip. Per
  * original CharacterInfo actual stable native sidecar, not guessed clip. */
 s->records[i].animation[j]=(MarvelNativeHeroSourceID){.typed=b->typed_id,.source=b->source_data,.native=b->native_metadata,
     .cached_clip=-1,.source_assigned=true,.cache_invalidated=true,.property_changed=true};return true;
}
static bool owns_id(void*u,const MarvelProductCharacterRow*r,unsigned j,const MarvelProductCharacterBinding*b)
{
 MarvelProductHeroPreloadSession*s=u;size_t i=r?ordinal(s,r->character):15;
 if(!live(s)||i>=15||j>=MARVEL_CHARACTER_SOURCE_ANIM_IDS||!b||b!=r->animation+j)return false;
 const MarvelNativeHeroSourceID*v=&s->records[i].animation[j];
 return v->typed==b->typed_id&&v->source==b->source_data&&v->native==b->native_metadata&&v->source_assigned&&v->cache_invalidated&&v->property_changed&&!v->actual_instance&&v->cached_clip==-1;
}
static bool assign_rank(void*u,const MarvelProductCharacterRow*r)
{
 MarvelProductHeroPreloadSession*s=u;size_t i=r?ordinal(s,r->character):15;trace_normal(s,14,i,0);
 if(!worker(s)||i>=15||!r->rank_palette||!r->rank_character_id||s->records[i].rank_assigned||!owns_animator(s,r->animator,r->native_metadata))return false;
 s->records[i].rank_palette=r->rank_palette;s->records[i].rank_source_id=r->rank_character_id;s->records[i].rank_assigned=true;return true;
}
static bool set_id(void*u,const MarvelProductCharacterRow*r)
{
 MarvelProductHeroPreloadSession*s=u;size_t i=r?ordinal(s,r->character):15;trace_normal(s,15,i,0);
 if(!worker(s)||i>=15||!r->character->character_info||!eq(r->internal_id,r->character->internal_name)||s->records[i].internal_assigned||!s->records[i].rank_assigned)return false;
 s->records[i].actual_character_id=r->character->character_info;s->records[i].internal_id=r->internal_id;s->records[i].internal_assigned=true;return true;
}
static bool owns_initialized(void*u,const MarvelProductCharacterRow*r)
{
 MarvelProductHeroPreloadSession*s=u;size_t i=r?ordinal(s,r->character):15;
 if(!live(s)||i>=15||!owns_character(s,r->character)||!owns_animator(s,r->animator,r->native_metadata))return false;
 const MarvelNativeHeroCharacterRecord*v=&s->records[i];
 if(!v->rank_assigned||!v->internal_assigned||v->rank_palette!=r->rank_palette||v->rank_source_id!=r->rank_character_id||v->actual_character_id!=r->character->character_info||!eq(v->internal_id,r->internal_id))return false;
 for(unsigned j=0;j<MARVEL_CHARACTER_SOURCE_ANIM_IDS;j++)if(!owns_id(s,r,j,r->animation+j))return false;return true;
}
static bool impact(void*u,MarvelCookedBytes k,int32_t n,bool p){(void)u;(void)k;(void)n;(void)p;return false;} /* actual all15 source empty, unexpected nonempty requires real source pool */
static bool template_path(MarvelCookedBytes k,char out[192])
{
 const char prefix[]="Actor2d/";if(!k.data||!k.size||k.size>=192-sizeof prefix)return false;
 memcpy(out,prefix,sizeof prefix-1);
 for(size_t i=0;i<k.size;i++){unsigned c=k.data[i];if(c<32||c>=127||c==':'||c=='*'||c=='?'||c=='\"')return false;out[sizeof prefix-1+i]=c=='\\'?'/':(char)c;}
 out[sizeof prefix-1+k.size]=0;return true;
}
static bool owns_template(void*u,uint64_t character,uint64_t id,MarvelCookedBytes k,MarvelCookedBytes raw,uint64_t gen)
{
 MarvelProductHeroPreloadSession*s=u;if(!live(s)||gen!=s->data->generation||!character||!id)return false;
 for(size_t i=0;i<15;i++){const MarvelNativeHeroTemplateRecord*t=s->templates+i;
  if(t->ready&&t->character&&t->character->character_info==character)
   return t->template_id==id&&eq(k,t->character->actor_template)&&same(raw,t->raw)&&owns_character(s,t->character)&&owns_asset(s,bytes(t->source_path),raw,gen);
 }return false;
}
static bool owns_template_row(void*u,const MarvelStage01CharacterInfo*c,uint64_t id,MarvelCookedBytes raw)
{MarvelProductHeroPreloadSession*s=u;return c&&owns_template(s,c->character_info,id,c->actor_template,raw,s->data->generation);}
static bool metadata_key(MarvelProductHeroPreloadSession*s,MarvelCookedBytes k)
{
 const MarvelRetainedAnimAsset*a=marvel_retained_anim_read_paged(s->frontend->master,k);
 if(!a)a=marvel_retained_anim_read(s->frontend->master,k);
 if(a&&a->source_generation==s->data->generation&&marvel_product_frontend_anim_owns_metadata_identity(s->frontend,k,a))return true;
 s->reached_asset_key=k;s->reached_asset_mode=2;a=marvel_product_frontend_anim_require_paged_metadata(s->frontend,k);s->reached_asset_key=(MarvelCookedBytes){0};s->reached_asset_mode=0;
 return a&&a->source_generation==s->data->generation&&marvel_product_frontend_anim_owns_metadata_identity(s->frontend,k,a);
}
static bool prepare_rocket(MarvelProductHeroPreloadSession*);
static bool reached_regen_resource(void*u,const MarvelAttackFXRuntime*fx,const void*descriptor,MarvelCookedBytes key)
{
 MarvelProductHeroPreloadSession*s=u;const MarvelStage01BodyInput*d=descriptor;
 bool disabled=false;MarvelProductEngineFlags flags={0};
 if(!worker(s)){trace_normal(s,33,s?s->setup.pools:0,81);return false;}
 if(!s->catalog_only||!s->body_owners_ready||fx!=s->common->common.fx||!d||!d->decoded){trace_normal(s,33,s->setup.pools,82);return false;}
 if(!eq(key,d->regen_fx)||!eq(key,bytes("FX\\HealthRegen"))){trace_normal(s,33,s->setup.pools,83);return false;}
 if(!s->pools.preload_source_scope||!s->pools.preload_source_scope->entered||s->pools.preload_source_scope->global_restored){trace_normal(s,33,s->setup.pools,84);return false;}
 if(!marvel_stage01_product_common_read_disable_invalidation(s->common,&disabled)||!disabled){trace_normal(s,33,s->setup.pools,85);return false;}
 if(!worker_flags(s,&flags)||!flags.use_global_content||s->setup.pools>=15){trace_normal(s,33,s->setup.pools,86);return false;}
 const MarvelStage01CharacterInfo*c=s->setup.rows[s->setup.pools].character;
 trace_normal(s,33,s->setup.pools,87);
 return c&&c->character_info==d->source.character_info&&
    owns_template(s,c->character_info,d->source.template_id,d->source.actor_template_key,d->source.payload,d->source.content_owner);
}
static bool ready_body_resources(MarvelProductHeroPreloadSession*s,const MarvelStage01CharacterInfo*c,uint64_t id,MarvelCookedBytes raw)
{
 /* Exact actual source type/fields discover all required Init resource
  * keys; this retained source data read-ahead doesn't execute Player.Init. */
 size_t cap=MARVEL_STAGE01_BODY_RESOURCES*8;MarvelCookedRoleField*fields=calloc(cap,sizeof *fields);MarvelStage01BodyInput d={0};if(!fields)return false;
 MarvelStage01BodySource src={.character_info=c->character_info,.template_id=id,.content_owner=s->data->generation,
   .actor_template_key=c->actor_template,.character_animator_key=c->animator,.payload=raw};
 size_t row=ordinal(s,c);bool ok=true;
#define BODY_RESOURCE_VISIT(n,call) do{if(ok){trace_normal(s,33,row,n);ok=(call);}}while(0)
 BODY_RESOURCE_VISIT(1,marvel_stage01_body_input_decode(&src,fields,cap,&d)&&marvel_native_hero_class_spec(&d));
 BODY_RESOURCE_VISIT(2,metadata_key(s,d.animator_key));
 BODY_RESOURCE_VISIT(3,metadata_key(s,s->assets.globals_special_hud));
 BODY_RESOURCE_VISIT(4,metadata_key(s,bytes("Animations\\HUD\\Players\\Players")));
 BODY_RESOURCE_VISIT(5,metadata_key(s,bytes("Animations\\FX\\Swap\\Swap")));
 BODY_RESOURCE_VISIT(6,(d.shadow_type?d.shadow_type:s->assets.globals_shadow)!=2||metadata_key(s,bytes("Animations\\Shadow\\Shadow")));
 BODY_RESOURCE_VISIT(7,!d.has_web_rope||metadata_key(s,d.web_rope_key));
#undef BODY_RESOURCE_VISIT
 if(ok&&s->catalog_only&&d.regen_fx.size){
    trace_normal(s,33,row,8);
    MarvelOriginalCharacterResourceVisitOps ops={s,reached_regen_resource};MarvelStage01AttackFXPoolResource resource={0};
    ok=marvel_attack_fx_runtime_qualify_reached_character_resource(s->common->common.fx,d.regen_fx,&d,&ops,&resource);
 }
 if(ok&&s->catalog_only&&d.type==MARVEL_BODY_TEMPLATE_ROCKET_RACOON&&!s->rocket.prepared){trace_normal(s,33,row,9);ok=prepare_rocket(s);}
 bool empty=!d.equipment_key.size;free(fields);return ok&&empty; /* actual all15 source has none; genuine future class owner required */
}
static bool read_template(void*u,const MarvelStage01CharacterInfo*c,uint64_t*id,MarvelCookedBytes*raw)
{
 MarvelProductHeroPreloadSession*s=u;size_t i=ordinal(s,c);if(!worker(s)||!s->content_scope||i>=15||!id||!raw||!owns_character(s,c)||s->templates[i].ready)return false;
 mark(s,30,i);trace_normal(s,30,i,1);MarvelNativeHeroTemplateRecord*t=s->templates+i;
 bool lock=s->catalog_only;
 if(lock&&!marvel_original_global_pool_runtime_begin(s->global))return false;
 bool ok=template_path(c->actor_template,t->source_path)&&read_global(s,bytes(t->source_path),65536,&t->raw)&&s->data->ops->resolve_template_identity&&
    s->data->ops->resolve_template_identity(s->data->ops->ctx,c->character_info,c->actor_template,false,&t->template_id)&&t->template_id;
 if(ok){for(size_t j=0;j<15;j++)if(j!=i&&s->templates[j].ready&&s->templates[j].template_id==t->template_id)ok=false;}
 if(ok){trace_normal(s,30,i,2);t->character=c;t->ready=true;ok=ready_body_resources(s,c,t->template_id,t->raw);}
 if(lock&&!marvel_original_global_pool_runtime_end(s->global))ok=false;
 if(!ok)return false;*id=t->template_id;*raw=t->raw;return true;
}
static bool owns_body_input(void*u,const MarvelStage01BodyInput*d)
{MarvelProductHeroPreloadSession*s=u;return d&&d->decoded&&owns_template(s,d->source.character_info,d->source.template_id,d->source.actor_template_key,d->source.payload,d->source.content_owner)&&marvel_native_hero_class_spec(d);}
static bool owns_paged(void*u,const MarvelStage01BodyInput*d,const MarvelRetainedAnimAsset*a)
{MarvelProductHeroPreloadSession*s=u;return owns_body_input(s,d)&&a&&a->paged&&marvel_product_frontend_anim_owns_metadata_identity(s->frontend,bytes(a->source_key),a)&&a->source_generation==s->data->generation;}
static bool owns_class_resources(void*u,const MarvelStage01BodyInput*d)
{MarvelProductHeroPreloadSession*s=u;return owns_body_input(s,d)&&d->type==MARVEL_BODY_TEMPLATE_ROCKET_RACOON&&marvel_rocket_particle_owner_owns_body_resources(&s->rocket,d);}
static bool owns_draw(void*u,const MarvelStage01BodyInput*d,const AnimSet*a,unsigned v,unsigned c)
{MarvelProductHeroPreloadSession*s=u;return live(s)&&!s->common->pre_context&&owns_body_input(s,d)&&s->ops->owns_reached_draw&&s->ops->owns_reached_draw(s->ops->ctx,d,a,v,c);}
static bool pool_count(void*u,uint64_t id,size_t*out){MarvelProductHeroPreloadSession*s=u;return thread(s)&&marvel_source_hero_pool_count(&s->pools,id,out);}
static bool difficulty(void*u,int32_t*out){MarvelProductHeroPreloadSession*s=u;return worker(s)&&out&&s->ops->read_original_difficulty&&s->ops->read_original_difficulty(s->ops->ctx,out);}
static bool renderer_size(void*u,MarvelStage01DetachedBody*b,float*w,float*h){MarvelProductHeroPreloadSession*s=u;return worker(s)&&b&&b->owner==&s->bodies&&s->ops->read_actual_renderer_size&&s->ops->read_actual_renderer_size(s->ops->ctx,w,h);}
static bool guid_peer(void*u,MarvelCookedGuid id,bool*out)
{
 MarvelProductHeroPreloadSession*s=u;bool other=false;if(!live(s)||!out||!s->ops->guid_exists_other_global||!s->ops->guid_exists_other_global(s->ops->ctx,id,&other))return false;
 bool rocket=false;if(s->rocket.prepared&&!marvel_rocket_particle_owner_guid_exists(&s->rocket,id,&rocket))return false;*out=other||rocket;return true;
}
static bool rocket_guid_exists(void*u,MarvelCookedGuid id,bool*out){MarvelProductHeroPreloadSession*s=u;bool peer;if(!guid_peer(s,id,&peer)||!marvel_source_hero_pool_own_guid_exists(&s->pools,id,out))return false;*out|=peer;return true;}
static bool rocket_reached(void*u,const MarvelStage01BodyInput*d,MarvelCookedBytes k){MarvelProductHeroPreloadSession*s=u;return marvel_native_hero_rocket_bridge_reached(&s->rocket_bridge,d,k);}
static bool rocket_add(void*u,MarvelStage01DetachedBody*b,MarvelCookedBytes k,int32_t n,bool p){MarvelProductHeroPreloadSession*s=u;return marvel_native_hero_rocket_bridge_add(&s->rocket_bridge,b,k,n,p);}
static bool rocket_owns(void*u,MarvelStage01DetachedBody*b,MarvelCookedBytes k,int32_t n,bool p){MarvelProductHeroPreloadSession*s=u;return marvel_native_hero_rocket_bridge_owns(&s->rocket_bridge,b,k,n,p);}
static bool rocket_admitted(void*u,const MarvelLooseParticlePoolOwner*p,const MarvelParticleFXNative*b,const Scene*scene){MarvelProductHeroPreloadSession*s=u;return live(s)&&!s->common->pre_context&&s->ops->owns_admitted_rocket&&s->ops->owns_admitted_rocket(s->ops->ctx,p,b,scene);}
static void body_fault(void*u,MarvelStage01DetachedBody*b,const char*why){(void)b;(void)fail(u,why);}
static bool next_serial(void*u,uint64_t*out)
{
 MarvelProductHeroPreloadSession*s=u;
 return live(s)&&s->catalog_only&&s->ops->next_identity&&s->ops->next_identity(s->ops->ctx,out);
}
static bool unlink_global(void*u,MarvelStage01DetachedBody*b,bool ctor)
{
 MarvelProductHeroPreloadSession*s=u;
 return s&&s->prepared&&s->catalog_only&&s->ops&&s->ops->unlink_global_original_messages&&
    s->ops->unlink_global_original_messages(s->ops->ctx,b,ctor);
}
static bool prepare_body_owners(MarvelProductHeroPreloadSession*);
static bool prepare_bridge(MarvelProductHeroPreloadSession*);
static bool add_hero(void*u,const MarvelProductCharacterRow*r,int32_t n,bool p)
{
 MarvelProductHeroPreloadSession*s=u;
 if(!s||!worker(s)||!s->content_scope)return false;
 if(!s->catalog_only){mark(s,31,s->bridge.completed);return marvel_product_character_pool_bridge_add(&s->bridge,r,n,p);}
 /* Source #12987 actual outer AddPool lock remains across the original
  * #12991 inner lock release, template construction, Init and append.
  * No other source worker enters while this outer lock is retained. */
 trace_normal(s,21,s->setup.pools,0);
 if(!marvel_original_global_pool_runtime_begin(s->global))return false;
 trace_normal(s,22,s->setup.pools,1);
 bool ok=marvel_original_global_pool_runtime_ensure_source_singleton(s->global,MARVEL_POOL_GETTER_HERO_ADD);
 const bool first=!s->body_owners_ready;
 if(ok&&first){trace_normal(s,22,s->setup.pools,2);ok=s->setup.initialized==15&&!s->setup.pools&&!s->setup.complete&&r==s->setup.rows&&n==4&&p&&
    s->ops->prepare_reached_common&&s->ops->prepare_reached_common(s->ops->ctx,s->common)&&s->common->hooks==s->ops->worker_common_hooks;}
 MarvelProductPoolScope scope={0};
 if(ok){
    trace_normal(s,23,s->setup.pools,0);
    /* Actual inner source flags before any source actor template/resource
     * read. Release inner only; original outer AddPool retained. */
    bool inner=marvel_original_global_pool_runtime_begin(s->global);
    ok=inner&&marvel_stage01_product_common_pool_begin(s->common,true,&scope);
    if(inner&&!marvel_original_global_pool_runtime_end(s->global))ok=false;
 }
 if(ok&&first){trace_normal(s,24,s->setup.pools,0);ok=s->ops->prepare_reached_body_resources&&s->ops->prepare_reached_body_resources(s->ops->ctx)&&prepare_body_owners(s)&&prepare_bridge(s);}
 if(ok){
    if(s->pools.preload_source_scope)ok=false;
    else {
       s->pools.preload_source_scope=&scope;
       mark(s,31,s->bridge.completed);ok=marvel_product_character_pool_bridge_add(&s->bridge,r,n,p);
       s->pools.preload_source_scope=NULL;
    }
 }
 /* Original final inner visit restores source global before dictionary
  * maxes (grow), then DisableInvalidate. On failure don't leave shared
  * flags changed or claim source class publication. */
 if(scope.entered){
    bool inner=marvel_original_global_pool_runtime_begin(s->global);
    bool restored=inner&&marvel_stage01_product_common_pool_end(s->common,&scope);
    if(inner&&!marvel_original_global_pool_runtime_end(s->global))restored=false;
    if(!restored)ok=false;
 }
 if(!marvel_original_global_pool_runtime_end(s->global))ok=false;
 return ok||fail(s,"actual original PreloadActors.AddPool scope");
}
static bool owns_hero(void*u,const MarvelProductCharacterRow*r,int32_t n,bool p){MarvelProductHeroPreloadSession*s=u;return marvel_product_character_pool_bridge_owns(&s->bridge,r,n,p);}
static bool rocket_asset(void*u,MarvelCookedBytes k,MarvelCookedBytes raw,uint64_t g){MarvelProductHeroPreloadSession*s=u;char path[192];return owns_asset(s,k,raw,g)||(template_path(k,path)&&owns_asset(s,bytes(path),raw,g));}
static bool prepare_rocket(MarvelProductHeroPreloadSession*s)
{
 /* Genuine original Rocket/Fumes strict small sheets, shared exact master.
  * This is source asset admission before virtual Init, not a Rocket pool. */
 const char*art[]={"Animations\\Players\\Rocket\\Rocket\\Rocket","Animations\\FX\\Fumes\\Fumes"};
 for(size_t i=0;i<2;i++){trace_normal(s,34,s->setup.pools,(uint32_t)(1+i));s->reached_asset_key=bytes(art[i]);s->reached_asset_mode=3;const MarvelRetainedAnimAsset*a=marvel_product_frontend_anim_require_strict(s->frontend,s->reached_asset_key,0);s->reached_asset_key=(MarvelCookedBytes){0};s->reached_asset_mode=0;if(!a||a->paged||!marvel_retained_anim_owns(s->frontend->master,a))return false;}
 const char*actors[]={"FX\\RocketRacoonRocketAttached","FX\\RocketRacoonRocketDetached"};
 const char*projects[]={"Particles\\RocketRacoonRocketAttached","Particles\\RocketRacoonRocketDetached"};
 MarvelRocketParticleInput in[2]={0};
 for(size_t i=0;i<2;i++){trace_normal(s,34,s->setup.pools,(uint32_t)(3+i));char path[192];in[i].actor_key=bytes(actors[i]);in[i].project_key=bytes(projects[i]);
   if(!template_path(in[i].actor_key,path)||!read_global(s,bytes(path),4096,&in[i].actor)||!read_global(s,in[i].project_key,4096,&in[i].project))return false;}
 s->rocket_guid=(MarvelSourceNewGuidOwner){s->data->generation,s->serial,s,rocket_guid_exists,s->catalog_only?next_serial:NULL};
 if(!marvel_rocket_particle_owner_prepare(&s->rocket,s->global,&s->rocket_guid,s->serial,s->frontend->master,in,s,rocket_asset,owns_body_input,rocket_reached,rocket_admitted))return false;
 s->rocket_bridge=(MarvelNativeHeroRocketBridge){&s->runtime,&s->rocket,s->global};
 return s->ops->attach_actual_rocket_owner&&s->ops->attach_actual_rocket_owner(s->ops->ctx,s->global,&s->rocket);
}
static bool prepare_body_owners(MarvelProductHeroPreloadSession*s)
{
 if(!s||s->body_owners_ready||!worker(s)||!s->content_scope||!s->common->prepared||!s->common->pre_context||
    s->common->class_only||s->common->room||s->common->active||s->common->common.capacity<s->capacity||
    !(s->catalog_only?marvel_attack_fx_runtime_published_attack_owner(s->common->common.fx):marvel_attack_fx_runtime_attack_owner(s->common->common.fx))||s->global->hero_ctx)return false;
 MarvelStage01ProductGlobalData*d=s->data;MarvelProductFrontendContentOwner*f=s->frontend;
 MarvelStage01ProductCommonOwner*c=s->common;MarvelOriginalGlobalPoolRuntime*g=s->global;
 size_t cap=s->capacity;uint64_t*serial=s->serial;bool catalog_only=s->catalog_only;volatile uint32_t*progress=s->progress;
 bool ok=true;MarvelCookedBytes raw={0};
 mark(s,2,0);
 /* Same actual global ContextManager cached GrabReaction; original Player.Init
  * still invokes the real cached object Init/Reset at actual reached visit. */
 ok=read_global(s,bytes("Menu\\Project\\GrabReaction"),65536,&raw)&&marvel_grab_menu_runtime_load(&s->grab,bytes("Menu\\Project\\GrabReaction"),raw,d->generation);
 if(ok){s->body_source=(MarvelStage01BodyOwnerSourceOps){.ctx=s,.owns_template=owns_template,.owns_asset=owns_asset,.owns_paged_body_asset=owns_paged,
    .owns_class_resources=owns_class_resources,.owns_reached_draw=owns_draw,.owns_catalog=owns_catalog,.owns_character=owns_catalog_character};
   ok=(catalog_only?marvel_stage01_body_owner_prepare_catalog_paged(&s->assets,&d->catalog,f->master,c->common.fx,&s->grab,&s->body_source,serial):
                  marvel_stage01_body_owner_prepare_paged(&s->assets,&d->players,f->master,c->common.fx,&s->grab,&s->body_source,serial));}
 mark(s,3,0);
 if(ok){s->body_rows=calloc(cap,sizeof *s->body_rows);s->runtime_rows=calloc(cap,sizeof *s->runtime_rows);s->pool_rows=calloc(cap,sizeof *s->pool_rows);
   ok=s->body_rows&&s->runtime_rows&&s->pool_rows;}
 if(ok){s->bodies=(MarvelStage01NativeBodyOwner){.allocations=s->body_rows,.capacity=cap,.allocation_serial=serial,.diagnostic_progress=progress?progress+2:NULL,.serial_ctx=s,.next_allocation_serial=catalog_only?next_serial:NULL};
   s->runtime_hooks=(MarvelSourceHeroRuntimeHooks){.ctx=s,.read_pool_count=pool_count,.read_precontext_difficulty=difficulty,.guid_exists_elsewhere=guid_peer,.fault=body_fault,
       .unlink_global_original_messages=catalog_only?unlink_global:NULL,.exact_subclass={.ctx=s,.add_original_rocket_pool=rocket_add,.owns_original_rocket_pool=rocket_owns,.read_original_renderer_size=renderer_size}};
   ok=(catalog_only?marvel_source_hero_runtime_prepare_catalog(&s->runtime,c,&s->bodies,&d->catalog,s,owns_catalog,&s->runtime_hooks,s->runtime_rows,cap,serial):
      marvel_source_hero_runtime_prepare(&s->runtime,c,&s->bodies,NULL,&d->players,&s->runtime_hooks,s->runtime_rows,cap,serial))&&
      marvel_source_hero_pool_prepare(&s->pools,&s->runtime,&s->assets,s->template_rows,15,s->pool_rows,cap,s,thread)&&
      marvel_source_hero_pool_bind_global(&s->pools,g,serial);}
 mark(s,4,0);if(ok&&!s->catalog_only)ok=prepare_rocket(s);

 if(!ok)return false;s->body_owners_ready=true;return true;
}
static bool prepare_bridge(MarvelProductHeroPreloadSession*s)
{
 if(!s||!s->body_owners_ready||s->bridge.ready)return false;
 s->bridge_ops=(MarvelProductCharacterPoolBridgeOps){s,read_template,owns_template_row};
 return marvel_product_character_pool_bridge_prepare(&s->bridge,&s->bridge_ops,&s->setup,&s->assets,&s->pools);
}
static bool prepare_session(MarvelProductHeroPreloadSession*s,const MarvelProductHeroPreloadOps*o,const MarvelSourcePreloadWorker*w,
 MarvelStage01ProductGlobalData*d,MarvelProductFrontendContentOwner*f,MarvelStage01ProductCommonOwner*c,MarvelOriginalGlobalPoolRuntime*g,size_t cap,uint64_t*serial,bool catalog_only)
{
 if(!s||s->prepared||!o||!w||!d||!f||!c||!g||!serial||cap<60||cap>SIZE_MAX/sizeof(MarvelSourceHeroRuntimeEntry)||
    !d->characters_loaded||!d->catalog.sealed||d->catalog.count!=15||
    (!catalog_only&&(!d->players_ready||d->players.count||d->players.last_join))||
    c->class_only||c->room||c->active||
    (!catalog_only&&(!c->pre_context||c->common.capacity<cap))||
    (catalog_only&&(!o->worker_common_hooks||!o->worker_common_hooks->read_precontext_engine_flags||
        !o->worker_common_hooks->read_collision_invalidation||!o->worker_common_hooks->set_collision_invalidation||!o->prepare_reached_common||!o->prepare_reached_body_resources||!o->unlink_global_original_messages||!o->next_identity))||
    !o->owns_actual_character_worker||!o->read_original_difficulty||!o->read_actual_renderer_size||!o->guid_exists_other_global||!o->attach_actual_rocket_owner||!o->fault)return false;
 volatile uint32_t*progress=s->progress;
 /* Actual worker stack must not hold a 27KB whole session compound
  * literal. Stable caller-owned heap session; initialize in place. */
 memset(s,0,sizeof *s);s->ops=o;s->worker=w;s->data=d;s->frontend=f;s->common=c;s->global=g;s->capacity=cap;s->serial=serial;s->prepared=true;s->progress=progress;s->catalog_only=catalog_only;
 mark(s,1,0);
 if(!worker(s)||!marvel_stage01_product_global_owns_catalog(d,&d->catalog)||g->hero_ctx||
    (!catalog_only&&(!same(c->pre_engine,d->engine_source)||!same(c->pre_game,d->game_source)||
       !marvel_attack_fx_runtime_attack_owner(c->common.fx)||!c->common.particles)))return fail(s,"original CharacterManager worker/global source");
 bool ok=true;
 if(!catalog_only){
    if(!begin_global(s))return fail(s,"actual scoped source global content");
    ok=prepare_body_owners(s);
 }
 mark(s,5,0);
 if(ok){s->palette_ops=(MarvelCharacterPaletteSourceOps){.ctx=s,.owns_catalog=owns_catalog,.owns_character=owns_character,.owns_animator_source=owns_asset};
   ok=marvel_character_palette_owner_prepare(&s->palettes,&d->catalog,&s->palette_ops);}
 if(ok){s->setup_ops=(MarvelProductCharacterSetupOps){.ctx=s,.owns_original_worker=owns_worker,.owns_catalog=owns_catalog,.begin_global_content=begin_global,.end_global_content=end_global,
   .resolve_actual_animator_source=resolve_animator,.initialize_original_animator=initialize_animator,.owns_initialized_animator=owns_animator,
   .assign_source_animation_id=assign_id,.owns_source_animation_id=owns_id,.assign_rank_palette_source=assign_rank,.set_character_id=set_id,.owns_initialized_character=owns_initialized,
   .add_impact_pool=impact,.owns_impact_pool=impact,.add_hero_pool=add_hero,.owns_hero_pool=owns_hero,.next_source_identity=catalog_only?next_serial:NULL};
   ok=marvel_product_character_setup_prepare(&s->setup,&s->setup_ops,&d->catalog,&s->palettes,f,g,d->generation,d->engine.max_players,serial)&&
      (catalog_only||prepare_bridge(s));}
 if(!catalog_only&&!end_global(s))ok=false;
 if(!ok)return fail(s,"actual original detached Player preload prerequisites");mark(s,6,0);return true;
}
bool marvel_product_hero_preload_prepare(MarvelProductHeroPreloadSession*s,const MarvelProductHeroPreloadOps*o,const MarvelSourcePreloadWorker*w,
 MarvelStage01ProductGlobalData*d,MarvelProductFrontendContentOwner*f,MarvelStage01ProductCommonOwner*c,MarvelOriginalGlobalPoolRuntime*g,size_t cap,uint64_t*serial)
{return prepare_session(s,o,w,d,f,c,g,cap,serial,false);}
bool marvel_product_hero_preload_prepare_catalog(MarvelProductHeroPreloadSession*s,const MarvelProductHeroPreloadOps*o,const MarvelSourcePreloadWorker*w,
 MarvelStage01ProductGlobalData*d,MarvelProductFrontendContentOwner*f,MarvelStage01ProductCommonOwner*c,MarvelOriginalGlobalPoolRuntime*g,size_t cap,uint64_t*serial)
{return prepare_session(s,o,w,d,f,c,g,cap,serial,true);}
static bool readback(MarvelProductHeroPreloadSession*s,MarvelProductHeroPreloadReceipt*out,bool recheck_setup)
{
 if(!live(s)||!out||!s->setup.complete||s->bridge.completed!=15||s->setup.pools!=15||s->setup.initialized!=15||
    !s->rocket.prepared||s->common->active||
    (s->catalog_only?(s->player_manager_attached||s->assets.players||s->runtime.roster.players):(s->data->players.count||s->data->players.last_join))||
    (recheck_setup&&!marvel_product_character_setup_still_live(&s->setup)))return false;
 MarvelProductHeroPreloadReceipt r={.metadata_classes=s->setup.initialized,.source_generation=s->data->generation,.worker_id=s->worker->id,.source_content_bytes=s->data->content->source_bytes};
 if(!marvel_original_global_pool_runtime_begin(s->global))return false;bool ok=true;
 for(size_t i=0;i<15&&ok;i++){
   mark(s,40,i);const MarvelNativeHeroTemplateRecord*t=s->templates+i;const MarvelProductCharacterRow*row=s->setup.rows+i;
   const MarvelStage01BodyOwnerSlot*a=marvel_stage01_body_owner_find(&s->assets,t->character->character_info,t->template_id);
   const MarvelOriginalGlobalPoolEntry*pool=marvel_original_global_pool_find(&s->global->dictionary,t->character->actor_template);
   const MarvelNativeHeroClassSpec*spec=a?marvel_native_hero_class_spec(&a->input):NULL;
   if(!a||!spec||!t->ready||t->character!=row->character||!pool||!pool->persistent||!pool->generation||!pool->actual_pool||pool->actual_pool->count!=4||
      !marvel_source_hero_pool_owns_global(&s->pools,pool->actual_pool,pool->generation)){ok=false;break;}
   ++r.template_count;if(row->native_asset->paged)++r.paged_primary;else ++r.strict_primary;
   for(int j=0;j<4&&ok;j++){
     SceneObject*obj=pool->actual_pool->objects[j];MarvelStage01DetachedBody*b=NULL;
     if(!obj||obj->kind!=OBJ_PLAYER||!marvel_stage01_native_materialized_body(&s->bodies,(Player*)obj,&b)||!b||b->source_class!=spec||b->plan->lease->input!=&a->input||
        b->phase!=MARVEL_NATIVE_BODY_READY||b->player.c.scene||obj->index!=-1||!obj->pooled||!obj->initialized||!obj->disposed||obj->active||b->player.c.bodyEnabled||b->player_info||b->fixed_hero||
        b->fixed_health.installed||b->source_state_count!=spec->state_count||b->common.state_count!=spec->state_count||!marvel_native_hero_owns_states(spec,&b->player,b->source_states,MARVEL_NATIVE_HERO_MAX_STATES)){ok=false;break;}
     MarvelSourceHeroRuntimeEntry*e=marvel_source_hero_runtime_entry(&s->runtime,b);
     if(!e||memcmp(e->authored_guid.identity,a->input.prefix.id.identity,16)||memcmp(e->source_guid.identity,e->authored_guid.identity,16)||memcmp(b->source_instance_guid.identity,e->authored_guid.identity,16)||!memcmp(e->constructor_guid.identity,((MarvelCookedGuid){0}).identity,16)||!e->subclass_initialized||!e->subclass.init_complete||!b->hero_components||!b->hero_components->initialized||!e->trail.initialized){ok=false;break;}
     if(s->catalog_only){
        if(e->global_unlink_visits!=2||e->ctor_disposed_field_time<=0||e->ctor_disposed_set_time<=0||b->disposed_time<=0||!b->disposed_time_observed){ok=false;break;}
        r.global_unlinks+=e->global_unlink_visits;r.ctor_disposed_time_reads+=2;
     }
     ++r.per_class[i];r.per_class_states[i]+=spec->state_count;++r.body_count;++r.initialized;++r.disposed;++r.inactive;r.physical_states+=spec->state_count;
   }
 }
 for(size_t i=0;i<2&&ok;i++){
   const MarvelLooseParticlePoolOwner*p=s->rocket.pool+i;
   if(!p->registered||p->native_pool.count!=8||!marvel_rocket_particle_owner_class(&s->rocket,&p->native_pool,p->pool_generation)||
      !marvel_original_global_pool_runtime_owns(s->global,&p->native_pool,p->pool_generation)){ok=false;break;}
   ++r.actual_rocket_pools;r.actual_rocket_bodies+=(size_t)p->native_pool.count;
 }
 if(!marvel_original_global_pool_runtime_end(s->global))ok=false;
 size_t physical=0;
 for(size_t i=0;i<s->capacity&&ok;i++){MarvelStage01DetachedBody*b=s->body_rows[i];if(!b)continue;++physical;
   if(!b->allocation_generation)ok=false;for(size_t j=0;j<i;j++)if(s->body_rows[j]&&(s->body_rows[j]==b||s->body_rows[j]->allocation_generation==b->allocation_generation))ok=false;
 }
 if(!ok||physical!=60||r.body_count!=60||r.initialized!=60||r.disposed!=60||r.inactive!=60||r.template_count!=15||r.physical_states!=2560||r.actual_rocket_pools!=2||r.actual_rocket_bodies!=16||
    (s->catalog_only&&(r.global_unlinks!=120||r.ctor_disposed_time_reads!=120)))return false;
 r.completed=true;*out=r;return true;
}
bool marvel_product_hero_preload_finish_actual_setup(MarvelProductHeroPreloadSession*s,MarvelProductHeroPreloadReceipt*out)
{
 if(!worker(s)||!out||s->finished||!s->setup.complete||!readback(s,&s->receipt,false))return fail(s,"actual CharacterManager.Setup source native pool");
 s->running=false;s->finished=true;*out=s->receipt;mark(s,100,15);return true;
}
bool marvel_product_hero_preload_run(MarvelProductHeroPreloadSession*s,MarvelProductHeroPreloadReceipt*out)
{
 if(!worker(s)||!out||s->running||s->finished||s->setup.started)return false;s->running=true;mark(s,10,0);
 if(!marvel_product_character_setup_run(&s->setup))return fail(s,"actual CharacterManager.Setup");
 return marvel_product_hero_preload_finish_actual_setup(s,out);
}
bool marvel_product_hero_preload_still_live(MarvelProductHeroPreloadSession*s,MarvelProductHeroPreloadReceipt*out)
{
 if(!live(s)||!out||!s->finished||!s->receipt.completed)return false;
 if(!s->player_manager_attached)return readback(s,out,true);
 /* The original preloaded bit is a historical completed worker receipt.
  * After legitimate source Manager bind some real persistent pool members
  * may already be active; verify the currently retained exact source
  * catalog/setup/native pool ownership, not old disposed flags. */
 if(!s->catalog_only||s->receipt.body_count!=60||s->receipt.template_count!=15||
    !marvel_product_character_setup_still_live(&s->setup))return false;
 *out=s->receipt;return true;
}
typedef struct InitialManagerBinding {
 MarvelProductHeroPreloadSession*s;void*ctx;
 bool(*owns)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*);
} InitialManagerBinding;
static bool owns_initial_manager(void*u,const MarvelSourcePlayerManager*m)
{
 const InitialManagerBinding*q=u;
 return q&&q->s&&q->owns&&q->owns(q->ctx,&q->s->assets,m);
}
bool marvel_product_hero_preload_attach_player_manager(MarvelProductHeroPreloadSession*s,MarvelSourcePlayerManager*m,void*u,
 bool(*owns)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*))
{
 InitialManagerBinding proof={s,u,owns};
 if(!live(s)||!s->catalog_only||s->player_manager_attached||s->binding_player_manager||!s->finished||!s->receipt.completed||
    s->receipt.body_count!=60||!s->worker||!SDL_AtomicGet((SDL_atomic_t*)&s->worker->finished)||
    !source_manager(s)||m!=&s->data->players||!owns||!s->common->pre_context||s->pools.publish_batch||s->pools.qualified_pool||
    !marvel_source_hero_runtime_accepts_initial_manager(&s->runtime,m,&proof,owns_initial_manager))return false;
 /* Asset owner authenticates original ctor and same complete 15 slots,
  * no active body resource batches. Update runtime only after asset bind
  * success; all actual BodyPlan/FirstLiveOps storage stays stable. */
 s->binding_player_manager=true;
 bool ok=marvel_stage01_body_owner_attach_player_manager(&s->assets,m,u,owns)&&
    marvel_source_hero_runtime_attach_initial_manager(&s->runtime,m,&proof,owns_initial_manager);
 s->binding_player_manager=false;
 if(!ok)return fail(s,"actual PlayerManager catalog binding");
 s->player_manager_attached=true;return live(s);
}


static bool equal_key(MarvelCookedBytes a,MarvelCookedBytes b)
{
 if(!a.data||!b.data||a.size!=b.size||!a.size)return false;
 for(size_t i=0;i<a.size;i++)if((a.data[i]=='\\'?'/':a.data[i])!=(b.data[i]=='\\'?'/':b.data[i]))return false;
 return true;
}
bool marvel_product_hero_preload_owns_reached_asset(const MarvelProductHeroPreloadSession*s,MarvelCookedBytes k)
{
 if(!s||!s->prepared||!s->worker||s->worker->native_thread!=SDL_ThreadID()||
    !s->worker->owner||!s->worker->owner->ops||!s->worker->owner->ops->owns_worker||
    !s->worker->owner->ops->owns_worker(s->worker->owner->ops->ctx,s->worker)||s->failed||s->finished)return false;
 if(equal_key(k,s->reached_asset_key))return true;
 /* Actual CharacterInfo.Init currently inside source row, palette typed
  * data already returned; native source loader calls same exact key. */
 size_t i=s->setup.initialized;return s->content_scope&&s->setup.started&&!s->setup.complete&&i<15&&
    s->setup.rows[i].character&&s->setup.rows[i].character==s->data->catalog.rows[i]&&
    equal_key(k,s->setup.rows[i].character->animator);
}

bool marvel_product_hero_preload_owns_native_asset_visit(const MarvelProductHeroPreloadSession*s,MarvelCookedBytes k,bool paged)
{
 if(!marvel_product_hero_preload_owns_reached_asset(s,k))return false;
 if(equal_key(k,s->reached_asset_key))return s->reached_asset_mode==(paged?2:3);
 /* Direct CharacterInfo row original native Animator2dData.Init is
  * metadata-only; raw read marker does not qualify a native loader. */
 return paged&&!s->reached_asset_key.data;
}
