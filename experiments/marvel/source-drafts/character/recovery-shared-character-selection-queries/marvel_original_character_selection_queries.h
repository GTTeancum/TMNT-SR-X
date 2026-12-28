#ifndef MARVEL_ORIGINAL_CHARACTER_SELECTION_QUERIES_H
#define MARVEL_ORIGINAL_CHARACTER_SELECTION_QUERIES_H
#include "marvel_original_fsm_state_requests.h"
typedef struct MarvelSelectionPanelCall {MarvelOriginalAnimatorRef panel;uint64_t source_visit;} MarvelSelectionPanelCall;
typedef enum MarvelSelectionPanelMethod {MARVEL_PANEL_GAME_OVER=1676,MARVEL_PANEL_GAME_OVER_OR_CONTINUE=1677,MARVEL_PANEL_CONTINUE_IGNORED=1678,MARVEL_PANEL_SELECTING_CHARACTER=1679,MARVEL_PANEL_SELECTING_PALETTE=1680,MARVEL_PANEL_READY=1681,MARVEL_PANEL_WAITING=1682,MARVEL_PANEL_OFF=1683,MARVEL_PANEL_GET_PLAYER=1690,MARVEL_PANEL_VALID_PLAYER=1734} MarvelSelectionPanelMethod;
typedef struct MarvelSelectionPanelQueryOps {
 const MarvelOriginalFSMStateOps *fsm;
 bool (*owns_body)(void *,const MarvelSelectionPanelCall *,MarvelSelectionPanelMethod);
 bool (*fsm_field)(void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef *);
 bool (*fsm_visit)(void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef,MarvelOriginalFSMCall *);
 bool (*player_info_field)(void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef *);
 bool (*panel_visit)(void *,const MarvelSelectionPanelCall *,MarvelSelectionPanelMethod,MarvelSelectionPanelCall *);
} MarvelSelectionPanelQueryOps;
bool marvel_original_selection_panel_query(const MarvelSelectionPanelQueryOps *,void *,const MarvelSelectionPanelCall *,MarvelSelectionPanelMethod,bool *);
bool marvel_original_selection_panel_get_player(const MarvelSelectionPanelQueryOps *,void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef *);
bool marvel_original_selection_panel_valid_player(const MarvelSelectionPanelQueryOps *,void *,const MarvelSelectionPanelCall *,MarvelOriginalAnimatorRef,bool *);
typedef struct MarvelSelectionContainerCall {MarvelOriginalAnimatorRef container;uint64_t source_visit;} MarvelSelectionContainerCall;
typedef enum MarvelSelectionContainerMethod {MARVEL_SELECTION_EVERYONE_READY=2106,MARVEL_SELECTION_PLAYER_READY=2114,MARVEL_SELECTION_PLAYER_SELECTING=2115,MARVEL_SELECTION_ANY_SELECTING=2116} MarvelSelectionContainerMethod;
typedef struct MarvelSelectionContainerQueryOps {
 const MarvelSelectionPanelQueryOps *panel;
 bool (*owns_body)(void *,const MarvelSelectionContainerCall *,MarvelSelectionContainerMethod);
 bool (*panels_field)(void *,const MarvelSelectionContainerCall *,MarvelOriginalAnimatorRef *);
 bool (*array_length)(void *,const MarvelSelectionContainerCall *,MarvelOriginalAnimatorRef,int32_t *);
 bool (*array_item)(void *,const MarvelSelectionContainerCall *,MarvelOriginalAnimatorRef,int32_t,MarvelOriginalAnimatorRef *);
 bool (*panel_visit)(void *,const MarvelSelectionContainerCall *,MarvelOriginalAnimatorRef,MarvelSelectionPanelMethod,MarvelSelectionPanelCall *);
} MarvelSelectionContainerQueryOps;
bool marvel_original_selection_container_query(const MarvelSelectionContainerQueryOps *,void *,const MarvelSelectionContainerCall *,MarvelSelectionContainerMethod,uint8_t,bool *);
#endif
