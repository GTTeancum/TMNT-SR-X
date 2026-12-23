#include "marvel_stage01_native_common_actor.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static void check(float dt,float v,float a,float d,float m,float expected)
{assert(fabsf(marvel_source_displacement_update_speed(dt,v,a,d,m)-expected)<.0001f);}
int main(void)
{
 /* Original UpdateSpeed exact sign/overspeed branches, no native
  * collision/selected-input test claimed. */
 check(.1f,0,100,70,20,10);
 check(.1f,15,100,70,20,20);
 check(.1f,30,100,70,20,23);
 check(.2f,30,100,70,20,20);
 check(.1f,-30,-100,70,-20,-23);
 check(.2f,-30,-100,70,-20,-20);
 check(.1f,-5,100,70,20,5);
 check(.1f,0,0,0,20,20);
 puts("source Vector3Displacement.UpdateSpeed exact signed overspeed/clamp branches PASS");
}
