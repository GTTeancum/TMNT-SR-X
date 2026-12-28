#include "marvel_original_camblock_contains.h"
#include <stddef.h>
bool marvel_original_camblock_contains_object(const MarvelOriginalCamBlockContainsOps *o,void *ctx,const MarvelOriginalCamBlock *self,const MarvelOriginalGameObject2d *obj,bool *result)
{
    const MarvelOriginalWaveList *list=NULL;
    MarvelOriginalWaveEnumerator *e=NULL;
    bool ok=true,found=false,more;
    if(!self || !result) return false;
    if(!obj) {*result=false;return true;}
    if(!o || !o->waves.get_waves || !o->waves.get_waves(ctx,self,&list) || !list || !o->waves.open_waves || !o->waves.dispose_waves || !o->waves.open_waves(ctx,list,&e) || !e) return false;
    for(;;) {
        const MarvelOriginalWaveInfo *wave=NULL;
        const MarvelOriginalGroupId *id=NULL;
        const MarvelOriginalGameObjectGroup *group=NULL;
        const MarvelOriginalGroupMembers *members=NULL;
        MarvelOriginalWaveMemberGuid key;
        if(!o->waves.move_wave || !o->waves.move_wave(ctx,e,&more)) {ok=false;break;}
        if(!more) break;
        if(!o->waves.current_wave || !o->waves.current_wave(ctx,e,&wave)) {ok=false;break;}
        if(!wave) continue;
        if(!o->waves.get_group_id || !o->waves.get_group_id(ctx,wave,&id)) {ok=false;break;}
        if(!id) continue;
        if(!o->waves.get_group || !o->waves.get_group(ctx,id,&group)) {ok=false;break;}
        if(!group) continue;
        if(!o->waves.get_members || !o->waves.get_members(ctx,group,&members) || !o->get_object_id || !o->get_object_id(ctx,obj,&key) || !members || !o->contains_key || !o->contains_key(ctx,members,key,&found)) {ok=false;break;}
        if(found) break;
    }
    if(!o->waves.dispose_waves(ctx,e)) ok=false;
    if(ok) *result=found;
    return ok;
}
