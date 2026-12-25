#include "marvel_original_boot_audio_messages.h"
#include <string.h>
#include <math.h>
static bool fail(MarvelOriginalBootAudioMessages*o){if(o)o->failed=true;return false;}
static bool live(MarvelOriginalBootAudioMessages*o){return o&&o->prepared&&!o->failed&&o->globals&&o->globals->constructed&&!o->globals->failed&&
 o->boot&&o->boot->prepared&&!o->boot->handed_off&&o->boot->generation==o->globals->generation&&o->source_identity&&o->ops.owns_actual_message_system(o->ops.ctx,o->source_identity);}
static bool same(const MarvelOriginalGlobalAudioLink*a,const MarvelOriginalGlobalAudioLink*b){return a&&b&&a->object&&a->object==b->object&&a->identity&&a->identity==b->identity&&a->id==b->id&&a->game_object==b->game_object;}
bool marvel_original_boot_audio_messages_prepare(MarvelOriginalBootAudioMessages*o,MarvelProductGlobalServices*g,MarvelStage01NativeBootRuntime*b,uint64_t id,MarvelOriginalBootAudioMessageOps ops){
 if(!o||o->prepared||!g||!b||!id||!ops.owns_actual_message_system||!ops.owns_actual_link_visit||!ops.owns_actual_source_message||
    !ops.read_actual_link_state||!ops.source_should_process||!ops.source_process||!ops.owns_actual_context_tail||!ops.owns_actual_multidash_tail||
    !ops.owns_actual_gameinfo_tail||!ops.owns_actual_achievement_tail)return false;
 *o=(MarvelOriginalBootAudioMessages){.globals=g,.boot=b,.source_identity=id,.ops=ops,.prepared=true};return live(o)||fail(o);
}
bool marvel_original_boot_audio_message_link(MarvelOriginalBootAudioMessages*o,const MarvelOriginalGlobalAudioLink*l){
 if(!live(o)||!l||!l->object||!l->identity||(l->id!=25&&l->id!=29)||o->count>=MARVEL_GLOBAL_AUDIO_LINK_CAPACITY||!o->ops.owns_actual_link_visit(o->ops.ctx,l,false))return false;
 /* Original source Link appends, including duplicate if actually reached. */
 o->rows[o->count++]=*l;return true;
}
bool marvel_original_boot_audio_message_unlink(MarvelOriginalBootAudioMessages*o,const MarvelOriginalGlobalAudioLink*l){
 if(!live(o)||!l||!o->ops.owns_actual_link_visit(o->ops.ctx,l,true))return false;
 /* Actual original MessageSystem.Unlink #13796 removes all matching
  * entries, not merely the first duplicate. */
 for(size_t i=0;i<o->count;){if(same(o->rows+i,l)){memmove(o->rows+i,o->rows+i+1,(o->count-i-1)*sizeof *o->rows);--o->count;}else ++i;}
 return true;
}
bool marvel_original_boot_send_audio_message(void*u,const MarvelOriginalAudioSourceMessage*m){
 MarvelOriginalBootAudioMessages*o=u;bool ok=false;
 if(!live(o)||!m||o->dispatching||(m->id!=25&&m->id!=29)||!m->sound.data||!m->sound.size||
    (m->id==29&&(!m->loc.data||!m->loc.size||!isfinite(m->original_duration)||m->original_duration<0))||!o->ops.owns_actual_source_message(o->ops.ctx,m))return false;
 o->dispatching=true;o->visits++;size_t count=o->count;
 for(size_t i=count;i-->0;){
   if(i>=o->count)goto end;
   MarvelOriginalGlobalAudioLink l=o->rows[i];if(l.id!=m->id)continue;
   bool focus=false,disposed=false,process=false;
   if(!o->ops.read_actual_link_state(o->ops.ctx,&l,&focus,&disposed))goto end;
   if(!focus||(l.game_object&&disposed))continue;
   if(!o->ops.source_should_process(o->ops.ctx,&l,m,&process))goto end;
   if(process){if(!o->ops.source_process(o->ops.ctx,&l,m))goto end;o->deliveries++;}
   if(o->count!=count)goto end;
 }
 /* Actual original ContextManager.ProcessMessage forwards current
  * Context and MultiDash; base Context literal ret, MenuContext handles
  * only 0; derived GameContextManager handles 8. GameInfo base ret,
  * derived 76/82/126 only, AchievementManagerBase 19 only. Prove actual
  * native singleton and current exact boot class, not a fake no-op. */
 const MarvelStage01NativeBootContextInfo*c=o->boot->registry.current;
 if(c){
   MarvelBootContextManager*m=&o->boot->manager;
   if(!c->registered||c->retired||!marvel_stage01_native_boot_registry_owns_registered(&o->boot->registry,c->kind,c->id,c->ticket)||
      (c->kind!=MARVEL_BOOT_LOGO&&c->kind!=MARVEL_BOOT_VIDEO&&c->kind!=MARVEL_BOOT_MAIN))goto end;
   if(c->loaded){
      if(c->id!=m->current||m->current_kind!=c->kind||!marvel_stage01_native_boot_registry_owns_loaded(&o->boot->registry,c->kind,c->id,c->ticket))goto end;
   }else{
      /* Original Main.Reset's actual synchronous title music occurs on
       * Context Loader after base Init/Reset, before source Load/RegainFocus
       * and before the main thread commits DoneLoading. Use actual native
       * registered source ContextInfo + real worker TLS, not old current id. */
      if(c->kind!=MARVEL_BOOT_MAIN||c->base_init!=1||c->base_reset!=1||c->source_load||c->regain_focus||
         !m->request_pending||m->worker!=c->worker||m->next.target!=c->kind||m->next.ticket!=c->ticket||
         !marvel_stage01_native_boot_load_on_worker(&o->boot->worker,c->worker,&m->next))goto end;
   }
 }
 if(!o->ops.owns_actual_context_tail(o->ops.ctx,o->boot,c))goto end;o->context_tail++;
 if(!o->globals->context_tail||!o->ops.owns_actual_multidash_tail(o->ops.ctx,o->globals->context_tail))goto end;o->multidash_tail++;
 uint64_t info=o->globals->receipt[MARVEL_GLOBAL_GAMEINFO_INIT],ach=o->globals->receipt[MARVEL_GLOBAL_ACHIEVEMENTS_INIT];
 if(info){if(!o->ops.owns_actual_gameinfo_tail(o->ops.ctx,info))goto end;o->gameinfo_tail++;}
 if(!ach||!o->ops.owns_actual_achievement_tail(o->ops.ctx,ach))goto end;o->achievement_tail++;
 ok=true; /* source network flags both false */
end:o->dispatching=false;return ok||fail(o);
}
