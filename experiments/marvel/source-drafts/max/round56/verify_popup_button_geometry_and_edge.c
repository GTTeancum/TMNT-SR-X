#include "marvel_product_popup_button_display.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
/* Pure source helper fixture only. The input records here are deliberately
 * not actual physical Xemu HID samples and cannot trigger a source modal. */
int main(void){
 MarvelCookedEngineUISettings settings={.button_offset={6,1},.button_text_offset={3,2}};
 float origin[2]={471,261},tw[2]={36,26},th[2]={11,11},start[2],size[2];
 MarvelOriginalActionCombo combo[2]={{.width=14,.height=13},{.width=14,.height=13}};
 assert(marvel_product_popup_button_geometry(&settings,origin,tw,th,combo,start,size));
 assert(start[0]==372&&start[1]==261&&size[0]==99&&size[1]==13);
 settings.ignore_button_size=true;
 assert(marvel_product_popup_button_geometry(&settings,origin,tw,th,combo,start,size)&&size[1]==11);
 combo[1].width=0;assert(!marvel_product_popup_button_geometry(&settings,origin,tw,th,combo,start,size));combo[1].width=14;
 tw[0]=NAN;assert(!marvel_product_popup_button_geometry(&settings,origin,tw,th,combo,start,size));
 MarvelSourceMenuButtonSample m={.visit=4,.controller=8,.attachment_generation=9,.scan_epoch=10,.connected=true,.previous_connected=true};
 TmnxOriginalPadSample p={.attached=true,.previous_attached=true,.attachment_generation=9,.scan_epoch=10,.current={.buttons=1}};
 assert(marvel_product_eula_popup_result_edge(&m,&p,true,9));
 assert(!marvel_product_eula_popup_result_edge(&m,&p,false,9));
 p.current.buttons=2;assert(marvel_product_eula_popup_result_edge(&m,&p,false,9));assert(!marvel_product_eula_popup_result_edge(&m,&p,true,9));
 p.previous.buttons=2;assert(!marvel_product_eula_popup_result_edge(&m,&p,false,9));p.previous.buttons=0;
 p.current.buttons=4;assert(!marvel_product_eula_popup_result_edge(&m,&p,true,9));
 p.current.buttons=2;p.scan_epoch=11;assert(!marvel_product_eula_popup_result_edge(&m,&p,false,9));p.scan_epoch=10;
 p.attachment_generation=5;assert(!marvel_product_eula_popup_result_edge(&m,&p,false,9));p.attachment_generation=9;
 p.attached=false;assert(!marvel_product_eula_popup_result_edge(&m,&p,false,9));p.attached=true;
 m.swap_accept_cancel=true;assert(!marvel_product_eula_popup_result_edge(&m,&p,false,9));m.swap_accept_cancel=false;
 m.connected=false;assert(!marvel_product_eula_popup_result_edge(&m,&p,false,9));
 puts("source Popup ButtonDisplay geometry helpers and physical edge refusal fixture PASS (not actual input or acceptance)");
}
