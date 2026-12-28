#include "marvel_source_network_controller_logical_metadata.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceNetworkControllerLogicalMetadataOps *o)
{
    const MarvelSourceControllerDerivedCtorOps *b=o&&o->base?o->base->base:0;
    return b&&b->base&&b->base->owner&&b->base->owner->lifecycle?b->base->owner->lifecycle->scalar:0;
}
static bool write_initial(const MarvelSourceNetworkControllerLogicalMetadataOps *o,const MarvelSourceScalarController *c)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    MarvelSourceDirectionVector z;
    return s&&c&&o->get_vector2_zero&&o->get_vector2_zero(s->ctx,&z)&&
        o->write_pad_dir_initial_field&&o->write_pad_dir_initial_field(s->ctx,c,z);
}
/* Game.exe #3757 exact original Vector2.Zero field initial store BEFORE
 * canonical GamePlayerController #3758 source ctor. */
bool marvel_source_network_controller_ctor(const MarvelSourceNetworkControllerLogicalMetadataOps *o,const MarvelSourceScalarController *c)
{return write_initial(o,c)&&marvel_source_game_player_controller_ctor(o->base,c);}
/* Game.exe #3754 exact direct canonical GamePlayerController.Reset
 * then Vector2.Zero initial padDir field write. No network/packet input. */
bool marvel_source_network_controller_reset_ids(const MarvelSourceNetworkControllerLogicalMetadataOps *o,const MarvelSourceScalarController *c)
{return scalar(o)&&marvel_source_game_player_controller_reset_ids(o->base,c)&&write_initial(o,c);}
/* Game.exe #3752 exact derived original ParisInputType enum literal8.
 * Qualified actual NetworkController receiver only, not inferred device. */
bool marvel_source_network_controller_get_type(const MarvelSourceNetworkControllerLogicalMetadataOps *o,const MarvelSourceScalarController *c,int32_t *out)
{if(!scalar(o)||!c||!out)return false;*out=8;return true;}
