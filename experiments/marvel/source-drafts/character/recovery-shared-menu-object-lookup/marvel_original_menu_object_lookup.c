#include "marvel_original_menu_object_lookup.h"
static bool own(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,unsigned m){return o&&a&&a->object&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
static bool visit(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef r,unsigned request,bool virt,MarvelOriginalAnimatedObjectCall*v){unsigned resolved=0;*v=(MarvelOriginalAnimatedObjectCall){0};return r&&o->child_visit&&o->child_visit(c,a,r,request,virt,&resolved,v)&&resolved==request&&v->object==r&&v->source_visit&&v->source_visit!=a->source_visit;}
bool marvel_original_menu_lookup_get_ref(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,unsigned m,MarvelOriginalAnimatorRef*out){MarvelOriginalAnimatorRef r;if(!out||(m!=14003&&m!=14010&&m!=9408&&m!=9430)||!own(o,c,a,m)||!o->ref_field||!o->ref_field(c,a,m,&r))return false;*out=r;return true;}
bool marvel_original_game_menu_get_just_switched_focus(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,bool*out){bool b;if(!out||!own(o,c,a,14007)||!o->bool_field||!o->bool_field(c,a,14007,&b))return false;*out=b;return true;}
static bool scan(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef list,bool menu_list,MarvelOriginalAnimatorRef name,MarvelOriginalAnimatorRef*out){MarvelOriginalAnimatorRef e=0,r=0,item,actual_name,found;MarvelOriginalAnimatedObjectCall v;bool more,equal,ok=false;
 if(!list||!o->get_enumerator||!o->dispose||!o->get_enumerator(c,a,list,menu_list,&e)||!e)return false;
 for(;;){
  if(!o->move_next||!o->move_next(c,a,e,&more))break;
  if(!more){ok=true;break;}
  if(!o->current||!o->current(c,a,e,&item)||!item||!visit(o,c,a,item,9408,true,&v)||!marvel_original_menu_lookup_get_ref(o,c,&v,9408,&actual_name)||!o->string_equal||!o->string_equal(c,a,actual_name,name,&equal))break;
  if(equal){if(!menu_list&&(!o->cast_menu_object||!o->cast_menu_object(c,a,item)))break;r=item;ok=true;break;}
  if(menu_list){if(!visit(o,c,a,item,9559,true,&v)||!marvel_original_game_object_get_child_object(o,c,&v,name,&found)||!o->cast_menu_object||!o->cast_menu_object(c,a,found))break;}
  else{if(!visit(o,c,a,a->object,9560,false,&v)||!marvel_original_game_object_get_child_object_from(o,c,&v,item,name,&found))break;}
  if(found){r=found;ok=true;break;}
 }
 if(!o->dispose(c,a,e)||!ok)return false;
 *out=r;return true;
}
bool marvel_original_game_object_get_child_object_from(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef parent,MarvelOriginalAnimatorRef name,MarvelOriginalAnimatorRef*out){MarvelOriginalAnimatedObjectCall v;MarvelOriginalAnimatorRef list;if(!out||!own(o,c,a,9560)||!visit(o,c,a,parent,9430,true,&v)||!marvel_original_menu_lookup_get_ref(o,c,&v,9430,&list))return false;return scan(o,c,a,list,false,name,out);}
bool marvel_original_game_object_get_child_object(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef name,MarvelOriginalAnimatorRef*out){MarvelOriginalAnimatedObjectCall v;if(!out||!own(o,c,a,9559)||!visit(o,c,a,a->object,9560,false,&v))return false;return marvel_original_game_object_get_child_object_from(o,c,&v,a->object,name,out);}
bool marvel_original_game_menu_get_object_by_name(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef name,MarvelOriginalAnimatorRef*out){MarvelOriginalAnimatedObjectCall v;MarvelOriginalAnimatorRef list;if(!out||!own(o,c,a,14029)||!visit(o,c,a,a->object,14010,false,&v)||!marvel_original_menu_lookup_get_ref(o,c,&v,14010,&list))return false;return scan(o,c,a,list,true,name,out);}
bool marvel_original_submenu_get_object_by_name(const MarvelMenuLookupOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelOriginalAnimatorRef name,MarvelOriginalAnimatorRef*out){MarvelOriginalAnimatedObjectCall v;MarvelOriginalAnimatorRef menu,list;if(!out||!own(o,c,a,14414)||!o->submenu_menu_field||!o->submenu_menu_field(c,a,&menu))return false;if(!menu){*out=0;return true;}if(!o->submenu_menu_field(c,a,&menu)||!visit(o,c,a,menu,14010,true,&v)||!marvel_original_menu_lookup_get_ref(o,c,&v,14010,&list))return false;return scan(o,c,a,list,true,name,out);}
