#include "marvel_original_camblock_role.h"
#include <stddef.h>
static bool host(const MarvelOriginalCamBlockRoleOps *o,void *ctx,bool *out)
{
    const MarvelOriginalNetworkManager *n=NULL;
    return o->get_network_manager&&o->get_network_manager(ctx,&n)&&n&&o->get_is_host&&o->get_is_host(ctx,n,out);
}
bool marvel_original_camblock_get_role(const MarvelOriginalCamBlockRoleOps *o,void *ctx,const MarvelOriginalCamBlock *self,int32_t *out)
{
    bool h;
    if(!o||!self||!out||!host(o,ctx,&h))return false;
    *out=h?1:2;return true;
}
bool marvel_original_camblock_get_remote_role(const MarvelOriginalCamBlockRoleOps *o,void *ctx,const MarvelOriginalCamBlock *self,int32_t *out)
{
    const MarvelOriginalNetworkManager *n=NULL;bool connected,h;int32_t role;
    if(!o||!self||!out||!o->get_network_manager||!o->get_network_manager(ctx,&n)||!n||!o->get_is_connected||!o->get_is_connected(ctx,n,&connected))return false;
    if(connected){if(!host(o,ctx,&h))return false;role=h?2:1;}
    else if(!o->base_game_object_get_remote_role||!o->base_game_object_get_remote_role(ctx,self,&role))return false;
    *out=role;return true;
}
