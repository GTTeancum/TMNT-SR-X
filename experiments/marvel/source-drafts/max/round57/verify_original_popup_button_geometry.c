#include "marvel_product_popup_button_display.h"
#include <assert.h>
#include <stdio.h>
/* Exact independently measured original English PommeTilt source metrics
 * and source MCBT A/B authored dimensions (not padded native extent).
 * Pure layout calculation, no physical input or guest draw. */
int main(void){
 MarvelCookedEngineUISettings s={.resolution={480,270},.button_offset={7,4},.button_icon_offset={2,0},.button_text_offset={0,0},.vertical_center=true,.ignore_button_size=false,.button_text_case=2};
 const float origin[2]={471,261},width[2]={48,29},height[2]={8,8};
 const MarvelOriginalActionCombo combo[2]={{.count=1,.width=26,.height=30},{.count=1,.width=26,.height=30}};
 float start[2],size[2];
 assert(marvel_product_popup_button_geometry(&s,origin,width,height,combo,start,size));
 assert(start[0]==335&&start[1]==261&&size[0]==136&&size[1]==30);
 puts("actual source Popup English ButtonDisplay operands (PommeTilt and A/B) geometry 335,261 136x30 PASS; host only");
 return 0;
}
