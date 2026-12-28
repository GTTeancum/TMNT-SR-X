#include "marvel_original_camblock_difficulty.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
/* Previous native two copies, with their already qualified nonnegative
 * count/max domains. Compare pure result only, no actual source roster. */
static int32_t previous(int32_t players,int32_t max,bool custom,int32_t value)
{
    int count=players>max?max:players;int difficulty=count<=1?1:count<=3?2:4;
    if(custom&&value>=1&&value<=3)difficulty=1<<(value-1);
    return difficulty;
}
int main(void)
{
    size_t n=0;
    for(int32_t count=0;count<=10;++count)
        for(int32_t max=0;max<=10;++max)
            for(int custom=0;custom<=1;++custom)
                for(int32_t value=-2;value<=6;++value){
                    assert(marvel_original_camblock_difficulty(count,max,custom!=0,value)==previous(count,max,custom!=0,value));
                    ++n;
                }
    const int32_t counts[]={0,1,2,3,4,6,7,INT32_MAX};
    const int32_t limits[]={0,1,2,3,4,INT32_MAX};
    const int32_t overrides[]={INT32_MIN,0,1,2,3,4,INT32_MAX};
    for(size_t i=0;i<sizeof counts/sizeof counts[0];++i)
        for(size_t j=0;j<sizeof limits/sizeof limits[0];++j)
            for(size_t k=0;k<sizeof overrides/sizeof overrides[0];++k)
                for(int custom=0;custom<=1;++custom){
                    const int32_t result=marvel_original_camblock_difficulty(counts[i],limits[j],custom!=0,overrides[k]);
                    assert(result==previous(counts[i],limits[j],custom!=0,overrides[k]));
                    ++n;
                }
    /* Source clamp minimum, outside actual caller domain, retained by
     * pure result helper; not a relaxed live admission. */
    assert(marvel_original_camblock_difficulty(-1,4,false,0)==1);++n;
    assert(marvel_original_camblock_difficulty(INT32_MIN,4,true,3)==4);++n;
    assert(marvel_original_camblock_difficulty(INT32_MIN,0,false,INT32_MIN)==1);++n;
    printf("PASS %zu pure original difficulty result checks; no actual source roster or actor\n",n);
    return 0;
}
