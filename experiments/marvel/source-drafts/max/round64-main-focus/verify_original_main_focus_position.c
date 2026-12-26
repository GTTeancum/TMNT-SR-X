#include "marvel_original_main_focus_position.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void){
 MarvelOriginalMainFocusPosition x={0};
 /* Actual MainMenuSelection authored Offset(0,24), ArrowOffset(0,-5),
  * CursorOffset(-106,-6), MaxShownItems6. Synthetic local position only
  * for pure branch arithmetic, no source action or live control. */
 const float o[2]={0,24},a[2]={0,-5},c[2]={-106,-6},p[2]={200,100};
 bool visible[]={0,0,0,0,0,0};
 assert(marvel_original_main_focus_position(visible,6,0,2,6,o,a,c,p,&x));
 assert(x.items[0][1]==0&&x.items[2][1]==48&&x.items[5][1]==120&&x.arrow_down[1]==149&&x.arrow_up[1]==-5&&x.cursor[0]==94&&x.cursor[1]==142);
 /* Source hidden row before BasePosition consumes interval; hidden
  * rows at/after base do not consume. Position always assigned first. */
 bool hidden[]={1,0,1,0,0,0};
 assert(marvel_original_main_focus_position(hidden,6,1,3,6,o,a,c,p,&x));
 assert(x.items[0][1]==-24&&x.items[1][1]==0&&x.items[2][1]==24&&x.items[3][1]==24&&x.items[4][1]==48&&x.cursor[1]==118);
 assert(marvel_original_main_focus_position(visible,2,0,1,0,o,a,c,p,&x));
 assert(x.arrow_down[1]==53&&x.cursor[1]==118);
 assert(!marvel_original_main_focus_position(visible,0,0,0,6,o,a,c,p,&x));
 assert(!marvel_original_main_focus_position(visible,6,-1,0,6,o,a,c,p,&x));
 assert(!marvel_original_main_focus_position(visible,6,6,0,6,o,a,c,p,&x));
 assert(!marvel_original_main_focus_position(visible,6,0,-1,6,o,a,c,p,&x));
 assert(!marvel_original_main_focus_position(visible,6,0,6,6,o,a,c,p,&x));
 assert(!marvel_original_main_focus_position(visible,6,0,0,31,o,a,c,p,&x));
 float bad[2]={NAN,0};
 assert(!marvel_original_main_focus_position(visible,6,0,0,6,bad,a,c,p,&x));
 assert(!marvel_original_main_focus_position(NULL,6,0,0,6,o,a,c,p,&x));
 puts("original Main Focus non-dropdown geometry 3 positive /8 negative UBSan PASS");
}
