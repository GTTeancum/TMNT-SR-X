/* Host observation arithmetic only; NEVER calls a real Popup, input,
 * acceptance setter, save writer, or callback. */
#include "marvel_product_eula_popup_native.h"
#include <assert.h>
#include <stdio.h>
#define NEG(field,value) do { MarvelProductEulaInputEvidence t=e;t.field=(value);assert(!marvel_product_eula_popup_accept_evidence_matches(&t,&source,&raw)); ++negative; } while(0)
int main(void) {
 unsigned negative=0;
 /* Isolated ordinary metadata fixture, no native input publication. */
 MarvelSourceMenuButtonSample source={.visit=103,.controller=22,.attachment_generation=9,.scan_epoch=27,.current=1,.connected=true,.previous_connected=true};
 TmnxOriginalPadSample raw={.attachment_generation=9,.scan_epoch=27,.instance=3,.port=1,.current={.buttons=1},.previous_attached=true,.attached=true};
 MarvelProductEulaInputEvidence e={.popup=1,.prepare_receipt=2,.save=3,.player=4,.join=5,.controller=22,.context=7,.item=8,
 .ticket=41,.generation=42,.show_visit=100,.draw_visit=101,.draw_outer=90,.draw_before_frame=12,.completed_frame=14,.completed_outer=90,.result_outer=91,.completed_checksum=17,.completed_pixels=129600,.seat=0,.source=source,.physical=raw};
 assert(marvel_product_eula_popup_accept_evidence_matches(&e,&source,&raw));
 NEG(popup,0);NEG(prepare_receipt,0);NEG(save,0);NEG(player,0);NEG(join,0);NEG(controller,0);NEG(context,0);NEG(item,0);
 NEG(ticket,0);NEG(generation,0);NEG(show_visit,0);NEG(show_visit,102);NEG(draw_outer,0);NEG(draw_outer,89);NEG(completed_outer,0);NEG(completed_outer,91);NEG(result_outer,90);NEG(completed_pixels,0);NEG(completed_pixels,129599);NEG(seat,4);NEG(shown_selection,1);NEG(draw_visit,0);NEG(draw_visit,103);NEG(completed_frame,12);NEG(completed_frame,0);
 NEG(source.scan_epoch,28);NEG(source.attachment_generation,10);NEG(source.visit,104);NEG(source.controller,23);
 NEG(source.previous,1);NEG(source.current,2);NEG(source.previous_connected,false);NEG(source.connected,false);NEG(source.swap_accept_cancel,true);
 NEG(physical.instance,-1);NEG(physical.port,0);NEG(physical.attached,false);NEG(physical.previous_attached,false);NEG(physical.previous.buttons,1);
 NEG(physical.current.buttons,2);NEG(physical.current.axis[0],100);NEG(physical.scan_epoch,28);NEG(physical.attachment_generation,11);
 /* Independent forged source/raw consistency fails, even with both
  * caller observations internally equal. */
 MarvelProductEulaInputEvidence t=e;t.source.current=2;
 assert(!marvel_product_eula_popup_accept_evidence_matches(&t,&t.source,&t.physical));++negative;
 t=e;t.source.current=t.physical.current.buttons=2;
 assert(!marvel_product_eula_popup_accept_evidence_matches(&t,&t.source,&t.physical));++negative;
 t=e;t.source.previous=t.physical.previous.buttons=1;
 assert(!marvel_product_eula_popup_accept_evidence_matches(&t,&t.source,&t.physical));++negative;
 t=e;t.source.current|=0x10000;
 assert(marvel_product_eula_popup_accept_evidence_matches(&t,&t.source,&t.physical));
 printf("readonly observation consistency 2/%u negatives PASS; no popup/input/consent/save\n",negative);
 return 0;
}
