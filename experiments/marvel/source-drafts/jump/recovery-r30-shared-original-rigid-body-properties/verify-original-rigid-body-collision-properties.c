#include "marvel_original_rigid_body_collision_properties.h"
#include <assert.h>
#include <stdio.h>
typedef struct { unsigned claims,reads,writes; bool denied,fail; int32_t n[3]; bool b[2]; } F;
static bool claim(void *p,MOOriginalRigidBodyRef r) { F*f=p; ++f->claims; return r==14&&!f->denied; }
static int ni(MOOriginalRigidBodyField k) { switch(k){case MO_RB_COLLISION_TYPE:return 0;case MO_RB_COLLISION_MASK:return 1;case MO_RB_COLLIDE_WITH_TILES:return 2;default:assert(0);return -1;} }
static int bi(MOOriginalRigidBodyField k) { assert(k==MO_RB_COLLIDE_WITH_BOUNDARY_X||k==MO_RB_COLLIDE_WITH_BOUNDARY_Y);return k==MO_RB_COLLIDE_WITH_BOUNDARY_Y; }
static bool rn(void*p,MOOriginalRigidBodyRef r,MOOriginalRigidBodyField k,int32_t*v){F*f=p;assert(r==14);++f->reads;*v=f->n[ni(k)];return !f->fail;}
static bool wn(void*p,MOOriginalRigidBodyRef r,MOOriginalRigidBodyField k,int32_t v){F*f=p;assert(r==14);++f->writes;if(f->fail)return false;f->n[ni(k)]=v;return true;}
static bool rb(void*p,MOOriginalRigidBodyRef r,MOOriginalRigidBodyField k,bool*v){F*f=p;assert(r==14);++f->reads;*v=f->b[bi(k)];return !f->fail;}
static bool wb(void*p,MOOriginalRigidBodyRef r,MOOriginalRigidBodyField k,bool v){F*f=p;assert(r==14);++f->writes;if(f->fail)return false;f->b[bi(k)]=v;return true;}
int main(void){F f={0};MOOriginalRigidBodyCollisionOps o={&f,claim,rn,wn,rb,wb};int32_t n=99;bool b=false;
#define SET(name,v) assert(mo_original_rigid_body_set_##name(&o,14,v))
#define GET(name,out,v) do {assert(mo_original_rigid_body_get_##name(&o,14,&out));assert(out==(v));}while(0)
 SET(collision_type,-123);SET(collision_mask,INT32_MIN);SET(collide_with_tiles,INT32_MAX);SET(collide_with_boundary_x,true);SET(collide_with_boundary_y,false);
 assert(f.claims==5&&f.writes==5&&f.reads==0);GET(collision_type,n,-123);GET(collision_mask,n,INT32_MIN);GET(collide_with_tiles,n,INT32_MAX);GET(collide_with_boundary_x,b,true);GET(collide_with_boundary_y,b,false);assert(f.claims==10&&f.writes==5&&f.reads==5);
 f.n[1]=31;GET(collision_mask,n,31);SET(collide_with_boundary_y,true);assert(f.b[0]&&f.b[1]&&f.n[0]==-123&&f.n[2]==INT32_MAX);
 f.denied=true;n=44;assert(!mo_original_rigid_body_get_collision_type(&o,14,&n)&&n==44);assert(!mo_original_rigid_body_set_collision_mask(&o,14,8));assert(f.n[1]==31&&f.reads==6&&f.writes==6);f.denied=false;
 assert(!mo_original_rigid_body_set_collision_mask(&o,0,9));assert(!mo_original_rigid_body_set_collision_mask(&o,15,9));assert(!mo_original_rigid_body_get_collision_mask(&o,14,0));assert(f.reads==6&&f.writes==6);
 f.fail=true;assert(!mo_original_rigid_body_get_collision_mask(&o,14,&n)&&n==44);assert(!mo_original_rigid_body_set_collision_mask(&o,14,99)&&f.n[1]==31);assert(!mo_original_rigid_body_get_collide_with_boundary_x(&o,14,&b)&&!b);assert(!mo_original_rigid_body_set_collide_with_boundary_y(&o,14,false)&&f.b[1]);
 f.fail=false;o.write_i32=0;o.read_bool=0;assert(!mo_original_rigid_body_set_collision_type(&o,14,4));assert(!mo_original_rigid_body_get_collide_with_boundary_x(&o,14,&b));assert(f.n[0]==-123&&f.reads==8&&f.writes==8);
 puts("PASS original RigidBody collision logical property methods; abstract field owner only");return 0; }
