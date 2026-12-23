#include "marvel_source_identity_time.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Seen {MarvelCookedGuid ids[128];size_t n;} Seen;
static bool exists(void*u,MarvelCookedGuid g,bool*out)
{
    Seen*s=u;*out=false;
    for(size_t i=0;i<s->n;i++)if(!memcmp(g.identity,s->ids[i].identity,16)){*out=true;break;}
    return true;
}
int main(void)
{
    int64_t t=0;assert(marvel_source_local_datetime_ticks(NULL,&t)&&t>INT64_C(630822816000000000));
    Seen s={0};uint64_t serial=0;MarvelSourceNewGuidOwner o={1,&serial,&s,exists};
    for(size_t i=0;i<128;i++){MarvelCookedGuid g;bool duplicate;
      assert(marvel_source_new_guid(&o,&g)&&exists(&s,g,&duplicate)&&!duplicate&&(g.identity[6]>>4)==4&&(g.identity[8]>>6)==2);
      s.ids[s.n++]=g;}
    assert(serial==128);printf("actual platform local ticks %lld; 128 fresh v4 unique registry checked: PASS\n",(long long)t);
}
