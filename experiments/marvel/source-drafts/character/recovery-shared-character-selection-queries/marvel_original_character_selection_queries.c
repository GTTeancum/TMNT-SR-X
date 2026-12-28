#include "marvel_original_character_selection_queries.h"
static bool panel_owns(const MarvelSelectionPanelQueryOps*o,void*c,const MarvelSelectionPanelCall*a,MarvelSelectionPanelMethod m){return o&&a&&a->panel&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
static bool in_state(const MarvelSelectionPanelQueryOps*o,void*c,const MarvelSelectionPanelCall*a,uint8_t state,bool*out){MarvelOriginalAnimatorRef r;MarvelOriginalFSMCall v={0};return o->fsm&&o->fsm_field&&o->fsm_field(c,a,&r)&&r&&o->fsm_visit&&o->fsm_visit(c,a,r,&v)&&v.fsm==r&&v.source_visit&&v.source_visit!=a->source_visit&&marvel_original_fsm_is_in_state(o->fsm,&v,state,out);}
bool marvel_original_selection_panel_get_player(const MarvelSelectionPanelQueryOps*o,void*c,const MarvelSelectionPanelCall*a,MarvelOriginalAnimatorRef*out){MarvelOriginalAnimatorRef r;if(!out||!panel_owns(o,c,a,MARVEL_PANEL_GET_PLAYER)||!o->player_info_field||!o->player_info_field(c,a,&r))return false;*out=r;return true;}
bool marvel_original_selection_panel_valid_player(const MarvelSelectionPanelQueryOps*o,void*c,const MarvelSelectionPanelCall*a,MarvelOriginalAnimatorRef player,bool*out){if(!out||!panel_owns(o,c,a,MARVEL_PANEL_VALID_PLAYER))return false;*out=player!=0;return true;}
bool marvel_original_selection_panel_query(const MarvelSelectionPanelQueryOps*o,void*c,const MarvelSelectionPanelCall*a,MarvelSelectionPanelMethod m,bool*out){bool value;MarvelOriginalAnimatorRef player;MarvelSelectionPanelCall child={0};
 if(!out||m==MARVEL_PANEL_GET_PLAYER||m==MARVEL_PANEL_VALID_PLAYER||!panel_owns(o,c,a,m))return false;
 switch(m){
 case MARVEL_PANEL_GAME_OVER:if(!in_state(o,c,a,4,&value))return false;break;
 case MARVEL_PANEL_GAME_OVER_OR_CONTINUE:if(!in_state(o,c,a,4,&value))return false;if(!value&&!in_state(o,c,a,5,&value))return false;break;
 case MARVEL_PANEL_CONTINUE_IGNORED:if(!in_state(o,c,a,7,&value))return false;break;
 case MARVEL_PANEL_SELECTING_CHARACTER:if(!in_state(o,c,a,1,&value))return false;break;
 case MARVEL_PANEL_SELECTING_PALETTE:value=false;break;
 case MARVEL_PANEL_READY:if(!in_state(o,c,a,3,&value))return false;break;
 case MARVEL_PANEL_WAITING:if(!in_state(o,c,a,0,&value))return false;break;
 case MARVEL_PANEL_OFF:
  if(!o->player_info_field||!o->player_info_field(c,a,&player)||!o->panel_visit||!o->panel_visit(c,a,MARVEL_PANEL_VALID_PLAYER,&child)||child.panel!=a->panel||!child.source_visit||child.source_visit==a->source_visit||!marvel_original_selection_panel_valid_player(o,c,&child,player,&value))return false;
  value=!value;break;
 default:return false;
 }
 *out=value;return true;
}
static bool panels(const MarvelSelectionContainerQueryOps*o,void*c,const MarvelSelectionContainerCall*a,MarvelOriginalAnimatorRef*r){return o->panels_field&&o->panels_field(c,a,r)&&*r;}
static bool len(const MarvelSelectionContainerQueryOps*o,void*c,const MarvelSelectionContainerCall*a,MarvelOriginalAnimatorRef r,int32_t*n){return o->array_length&&o->array_length(c,a,r,n)&&*n>=0;}
static bool panel_at(const MarvelSelectionContainerQueryOps*o,void*c,const MarvelSelectionContainerCall*a,MarvelOriginalAnimatorRef array,int32_t index,MarvelSelectionPanelMethod m,MarvelSelectionPanelCall*v){MarvelOriginalAnimatorRef r;*v=(MarvelSelectionPanelCall){0};return o->panel&&o->array_item&&o->array_item(c,a,array,index,&r)&&r&&o->panel_visit&&o->panel_visit(c,a,r,m,v)&&v->panel==r&&v->source_visit&&v->source_visit!=a->source_visit;}
bool marvel_original_selection_container_query(const MarvelSelectionContainerQueryOps*o,void*c,const MarvelSelectionContainerCall*a,MarvelSelectionContainerMethod m,uint8_t index,bool*out){
 MarvelOriginalAnimatorRef array,player;MarvelSelectionPanelCall child={0};int32_t i=0,n;bool r;MarvelSelectionPanelMethod method;
 if(!o||!a||!a->container||!a->source_visit||!out||!o->owns_body||!o->owns_body(c,a,m))return false;
 if(m==MARVEL_SELECTION_PLAYER_READY||m==MARVEL_SELECTION_PLAYER_SELECTING){method=m==MARVEL_SELECTION_PLAYER_READY?MARVEL_PANEL_READY:MARVEL_PANEL_SELECTING_CHARACTER;if(!panels(o,c,a,&array)||!panel_at(o,c,a,array,index,method,&child)||!marvel_original_selection_panel_query(o->panel,c,&child,method,&r))return false;*out=r;return true;}
 if(m==MARVEL_SELECTION_EVERYONE_READY){
  for(;;){
   if(!panels(o,c,a,&array)||!len(o,c,a,array,&n))return false;
   if(i>=n){*out=true;return true;}
   if(!panels(o,c,a,&array)||!panel_at(o,c,a,array,i,MARVEL_PANEL_GET_PLAYER,&child)||!marvel_original_selection_panel_get_player(o->panel,c,&child,&player))return false;
   if(player){if(!panels(o,c,a,&array)||!panel_at(o,c,a,array,i,MARVEL_PANEL_READY,&child)||!marvel_original_selection_panel_query(o->panel,c,&child,MARVEL_PANEL_READY,&r))return false;if(!r){*out=false;return true;}}
   ++i;
  }
 }
 if(m==MARVEL_SELECTION_ANY_SELECTING){
  if(!panels(o,c,a,&array))return false;
  for(;;){if(!len(o,c,a,array,&n))return false;if(i>=n){*out=false;return true;}if(!panel_at(o,c,a,array,i,MARVEL_PANEL_SELECTING_CHARACTER,&child)||!marvel_original_selection_panel_query(o->panel,c,&child,MARVEL_PANEL_SELECTING_CHARACTER,&r))return false;if(r){*out=true;return true;}++i;}
 }
 return false;
}
