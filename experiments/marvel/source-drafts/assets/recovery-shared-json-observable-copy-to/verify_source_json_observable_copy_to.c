#include "marvel_source_json_observable_copy_to.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
/* Abstract identity tokens only; no array contents, actual collection,
 * allocation or input involved. */
struct MarvelSourceObservableCollectionType{int tag;};
struct MarvelSourceObservableCollection{int tag;};
struct MarvelSourceObservableList{int tag;};
struct MarvelSourceObservableValueArray{int tag;};
static const MarvelSourceObservableCollectionType type={0};
static const MarvelSourceObservableCollection wrappers[]={{0},{1}};
static const MarvelSourceObservableList lists[]={{0},{1}};
static const MarvelSourceObservableValueArray arr={0};
typedef struct F{
    unsigned selector,calls,fail_at;
    const MarvelSourceObservableValueArray *array;
    int32_t index;
    bool null_list,copy_success;
    char trace[8];
} F;
static bool step(F *f,char c)
{assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;return f->calls!=f->fail_at;}
static bool get_list(void *ctx,const MarvelSourceObservableCollection *c,const MarvelSourceObservableList **out)
{
    F *f=ctx;assert(c==&wrappers[f->selector]);
    if(!step(f,'L'))return false;
    *out=f->null_list?0:&lists[f->selector];return true;
}
static bool copy(void *ctx,const MarvelSourceObservableList *l,const MarvelSourceObservableValueArray *a,int32_t i)
{
    F *f=ctx;assert(l==&lists[f->selector]&&a==f->array&&i==f->index);
    return step(f,'C')&&f->copy_success;
}
static unsigned checks;
static void run(F f,const char *trace,bool ok,bool has_provider,bool receiver)
{
    MarvelSourceJsonObservableCollectionOps owner={0};owner.ctx=&f;owner.type=&type;owner.read_list=get_list;
    MarvelSourceJsonObservableCopyOps o={&owner,has_provider?copy:0};
    bool ret=marvel_source_json_observable_copy_to(&o,receiver?&wrappers[f.selector]:0,f.array,f.index);
    assert(ret==ok&&!strcmp(trace,f.trace));++checks;
}
int main(void)
{
    F f={0};f.array=&arr;f.index=3;f.copy_success=true;
    run(f,"LC",true,true,true);f.selector=1;run(f,"LC",true,true,true);
    f.index=-1;f.copy_success=false;run(f,"LC",false,true,true);
    f.index=INT32_MAX;run(f,"LC",false,true,true);
    f.array=0;f.index=0;run(f,"LC",false,true,true);
    f.array=&arr;f.copy_success=true;f.fail_at=1;run(f,"L",false,true,true);
    f.fail_at=2;run(f,"LC",false,true,true);f.fail_at=0;
    f.null_list=true;run(f,"L",false,true,true);f.null_list=false;
    run(f,"L",false,false,true);run(f,"",false,true,false);
    assert(checks==10);puts("PASS 10 original generic CopyTo source order/identity checks");return 0;
}
