#include "marvel_original_character_constructor_tail.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
typedef struct Seen {MarvelOriginalAnimatorRef refs[9];unsigned n;} Seen;
static bool store_child(const MarvelCharacterConstructorTailOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,Seen*s,MarvelCharacterCtorTailField f,MarvelOriginalAnimatorRef r){unsigned i;
 if(!r||r==a->object||s->n>=9||!o->owns_new_child||!o->owns_new_child(c,a,f,r))return false;
 for(i=0;i<s->n;++i)if(s->refs[i]==r)return false;
 s->refs[s->n++]=r;return o->store_ref&&o->store_ref(c,a,f,r);
}
MarvelComponentStatus marvel_original_character_constructor_tail(const MarvelCharacterConstructorTailOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 Seen s={0};MarvelOriginalAnimatorRef r;unsigned n;
 if(!o||!a||!a->object||!a->source_visit||!o->owns_phase||!o->owns_phase(c,a,0x2cc,0x3b9)||!o->completed_defaults||!o->completed_defaults(c,a))return NS;
 if(!o->store_single||!o->store_single(c,a,MARVEL_CHAR_TAIL_WALK_SPEED,90.0f)||!o->store_single(c,a,MARVEL_CHAR_TAIL_WALK_ACCEL,1440.0f)||!o->store_bool||!o->store_bool(c,a,MARVEL_CHAR_TAIL_CAMERA_COLLISION,true)||!o->store_single(c,a,MARVEL_CHAR_TAIL_RUN_SPEED,180.0f)||!o->store_single(c,a,MARVEL_CHAR_TAIL_RUN_ACCEL,1440.0f))return INC;
 for(n=MARVEL_CHAR_TAIL_HURT_SOUND;n<=MARVEL_CHAR_TAIL_REINFORCEMENT_SOUND;++n){MarvelCharacterCtorTailField f=(MarvelCharacterCtorTailField)n;if(!o->new_sound_id||!o->new_sound_id(c,a,f,&r)||!store_child(o,c,a,&s,f,r))return INC;}
 if(!o->new_equipment_pairs||!o->new_equipment_pairs(c,a,&r)||!store_child(o,c,a,&s,MARVEL_CHAR_TAIL_EQUIPMENT_PAIRS,r)||!o->store_int||!o->store_int(c,a,MARVEL_CHAR_TAIL_REGEN_AMOUNT,1)||!o->store_single(c,a,MARVEL_CHAR_TAIL_REGEN_INTERVAL,1.0f)||!o->health_regen_path_literal||!o->health_regen_path_literal(c,a,&r)||!r||!o->store_ref||!o->store_ref(c,a,MARVEL_CHAR_TAIL_REGEN_PATH,r))return INC;
 if(!o->store_constructed_vector3||!o->store_constructed_vector3(c,a,MARVEL_CHAR_TAIL_REGEN_OFFSET,0.0f,0.0f,55.0f)||!o->store_bool(c,a,MARVEL_CHAR_TAIL_CAN_DO_DAMAGE,true)||!o->store_vector3_zero||!o->store_vector3_zero(c,a,MARVEL_CHAR_TAIL_STAGGER_PIVOT)||!o->store_bool(c,a,MARVEL_CHAR_TAIL_HURT_THROWN_BOUNCE,true)||!o->store_bool(c,a,MARVEL_CHAR_TAIL_EQUIPMENT_VULNERABLE,true))return INC;
 return DONE;
}
#undef NS
#undef INC
#undef DONE
