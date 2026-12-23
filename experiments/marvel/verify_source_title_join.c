/* HOST edge-rule regression only. Recorded/raw fixture values exercise the
 * source conditions; no hardware or guest event is synthesized. */
#include "marvel_stage01_native_title_join.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    TmnxOriginalPadSample p[4]={0};MarvelFrontendTitlePress r={0};
    for(unsigned i=0;i<4;++i)p[i].scan_epoch=1;
    assert(marvel_source_title_press_from_scan(p,1,&r)&&!r.pressed&&r.input_type==11);
    p[0].attached=p[0].previous_attached=true;p[0].attachment_generation=3;
    p[0].current.buttons=1u<<11;p[0].current.axis[0]=32767;
    assert(marvel_source_title_press_from_scan(p,2,&r)&&!r.pressed);
    p[0].current.buttons=1u<<0;p[0].previous.buttons=1u<<0;
    assert(marvel_source_title_press_from_scan(p,3,&r)&&!r.pressed);
    p[0].current.buttons=1u<<5;p[0].previous.buttons=0;
    p[1].attached=p[1].previous_attached=true;p[1].attachment_generation=7;p[1].current.buttons=1u<<0;
    assert(marvel_source_title_press_from_scan(p,4,&r)&&r.pressed&&r.native_seat==0&&r.input_type==0&&r.attachment_generation==3);
    p[0].current.buttons=0;
    assert(marvel_source_title_press_from_scan(p,5,&r)&&r.pressed&&r.native_seat==1&&r.input_type==1);
    p[2].scan_epoch=2;assert(!marvel_source_title_press_from_scan(p,6,&r));
    puts("HOST exact source title face/Start/Back edge, no held/Dpad/axis, first attached source seat, mixed scan rejection PASS. No native input injected or legal acceptance.");
    return 0;
}
