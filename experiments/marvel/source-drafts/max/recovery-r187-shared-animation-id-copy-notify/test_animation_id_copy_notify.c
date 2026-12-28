#include "marvel_original_animation_id_copy_notify.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[100];unsigned n,fail;
    MarvelOriginalAnimationIDRef source[2],data[2],name[2],delegate;
    int32_t cache[2];
    bool wrong,other_cast;
} T;
#define SIG void*v,const MarvelOriginalAnimationIDCall*c
static bool hit(T*t,const MarvelOriginalAnimationIDCall*c,char ch)
{assert((c->id==10||c->id==11)&&c->source_visit==100+c->id);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool own(SIG,unsigned m)
{
    const unsigned ms[]={9159,16787,16792,16790,16791,16786,17052};
    for(unsigned i=0;i<sizeof(ms)/sizeof(*ms);i++)if(ms[i]==m)return hit(v,c,(char)('A'+i));
    assert(0);return false;
}
#define GET(name,ch,f) static bool name(SIG,MarvelOriginalAnimationIDRef*out){T*t=v;*out=t->f[c->id-10];return hit(t,c,ch);}
#define SET(name,ch,f) static bool name(SIG,MarvelOriginalAnimationIDRef x){T*t=v;if(!hit(t,c,ch))return false;t->f[c->id-10]=x;return true;}
GET(source,'s',source) GET(data,'d',data) GET(name,'n',name)
SET(store_source,'S',source) SET(store_data,'D',data)
static bool remove_handler(SIG,MarvelOriginalAnimationIDRef a){T*t=v;assert(a==t->source[c->id-10]&&a);return hit(t,c,'r');}
static bool add_handler(SIG,MarvelOriginalAnimationIDRef a){T*t=v;assert(a==t->source[c->id-10]&&a);return hit(t,c,'a');}
static bool resolve(SIG,unsigned*out){*out=17052;return hit(v,c,'m');}
static bool delegate(SIG,MarvelOriginalAnimationIDRef*out){T*t=v;*out=t->delegate;return hit(t,c,'e');}
static bool invoke(SIG,MarvelOriginalAnimationIDRef d,MarvelOriginalAnimationIDRef sender,MarvelOriginalAnimationIDRef args)
{T*t=v;assert(d==t->delegate&&sender==c->id&&!args);return hit(t,c,'V');}
static bool cache(SIG,int32_t x){T*t=v;if(!hit(t,c,'N'))return false;t->cache[c->id-10]=x;return true;}
static bool clone(SIG,MarvelOriginalAnimationIDCall*out)
{
    T*t=v;assert(c->id==10);if(!hit(t,c,'c'))return false;
    t->source[1]=t->source[0];t->data[1]=t->data[0];t->name[1]=t->name[0];t->cache[1]=t->cache[0];
    *out=(MarvelOriginalAnimationIDCall){t->wrong?10:11,t->wrong?110:111};return true;
}
static bool cast(SIG,MarvelOriginalAnimationIDRef other,MarvelOriginalAnimationIDCall*out)
{
    T*t=v;if(!hit(t,c,'t'))return false;
    *out=t->other_cast?(MarvelOriginalAnimationIDCall){t->wrong?10:other,100+other}:(MarvelOriginalAnimationIDCall){0};return true;
}
static bool eq(SIG,MarvelOriginalAnimationIDRef a,MarvelOriginalAnimationIDRef b,int32_t cmp,bool*out)
{assert(cmp==3);*out=a==b;return hit(v,c,'q');}
static bool comparer(SIG,MarvelOriginalAnimationIDRef*out){*out=50;return hit(v,c,'i');}
static bool hash(SIG,MarvelOriginalAnimationIDRef r,MarvelOriginalAnimationIDRef value,int32_t*out)
{T*t=v;assert(r==50&&value==t->name[c->id-10]);*out=-99;return hit(t,c,'h');}
static bool trigger(SIG); /* R175 common cache callback delegates exact R187 method */
static MarvelOriginalAnimationIDOps fields(T*t)
{
    return (MarvelOriginalAnimationIDOps){.ctx=t,.owns_body=own,.source=source,.source_data=data,.store_source=store_source,
        .store_source_data=store_data,.remove_data_changed=remove_handler,.add_data_changed=add_handler,
        .resolve_invalidate_cache=resolve,.trigger_update_list_event=trigger,.store_anim_index=cache,.get_id=name};
}
static MarvelOriginalAnimationIDCopyNotifyOps ops(T*t,const MarvelOriginalAnimationIDOps*id)
{return (MarvelOriginalAnimationIDCopyNotifyOps){.ctx=t,.id=id,.owns_body=own,.updated_list=delegate,.invoke_updated_list=invoke,
    .memberwise_clone=clone,.as_base_animation_id=cast,.string_equals_comparison=eq,.ordinal_ignore_case_comparer=comparer,.comparer_hash_code=hash};}
static bool trigger(SIG)
{
    MarvelOriginalAnimationIDOps id=fields(v);MarvelOriginalAnimationIDCopyNotifyOps o=ops(v,&id);
    return marvel_original_collection_id_string_trigger_update_list_event(&o,c);
}
static bool run(T*t,int op,MarvelOriginalAnimationIDRef source_arg,MarvelOriginalAnimationIDRef data_arg,MarvelOriginalAnimationIDRef*out,bool*yes,int32_t*code)
{
    const MarvelOriginalAnimationIDCall c={10,110};
    MarvelOriginalAnimationIDOps id=fields(t);MarvelOriginalAnimationIDCopyNotifyOps o=ops(t,&id);
    switch(op){
        case 0:return marvel_original_animation_collection_id_copy_sources(&o,&c,source_arg,data_arg);
        case 1:return marvel_original_collection_id_string_trigger_update_list_event(&o,&c);
        case 2:return marvel_original_animation_collection_id_clone(&o,&c,out);
        case 3:return marvel_original_animation_collection_id_equals(&o,&c,source_arg,yes);
        case 4:return marvel_original_animation_collection_id_hash_code(&o,&c,code);
    }
    return false;
}
int main(void)
{
    unsigned cases=0;bool yes;int32_t code;MarvelOriginalAnimationIDRef out;
    const T base={.source={20,21},.data={30,31},.name={40,40},.delegate=60,.cache={3,4},.other_cast=true};
    T t=base;const char *trace="BssrSssaDmGFAeVN";
    assert(run(&t,0,22,32,&out,&yes,&code)&&!strcmp(t.trace,trace)&&t.source[0]==22&&t.data[0]==32&&t.cache[0]==-1);cases++;
    for(unsigned n=1;n<=strlen(trace);n++){t=base;t.fail=n;assert(!run(&t,0,22,32,&out,&yes,&code));assert(t.n==n&&!strncmp(t.trace,trace,n));cases++;}
    t=base;assert(run(&t,0,20,0,&out,&yes,&code)&&!strcmp(t.trace,trace)&&t.data[0]==0);cases++;
    t=base;t.source[0]=0;t.delegate=0;assert(run(&t,0,0,32,&out,&yes,&code)&&!strcmp(t.trace,"BsSsDmGFAeN")&&t.data[0]==32);cases++;
    t=base;assert(run(&t,1,0,0,&out,&yes,&code)&&!strcmp(t.trace,"AeV"));cases++;
    t=base;t.delegate=0;assert(run(&t,1,0,0,&out,&yes,&code)&&!strcmp(t.trace,"Ae"));cases++;
    t=base;assert(run(&t,2,0,0,&out,&yes,&code)&&out==11&&!strcmp(t.trace,"CcsdBssrSssaDmGFAeVN"));
    assert(t.source[0]==20&&t.source[1]==20&&t.data[1]==30&&t.cache[0]==3&&t.cache[1]==-1);cases++;
    t=base;t.wrong=true;assert(!run(&t,2,0,0,&out,&yes,&code)&&!out&&!strcmp(t.trace,"Cc"));cases++;
    t=base;assert(run(&t,3,11,0,&out,&yes,&code)&&yes&&!strcmp(t.trace,"Dtnnq"));cases++;
    t=base;t.name[1]=41;assert(run(&t,3,11,0,&out,&yes,&code)&&!yes&&!strcmp(t.trace,"Dtnnq"));cases++;
    t=base;t.other_cast=false;assert(run(&t,3,0,0,&out,&yes,&code)&&!yes&&!strcmp(t.trace,"Dt"));cases++;
    t=base;t.wrong=true;assert(!run(&t,3,11,0,&out,&yes,&code)&&!strcmp(t.trace,"Dt"));cases++;
    t=base;assert(run(&t,4,0,0,&out,&yes,&code)&&code==-99&&!strcmp(t.trace,"Eninh"));cases++;
    t=base;t.name[0]=0;assert(run(&t,4,0,0,&out,&yes,&code)&&code==0&&!strcmp(t.trace,"En"));cases++;
    printf("PASS %u original shared animation ID copy/notification host cases\n",cases);
}
