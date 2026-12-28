#include "marvel_original_range_value.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
static bool pair(MarvelOriginalRangeValue r,float a,float b){return r.min==a&&r.max==b;}
int main(void){unsigned n=0;
#define C(x) do{assert(x);++n;}while(0)
 MarvelOriginalRangeValue a=marvel_original_range_ctor(2.f,7.f),rev=marvel_original_range_ctor(7.f,2.f),q={NAN,9.f};
 C(pair(rev,7.f,2.f));C(pair(marvel_original_range_copy(a),2.f,7.f));C(marvel_original_range_spread(rev)==-5.f);C(marvel_original_range_spread(a)==5.f);
 C(marvel_original_range_intersects(a,(MarvelOriginalRangeValue){6.f,8.f}));C(!marvel_original_range_intersects(a,(MarvelOriginalRangeValue){7.f,8.f}));C(!marvel_original_range_intersects(a,(MarvelOriginalRangeValue){8.f,9.f}));C(marvel_original_range_intersects(rev,(MarvelOriginalRangeValue){1.f,9.f}));C(!marvel_original_range_intersects(q,a));
 C(marvel_original_range_contains(a,2.f));C(marvel_original_range_contains(a,7.f));C(marvel_original_range_contains(a,3.f));C(!marvel_original_range_contains(a,1.f));C(!marvel_original_range_contains(a,8.f));C(!marvel_original_range_contains(rev,4.f));C(!marvel_original_range_contains(a,NAN));C(!marvel_original_range_contains(q,5.f));
 C(pair(marvel_original_range_offset(a,3.f),5.f,10.f));C(pair(marvel_original_range_scale(a,-2.f),-4.f,-14.f));C(pair(marvel_original_range_scale(a,0.f),0.f,0.f));C(pair(marvel_original_range_inflate(a,1.f),1.f,8.f));C(pair(marvel_original_range_inflate(a,-4.f),6.f,3.f));C(pair(marvel_original_range_with_min(a,9.f),9.f,7.f));C(pair(marvel_original_range_with_max(a,-1.f),2.f,-1.f));
 C(marvel_original_range_equals((MarvelOriginalRangeValue){0.f,0.f},(MarvelOriginalRangeValue){-0.f,0.f}));C(!marvel_original_range_equals(q,q));C(marvel_original_range_op_equality(a,a));C(marvel_original_range_op_inequality(a,rev));C(!marvel_original_range_op_inequality(a,a));
 printf("original Range value %u checks PASS\n",n);return 0;
}
