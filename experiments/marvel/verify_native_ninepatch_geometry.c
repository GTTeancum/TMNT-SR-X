#include "marvel_native_ninepatch.h"
#include <assert.h>
#include <stdio.h>
#include <math.h>
typedef struct Cells {MarvelNinePatchCell cells[9];size_t n;} Cells;
static bool visit(void*u,const MarvelNinePatchCell*c){Cells*a=u;assert(a->n<9);a->cells[a->n++]=*c;return true;}
int main(void){
 /* Actual original decoded Popup source Warning and Info, Cursor fields.
  * Native file/source pixel extent independently verified by texture owner. */
 MarvelNinePatchSource popup={.left=16,.right=16,.top=8,.bottom=14,.size={0,0,264,128},.stretch_middle=true};
 Cells a={0};assert(marvel_native_ninepatch_cells(24,24,&popup,visit,&a)&&a.n==9);
 const MarvelNinePatchCell*center=a.cells+4;
 assert(center->source_x==16&&center->source_w==-8&&center->source_h==2&&center->dest_w==232&&center->dest_h==106&&!center->wrapped);
 MarvelPointClampSpan spans[3];size_t n;
 assert(marvel_native_point_clamp_spans(24,16,-8,16,232,spans,&n)&&n==1);
 assert(spans[0].source0==16&&spans[0].source1==8&&spans[0].dest0==16&&spans[0].dest1==248);
 MarvelNinePatchSource cursor={.left=24,.right=24,.top=999,.bottom=0,.size={0,0,120,22},.stretch_middle=true};
 a.n=0;assert(marvel_native_ninepatch_cells(56,26,&cursor,visit,&a)&&a.n==3);
 assert(a.cells[0].source_h==999&&a.cells[0].dest_h==999);
 assert(marvel_native_point_clamp_spans(26,0,999,0,999,spans,&n)&&n==2);
 assert(spans[0].dest0==0&&fabsf(spans[0].dest1-26)<.001f&&spans[1].source0==25.5f&&spans[1].source1==25.5f);
 /* Host standard nextafterf is real (nxdk guest stub is not): exact
  * independent IEEE predecessor comparison for reached source extent. */
 assert(spans[0].source1==nextafterf(26.0f,0.0f));
 for(size_t extent=1;extent<=4096;extent*=2){
  assert(marvel_native_point_clamp_spans(extent,0,(float)extent,0,(float)extent,spans,&n)&&n==1);
  assert(spans[0].source1==nextafterf((float)extent,0.0f));
 }
 printf("Actual Popup source signed center -8x2 ->232x106; oversized Cursor source top999 preserved and PointClamp original bottom edge, no native draw claim\n");
 return 0;
}
