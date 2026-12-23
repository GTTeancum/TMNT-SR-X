#include "marvel_stage01_native_common_actor.h"
#include <assert.h>
#include <stdio.h>
int main(void)
{
 Vec3 p,d;BodyBox box={-8,-8,16,16};Rect bounds={0,0,100,80};
 assert(marvel_source_camera_collision(box,(Vec3){5.7f,20.2f,0},(Vec3){5,20,0},0,bounds,10,2,true,true,&p,&d));
 assert(p.x==18&&d.x==13&&p.y==20.2f&&d.y==0);
 assert(marvel_source_camera_collision(box,(Vec3){99.5f,100.5f,0},(Vec3){99,100,0},0,bounds,10,2,true,true,&p,&d));
 assert(p.x==82&&d.x==-17&&p.y==86&&d.y==-14);
 /* Exact source Math.Max(0,FloorHeight), unlike previous native helper
  * which treated a negative floor as owner Z. */
 assert(marvel_source_camera_collision(box,(Vec3){50,10,20},(Vec3){50,10,20},-5,bounds,0,0,true,true,&p,&d));
 assert(p.y==10&&d.y==0);
 assert(marvel_source_camera_collision(box,(Vec3){50,10,20},(Vec3){50,10,20},32767,bounds,0,0,true,true,&p,&d));
 assert(p.y==28&&d.y==18);
 assert(marvel_source_camera_collision(box,(Vec3){50,10,20},(Vec3){50,10,20},32767,bounds,0,0,false,true,&p,&d));
 assert(p.y==10&&d.y==0);
 puts("original source RigidBody camera collision exact source bounds/negative floor/sentinel branches PASS");
}
