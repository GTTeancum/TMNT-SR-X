/* HOST explicit raw-input fixture; native production input reads actual
 * XID scans only. Never injects user/guest input or accepts legal terms. */
#include "marvel_stage01_native_boot_input.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static TmnxOriginalPadSample pads[4];static bool swapped,topology=true;
bool tmnxOriginalPadRead(unsigned seat,TmnxOriginalPadSample*out){if(seat>=4||!out)return false;*out=pads[seat];return true;}
bool tmnxOriginalPadTopology(unsigned*slots,bool*xid){*slots=4;*xid=topology;return true;}
static bool visit(void*u,MarvelSourceBootKind k,uint64_t c,uint64_t v,uint64_t scan){(void)u;return k<=MARVEL_BOOT_VIDEO&&c==7&&v==scan;}

static bool read_type(void*u,unsigned n,const TmnxOriginalPadSample*p,unsigned*type,bool*japanese){
    (void)u;assert(n==1&&p->port==4&&p->attached);*type=swapped?5:0;*japanese=false;return true;
}
static void epoch(uint64_t e){for(unsigned i=0;i<4;i++)pads[i].scan_epoch=e;}
int main(void){
    MarvelStage01NativeBootInput i={0};
    MarvelStage01NativeBootInputOps o={NULL,visit,marvel_stage01_native_boot_input_actual_xid_topology,read_type};
    assert(marvel_stage01_native_boot_input_prepare(&i,&o));bool pressed;
    for(unsigned type=0;type<=8;type++)for(unsigned j=0;j<2;j++){
        assert(marvel_source_boot_should_swap_accept(type,j,&pressed));
        assert(pressed==((j&&type>=1&&type<=3)||type>=5));
    }
    epoch(1);assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_LOGO,7,1));
    assert(marvel_stage01_native_boot_input_someone_pressed(&i,7,true,false,&pressed)&&!pressed);
    epoch(2);pads[1]=(TmnxOriginalPadSample){.attachment_generation=3,.scan_epoch=2,.instance=5,.port=4,.attached=true,
        .current={.buttons=1u<<11}};
    assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_LOGO,7,2));
    assert(marvel_stage01_native_boot_input_someone_pressed(&i,7,true,false,&pressed)&&!pressed); /* source direction ignored */
    epoch(3);pads[1].current.buttons=2;
    assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_LOGO,7,3));
    assert(marvel_stage01_native_boot_input_someone_pressed(&i,7,true,false,&pressed)&&pressed); /* raw B */
    epoch(4);pads[1].previous_attached=true;pads[1].previous.buttons=2;
    assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_LOGO,7,4));
    assert(marvel_stage01_native_boot_input_someone_pressed(&i,7,true,false,&pressed)&&!pressed); /* held */
    epoch(5);pads[1].previous.buttons=0;pads[1].current.buttons=1;swapped=true;
    assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_VIDEO,7,5));
    assert(marvel_stage01_native_boot_input_a_or_start(&i,7,&pressed)&&!pressed); /* actual source swapped A */
    epoch(6);pads[1].current.buttons=2;
    assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_VIDEO,7,6));
    assert(marvel_stage01_native_boot_input_a_or_start(&i,7,&pressed)&&pressed); /* actual swapped B */
    epoch(7);pads[1].current.buttons=16;
    assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_VIDEO,7,7));
    assert(marvel_stage01_native_boot_input_a_or_start(&i,7,&pressed)&&pressed); /* Start independent */
    epoch(8);assert(marvel_stage01_native_boot_input_begin(&i,MARVEL_BOOT_VIDEO,7,8));
    pads[1].scan_epoch=9;assert(!marvel_stage01_native_boot_input_a_or_start(&i,7,&pressed));
    puts("PASS source raw Logo mask, held/disconnected, exact Video swapped accept then Start, stale scan rejected (HOST fixture only)");
}
