#include "marvel_original_character_animation_binding.h"
#define NS MARVEL_COMPONENT_NOT_STARTED
#define INC MARVEL_COMPONENT_INCOMPLETE
#define DONE MARVEL_COMPONENT_COMPLETE
static bool bind(const MarvelCharacterAnimationBindingOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,unsigned getter,bool virtual_dispatch){
 const MarvelOriginalAnimatedObjectInitOps*i=o->animated;
 MarvelOriginalAnimationIDRef id;MarvelOriginalAnimatorRef animator;MarvelOriginalAnimationIDCall visit={0};
 return o->collection_getter&&o->collection_getter(c,a,getter,virtual_dispatch,&id)&&i&&i->animator&&i->animator(i->ctx,a,&animator)&&id&&i->id_visit&&i->id_visit(i->ctx,a,id,16780,&visit)&&visit.id==id&&visit.source_visit&&visit.source_visit!=a->source_visit&&marvel_original_animation_id_set_source(i->id,&visit,animator);
}
static bool add_handler(const MarvelCharacterAnimationBindingOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,bool custom){
 const MarvelOriginalAnimatedObjectInitOps*i=o->animated;MarvelOriginalAnimatorRef equipment,animator;MarvelOriginalComponentCall v={0};
 if(!i||!o->equipment_field||!o->equipment_field(c,a,&equipment)||!equipment||!o->equipment_animator_visit||!o->equipment_animator_visit(c,a,equipment,&v)||v.component!=equipment||!v.source_visit||v.source_visit==a->source_visit||!o->equipment_animator||!o->equipment_animator(c,&v,&animator))return false;
 if(custom)return i->add_custom_message_handler&&i->add_custom_message_handler(i->ctx,a,animator,a->object,5404);
 return i->add_string_message_handler&&i->add_string_message_handler(i->ctx,a,animator,a->object,5403);
}
MarvelComponentStatus marvel_original_character_animation_binding(const MarvelCharacterAnimationBindingOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){
 static const unsigned getters[]={5077,5079,5081,5087,5089,5085,5097,5099,5101,5103,5107,5109,5111,5113,5115,5117};
 MarvelOriginalAnimatorRef equipment;unsigned n;
 if(!o||!a||!a->object||!a->source_visit||!o->owns_phase||!o->owns_phase(c,a,0x194,0x2e4))return NS;
 for(n=0;n<sizeof(getters)/sizeof(getters[0]);++n)if(!bind(o,c,a,getters[n],n==0))return INC;
 if(!o->equipment_field||!o->equipment_field(c,a,&equipment))return INC;
 if(!equipment)return DONE;
 return add_handler(o,c,a,false)&&add_handler(o,c,a,true)?DONE:INC;
}
#undef NS
#undef INC
#undef DONE
