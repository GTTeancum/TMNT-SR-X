/* HOST ONLY. Pure source-reference/tail-rule and original reverse-loop
 * fixtures. No real Scene, GameObject, Stage, source callback or guest. */
#include "marvel_scene_open_list_order.h"
#include <assert.h>
#include <stdio.h>
typedef struct TailReceipt {size_t count,reads,removed;} TailReceipt;
static TailReceipt fixture(MarvelSceneOpenKey*rows,size_t count,MarvelSceneOpenKey current){
 TailReceipt r={.count=count};for(size_t k=count;k;--k){
   assert(r.count);++r.reads;
   if(marvel_scene_open_tail_remove(rows[r.count-1],current)){--r.count;++r.removed;}
 }return r;
}
int main(void){
 int a,b;MarvelSceneOpenKey A={&a,1},B={&b,2},reuse={&a,3},nil={0};
 assert(marvel_scene_open_key_equal(A,A)&&!marvel_scene_open_key_equal(A,B)&&!marvel_scene_open_key_equal(A,reuse));
 assert(marvel_scene_open_key_null(nil)&&!marvel_scene_open_key_null(A));
 assert(marvel_scene_open_tail_remove(A,A)&&marvel_scene_open_tail_remove(nil,A)&&!marvel_scene_open_tail_remove(B,A)&&!marvel_scene_open_tail_remove(reuse,A));
 MarvelSceneOpenKey rows1[]={A,B,A,nil};TailReceipt r=fixture(rows1,4,A);assert(r.count==2&&r.reads==4&&r.removed==2);
 /* Older A remains because original repeats same nonmatching B tail. */
 assert(marvel_scene_open_key_equal(rows1[0],A));
 MarvelSceneOpenKey rows2[]={A,B};r=fixture(rows2,2,A);assert(r.count==2&&r.reads==2&&!r.removed);
 MarvelSceneOpenKey rows3[]={B,A,A};r=fixture(rows3,3,A);assert(r.count==1&&r.reads==3&&r.removed==2);
 MarvelSceneOpenKey rows4[]={A,A};r=fixture(rows4,2,A);assert(!r.count&&r.reads==2&&r.removed==2);
 MarvelSceneOpenKey rows5[]={A,reuse};r=fixture(rows5,2,A);assert(r.count==2&&r.reads==2&&!r.removed);
 r=fixture(rows5,0,A);assert(!r.count&&!r.reads&&!r.removed);
 puts("HOST only: exact original #13170 repeated-last removal, six list fixtures; separate source reference lifetime, null and blocked older entry. No source scene, Active write, or guest.");
 return 0;
}
