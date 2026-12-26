/* Host observation predicates only; no actual Popup, input injection,
 * legal action, result callback invocation or file writer. */
#include "marvel_product_eula_popup_native.h"
#include <assert.h>
#include <stdio.h>
#define NEG(field,value) do {MarvelProductPopupCallbackObservation x=o;x.field=(value);assert(!marvel_product_popup_callback_observation_matches(&x,&a,&raw));++neg;}while(0)
int main(void){
 unsigned neg=0,pos=0;
 MarvelSourceMenuButtonSample a={.visit=72,.controller=8,.attachment_generation=3,.scan_epoch=9,.current=1,.connected=true,.previous_connected=true};
 TmnxOriginalPadSample raw={.attachment_generation=3,.scan_epoch=9,.instance=2,.port=1,.current={.buttons=1},.previous_attached=true,.attached=true};
 MarvelProductPopupCallbackObservation o={.popup=1,.prepare_receipt=2,.context=3,.save=4,.controller=8,.player=5,.join=6,.item=7,.visit=72,.frame=70,.result=32,.selection=0,.source=a,.physical=raw};
 assert(marvel_product_popup_callback_observation_matches(&o,&a,&raw));++pos;
 NEG(popup,0);NEG(prepare_receipt,0);NEG(context,0);NEG(save,0);NEG(controller,0);NEG(player,0);NEG(join,0);NEG(item,0);NEG(visit,0);NEG(frame,0);
 NEG(selection,1);NEG(selection,2);NEG(result,1);NEG(result,8);NEG(result,0);
 NEG(source.visit,73);NEG(source.scan_epoch,10);NEG(source.controller,9);NEG(source.attachment_generation,4);
 NEG(source.swap_accept_cancel,true);NEG(source.previous_connected,false);NEG(source.connected,false);
 NEG(physical.instance,-1);NEG(physical.port,5);NEG(physical.attached,false);NEG(physical.current.axis[0],33);NEG(physical.scan_epoch,10);
 o.result=1;o.selection=1;o.item=11;assert(marvel_product_popup_callback_observation_matches(&o,&a,&raw));++pos;
 o.source.current=a.current=o.physical.current.buttons=raw.current.buttons=2;o.result=8;
 assert(marvel_product_popup_callback_observation_matches(&o,&a,&raw));++pos;
 o.selection=0;o.item=7;assert(marvel_product_popup_callback_observation_matches(&o,&a,&raw));++pos;
 o.result=32;assert(!marvel_product_popup_callback_observation_matches(&o,&a,&raw));++neg;
 o.result=8;o.source.previous=a.previous=o.physical.previous.buttons=raw.previous.buttons=2;
 assert(!marvel_product_popup_callback_observation_matches(&o,&a,&raw));++neg;
 printf("Host read-only Popup callback observation %u+/%u- PASS (no native input or legal write)\n",pos,neg);
}
