#include "marvel_original_range_value.h"
MarvelOriginalRangeValue marvel_original_range_ctor(float min,float max){MarvelOriginalRangeValue r;r.min=min;r.max=max;return r;}
MarvelOriginalRangeValue marvel_original_range_copy(MarvelOriginalRangeValue s){MarvelOriginalRangeValue r;r.min=s.min;r.max=s.max;return r;}
float marvel_original_range_spread(MarvelOriginalRangeValue r){return r.max-r.min;}
bool marvel_original_range_intersects(MarvelOriginalRangeValue a,MarvelOriginalRangeValue b){return b.min<a.max&&a.min<b.max;}
bool marvel_original_range_contains(MarvelOriginalRangeValue r,float v){return v>=r.min&&v<=r.max;}
MarvelOriginalRangeValue marvel_original_range_offset(MarvelOriginalRangeValue r,float x){float min=r.min+x,max=r.max+x;return marvel_original_range_ctor(min,max);}
MarvelOriginalRangeValue marvel_original_range_scale(MarvelOriginalRangeValue r,float x){float min=r.min*x,max=r.max*x;return marvel_original_range_ctor(min,max);}
MarvelOriginalRangeValue marvel_original_range_inflate(MarvelOriginalRangeValue r,float x){r.min-=x;r.max+=x;return r;}
MarvelOriginalRangeValue marvel_original_range_with_min(MarvelOriginalRangeValue r,float v){r.min=v;return r;}
MarvelOriginalRangeValue marvel_original_range_with_max(MarvelOriginalRangeValue r,float v){r.max=v;return r;}
bool marvel_original_range_equals(MarvelOriginalRangeValue a,MarvelOriginalRangeValue b){return a.min==b.min&&a.max==b.max;}
bool marvel_original_range_op_equality(MarvelOriginalRangeValue a,MarvelOriginalRangeValue b){return marvel_original_range_equals(a,b);}
bool marvel_original_range_op_inequality(MarvelOriginalRangeValue a,MarvelOriginalRangeValue b){return !marvel_original_range_op_equality(a,b);}
