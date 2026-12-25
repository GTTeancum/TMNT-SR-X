#include "marvel_product_native_startinit_services.h"
#include <string.h>
#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <SDL_timer.h>
static bool live(const MarvelProductNativeStartInitServices*s){return s&&s->prepared&&!s->failed&&s->globals&&s->globals->constructed&&!s->globals->failed&&s->source->owns_actual_application(s->source->ctx,s->globals->generation);}
static bool fail(MarvelProductNativeStartInitServices*s){if(s)s->failed=true;return false;}
static bool current(const MarvelProductNativeStartInitServices*s,MarvelSourceGlobalBootStep v){return live(s)&&marvel_product_global_services_step_current(s->globals,v);}
static bool equal(MarvelCookedBytes a,MarvelCookedBytes b){if(!a.data||!b.data||a.size!=b.size)return false;for(size_t i=0;i<a.size;i++){unsigned x=a.data[i],y=b.data[i];if(x=='/')x='\\';if(y=='/')y='\\';if(x!=y)return false;}return true;}
static bool allocate(MarvelProductNativeStartInitServices*s,uint64_t*out){if(!out||*out||!marvel_product_global_services_identity_begin(s->globals))return false;bool ok=*s->globals->serial<UINT64_MAX;if(ok)*out=++*s->globals->serial;return marvel_product_global_services_identity_end(s->globals)&&ok;}
static unsigned debug_kind(MarvelSourceGlobalBootStep v){switch(v){case MARVEL_GLOBAL_DEBUG_LEVEL_MENU:return 0;case MARVEL_GLOBAL_DEBUG_SAVE_MENU:return 1;case MARVEL_GLOBAL_DEBUG_NETWORK_MENU:return 2;case MARVEL_GLOBAL_CHEAT_MENU:return 3;default:return 99;}}
static bool debug_step(const MarvelProductNativeStartInitServices*s){return live(s)&&s->globals->step_live&&debug_kind(s->globals->current)<4&&s->debug_inflight>=1&&s->debug_inflight<=4;}
bool marvel_product_native_startinit_global_load(const MarvelProductNativeStartInitServices*s,MarvelCookedBytes key){
 if(!live(s))return false;
 if(current(s,MARVEL_GLOBAL_LOC_INIT)){
  const MarvelOriginalLocOwner*l=&s->globals->frontend->loc;
  if(l->loaded>=MARVEL_ORIGINAL_LANGUAGE_COUNT)return false;
  const char*actual=marvel_original_loc_languages[l->loaded].source_key;
  return actual&&equal((MarvelCookedBytes){(const uint8_t*)actual,strlen(actual)},key);
 }
 return equal(s->cursor_key,key)&&((current(s,MARVEL_GLOBAL_CURSOR)&&s->cursor_requested)||debug_step(s));
}
bool marvel_product_native_startinit_route(void*u,const MarvelProductContentContext*c,MarvelCookedBytes key,MarvelProductFrontendLoadRoute*out){
 MarvelProductNativeStartInitServices*s=u;MarvelProductContextSnapshot snapshot={0};uint64_t names=0;
 if(!out||!c||!c->global||c->context||c->manager!=s->overlays->global_content.manager||!marvel_product_native_startinit_global_load(s,key)||
 !marvel_product_context_state_read(&s->process->source_context_state,&snapshot)||snapshot.context||snapshot.handed_off||
 !marvel_product_source_preloaded_names_owns(s->globals->source_singletons,&names)||!names)return false;
 *out=(MarvelProductFrontendLoadRoute){.uses_default_overload=true,.force_global=snapshot.use_global_content,.use_global=snapshot.use_global_content,.preloaded_names_present=true};return true;
}
bool marvel_product_native_startinit_native_load(void*u,const MarvelProductAnimatorSource*a,bool paged){
 MarvelProductNativeStartInitServices*s=u;return paged&&a&&a->owner.global&&!a->owner.context&&a->owner.manager==s->overlays->global_content.manager&&marvel_product_native_startinit_global_load(s,a->key);
}
bool marvel_product_native_startinit_cursor_visit(void*u,uint64_t renderer,MarvelCookedBytes key){
 MarvelProductNativeStartInitServices*s=u;if(!current(s,MARVEL_GLOBAL_CURSOR)||s->cursor_requested||renderer!=s->provider->platform->renderer||!equal(key,s->cursor_key))return false;s->cursor_requested=true;return true;
}
static bool unexpected_gate(void*u,const Animator*a,bool*out){(void)u;(void)a;(void)out;return false;}
static bool unexpected_event(void*u,const Animator*a,const AnimSet*set,uint32_t kind,int32_t type,const char*text){(void)u;(void)a;(void)set;(void)kind;(void)type;(void)text;return false;}
static bool empty_messages(MarvelProductNativeStartInitServices*s,const MarvelFrontendAnimLease*l,const Animator*a){
 if(!live(s)||!l||!a||!l->view||a->set!=l->view||!a->set->hdr||a->set->hdr->version!=4||a->set->hdr->msgCount||!marvel_product_frontend_anim_owns(s->globals->frontend,s->cursor_key,l))return false;
 for(size_t i=0;i<a->set->hdr->frameCount;i++)if(a->set->frames[i].msgCount)return false;return true;
}
const AnimMarvelMessageOps *marvel_product_native_startinit_cursor_messages(void*u,const Animator*a){
 MarvelProductNativeStartInitServices*s=u;return current(s,MARVEL_GLOBAL_CURSOR)&&s->cursor_requested&&a==&s->provider->cursor&&empty_messages(s,&s->provider->cursor_lease,a)?&s->empty_message_ops:NULL;
}
bool marvel_product_native_startinit_language_change(void*u,int index){
 /* Actual later user option mutation is outside current no-input boot.
  * Loc.Init initial source path reads actual native OS locale directly. */
 (void)u;(void)index;return false;
}
bool marvel_product_native_startinit_set_japanese(void*u,bool value){
 MarvelProductNativeStartInitServices*s=u;MarvelOriginalLocOwner*l=&s->globals->frontend->loc;
 if(!current(s,MARVEL_GLOBAL_LOC_INIT)||!s->core->early->loc_ctor||s->core->early->loc!=l||!s->core->input->input_initialized||
 !l->selecting||l->notifying||l->initialized||l->loaded!=13||l->selected<0||l->selected>=13||value!=(l->selected==2)||!l->selection_serial||s->loc_serial)return false;
 s->core->input->japanese=value;s->loc_serial=l->selection_serial;return true;
}
bool marvel_product_native_startinit_owns_language_notice(void*u){
 MarvelProductNativeStartInitServices*s=u;int i=-1;uint64_t serial=0;MarvelProductFrontendContentOwner*f=s->globals->frontend;
 return current(s,MARVEL_GLOBAL_LOC_INIT)&&marvel_original_loc_notification_current(&f->loc,&f->loc_ops,&i,&serial)&&serial==s->loc_serial&&s->core->input->japanese==(i==2);
}
bool marvel_product_native_startinit_language_notice(void*u){
 MarvelProductNativeStartInitServices*s=u;return marvel_product_native_startinit_owns_language_notice(s)&&marvel_original_product_messages_language_changed0(s->messages);
}
static bool debug_actual_step(void*u,MarvelSourceGlobalBootStep v){return current(u,v);}
static bool debug_resolution(void*u,int32_t*w,int32_t*h){
 MarvelProductNativeStartInitServices*s=u;if(!live(s)||!w||!h)return false;float x=s->globals->data->engine.logical_resolution[0],y=s->globals->data->engine.logical_resolution[1];if(x<=0||y<=0||(double)x>INT32_MAX||(double)y>INT32_MAX)return false;*w=(int32_t)x;*h=(int32_t)y;return true;
}
static bool debug_font(void*u,uint64_t*out){
 MarvelProductNativeStartInitServices*s=u;MarvelProductFrontendContentOwner*f=s->globals->frontend;
 if(!live(s)||!out||!s->globals->step_live||debug_kind(s->globals->current)>=4||f->fonts_ready||f->fonts.manager.prepared_count)return false;
 /* Original Renderer._debugFont is CLR null until later original
  * Renderer.LoadFonts/AddGameFont("Fonts\\DebugSettings") returns. */
 *out=0;return true;
}
static bool debug_language(void*u,size_t i,const char**out,size_t*n){
 MarvelProductNativeStartInitServices*s=u;MarvelProductFrontendContentOwner*f=s->globals->frontend;
 if(!live(s)||!out||!n||i>=13||!marvel_product_frontend_loc_owns(f,f->loc_receipt))return false;
 *out=marvel_original_loc_languages[i].name;*n=13;return *out!=NULL;
}
static bool source_debug_ctor(MarvelProductNativeStartInitServices*s,unsigned i){
 if(i>=4||!live(s))return false;MarvelProductNativeDebugRow*r=s->debug_rows+i;
 if(r->constructed)return true;
 if(s->debug_inflight||!allocate(s,&r->selection))return false;
 /* Original derived Debug/Cheat constructor first creates actual
  * SelectionMenuControl with original EngineSettings.GameCursor path,
  * four empty native logical Animator stores except this actual cursor.
  * Source GameMenu constructor follows this field initializer. */
 s->debug_inflight=i+1;bool ok=marvel_product_frontend_anim_acquire(s->globals->frontend,s->cursor_key,(MarvelCookedBytes){0},0,&r->cursor_lease);
 if(ok){animatorInit(&r->cursor,r->cursor_lease.view);ok=empty_messages(s,&r->cursor_lease,&r->cursor)&&animatorBindMarvelMessages(&r->cursor,&s->empty_message_ops)&&animatorRequireMarvelClip(&r->cursor,0);}
 if(ok){r->cursor.audioOff=true;animatorSetData(&r->cursor,r->cursor_lease.view);r->cursor.audioOff=false;r->cursor.visible=false;ok=!animatorMarvelMessageFault(&r->cursor);}
 s->debug_inflight=0;if(!ok||!allocate(s,&r->menu))return false;
 r->offset_y=16.f;r->constructed=true;return true;
}
static bool debug_menu(void*u,MarvelSourceGlobalBootStep v,uint64_t*m,uint64_t*sel){
 MarvelProductNativeStartInitServices*s=u;unsigned i=debug_kind(v);if(!m||!sel||i>=4||!current(s,v)||!source_debug_ctor(s,i))return false;*m=s->debug_rows[i].menu;*sel=s->debug_rows[i].selection;return true;
}
static bool debug_set_font(void*u,uint64_t m,uint64_t heading,uint64_t main){
 MarvelProductNativeStartInitServices*s=u;if(!live(s)||heading||main)return false;
 unsigned i=debug_kind(s->globals->current);if(i>=4||s->debug_rows[i].menu!=m)return false;MarvelProductNativeDebugRow*r=s->debug_rows+i;
 r->heading_font=heading;r->main_font=main;
 /* Actual DebugLevelSelect.Init first source CheatManager.GetSingleton
  * occurs immediately after actual two DebugFont property assignments,
  * before IsCheatDebugEnabled literal false and any level enumeration.
  * Retain that same actual early CheatManager constructor for later Init. */
 return i!=0||source_debug_ctor(s,3);
}
static bool lower(char c){return c>='a'&&c<='z';}
static bool append_char(char*out,size_t cap,size_t*n,char c){if(*n+1>=cap)return false;out[(*n)++]=c;out[*n]=0;return true;}
static bool split_camel(const char*in,char*out,size_t cap){
 /* Exact original two Regex.Replace passes over ordinary ASCII source
  * identifiers: (nonlower)(nonlower lower), then (lower)(nonlower). */
 char tmp[96]={0};size_t n=0,m=0,l=strlen(in);for(size_t i=0;i<l;){
  if(i+2<l&&!lower(in[i])&&!lower(in[i+1])&&lower(in[i+2])){
   if(!append_char(tmp,sizeof tmp,&n,in[i])||!append_char(tmp,sizeof tmp,&n,' ')||!append_char(tmp,sizeof tmp,&n,in[i+1])||!append_char(tmp,sizeof tmp,&n,in[i+2]))return false;i+=3;
  }else if(!append_char(tmp,sizeof tmp,&n,in[i++]))return false;
 }
 for(size_t i=0;i<n;){if(i+1<n&&lower(tmp[i])&&!lower(tmp[i+1])){
  if(!append_char(out,cap,&m,tmp[i])||!append_char(out,cap,&m,' ')||!append_char(out,cap,&m,tmp[i+1]))return false;i+=2;
 }else if(!append_char(out,cap,&m,tmp[i++]))return false;}
 return true;
}
static const char*pretty(int32_t k,char letter[2]){
 if((k>=48&&k<=57)||(k>=65&&k<=90)){letter[0]=(char)k;letter[1]=0;return letter;}
 switch(k){case 8:return "Back";case 19:return "Pause";case 32:return "Space";case 119:return "F8";case 121:return "F10";case 122:return "F11";case 145:return "Scroll";case 160:case 161:return "Shift";case 162:case 163:return "Ctrl";case 164:case 165:return "Alt";case 187:return "OemPlus";case 189:return "OemMinus";default:return NULL;}
}
static bool cheat_add(void*u,uint64_t selected,const MarvelOriginalCheatSpec*spec,uint64_t*out){
 MarvelProductNativeStartInitServices*s=u;if(!live(s)||!spec||!out||selected!=s->debug_rows[3].selection||s->cheat_count>=62||spec->id!=s->cheat_count||!s->debug_rows[3].constructed||
 !(current(s,MARVEL_GLOBAL_CHEAT_MENU)||current(s,MARVEL_GLOBAL_PARIS_CHEATS)))return false;
 MarvelProductNativeCheatRow*q=s->cheats+s->cheat_count;char label[2];if(!split_camel(spec->internal_name,q->name,sizeof q->name)||!allocate(s,&q->identity))return false;
 q->source=spec;size_t n=strlen(q->name);memcpy(q->display,q->name,n+1);
 if(spec->key_count){if(snprintf(q->display+n,sizeof q->display-n," (")!=2)return false;n+=2;
  for(unsigned i=0;i<spec->key_count;i++){const char*k=pretty(spec->keys[i],label);if(!k)return false;int z=snprintf(q->display+n,sizeof q->display-n,"%s%s",k,i+1==spec->key_count?")":"+");if(z<0||(size_t)z>=sizeof q->display-n)return false;n+=(size_t)z;}
 }
 ++s->cheat_count;
 /* Original AddCheat uses actual source SelectionItem ctor, appends
  * current list and RefreshPositioning; all unhidden authored entries
  * begin BasePosition0 and advance by actual source Offset. */
 for(unsigned i=0;i<s->cheat_count;i++){s->cheats[i].x=0;s->cheats[i].y=s->debug_rows[3].offset_y*i;}
 *out=q->identity;return true;
}
static bool cheat_owns(void*u,uint64_t selected,uint64_t id,const MarvelOriginalCheatSpec*spec,int32_t*out){
 MarvelProductNativeStartInitServices*s=u;if(!live(s)||!spec||!out||spec->id>=s->cheat_count||selected!=s->debug_rows[3].selection)return false;
 MarvelProductNativeCheatRow*q=s->cheats+spec->id;if(q->source!=spec||q->identity!=id||!q->name[0]||!q->display[0])return false;*out=q->value;return true;
}
static bool debug_selection(void*u,const MarvelProductDebugSelection*m){
 MarvelProductNativeStartInitServices*s=u;unsigned i=debug_kind(s->globals->current);if(!live(s)||!m||i>=4)return false;
 MarvelProductNativeDebugRow*r=s->debug_rows+i;if(!r->constructed||r->initialized||r->menu!=m->menu||r->selection!=m->selection||m->heading_font||m->main_font||!empty_messages(s,&r->cursor_lease,&r->cursor))return false;
 /* Actual source GameMenu.Focus, Position2D, Offset, MaxShownItems,
  * Add(selection,-1), then source GameMenu.Init and Selection.Init.
  * Analogous original empty OffCursor/scroll Animator.Init has no data. */
 r->focus=r->selection;r->x=m->x;r->y=m->y;r->offset_y=m->offset_y;r->max_shown=m->max_shown;r->added=true;
 r->cursor.visible=true;r->cursor.audioOff=false;r->cursor.reversed=false;r->initialized=true;return true;
}
static bool debug_selection_owns(void*u,const MarvelProductDebugSelection*m,bool*visible){
 MarvelProductNativeStartInitServices*s=u;if(!live(s)||!m||!visible)return false;
 for(unsigned i=0;i<4;i++){MarvelProductNativeDebugRow*r=s->debug_rows+i;
  if(r->menu==m->menu&&r->selection==m->selection&&r->initialized&&r->added&&r->focus==r->selection&&r->heading_font==m->heading_font&&r->main_font==m->main_font&&r->x==m->x&&r->y==m->y&&r->offset_y==m->offset_y&&r->max_shown==m->max_shown&&empty_messages(s,&r->cursor_lease,&r->cursor)){*visible=r->visible;return true;}
 }return false;
}
static bool timer(void*u,uint64_t start,uint64_t frequency){MarvelProductNativeStartInitServices*s=u;return live(s)&&start&&frequency&&frequency==SDL_GetPerformanceFrequency()&&SDL_GetPerformanceCounter()>=start;}
bool marvel_product_native_startinit_debug_tick(void*u,float dt){
 MarvelProductNativeStartInitServices*s=u;
 if(!live(s)||!s->source->owns_actual_debug_tick(s->source->ctx,dt)||!marvel_product_debug_owns(s->debug)||!isfinite(dt)||dt<0)return false;
 /* Retail source hidden: level source reads already-owned CheatManager
  * IsCheatDebugEnabled false; Save editor clears WantsToExit only if
  * true; MultiDash debug InputLobbyCode hidden resets code to empty;
  * CheatManager.Tick immediately returns. No key/device or network input. */
 s->debug_save_wants_exit=false;s->lobby_code[0]=0;++s->debug_ticks;return true;
}
bool marvel_product_native_startinit_animation_singleton(void*u,uint64_t*out){
 MarvelProductNativeStartInitServices*s=u;if(!out||!current(s,MARVEL_GLOBAL_ANIMATION_MESSAGE_INIT))return false;
 if(!s->animation_id){s->animation_lock=SDL_CreateMutex();if(!s->animation_lock||!allocate(s,&s->animation_id))return fail(s);}
 *out=s->animation_id;return true;
}
static bool anim_init(void*u,uint64_t id){MarvelProductNativeStartInitServices*s=u;return current(s,MARVEL_GLOBAL_ANIMATION_MESSAGE_INIT)&&id&&id==s->animation_id&&s->animation_lock;}
static bool factory_register(void*u,uint64_t id,const MarvelProductAnimationMessageClass*c,uint64_t*out){
 MarvelProductNativeStartInitServices*s=u;if(!anim_init(s,id)||!c||c->source_type<0||c->source_type>=8||!out||!allocate(s,&s->animation_factory[c->source_type]))return false;s->animation_class[c->source_type]=c;*out=s->animation_factory[c->source_type];return true;
}
static bool factory_owns(void*u,uint64_t id,const MarvelProductAnimationMessageClass*c,uint64_t v){MarvelProductNativeStartInitServices*s=u;return live(s)&&id==s->animation_id&&c&&c->source_type>=0&&c->source_type<8&&s->animation_class[c->source_type]==c&&v&&s->animation_factory[c->source_type]==v;}
static bool cache_lock(void*u,uint64_t id){MarvelProductNativeStartInitServices*s=u;return live(s)&&id==s->animation_id&&s->animation_lock&&!SDL_LockMutex(s->animation_lock);}
static bool cache_unlock(void*u,uint64_t id){MarvelProductNativeStartInitServices*s=u;return s&&id==s->animation_id&&s->animation_lock&&!SDL_UnlockMutex(s->animation_lock);}
static bool parse(void*u,uint64_t id,const MarvelProductAnimationMessageClass*c,uint64_t f,const char*v,void**out){MarvelProductNativeStartInitServices*s=u;return factory_owns(s,id,c,f)&&s->source->parse_actual_animation_message&&s->source->parse_actual_animation_message(s->source->ctx,c,v,out);}
static bool retain(void*u,void*v){MarvelProductNativeStartInitServices*s=u;return live(s)&&s->source->retain_actual_animation_message&&s->source->retain_actual_animation_message(s->source->ctx,v);}
static void release(void*u,void*v){MarvelProductNativeStartInitServices*s=u;if(live(s)&&s->source->release_actual_animation_message)s->source->release_actual_animation_message(s->source->ctx,v);}
bool marvel_product_native_startinit_prepare(MarvelProductNativeStartInitServices*s,const MarvelProductNativeStartInitOps*o,MarvelProductGlobalServices*g,MarvelProductProcessCtor*p,MarvelProductNativeCoreServices*c,MarvelProductGlobalProvider*provider,MarvelOriginalProductMessageSystem*m,MarvelProductNativeOverlayBoot*b,MarvelProductDebugOwner*d,MarvelProductAnimationMessageOwner*a){
 if(!s||s->prepared||!o||!o->owns_actual_application||!o->owns_actual_debug_tick||!g||!p||!c||!provider||!m||!b||!d||!a)return false;
 *s=(MarvelProductNativeStartInitServices){.source=o,.globals=g,.process=p,.core=c,.provider=provider,.messages=m,.overlays=b,.debug=d,.animation=a,.prepared=true};MarvelCookedBytes raw={0};
 if(!live(s)||!marvel_cooked_boot_engine_cursor(g->engine,&s->cursor_key,&raw)||!s->cursor_key.size)return fail(s);
 s->empty_message_ops=(AnimMarvelMessageOps){.ctx=s,.gate=unexpected_gate,.canDeliver=unexpected_event,.deliver=unexpected_event};
 s->debug_ops=(MarvelProductDebugOwnerOps){s,debug_actual_step,debug_resolution,debug_font,debug_language,debug_menu,debug_set_font,cheat_add,cheat_owns,debug_selection,debug_selection_owns,timer};
 s->animation_ops=(MarvelProductAnimationMessageOwnerOps){s,anim_init,factory_register,factory_owns,cache_lock,cache_unlock,parse,retain,release};
 return marvel_product_debug_prepare(d,&s->debug_ops);
}
