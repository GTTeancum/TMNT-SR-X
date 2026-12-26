#include "marvel_original_main_selection_logic.h"
#include <assert.h>
#include <stdio.h>
int main(void){
 MarvelOriginalSelectionFlags main[6]={{0},{0},{0},{0},{1,0},{0}},story[2]={{0,1},{0,0}};
 MarvelOriginalSelectionPlan p;
 /* Original ResetSelection backing0 requests0, one source allowed row. */
 assert(marvel_original_main_selection_plan(main,6,6,0,0,0,&p)&&p.result==0&&p.selected_count==1&&p.base_count==1&&p.base[0]==0);
 /* Original Story fresh Continue genuinely disabled: source recursive
  * setter visits0 then1. This is an internal default cursor, not input. */
 assert(marvel_original_main_selection_plan(story,2,7,0,0,0,&p)&&p.result==1&&p.selected_count==2&&p.selected[0]==0&&p.selected[1]==1&&p.base_count==0);
 assert(marvel_original_main_selection_plan(story,2,7,0,0,1,&p)&&p.result==1&&p.selected_count==1);
 assert(marvel_original_main_selection_plan(main,6,6,3,0,4,&p)&&p.result==5&&p.selected_count==2&&p.selected[0]==4&&p.selected[1]==5);
 assert(marvel_original_main_selection_plan(main,6,6,5,0,6,&p)&&p.result==0);
 assert(marvel_original_main_selection_plan(main,6,6,0,0,-1,&p)&&p.result==5);
 MarvelOriginalSelectionFlags none[2]={{1,0},{0,1}};
 assert(marvel_original_main_selection_plan(none,2,7,0,0,0,&p)&&p.result==0&&p.selected_count==1);
 assert(!marvel_original_main_selection_plan(NULL,0,0,0,0,0,&p));
 assert(!marvel_original_main_selection_plan(main,6,6,6,0,0,&p));
 assert(!marvel_original_main_selection_plan(main,6,6,0,-1,0,&p));
 assert(!marvel_original_main_selection_plan(main,6,6,0,0,7,&p));
 assert(!marvel_original_main_selection_plan(main,6,0,0,0,0,&p));
 puts("original Main/Story selection setter source plan 7 positive /5 negative PASS");
}
