#include "marvel_original_paris_lerp.h"
float marvel_original_paris_lerp(double a,double b,double t){
 volatile double delta=b-a;
 volatile double weighted=delta*t;
 return (float)(weighted+a);
}
float marvel_original_range_lerp(float min,float max,float ratio){return marvel_original_paris_lerp((double)min,(double)max,(double)ratio);}
bool marvel_original_paris_lerp_v2(const MOOriginalParisLerpOps *o,void *c,MarvelOriginalVector2 a,MarvelOriginalVector2 b,double t,MarvelOriginalVector2 *out){
 if(!o||!o->vector2_ctor||!out)return false;
 float x=marvel_original_paris_lerp((double)a.x,(double)b.x,t);
 float y=marvel_original_paris_lerp((double)a.y,(double)b.y,t);
 MarvelOriginalVector2 v;
 if(!o->vector2_ctor(c,x,y,&v))return false;
 *out=v;return true;
}
bool marvel_original_paris_lerp_v3(const MOOriginalParisLerpOps *o,void *c,MarvelOriginalVector3 a,MarvelOriginalVector3 b,double t,MarvelOriginalVector3 *out){
 if(!o||!o->vector3_ctor||!out)return false;
 float x=marvel_original_paris_lerp((double)a.x,(double)b.x,t);
 float y=marvel_original_paris_lerp((double)a.y,(double)b.y,t);
 float z=marvel_original_paris_lerp((double)a.z,(double)b.z,t);
 MarvelOriginalVector3 v;
 if(!o->vector3_ctor(c,x,y,z,&v))return false;
 *out=v;return true;
}
