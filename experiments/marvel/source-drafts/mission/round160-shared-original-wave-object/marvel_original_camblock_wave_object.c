#include "marvel_original_camblock_wave_object.h"
#include <stddef.h>
bool marvel_original_camblock_should_count_wave_object(const MarvelOriginalCamBlockWaveObjectOps *ops,void *ctx,const MarvelOriginalGameObject2d *obj,bool *result)
{
 const MarvelOriginalCameraBlockWaveObject *typed=NULL;
 bool active,can_block,blocking;
 if(!result)return false;
 if(!obj){*result=false;return true;}
 if(!ops||!ops->as_wave_object||!ops->as_wave_object(ctx,obj,&typed))return false;
 if(!typed){*result=false;return true;}
 if(!ops->get_active||!ops->get_active(ctx,obj,&active))return false;
 if(!active){
  if(!ops->get_can_block_when_inactive||!ops->get_can_block_when_inactive(ctx,typed,&can_block))return false;
  if(!can_block){*result=false;return true;}
 }
 if(!ops->get_is_blocking_wave_completion||!ops->get_is_blocking_wave_completion(ctx,typed,&blocking))return false;
 *result=blocking;return true;
}
