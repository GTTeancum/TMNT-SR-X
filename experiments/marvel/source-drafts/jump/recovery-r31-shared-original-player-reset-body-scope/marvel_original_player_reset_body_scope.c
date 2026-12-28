#include "marvel_original_player_reset_body_scope.h"
static bool owns(const MOOriginalPlayerResetBodyScopeOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p,unsigned il)
{return o&&a&&p&&o->shared&&o->owns_reset_phase&&o->owns_reset_phase(o->shared->ctx,a,p,il);}
static bool body_get(const MOOriginalPlayerResetBodyScopeOps*o,MOJumpActor*a,MOJumpBody**b)
{*b=0;return o->shared->body_component&&o->shared->body_component(o->shared->ctx,a,b);}
static bool body_ref(const MOOriginalPlayerResetBodyScopeOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p,unsigned il,unsigned method,MOOriginalRigidBodyRef*r)
{
 MOJumpBody*b;*r=0;
 return body_get(o,a,&b)&&b&&o->claim_body_ref&&o->claim_body_ref(o->shared->ctx,a,p,b,il,method,r)&&*r;
}
bool mo_original_player_reset_collision_fields(const MOOriginalPlayerResetBodyScopeOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p)
{
 if(!owns(o,a,p,0x018a))return false;
 MOJumpBody*b;MOOriginalRigidBodyRef r;
 if(!body_get(o,a,&b))return false;
 if(!b)return true;
 return body_ref(o,a,p,0x0199,13603,&r)&&mo_original_rigid_body_set_collision_type(o->rigid,r,2)&&
 body_ref(o,a,p,0x01a5,13605,&r)&&mo_original_rigid_body_set_collision_mask(o->rigid,r,1)&&
 body_ref(o,a,p,0x01b5,13615,&r)&&mo_original_rigid_body_set_collide_with_tiles(o->rigid,r,65533);
}
bool mo_original_player_reset_boundary_x(const MOOriginalPlayerResetBodyScopeOps*o,MOJumpActor*a,const MOPlayerResetOccurrence*p)
{
 MOOriginalRigidBodyRef r;
 return owns(o,a,p,0x0258)&&body_ref(o,a,p,0x025f,13619,&r)&&mo_original_rigid_body_set_collide_with_boundary_x(o->rigid,r,true);
}
