#ifndef MARVEL_ORIGINAL_PARIS_LERP_H
#define MARVEL_ORIGINAL_PARIS_LERP_H
#include "marvel_original_geometry.h"
float marvel_original_paris_lerp(double,double,double);
float marvel_original_range_lerp(float,float,float);
typedef struct MOOriginalParisLerpOps {
 bool (*vector2_ctor)(void *,float,float,MarvelOriginalVector2 *);
 bool (*vector3_ctor)(void *,float,float,float,MarvelOriginalVector3 *);
} MOOriginalParisLerpOps;
bool marvel_original_paris_lerp_v2(const MOOriginalParisLerpOps *,void *,MarvelOriginalVector2,MarvelOriginalVector2,double,MarvelOriginalVector2 *);
bool marvel_original_paris_lerp_v3(const MOOriginalParisLerpOps *,void *,MarvelOriginalVector3,MarvelOriginalVector3,double,MarvelOriginalVector3 *);
#endif
