#include "marvel_original_camblock_force_delay.h"
#include <stddef.h>
static bool group_empty(const MarvelOriginalCamBlockForceDelayOps *o,void *ctx,const MarvelOriginalWaveInfo *wave,bool *empty)
{
    const MarvelOriginalGroupId *id=NULL;
    return o->members.get_group_id && o->members.get_group_id(ctx,wave,&id) && id && o->group_id_is_empty && o->group_id_is_empty(ctx,id,empty);
}
static bool scan(const MarvelOriginalCamBlockForceDelayOps *o,void *ctx,const MarvelOriginalGameObjectGroup *group,bool *result)
{
    const MarvelOriginalCamBlockEndOps *m=&o->members;
    const MarvelOriginalGroupMembers *members=NULL;
    MarvelOriginalMemberEnumerator *e=NULL;
    bool ok=true, force=true, more;
    if(!m->get_members || !m->get_members(ctx,group,&members) || !members || !m->open_members || !m->dispose_members || !m->open_members(ctx,members,&e) || !e) return false;
    for(;;) {
        const MarvelOriginalMemberPair *pair=NULL;
        const MarvelOriginalScene2d *scene=NULL;
        const MarvelOriginalGameObjectData *data=NULL;
        const MarvelOriginalGameObject2d *obj=NULL;
        MarvelOriginalWaveMemberGuid key;
        bool counts;
        if(!m->move_member || !m->move_member(ctx,e,&more)) {ok=false;break;}
        if(!more) break;
        if(!m->current_member || !m->current_member(ctx,e,&pair) || !pair || !m->get_active_scene || !m->get_active_scene(ctx,&scene) || !m->get_key || !m->get_key(ctx,pair,&key) || !scene || !m->get_game_object_data_by_id || !m->get_game_object_data_by_id(ctx,scene,key,&data)) {ok=false;break;}
        if(!data) continue;
        if(!m->get_game_object || !m->get_game_object(ctx,data,&obj) || !marvel_original_camblock_should_count_wave_object(&o->wave_object,ctx,obj,&counts)) {ok=false;break;}
        if(counts) {force=false;break;}
    }
    if(!m->dispose_members(ctx,e)) ok=false;
    if(ok) *result=force;
    return ok;
}
bool marvel_original_camblock_should_force_delay_next(const MarvelOriginalCamBlockForceDelayOps *o,void *ctx,const MarvelOriginalCamBlock *self,const MarvelOriginalWaveInfo *wave,bool *result)
{
    const MarvelOriginalSourceString *name=NULL,*text=NULL;
    const MarvelOriginalGroupId *id=NULL;
    const MarvelOriginalGameObjectGroup *group=NULL;
    bool empty;
    if(!o || !self || !result || !o->get_name || !o->get_name(ctx,self,&name) || !o->concat_name || !o->concat_name(ctx,"Bad wave data (no wave) in ",name,&text) || !o->source_assert || !o->source_assert(ctx,wave!=NULL,text)) return false;
    if(!wave) {*result=false;return true;}
    if(!group_empty(o,ctx,wave,&empty) || !o->get_name(ctx,self,&name) || !o->format_wave_name || !o->format_wave_name(ctx,"Bad wave data (no group): wave={0} in {1}",wave,name,&text) || !o->source_assert(ctx,!empty,text)) return false;
    if(!group_empty(o,ctx,wave,&empty)) return false;
    if(empty) {*result=false;return true;}
    if(!o->members.get_group_id || !o->members.get_group_id(ctx,wave,&id) || !id || !o->members.get_group || !o->members.get_group(ctx,id,&group)) return false;
    if(!o->members.get_group_id(ctx,wave,&id) || !o->get_name(ctx,self,&name) || !o->format_wave_group_name || !o->format_wave_group_name(ctx,"Bad wave group data: wave={0} group={1} in {2}",wave,id,name,&text) || !o->source_assert(ctx,group!=NULL,text)) return false;
    if(!group) {*result=false;return true;}
    return scan(o,ctx,group,result);
}
