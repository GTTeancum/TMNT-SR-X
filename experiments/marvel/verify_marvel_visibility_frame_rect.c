/* Host unit check of exact source ParisMath.TransformBox unit transform
 * branch. Numeric geometry fixture only, no admitted actual scene. */
#include "marvel_original_animated_visibility.h"
#include <assert.h>
#include <stdio.h>
static void expect(Rect r,int x,int y,int w,int h){assert(r.x==x&&r.y==y&&r.w==w&&r.h==h);}
int main(void)
{
    TanmHeader hdr={.animCount=1,.frameCount=2};
    TanmAnim clip={.firstFrame=0,.frameCount=2};
    TanmFrame frames[2]={{.rectX=-12,.rectY=-25,.rectW=20,.rectH=32},{.rectX=3,.rectY=4,.rectW=0,.rectH=10}};
    AnimSet s={.hdr=&hdr,.anims=&clip,.frames=frames};Animator a={.set=&s,.anim=0,.frame=0};Rect r;
    Vec3 p={100.9f,82.5f,13.75f};
    assert(marvel_original_visibility_frame_rect(&a,p,false,false,1,0,&r));expect(r,88,43,20,32);
    assert(marvel_original_visibility_frame_rect(&a,p,true,true,1,0,&r));expect(r,92,61,20,32);
    a.frame=1;assert(marvel_original_visibility_frame_rect(&a,p,true,true,1,0,&r));expect(r,3,4,0,10);
    a.frame=2;assert(marvel_original_visibility_frame_rect(&a,p,true,true,1,0,&r));expect(r,100,68,20,20);
    assert(!marvel_original_visibility_frame_rect(&a,p,true,true,2,0,&r));
    puts("PASS exact unit frame rectangle truncation, source horizontal/vertical flip, empty-width unchanged and absent-frame branch.");
}
