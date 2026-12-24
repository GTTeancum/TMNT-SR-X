#include "marvel_product_multidash_owner.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#define T(n) "ParisSerializer." #n "ReadWriter"
static bool fail(MarvelProductMultiDashOwner*d){if(d)d->failed=true;return false;}
static bool live(const MarvelProductMultiDashOwner*d){return d&&d->prepared&&!d->failed&&d->tree&&d->tree->live&&!d->tree->failed&&d->network&&d->ops&&d->ops->owns_actual_context(d->ops->ctx,d->context,d->tree);}
static MarvelNativeMenuControl*named(MarvelProductMultiDashOwner*d,const char*n,const char*type){
 MarvelNativeMenuControl*r=0;for(size_t i=0;i<d->tree->count;i++)if(marvel_cooked_string_equals(d->tree->node[i].source->base.name,n)){
   if(r||!marvel_cooked_string_equals(d->tree->node[i].source->base.reader_name,type))return 0;r=d->tree->node+i;}return r;
}
static bool hide(MarvelProductMultiDashOwner*d,const char*n,const char*t){MarvelNativeMenuControl*r=named(d,n,t);if(!r)return false;r->visible=false;return true;}
static MarvelProductDashItem*add(MarvelProductMultiDashOwner*d,MarvelNativeMenuControl*c,const char*loc,unsigned ordinal,bool notification){
 if(!c||!loc||d->count>=16||*d->serial==UINT64_MAX)return 0;MarvelProductDashItem*r=d->items+d->count++;
 *r=(MarvelProductDashItem){.id=++*d->serial,.control=c->id,.loc=loc,.source_index=ordinal,.notification=notification};return r;
}
static bool status(MarvelProductMultiDashOwner*d){
 bool connected;if(!live(d)||!marvel_product_local_network_connected(d->network,&connected)||connected||d->network->current_state!=0||d->network->invites)return fail(d);
 /* Actual source not Connected, not Creating, not Joining. Exact Offline
  * LocID and uppercase Case=2, clears OverrideString; invite count0 hides. */
 if(!d->ops->set_button_status(d->ops->ctx,d->online->id,2,d->online_status[0],""))return fail(d);
 d->invite_icon->visible=false;return true;
}
bool marvel_product_multidash_init(MarvelProductMultiDashOwner*d,const MarvelProductMultiDashOwnerOps*o,MarvelProductLocalNetwork*n,uint64_t context,MarvelNativeMenuTree*t,uint64_t*serial){
 if(!d||d->prepared||d->failed||!o||!n||!context||!t||!t->live||!t->typed||!serial||!marvel_cooked_string_equals(t->typed->key,"Menu\\Project\\MultiplayerDash")||
    !o->owns_actual_context||!o->owns_base_menu_init||!o->setup_button_style||!o->read_actual_network_settings||!o->set_override||!o->set_button_status||
    !o->menu_context_reset||!o->read_actual_edit_value||!o->set_actual_edit_value||!o->read_actual_frame_rect||!o->set_actual_position||
    !o->set_active_buttons_none||!o->clear_menu_focus||!o->read_freeze_context||!o->menu_context_tick_closed||!o->read_actual_popup_visible||
    !o->owns_original_dlc_focus||!o->owns_actual_derived_visit)return false;
 *d=(MarvelProductMultiDashOwner){.ops=o,.network=n,.context=context,.tree=t,.serial=serial,.prepared=true};
 if(!live(d)||!o->owns_base_menu_init(o->ctx,context,t)||!o->setup_button_style(o->ctx,context))return fail(d);
 /* Original GameLobbySelectionItem.PreloadAssets checked literal ret.
  * Real MenuContext already added exact 13 source state delegates. */
 d->source_state_delegates=13;
 d->dash=named(d,"Dash",T(AnimatedObjectControl));d->fade=named(d,"GrayFade",T(AnimatedObjectControl));d->online=named(d,"OnlineState",T(ButtonControl));d->invite_icon=named(d,"InviteNotif",T(AnimatedObjectControl));
 d->players=named(d,"PlayerList",T(GameSelectionMenuControl));d->main=named(d,"MainMenu",T(GameSelectionMenuControl));d->lobby=named(d,"LobbyMode",T(GameSelectionMenuControl));d->share=named(d,"GameShareMode",T(GameSelectionMenuControl));
 d->input=named(d,"LobbyCodeInput",T(TextEditControl));
 if(!d->dash||!d->fade||!d->online||!d->invite_icon||!d->players||!d->main||!d->lobby||!d->share||!d->input||
    !hide(d,"ButtonRefresh",T(ButtonControl))||!hide(d,"MainMenuToolTip",T(GroupControl))||!named(d,"MainMenuTip",T(DialogControl))||!hide(d,"GameShareMode",T(GameSelectionMenuControl)))return fail(d);
 if(!add(d,d->share,"mnuGameShareLocal",0,false)||!add(d,d->share,"mnuGameShareOnline",1,false))return fail(d);
 if(!named(d,"GameList",T(GameSelectionMenuControl))||!hide(d,"Searching",T(AnimatedObjectControl))||!named(d,"NoGamesFound",T(MenuTextControl))||
    !hide(d,"FriendsList",T(GameSelectionMenuControl))||!named(d,"NoFriends",T(MenuTextControl))||!named(d,"StatusMessage",T(MenuTextControl))||
    !named(d,"InviteList",T(GameSelectionMenuControl))||!hide(d,"NoInvites",T(MenuTextControl)))return fail(d);
 for(unsigned i=0;i<5;i++){char name[16];snprintf(name,sizeof name,"Code%u",i);MarvelNativeMenuControl*c=named(d,name,T(MenuTextControl));if(!c||!o->set_override(o->ctx,c->id,"-"))return fail(d);}
 if(!hide(d,"LobbyCodeInput",T(TextEditControl))||!hide(d,"LobbyCodeInputGroup",T(GroupControl))||
    !named(d,"LobbyCodeArrows",T(AnimatedObjectControl))||!hide(d,"LobbyCode",T(MenuTextControl))||!hide(d,"LoginMode",T(GameSelectionMenuControl))||
    !named(d,"LoginModeDesc",T(DialogControl)))return fail(d);
 const char*report[]={"mnuNetworkReportReasonCheating","mnuNetworkReportReasonExploiting","mnuNetworkReportReasonOffensiveProfile","mnuNetworkReportReasonScamming","mnuNetworkReportReasonSpamming","mnuNetworkReportReasonOther"};
 for(unsigned i=0;i<6;i++)d->report_reason[d->report_count++]=report[i];
 bool supported,crossplay,lobbycode,platform;char lobby_start;
 if(!o->read_actual_network_settings(o->ctx,&supported,&crossplay,&lobbycode,&platform,&lobby_start)||!supported||!platform||lobby_start!='A')return fail(d);
 /* Original source platform supports crossplay and NetworkManagerBase
  * IsSupported return true even when actual Epic backend unavailable.
  * These are menu properties, not connectivity or auth. */
 const char*main[]={"mnuOnlineModeCreateLobby","mnuInvites","mnuOnlineModeJoinFriends","mnuOnlineModeJoinWithLobbyCode","mnuOnlineModeQuickJoin","","mnuOnlineModeLinkEpicAccount","mnuOnlineModeLoginOut"};
 for(unsigned i=0;i<8;i++){MarvelProductDashItem*r=add(d,d->main,main[i],i,i==1);if(!r)return fail(d);if(i==5){r->option=true;r->choice[0]="mnuCrossPlayOn";r->choice[1]="mnuCrossPlayOff";r->value=!crossplay;r->callback=1;}}
 const char*mode[]={"mnuOnlineModePublic","mnuOnlineModeFriends","mnuOnlineModePrivate"};
 for(unsigned i=0;i<3;i++)if(!add(d,d->lobby,mode[i],i,false))return fail(d);
 MarvelProductDashItem*c=add(d,d->lobby,"",3,false);if(!c)return fail(d);
 c->option=true;c->choice[0]="mnuLobbyCodeOn";c->choice[1]="mnuLobbyCodeOff";c->value=!lobbycode;c->callback=2;
 d->dash->visible=d->fade->visible=false;
 const char*states[]={"mnuNetStateOffline","mnuNetStateOnline","mnuNetStateJoining","mnuNetStateCreatingGame"};
 for(unsigned i=0;i<4;i++)d->online_status[d->status_count++]=states[i];
 MarvelProductDashItem*invite=add(d,d->players,"mnuInvite",0,false),*disconnect=add(d,d->players,"mnuDisconnect",1,false);
 if(!invite||!disconnect)return fail(d);invite->select_callback=disconnect->select_callback=true;invite->callback=3;disconnect->callback=4;
 d->disabled=!supported;d->initialized=true;return d->count==16;
}
bool marvel_product_multidash_reset(MarvelProductMultiDashOwner*d,float h){
 if(!live(d)||!d->initialized||d->reset||!isfinite(h)||h<=9||!d->ops->menu_context_reset(d->ops->ctx,d->context,d->tree))return fail(d);
 const char*value=0;bool supported,crossplay,lobbycodes,plat;char start;int32_t width=0;
 if(!d->ops->read_actual_edit_value(d->ops->ctx,d->input->id,&value)||!value||strcmp(value,"AAAAA")||
    !d->ops->read_actual_network_settings(d->ops->ctx,&supported,&crossplay,&lobbycodes,&plat,&start)||start!='A'||
    !d->ops->read_actual_frame_rect(d->ops->ctx,d->dash->id,&width)||width<=0)return fail(d);
 /* Original TextEdit.Reset min5 actual source alphanumeric[0]='A';
  * source MultiDash.Reset removes first and inserts platform range start. */
 memcpy(d->lobby_value,value,5);d->lobby_value[0]=start;d->lobby_value[5]=0;
 if(!d->ops->set_actual_edit_value(d->ops->ctx,d->input->id,d->lobby_value)||
    !d->ops->set_actual_position(d->ops->ctx,d->dash->id,-(float)width,0,0)||!status(d)||
    !d->ops->set_actual_position(d->ops->ctx,d->online->id,d->online->x,h-9,d->online->z))return fail(d);
 d->dash->x=-(float)width;d->dash->y=d->dash->z=0;d->online->y=h-9;
 d->state=0; /* source FSM.SetState(0) then StateHidden entry */
 if(d->need_save_settings||!d->ops->set_active_buttons_none(d->ops->ctx,d->context)||!d->ops->clear_menu_focus(d->ops->ctx,d->context))return fail(d);
 d->dash->visible=d->fade->visible=false;d->visible=false;d->reset=true;return true;
}
bool marvel_product_multidash_owns(const MarvelProductMultiDashOwner*d){return live(d)&&d->initialized&&d->reset&&d->count==16&&d->report_count==6&&d->status_count==4&&d->source_state_delegates==13&&!d->disabled;}
bool marvel_product_multidash_disable_game_creation(MarvelProductMultiDashOwner*d,bool value){if(!marvel_product_multidash_owns(d))return fail(d);d->disable_game_creation=value;return true;}
bool marvel_product_multidash_tick_closed(MarvelProductMultiDashOwner*d,uint64_t visit,float dt){
 bool freeze,closed=false,popup;
 if(!marvel_product_multidash_owns(d)||!visit||visit<=d->last_visit||!isfinite(dt)||dt<0||
    !d->ops->owns_actual_derived_visit(d->ops->ctx,visit,dt)||!d->ops->read_freeze_context(d->ops->ctx,&freeze))return fail(d);
 d->last_visit=visit;if(freeze)return true;
 if(d->visible||d->state!=0||!d->ops->menu_context_tick_closed(d->ops->ctx,d->context,dt,&closed)||!closed||!status(d)||
    !d->ops->read_actual_popup_visible(d->ops->ctx,&popup))return fail(d);
 d->popup_was_visible=popup;return true;
}
bool marvel_product_multidash_render_closed(MarvelProductMultiDashOwner*d){
 bool focus;return marvel_product_multidash_owns(d)&&!d->visible&&d->state==0&&d->ops->owns_original_dlc_focus(d->ops->ctx,&focus);
}
