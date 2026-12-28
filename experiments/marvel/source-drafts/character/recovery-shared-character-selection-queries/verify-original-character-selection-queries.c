#include "marvel_original_character_selection_queries.h"
#include <assert.h>
#include <stdio.h>
typedef MarvelOriginalAnimatorRef R;typedef MarvelSelectionPanelCall P;typedef MarvelSelectionContainerCall C;typedef MarvelOriginalFSMCall FS;
typedef struct F{bool ready,fsm_missing,null_panel,change_second_state;unsigned len,panels_reads,length_reads,items,panel_visits,fsm_reads,fsm_visits,player_reads,valid_visits,last_panel;R player[3],last_fsm;uint8_t state[3];}F;
static F fresh(void){F f={0};f.ready=true;f.len=3;return f;}
static unsigned panel_index(const P*a){assert(a->panel>=100&&a->panel<=102);return (unsigned)(a->panel-100);}
static bool panel_own(void*c,const P*a,MarvelSelectionPanelMethod m){F*f=c;panel_index(a);return f->ready&&a->source_visit&&((m>=1676&&m<=1683)||m==1690||m==1734);}
static bool fsm_field(void*c,const P*a,R*r){F*f=c;f->last_panel=panel_index(a);++f->fsm_reads;*r=f->fsm_missing?0:400+f->fsm_reads;f->last_fsm=*r;return true;}
static bool fsm_visit(void*c,const P*a,R r,FS*v){F*f=c;(void)a;assert(r==f->last_fsm&&r);*v=(FS){r,500+ ++f->fsm_visits};return true;}
static bool fsm_own(void*c,const FS*a,unsigned m){F*f=c;return a->fsm==f->last_fsm&&a->source_visit==500+f->fsm_visits&&m==9754;}
static bool current_state(void*c,const FS*a,uint8_t*v){F*f=c;assert(a->fsm==f->last_fsm);*v=f->change_second_state&&f->fsm_reads==2?5:f->state[f->last_panel];return true;}
static bool player(void*c,const P*a,R*r){F*f=c;*r=f->player[panel_index(a)];++f->player_reads;return true;}
static bool valid_visit(void*c,const P*a,MarvelSelectionPanelMethod m,P*v){F*f=c;assert(m==1734);*v=(P){a->panel,700+ ++f->valid_visits};return true;}
static bool container_own(void*c,const C*a,MarvelSelectionContainerMethod m){F*f=c;return f->ready&&a->container==1&&a->source_visit==10&&(m==2106||m==2114||m==2115||m==2116);}
static bool panels(void*c,const C*a,R*r){F*f=c;(void)a;*r=800+ ++f->panels_reads;return true;}
static bool length(void*c,const C*a,R r,int32_t*n){F*f=c;(void)a;assert(r==800+f->panels_reads);++f->length_reads;*n=(int32_t)f->len;return true;}
static bool item(void*c,const C*a,R r,int32_t index,R*v){F*f=c;(void)a;assert(r==800+f->panels_reads);++f->items;if(index<0||(unsigned)index>=f->len)return false;*v=f->null_panel?0:100+(unsigned)index;return true;}
static bool panel_visit(void*c,const C*a,R r,MarvelSelectionPanelMethod m,P*v){F*f=c;(void)a;assert(m==1690||m==1681||m==1679);*v=(P){r,900+ ++f->panel_visits};return true;}
static bool run_panel(F*f,MarvelSelectionPanelMethod m,bool*out){MarvelOriginalFSMConstructorOps fields={.ctx=f};MarvelOriginalFSMStateOps fs={.ctx=f,.fields=&fields,.owns_body=fsm_own,.current_state=current_state};MarvelSelectionPanelQueryOps o={&fs,panel_own,fsm_field,fsm_visit,player,valid_visit};const P a={100,10};return marvel_original_selection_panel_query(&o,f,&a,m,out);}
static bool run_get_player(F*f,R*out){MarvelSelectionPanelQueryOps o={.owns_body=panel_own,.player_info_field=player};const P a={100,10};return marvel_original_selection_panel_get_player(&o,f,&a,out);}
static bool run_container(F*f,MarvelSelectionContainerMethod m,uint8_t index,bool*out){MarvelOriginalFSMConstructorOps fields={.ctx=f};MarvelOriginalFSMStateOps fs={.ctx=f,.fields=&fields,.owns_body=fsm_own,.current_state=current_state};MarvelSelectionPanelQueryOps p={&fs,panel_own,fsm_field,fsm_visit,player,valid_visit};MarvelSelectionContainerQueryOps o={&p,container_own,panels,length,item,panel_visit};const C a={1,10};return marvel_original_selection_container_query(&o,f,&a,m,index,out);}
#define CK(x) do{assert(x);++count;}while(0)
int main(void){unsigned count=0;bool yes=false;R p=99;F f=fresh();f.state[0]=4;CK(run_panel(&f,MARVEL_PANEL_GAME_OVER,&yes)&&yes&&f.fsm_reads==1);
 f=fresh();f.state[0]=4;CK(run_panel(&f,MARVEL_PANEL_GAME_OVER_OR_CONTINUE,&yes)&&yes&&f.fsm_reads==1);
 f=fresh();f.state[0]=3;f.change_second_state=true;CK(run_panel(&f,MARVEL_PANEL_GAME_OVER_OR_CONTINUE,&yes)&&yes&&f.fsm_reads==2&&f.fsm_visits==2);
 f=fresh();f.state[0]=7;CK(run_panel(&f,MARVEL_PANEL_CONTINUE_IGNORED,&yes)&&yes);
 f=fresh();f.state[0]=1;CK(run_panel(&f,MARVEL_PANEL_SELECTING_CHARACTER,&yes)&&yes);
 f=fresh();f.state[0]=3;CK(run_panel(&f,MARVEL_PANEL_READY,&yes)&&yes);
 f=fresh();CK(run_panel(&f,MARVEL_PANEL_WAITING,&yes)&&yes);
 f=fresh();f.fsm_missing=true;yes=true;CK(run_panel(&f,MARVEL_PANEL_SELECTING_PALETTE,&yes)&&!yes&&!f.fsm_reads);
 f=fresh();CK(run_panel(&f,MARVEL_PANEL_OFF,&yes)&&yes&&f.player_reads==1&&f.valid_visits==1);
 f=fresh();f.player[0]=70;CK(run_panel(&f,MARVEL_PANEL_OFF,&yes)&&!yes&&f.player_reads==1);
 f=fresh();CK(run_get_player(&f,&p)&&!p&&f.player_reads==1);
 f=fresh();f.player[0]=71;f.player[2]=72;f.state[0]=f.state[2]=3;CK(run_container(&f,MARVEL_SELECTION_EVERYONE_READY,0,&yes)&&yes&&f.panels_reads==9&&f.length_reads==4&&f.items==5&&f.fsm_reads==2);
 f=fresh();f.player[0]=71;f.state[0]=1;CK(run_container(&f,MARVEL_SELECTION_EVERYONE_READY,0,&yes)&&!yes&&f.panels_reads==3&&f.length_reads==1&&f.items==2);
 f=fresh();f.len=0;CK(run_container(&f,MARVEL_SELECTION_EVERYONE_READY,0,&yes)&&yes&&f.panels_reads==1&&!f.items);
 f=fresh();f.state[1]=1;CK(run_container(&f,MARVEL_SELECTION_ANY_SELECTING,0,&yes)&&yes&&f.panels_reads==1&&f.length_reads==2&&f.items==2);
 f=fresh();f.state[1]=3;CK(run_container(&f,MARVEL_SELECTION_PLAYER_READY,1,&yes)&&yes&&f.panels_reads==1&&f.items==1);
 f=fresh();yes=true;CK(!run_container(&f,MARVEL_SELECTION_PLAYER_SELECTING,9,&yes)&&yes&&f.items==1&&!f.panel_visits);
 f=fresh();f.null_panel=true;yes=true;CK(!run_container(&f,MARVEL_SELECTION_EVERYONE_READY,0,&yes)&&yes&&!f.panel_visits);
 printf("PASS %u original read-only CharacterSelectionPanel/container checks\n",count);return 0;}
