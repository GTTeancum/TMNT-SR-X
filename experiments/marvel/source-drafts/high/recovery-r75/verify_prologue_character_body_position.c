/* Standalone source setter arithmetic fixture, not physical root/map. */
#include "marvel_prologue_character_body_domain.c"
#include <assert.h>
#include <stdio.h>
int main(void){
 Character c={0};MarvelStage01NativeCommonActor a={.character=&c,.body_present=true};
 c.obj.pos=(Vec3){7,8,9};c.colIsStill=true;
 assert(!body_position_store(NULL,(Vec3){0,0,0}));
 assert(body_position_store(&a,(Vec3){FLT_TRUE_MIN,0,0}));
 assert(!a.body_invalid_quadrant&&a.body_position.x==FLT_TRUE_MIN&&c.pendingBodyPos.x==FLT_TRUE_MIN);
 assert(c.hasPendingBodyPos&&!c.colIsStill&&c.stalePos.x==7&&c.obj.pos.x==7);
 assert(displacement_store_after_body(&a,(Vec3){FLT_TRUE_MIN,0,0})&&!a.body_invalid_quadrant);
 assert(!displacement_store_after_body(&a,(Vec3){1,0,0}));
 assert(body_position_store(&a,(Vec3){0,0,10})&&!a.body_invalid_quadrant);
 assert(body_position_store(&a,(Vec3){FLT_TRUE_MIN*2,0,10})&&a.body_invalid_quadrant);
 assert(displacement_store_after_body(&a,(Vec3){FLT_TRUE_MIN*2,0,10})&&a.body_invalid_quadrant);
 assert(!body_position_store(&a,(Vec3){NAN,0,0}));
 a.body_present=false;assert(!body_position_store(&a,(Vec3){0,0,0}));
 puts("source setter/alias arithmetic fixture PASS; no collision manager/map/body admission");
 return 0;
}
