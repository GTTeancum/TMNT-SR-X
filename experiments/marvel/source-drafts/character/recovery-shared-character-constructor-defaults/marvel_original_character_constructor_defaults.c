#include "marvel_original_character_constructor_defaults.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
typedef struct SeenIDs{MarvelOriginalAnimationIDRef refs[17];uint64_t visits[17];unsigned n;} SeenIDs;
bool marvel_original_impulse_value_ctor(float speed,float deceleration,MarvelOriginalAttackImpulse*out){if(!out)return false;out->speed=speed;out->deceleration=deceleration;return true;}
static bool impulse(const MarvelCharacterConstructorDefaultsOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterDefaultField f,float speed,float d){MarvelOriginalAttackImpulse value;return marvel_original_impulse_value_ctor(speed,d,&value)&&o->store_impulse&&o->store_impulse(c,a,f,value);}
static bool literal_ref(const MarvelCharacterConstructorDefaultsOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelCharacterDefaultField f,MarvelCharacterDefaultLiteral l){MarvelOriginalAnimationIDRef r;return o->literal&&o->literal(c,a,l,&r)&&r&&o->store_ref&&o->store_ref(c,a,f,r);}
static bool id(const MarvelCharacterConstructorDefaultsOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,SeenIDs*s,MarvelCharacterDefaultField f,bool named,MarvelCharacterDefaultLiteral literal){
 MarvelOriginalAnimationIDRef name=0;MarvelOriginalAnimationIDCall v={0};unsigned i;
 if(named&&(!o->literal||!o->literal(c,a,literal,&name)||!name))return false;
 if(!o->id||!o->reserve_id||!o->reserve_id(c,a,f,&v)||!v.id||v.id==a->object||!v.source_visit||v.source_visit==a->source_visit||s->n>=17||!o->owns_new_id||!o->owns_new_id(c,a,f,&v))return false;
 for(i=0;i<s->n;++i)if(v.id==s->refs[i]||v.source_visit==s->visits[i])return false;
 s->refs[s->n]=v.id;s->visits[s->n++]=v.source_visit;
 return marvel_original_animation_id_ctor(o->id,&v,named,name)&&o->store_ref&&o->store_ref(c,a,f,v.id);
}
MarvelComponentStatus marvel_original_character_constructor_defaults(const MarvelCharacterConstructorDefaultsOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 SeenIDs seen={0};MarvelOriginalAnimatorRef settings;MarvelOriginalRangeValue range;unsigned f;
 if(!o||!a||!a->object||!a->source_visit||!o->owns_phase||!o->owns_phase(c,a,0xd7,0x2cc)||!o->completed_prefix||!o->completed_prefix(c,a))return NS;
 if(!o->store_bool||!o->store_bool(c,a,MARVEL_CHAR_DEF_SHAKE_HURT,true)||!o->store_bool(c,a,MARVEL_CHAR_DEF_SHAKE_PARRY,true)||!o->store_bool(c,a,MARVEL_CHAR_DEF_CAN_KNOCKDOWN,true)||!o->store_int||!o->store_int(c,a,MARVEL_CHAR_DEF_KNOCKDOWN_THRESHOLD,-1)||!o->store_single||!o->store_single(c,a,MARVEL_CHAR_DEF_KNOCKDOWN_SCALE,1.0f)||!o->store_constructed_vector2||!o->store_constructed_vector2(c,a,MARVEL_CHAR_DEF_GRAB_OFFSET,37.0f,-0.1f))return INC;
 if(!o->game_settings_singleton||!o->game_settings_singleton(c,a,&settings)||!settings||!o->default_vulnerability_depth||!o->default_vulnerability_depth(c,a,settings,&range)||!o->store_range||!o->store_range(c,a,MARVEL_CHAR_DEF_VULNERABILITY_DEPTH,range))return INC;
 if(!impulse(o,c,a,MARVEL_CHAR_DEF_GROUND_HORIZONTAL,100.0f,200.0f)||!impulse(o,c,a,MARVEL_CHAR_DEF_GROUND_VERTICAL,100.0f,0.0f)||!impulse(o,c,a,MARVEL_CHAR_DEF_THROWN_HORIZONTAL,250.0f,100.0f)||!impulse(o,c,a,MARVEL_CHAR_DEF_THROWN_VERTICAL,200.0f,0.0f)||!o->store_single(c,a,MARVEL_CHAR_DEF_PUSHBACK_FACTOR,1.0f)||!o->store_single(c,a,MARVEL_CHAR_DEF_HURT_FACTOR,1.0f)||!literal_ref(o,c,a,MARVEL_CHAR_DEF_PREDEATH_PATH,MARVEL_CHAR_LITERAL_EMPTY)||!literal_ref(o,c,a,MARVEL_CHAR_DEF_DEATH_PATH,MARVEL_CHAR_LITERAL_EMPTY))return INC;
 if(!o->store_transparent||!o->store_transparent(c,a,MARVEL_CHAR_DEF_SLOW_COLOR)||!o->store_transparent(c,a,MARVEL_CHAR_DEF_REGEN_COLOR)||!o->store_transparent(c,a,MARVEL_CHAR_DEF_STAGGER_COLOR)||!id(o,c,a,&seen,MARVEL_CHAR_DEF_IDLE,true,MARVEL_CHAR_LITERAL_IDLE))return INC;
 for(f=MARVEL_CHAR_DEF_RUN;f<=MARVEL_CHAR_DEF_JUMP_DOWN;++f)if(!id(o,c,a,&seen,(MarvelCharacterDefaultField)f,false,MARVEL_CHAR_LITERAL_EMPTY))return INC;
 if(!o->store_bool(c,a,MARVEL_CHAR_DEF_FALL_IDLE,true)||!o->store_bool(c,a,MARVEL_CHAR_DEF_FALL_WALK,true)||!o->store_bool(c,a,MARVEL_CHAR_DEF_FALL_RUN,true)||!id(o,c,a,&seen,MARVEL_CHAR_DEF_LAND,false,MARVEL_CHAR_LITERAL_EMPTY)||!id(o,c,a,&seen,MARVEL_CHAR_DEF_HITSTUN,true,MARVEL_CHAR_LITERAL_HITSTUN)||!id(o,c,a,&seen,MARVEL_CHAR_DEF_HITSTUN_FLYING,true,MARVEL_CHAR_LITERAL_HITSTUN)||!id(o,c,a,&seen,MARVEL_CHAR_DEF_STAGGER,false,MARVEL_CHAR_LITERAL_EMPTY)||!literal_ref(o,c,a,MARVEL_CHAR_DEF_STAGGER_FX_PATH,MARVEL_CHAR_LITERAL_STAGGER_FX))return INC;
 for(f=MARVEL_CHAR_DEF_KNOCKDOWN_ASC;f<=MARVEL_CHAR_DEF_GET_UP;++f)if(!id(o,c,a,&seen,(MarvelCharacterDefaultField)f,true,MARVEL_CHAR_LITERAL_EMPTY))return INC;
 return id(o,c,a,&seen,MARVEL_CHAR_DEF_DOWN,true,MARVEL_CHAR_LITERAL_DOWN)&&id(o,c,a,&seen,MARVEL_CHAR_DEF_KO,true,MARVEL_CHAR_LITERAL_DOWN)?DONE:INC;
}
#undef NS
#undef INC
#undef DONE
