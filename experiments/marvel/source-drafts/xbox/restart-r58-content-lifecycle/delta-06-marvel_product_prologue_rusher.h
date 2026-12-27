#ifndef MARVEL_PRODUCT_PROLOGUE_RUSHER_H
#define MARVEL_PRODUCT_PROLOGUE_RUSHER_H
#include "marvel_product_prologue_character_factory.h"
#include "marvel_native_attack_owner.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
typedef struct MarvelPrologueRusher MarvelPrologueRusher;
typedef enum { RUSHER_CTOR=1,RUSHER_INIT,RUSHER_RESET,RUSHER_ADD_STATES,RUSHER_ADD_LINKS,RUSHER_STATE,RUSHER_ANIMATION_MESSAGE,RUSHER_MESSAGE } MarvelRusherVisit;
/* Source callbacks own the original base Enemy and actual source components,
   not stock Enemy, physics or guessed camera/player values. */
typedef struct {
 void *ctx;
 bool(*owns)(void*,const MarvelPrologueRusher*,MarvelRusherVisit);
 bool(*base_ctor)(void*,MarvelPrologueRusher*,const CharacterVT**);
 bool(*ctor_inherited_setters)(void*,MarvelPrologueRusher*,bool can_be_grabbed,bool can_grab,float walk_speed);
 bool(*base_lifecycle)(void*,MarvelPrologueRusher*,MarvelRusherVisit);
 bool(*base_state)(void*,MarvelPrologueRusher*,unsigned,int,float);
 bool(*base_attack_state)(void*,MarvelPrologueRusher*,int,float);
 bool(*add_state)(void*,MarvelPrologueRusher*,unsigned,const char*);
 bool(*add_link)(void*,MarvelPrologueRusher*,int);
 bool(*editor_mode)(void*,const MarvelPrologueRusher*,bool*);
 bool(*read_enemy_combat_log)(void*,MarvelPrologueRusher*);
 bool(*resume)(void*,MarvelPrologueRusher*);
 bool(*shadow)(void*,MarvelPrologueRusher*,bool,bool);
 bool(*hurt_enabled)(void*,MarvelPrologueRusher*,bool);
 bool(*has_shadow)(void*,MarvelPrologueRusher*,bool*);
 bool(*get_idle)(void*,MarvelPrologueRusher*,const char**);
 bool(*get_walk)(void*,MarvelPrologueRusher*,const char**);
 bool(*set_current_attack)(void*,MarvelPrologueRusher*,const AttackStats*);
 bool(*clear_attack_damage)(void*,MarvelPrologueRusher*);
 bool(*authority)(void*,MarvelPrologueRusher*,bool*);
 bool(*ready_attack)(void*,MarvelPrologueRusher*,bool*);
 bool(*update_target)(void*,MarvelPrologueRusher*);
 bool(*read_target)(void*,MarvelPrologueRusher*,Character**);
 bool(*face)(void*,MarvelPrologueRusher*,Character*);
 bool(*is_facing)(void*,MarvelPrologueRusher*,Character*,bool*);
 bool(*camera)(void*,MarvelPrologueRusher*,float *left,float *width,float *center);
 bool(*warning_play)(void*,MarvelPrologueRusher*,int direction,float speed);
 bool(*warning_tick)(void*,MarvelPrologueRusher*,float dt,bool *finished);
 bool(*warning_hide)(void*,MarvelPrologueRusher*);
 bool(*move)(void*,MarvelPrologueRusher*,int direction,float speed,float accel,bool);
 bool(*read_attack_cooldown)(void*,MarvelPrologueRusher*,float*);
 bool(*set_attack_cooldown_override)(void*,MarvelPrologueRusher*,float);
 bool(*clear_attack_loop_timer)(void*,MarvelPrologueRusher*);
 bool(*read_ranged_count)(void*,MarvelPrologueRusher*,size_t*);
 bool(*read_visible)(void*,MarvelPrologueRusher*,bool*);
 bool(*read_wall_collision)(void*,MarvelPrologueRusher*,bool*);
 bool(*play_loop_sound)(void*,MarvelPrologueRusher*,MarvelCookedBytes,int);
 bool(*despawn)(void*,MarvelPrologueRusher*);
 bool(*owns_animation_delivery)(void*,MarvelPrologueRusher*,const MarvelStage01NativeAnimatedBase*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
 bool(*base_animation_delivery)(void*,MarvelPrologueRusher*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
 bool(*base_custom_message)(void*,MarvelPrologueRusher*,int,const void*);
 bool(*base_message)(void*,MarvelPrologueRusher*,SceneObject*,int,const void*);
 bool(*remote_role)(void*,MarvelPrologueRusher*,int*);
 bool(*message_target)(void*,MarvelPrologueRusher*,SceneObject*,const void*,Character**);
 bool(*set_target)(void*,MarvelPrologueRusher*,Character*,bool);
 bool(*counter_cooldown)(void*,MarvelPrologueRusher*,const float[3],float*);
} MarvelPrologueRusherOps;
typedef struct { size_t count,capacity; MarvelCookedGuid *rows; } MarvelPrologueRiderGuidList;
typedef struct {
 const MarvelCookedRoleField *attack[4];
 MarvelCookedBytes rider,loop_sound;
 float delay,offset,extra_start,extra_max,extra_inc,cool_min,cool_max,cool_inc,close_width,close_min,close_max,hidden_delay,counter[3];
 float walk_speed,walk_accel;
 bool attack_once,attack_while_moving,can_attack,ignore_token,show_warning,damage_creator,has_sliding,aim,rider_drops;
 size_t lanes;
} MarvelPrologueRusherSource;
struct MarvelPrologueRusher {
 MarvelProloguePhysicalCharacter *physical;
 const MarvelPrologueRusherOps *ops;
 const MarvelNativeAttackOwner *attacks;
 const CharacterVT *base_vt;
 CharacterVT vt;
 MarvelPrologueRusherSource authored;
 const AttackStats *rush,*explode,*close,*counter;
 const MarvelCookedRoleField *getter_live;
 MarvelStage01GlobalAttackCast getter_cast;
 float extra,cooldown_factor,delay_override;
 bool delay_present,first,rush_flipped,warning,prepared,initialized,failed;
 unsigned reset_count,state_depth;
 /* ctor's real List<Guid> allocation; empty authored RiderPath never
    replaces it or manufactures a source ID. */
 MarvelPrologueRiderGuidList *rider_guids;
 unsigned drop_count;
 float delayed_rider;
};
bool marvel_prologue_rusher_read_source(const MarvelStage01TypedCatalog*,const MarvelStage01TypedActor*,MarvelPrologueRusherSource*);
bool marvel_prologue_rusher_prepare(MarvelPrologueRusher*,MarvelProloguePhysicalCharacter*,const MarvelNativeAttackOwner*,const MarvelPrologueRusherOps*);
bool marvel_prologue_rusher_init(MarvelPrologueRusher*);
bool marvel_prologue_rusher_reset(MarvelPrologueRusher*);
bool marvel_prologue_rusher_add_states(MarvelPrologueRusher*);
bool marvel_prologue_rusher_add_links(MarvelPrologueRusher*);
bool marvel_prologue_rusher_state(MarvelPrologueRusher*,unsigned,int,float);
bool marvel_prologue_rusher_common_state(MarvelPrologueRusher*,unsigned,int,float);
bool marvel_prologue_rusher_change_state(MarvelPrologueRusher*,unsigned);
bool marvel_prologue_rusher_animation_deliver(MarvelPrologueRusher*,MarvelStage01NativeAnimatedBase*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_prologue_rusher_animation_message(MarvelPrologueRusher*,int,const void*);
bool marvel_prologue_rusher_message(MarvelPrologueRusher*,SceneObject*,int,const void*);
#endif
#endif
