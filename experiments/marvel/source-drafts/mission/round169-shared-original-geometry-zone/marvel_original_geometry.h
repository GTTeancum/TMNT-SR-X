#ifndef MARVEL_ORIGINAL_GEOMETRY_H
#define MARVEL_ORIGINAL_GEOMETRY_H
#include <stdbool.h>
#include <stdint.h>
typedef struct MarvelOriginalRectangle {int32_t x,y,width,height;} MarvelOriginalRectangle;
typedef struct MarvelOriginalVector2 {float x,y;} MarvelOriginalVector2;
typedef struct MarvelOriginalVector3 {float x,y,z;} MarvelOriginalVector3;
typedef struct MarvelOriginalGeometryOps {
    bool (*source_conv_i4)(void *,float,int32_t *);
    bool (*source_rectangle_ctor)(void *,int32_t,int32_t,int32_t,int32_t,MarvelOriginalRectangle *);
} MarvelOriginalGeometryOps;
bool marvel_original_to_origin_rectangle(const MarvelOriginalGeometryOps *,void *,MarvelOriginalVector2,MarvelOriginalRectangle *);
bool marvel_original_offset_rectangle_vector3(const MarvelOriginalGeometryOps *,void *,MarvelOriginalRectangle,MarvelOriginalVector3,MarvelOriginalRectangle *);
typedef struct MarvelOriginalCamBlock MarvelOriginalCamBlock;
typedef struct MarvelOriginalEngineSettings MarvelOriginalEngineSettings;
typedef struct MarvelOriginalCamBlockZoneOps {
    MarvelOriginalGeometryOps geometry;
    bool (*get_instance_zone)(void *,const MarvelOriginalCamBlock *,MarvelOriginalRectangle *);
    bool (*source_rectangle_is_empty)(void *,MarvelOriginalRectangle,bool *);
    bool (*get_engine_settings)(void *,const MarvelOriginalEngineSettings **);
    bool (*get_game_resolution)(void *,const MarvelOriginalEngineSettings *,MarvelOriginalVector2 *);
    bool (*get_position)(void *,const MarvelOriginalCamBlock *,MarvelOriginalVector3 *);
} MarvelOriginalCamBlockZoneOps;
bool marvel_original_camblock_get_zone(const MarvelOriginalCamBlockZoneOps *,void *,const MarvelOriginalCamBlock *,MarvelOriginalRectangle *);
bool marvel_original_camblock_get_zone_at_world_pos(const MarvelOriginalCamBlockZoneOps *,void *,const MarvelOriginalCamBlock *,MarvelOriginalRectangle *);
#endif
