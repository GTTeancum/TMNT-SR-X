#include "marvel_product_debug_owner.h"
#include <SDL.h>
#include <string.h>
#include "marvel_original_debug_cheats.inc"
static bool fail(MarvelProductDebugOwner*d){if(d)d->failed=true;return false;}
static bool ready(const MarvelProductDebugOwner*d){return d&&d->prepared&&!d->failed&&d->ops;}
bool marvel_product_debug_prepare(MarvelProductDebugOwner*d,const MarvelProductDebugOwnerOps*o){
 if(!d||d->prepared||!o||!o->owns_actual_step||!o->read_actual_resolution||!o->read_actual_debug_font||!o->read_actual_language||
 !o->construct_actual_menu||!o->set_actual_font||!o->add_actual_cheat||!o->owns_actual_cheat||!o->init_actual_selection||
 !o->owns_actual_selection||!o->owns_actual_timer)return false;
 memset(d,0,sizeof *d);d->ops=o;d->prepared=true;return true;
}
static bool menu_ctor(MarvelProductDebugOwner*d,MarvelSourceGlobalBootStep step,unsigned i){
 const MarvelProductDebugOwnerOps*o=d->ops;MarvelProductDebugSelection*m=&d->menus[i];int32_t w=0,h=0;
 if(m->menu||!o->read_actual_resolution(o->ctx,&w,&h)||w<=0||h<=50||
 !o->construct_actual_menu(o->ctx,step,&m->menu,&m->selection)||!m->menu||!m->selection||m->menu==m->selection||
 !o->read_actual_debug_font(o->ctx,&m->heading_font)||!m->heading_font)return false;
 m->main_font=m->heading_font;m->x=18.0f;m->y=i==3?40.0f:50.0f;m->offset_y=i==1?18.0f:12.0f;
 m->max_shown=(h-(int32_t)m->y+(int32_t)m->offset_y-1)/(int32_t)m->offset_y;
 for(unsigned j=0;j<i;++j)if(m->menu==d->menus[j].menu||m->selection==d->menus[j].selection)return false;
 return o->set_actual_font(o->ctx,m->menu,m->heading_font,m->main_font);
}
static bool menu_init(MarvelProductDebugOwner*d,unsigned i){
 MarvelProductDebugSelection*m=&d->menus[i];bool visible=true;
 /* Original source DebugLevelSelect.IsCheatDebugEnabled literal false:
  * no directory enumeration, exact empty authored debug selection.
  * Init source focus, position, offset, MaxShownItems, Add(-1), GameMenu.Init. */
 if(!d->ops->init_actual_selection(d->ops->ctx,m)||!d->ops->owns_actual_selection(d->ops->ctx,m,&visible)||visible)return false;
 m->initialized=true;return true;
}
static bool add(MarvelProductDebugOwner*d,unsigned end){
 const MarvelProductDebugOwnerOps*o=d->ops;
 while(d->count<end){
  unsigned n=(unsigned)d->count;
  MarvelOriginalCheatSpec*s=&d->cheats[n];*s=original_cheats[n];if(s->id!=n)return false;
  if(s->option_kind==2){ /* actual LocManager.LanguageList copy, not a substitute list */
   size_t count=0,actual=0; const char*label=NULL;
   if(!o->read_actual_language(o->ctx,0,&label,&count)||!count||count>16||!label||!*label)return false;
   s->option_count=(unsigned)count;s->options[0]=label;
   for(size_t i=1;i<count;++i){label=NULL;if(!o->read_actual_language(o->ctx,i,&label,&actual)||actual!=count||!label||!*label)return false;s->options[i]=label;}
  }
  if(!o->add_actual_cheat(o->ctx,d->menus[3].selection,s,&d->items[n])||!d->items[n])return false;
  for(unsigned j=0;j<n;++j)if(d->items[j]==d->items[n])return false;
  int32_t value=-1;if(!o->owns_actual_cheat(o->ctx,d->menus[3].selection,d->items[n],s,&value)||value!=0)return false;
  ++d->count;
 }
 return true;
}
bool marvel_product_debug_visit(MarvelProductDebugOwner*d,MarvelSourceGlobalBootStep step){
 if(!ready(d)||!d->ops->owns_actual_step(d->ops->ctx,step))return fail(d);
 unsigned i=0;switch(step){
 case MARVEL_GLOBAL_DEBUG_LEVEL_MENU:i=0;break;
 case MARVEL_GLOBAL_DEBUG_SAVE_MENU:i=1;break;
 case MARVEL_GLOBAL_DEBUG_NETWORK_MENU:i=2;break;
 case MARVEL_GLOBAL_CHEAT_MENU:
  return d->menus[2].initialized&&d->count==0&&menu_ctor(d,step,3)&&add(d,20)&&menu_init(d,3)?true:fail(d);
 case MARVEL_GLOBAL_PARIS_CHEATS:
  return d->menus[3].initialized&&d->count==20&&add(d,62)?true:fail(d);
 case MARVEL_GLOBAL_DEBUG_STATS:
  if(d->stats_initialized||d->count!=62)return fail(d);
  d->timer_frequency=SDL_GetPerformanceFrequency();d->timer_start=SDL_GetPerformanceCounter();
  if(!d->timer_frequency||!d->ops->owns_actual_timer(d->ops->ctx,d->timer_start,d->timer_frequency))return fail(d);
  d->stats_initialized=true;return true;
 default:return fail(d);
 }
 return (!i||d->menus[i-1].initialized)&&menu_ctor(d,step,i)&&menu_init(d,i)?true:fail(d);
}
bool marvel_product_debug_value(const MarvelProductDebugOwner*d,unsigned id,int32_t*out){
 if(!ready(d)||!out||id>=d->count||d->cheats[id].id!=id)return false;
 return d->ops->owns_actual_cheat(d->ops->ctx,d->menus[3].selection,d->items[id],&d->cheats[id],out);
}
bool marvel_product_debug_active(const MarvelProductDebugOwner*d,unsigned id,bool*out){
 int32_t value=0;if(!out||!marvel_product_debug_value(d,id,&value))return false;*out=value>0;return true;
}
bool marvel_product_debug_closed(const MarvelProductDebugOwner*d,unsigned i){
 bool visible=true;return ready(d)&&i<4&&d->menus[i].initialized&&
 d->ops->owns_actual_selection(d->ops->ctx,&d->menus[i],&visible)&&!visible;
}
bool marvel_product_debug_owns(const MarvelProductDebugOwner*d){
 if(!ready(d)||d->count!=62||!d->stats_initialized||
 !d->ops->owns_actual_timer(d->ops->ctx,d->timer_start,d->timer_frequency))return false;
 for(unsigned i=0;i<4;++i)if(!marvel_product_debug_closed(d,i))return false;
 for(unsigned i=0;i<62;++i){int32_t value;if(!marvel_product_debug_value(d,i,&value)||value!=0)return false;}
 return true;
}

bool marvel_product_debug_owns_step(const MarvelProductDebugOwner*d,MarvelSourceGlobalBootStep step,uint64_t*out){
 if(!ready(d)||!out)return false;unsigned i=0,end=0;switch(step){
 case MARVEL_GLOBAL_DEBUG_LEVEL_MENU:i=0;break;
 case MARVEL_GLOBAL_DEBUG_SAVE_MENU:i=1;break;
 case MARVEL_GLOBAL_DEBUG_NETWORK_MENU:i=2;break;
 case MARVEL_GLOBAL_CHEAT_MENU:i=3;end=20;break;
 case MARVEL_GLOBAL_PARIS_CHEATS:i=3;end=62;break;
 case MARVEL_GLOBAL_DEBUG_STATS:
  if(!d->stats_initialized||!d->timer_frequency||!d->ops->owns_actual_timer(d->ops->ctx,d->timer_start,d->timer_frequency))return false;
  *out=d->timer_start;return *out!=0;
 default:return false;
 }
 if(!marvel_product_debug_closed(d,i)||d->count<end)return false;
 for(unsigned j=0;j<end;++j){int32_t val=0;if(!marvel_product_debug_value(d,j,&val)||val)return false;}
 *out=end?d->items[end-1]:d->menus[i].menu;return *out!=0;
}
