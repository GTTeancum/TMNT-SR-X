#include "marvel_original_camera_target_list_lifetime.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static int list,cam,other,foreign;
static unsigned passed,refused;
#define YES(expr) do{assert(expr);++passed;}while(0)
#define NO(expr) do{MarvelOriginalCameraTargetListLifetime before=l;assert(!(expr));assert(!memcmp(&before,&l,sizeof l));++refused;}while(0)
int main(void)
{
  MarvelOriginalCameraTargetListLifetime l={0};
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,7,0,0,false));
  NO(marvel_original_camera_target_list_bind(&l,&list,&cam,7,0,9,1));
  NO(marvel_original_camera_target_list_ctor(&l,&list,&cam,0));
  YES(marvel_original_camera_target_list_ctor(&l,&list,&cam,7));
  NO(marvel_original_camera_target_list_ctor(&l,&list,&cam,7));
  NO(marvel_original_camera_target_list_clear(&l,&other,&cam,7,0,0,false));
  NO(marvel_original_camera_target_list_clear(&l,&list,&foreign,7,0,0,false));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,8,0,0,false));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,7,1,0,false));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,7,0,1,false));
  NO(marvel_original_camera_target_list_bind(&l,&list,&cam,7,0,9,1));
  YES(marvel_original_camera_target_list_clear(&l,&list,&cam,7,0,0,false));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,7,0,0,false));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,7,0,0,true));
  NO(marvel_original_camera_target_list_bind(&l,&other,&cam,7,0,9,1));
  NO(marvel_original_camera_target_list_bind(&l,&list,&cam,7,0,0,1));
  NO(marvel_original_camera_target_list_bind(&l,&list,&cam,7,0,9,2));
  YES(marvel_original_camera_target_list_bind(&l,&list,&cam,7,0,9,1));
  NO(marvel_original_camera_target_list_bind(&l,&list,&cam,7,0,10,1));
  YES(marvel_original_camera_target_list_clear(&l,&list,&cam,7,9,1,true));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,7,9,1,true));
  YES(marvel_original_camera_target_list_clear(&l,&list,&cam,7,9,1,false));
  NO(marvel_original_camera_target_list_bind(&l,&list,&cam,7,9,9,2));
  YES(marvel_original_camera_target_list_bind(&l,&list,&cam,7,9,11,2));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,7,11,2,false));
  assert(l.list==&list&&l.camera==&cam&&l.room_generation==7&&l.constructor_visits==1&&l.reset_clears==2&&l.reset_binds==2&&l.deactivate_clears==1&&l.reset_generation==11);
  l=(MarvelOriginalCameraTargetListLifetime){0};
  YES(marvel_original_camera_target_list_ctor(&l,&list,&cam,8));
  YES(marvel_original_camera_target_list_clear(&l,&list,&cam,8,0,0,true));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,8,0,0,true));
  YES(marvel_original_camera_target_list_clear(&l,&list,&cam,8,0,0,false));
  YES(marvel_original_camera_target_list_bind(&l,&list,&cam,8,0,14,1));
  YES(marvel_original_camera_target_list_clear(&l,&list,&cam,8,14,1,true));
  NO(marvel_original_camera_target_list_clear(&l,&list,&cam,8,14,1,true));
  YES(marvel_original_camera_target_list_clear(&l,&list,&cam,8,14,1,false));
  YES(marvel_original_camera_target_list_bind(&l,&list,&cam,8,14,15,2));
  assert(l.constructor_visits==1&&l.reset_clears==2&&l.reset_binds==2&&l.deactivate_clears==2&&l.reset_generation==15);
  printf("source TargetList identity/order: %u positive, %u negative\n",passed,refused);
}
