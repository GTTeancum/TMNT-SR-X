#include "marvel_original_scene_reset_composition.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int id[8];bool deny_phase,deny_receipt;unsigned phase_checks,receipt_checks;
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool phase(void*v,const MarvelOriginalSceneResetCompositionRef*r,MarvelOriginalSceneResetCompositionPhase p){
 F*f=v;assert(r->scene.object==&f->id[0]&&p==MARVEL_ORIGINAL_RESET_AWAITING_SPAWN);f->phase_checks++;return !f->deny_phase;
}
static bool receipt(void*v,const MarvelOriginalSceneResetCompositionRef*r,const MarvelOriginalSceneResetSpawnReceipt*s){
 F*f=v;assert(r->scene.object==&f->id[0]&&s->actual_spawn_occurrence.object==&f->id[4]);f->receipt_checks++;return !f->deny_receipt;
}
int main(void){
 F f={0};MarvelOriginalSceneResetCompositionRef r={ref(&f,0),ref(&f,1),ref(&f,2),&f.id[3]};
 MarvelOriginalSceneResetCompositionOps o={.ctx=&f,.owns_phase=phase,.owns_actual_spawn_return=receipt};
 MarvelOriginalSceneResetSpawnReceipt original={.scene=r.scene,.actual_reset_occurrence=r.actual_reset_occurrence,.actual_players_map=r.actual_players_map,.actual_spawn_occurrence=ref(&f,4),.actual_attempted_spawn_backing=r.actual_attempted_spawn_backing,.original_caller_method=13172,.original_callee_method=13182,.original_call_il=0x027b,.arg0=true,.source_returned=true,.cleanup_returned=true};
 /* Abstract receipt structural predicate only: never pass this to
  * actual composition continuation or assert full source return. */
 assert(marvel_original_scene_reset_spawn_receipt_qualifies(&r,&o,&original)&&f.phase_checks==1&&f.receipt_checks==1);unsigned n=1;
#define BAD(change) do{MarvelOriginalSceneResetSpawnReceipt x=original;change;unsigned p=f.phase_checks,q=f.receipt_checks;assert(!marvel_original_scene_reset_spawn_receipt_qualifies(&r,&o,&x)&&f.phase_checks==p&&f.receipt_checks==q);n++;}while(0)
 BAD(x.scene=ref(&f,5));BAD(x.scene.lifetime++);BAD(x.actual_reset_occurrence.lifetime++);BAD(x.actual_players_map=ref(&f,5));BAD(x.actual_players_map.lifetime++);
 BAD(x.actual_attempted_spawn_backing=&f.id[5]);BAD(x.actual_spawn_occurrence=(Ref){0});BAD(x.actual_spawn_occurrence=r.actual_reset_occurrence);BAD(x.original_caller_method=13205);BAD(x.original_callee_method=13181);
 BAD(x.original_call_il=0x0303);BAD(x.arg0=false);BAD(x.arg2=true);BAD(x.arg_position.x=-0.0f);BAD(x.arg_position.y=1.0f);BAD(x.arg_position.z=NAN);
 BAD(x.source_returned=false);BAD(x.cleanup_returned=false);
#undef BAD
 f.deny_phase=true;assert(!marvel_original_scene_reset_spawn_receipt_qualifies(&r,&o,&original)&&f.phase_checks==2&&f.receipt_checks==1);n++;
 f.deny_phase=false;f.deny_receipt=true;assert(!marvel_original_scene_reset_spawn_receipt_qualifies(&r,&o,&original)&&f.phase_checks==3&&f.receipt_checks==2);n++;
 f.deny_receipt=false;
 MarvelOriginalSceneResetComposition c={0};assert(marvel_original_scene_reset_before_spawn(&c,&r,&o)==MARVEL_ORIGINAL_RESET_INCOMPLETE&&!c.begun&&f.phase_checks==3);n++;
 assert(marvel_original_scene_reset_after_actual_spawn(&c,&original)==MARVEL_ORIGINAL_RESET_INCOMPLETE&&!c.begun&&f.phase_checks==3);n++;
 /* All same-context types with no actual callbacks. Context check may
  * pass but no source phase is granted when ownership callback denied.
  * No prefix or tail function actually entered. */
 MarvelOriginalSceneResetPrefixOps prefix={.ctx=&f};
 MarvelOriginalSceneCacheRef cache={r.scene,ref(&f,5)};
 MarvelOriginalSceneCacheOps cache_ops={.ctx=&f};
 MarvelOriginalSpawnLockRef spawn={r.scene.object,r.scene.lifetime,ref(&f,6).object,ref(&f,6).lifetime,&f.id[7],&f.id[3]};
 MarvelOriginalSpawnLockOps spawn_ops={.ctx=&f};
 MarvelOriginalScenePauseOps pause={.ctx=&f};MarvelOriginalSceneRoomResetOps room={.ctx=&f};MarvelOriginalGroupRepopulateOps groups={.ctx=&f};
 MarvelOriginalSceneResetSettingsOps settings={.ctx=&f};MarvelOriginalSceneShakeOps shake={.ctx=&f};MarvelOriginalSceneAmbientOps ambient={.ctx=&f};MarvelOriginalSceneResetEventOps events={.ctx=&f};
 MarvelOriginalSceneResetCameraTailOps tail={.ctx=&f};MarvelOriginalSceneUpdateCameraOps layout={.ctx=&f};
 o.prefix=&prefix;o.cache=&cache;o.cache_ops=&cache_ops;o.spawn_lock=&spawn;o.spawn_lock_ops=&spawn_ops;o.pause=&pause;o.room=&room;o.groups=&groups;o.settings=&settings;o.shake=&shake;o.ambient=&ambient;o.events=&events;o.tail=&tail;o.layout=&layout;
 assert(msrcmp_contexts(&r,&o));n++;
 layout.ctx=&f.id[5];assert(!msrcmp_contexts(&r,&o));assert(marvel_original_scene_reset_before_spawn(&c,&r,&o)==MARVEL_ORIGINAL_RESET_INCOMPLETE&&!c.begun);n++;
 layout.ctx=&f;spawn.scene_lifetime++;assert(!msrcmp_contexts(&r,&o));n++;
 spawn.scene_lifetime--;cache.scene.lifetime++;assert(!msrcmp_contexts(&r,&o));n++;
 cache.scene.lifetime--;r.actual_attempted_spawn_backing=NULL;assert(!msrcmp_contexts(&r,&o));n++;
 printf("PASS %u pure Scene.Reset composition receipt/context checks (no source invocation)\n",n);
}
