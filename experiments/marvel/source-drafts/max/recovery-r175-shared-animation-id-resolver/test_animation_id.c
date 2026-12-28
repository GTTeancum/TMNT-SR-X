#include "marvel_original_animation_id.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct T {
    char trace[100]; unsigned n,fail,method;
    MarvelOriginalAnimationIDRef source,data,id;
    int32_t index,texture,lookup;
    bool empty,found;
} T;
#define SIG void*v,const MarvelOriginalAnimationIDCall*c
static bool hit(T*t,const MarvelOriginalAnimationIDCall*c,char ch)
{assert(c->id==70&&c->source_visit==71);assert(t->n<sizeof(t->trace)-1);t->trace[t->n++]=ch;return t->n!=t->fail;}
static bool owns(SIG,unsigned m)
{
    const unsigned methods[]={16780,16781,16783,16785,16786,16788,16800,17051,17052,17053,17054};
    const char ids[]="ABCDEFGHIJK";
    for(unsigned i=0;i<sizeof(methods)/sizeof(*methods);i++)if(m==methods[i])return hit(v,c,ids[i]);
    assert(0);return false;
}
#define GET(name,ch,f) static bool name(SIG,MarvelOriginalAnimationIDRef*out){T*t=v;*out=t->f;return hit(t,c,ch);}
#define SET(name,ch,f) static bool name(SIG,MarvelOriginalAnimationIDRef x){T*t=v;if(!hit(t,c,ch))return false;t->f=x;return true;}
GET(source,'s',source) GET(data,'d',data) GET(id,'i',id)
SET(storesource,'S',source) SET(storedata,'D',data) SET(storeid,'I',id)
static bool rem(SIG,MarvelOriginalAnimationIDRef r){T*t=v;assert(r&&r==t->source);return hit(t,c,'r');}
static bool add(SIG,MarvelOriginalAnimationIDRef r){T*t=v;assert(r&&r==t->source);return hit(t,c,'a');}
static bool raise(SIG,MarvelOriginalAnimationIDProperty p){assert(p<=MARVEL_ANIMATION_ID_ID);return hit(v,c,(char)('0'+p));}
static bool animdata(SIG,MarvelOriginalAnimationIDRef a,MarvelOriginalAnimationIDRef*out)
{assert(a);*out=a+100;return hit(v,c,'v');}
static bool resolve(SIG,unsigned*out){T*t=v;*out=t->method;return hit(t,c,'m');}
static bool trigger(SIG){return hit(v,c,'u');}
static bool index(SIG,int32_t*out){T*t=v;*out=t->index;return hit(t,c,'n');}
static bool setindex(SIG,int32_t x){T*t=v;if(!hit(t,c,'N'))return false;t->index=x;return true;}
static bool settexture(SIG,int32_t x){T*t=v;if(!hit(t,c,'X'))return false;t->texture=x;return true;}
static bool empty(SIG,bool*out){T*t=v;*out=t->empty;return hit(t,c,'e');}
static bool dict(SIG,MarvelOriginalAnimationIDRef d,MarvelOriginalAnimationIDRef*out){assert(d);*out=d+100;return hit(v,c,'k');}
static bool lookup(SIG,MarvelOriginalAnimationIDRef d,MarvelOriginalAnimationIDRef key,bool*found)
{T*t=v;assert(d&&key==t->id);if(!hit(t,c,'l'))return false;*found=t->found;t->index=t->lookup;return true;}
static MarvelOriginalAnimationIDOps ops(T*t)
{
    return (MarvelOriginalAnimationIDOps){.ctx=t,.owns_body=owns,.source=source,.source_data=data,
        .store_source=storesource,.store_source_data=storedata,.remove_data_changed=rem,.add_data_changed=add,
        .raise_property_changed=raise,.animation_data=animdata,.resolve_invalidate_cache=resolve,
        .trigger_update_list_event=trigger,.anim_index=index,.store_anim_index=setindex,.store_texture_id=settexture,
        .base_set_id=storeid,.get_id=id,.is_empty=empty,.indexes_by_name=dict,.try_get_index_into_cache=lookup};
}
int main(void)
{
    unsigned cases=0;
    const MarvelOriginalAnimationIDCall c={70,71};
    const T base={.source=10,.data=20,.id=30,.index=8,.texture=9,.method=17052};
    T t=base;MarvelOriginalAnimationIDOps o=ops(&t);
    const char*set_trace="AssrS0ssavDmIEuN";
    assert(marvel_original_animation_id_set_source(&o,&c,11));assert(!strcmp(t.trace,set_trace));assert(t.source==11&&t.data==111&&t.index==-1);cases++;
    for(unsigned n=1;n<=strlen(set_trace);n++){
        t=base;t.fail=n;o=ops(&t);assert(!marvel_original_animation_id_set_source(&o,&c,11));
        assert(t.n==n&&!strncmp(t.trace,set_trace,n));cases++;
    }
    t=base;o=ops(&t);assert(marvel_original_animation_id_set_source(&o,&c,10));assert(!strcmp(t.trace,set_trace));cases++;
    t=base;o=ops(&t);assert(marvel_original_animation_id_set_source(&o,&c,0));assert(!strcmp(t.trace,"AssrS0sDmIEuN")&&!t.source&&!t.data);cases++;
    t=base;t.source=0;o=ops(&t);assert(marvel_original_animation_id_set_source(&o,&c,11));assert(!strcmp(t.trace,"AsS0ssavDmIEuN"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animation_id_set_source_data(&o,&c,99));assert(!strcmp(t.trace,"CD1ssrSmIEuN")&&!t.source&&t.data==99);cases++;
    t=base;t.source=0;o=ops(&t);assert(marvel_original_animation_id_set_source_data(&o,&c,0));assert(!strcmp(t.trace,"CD1sSmIEuN"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animation_id_set_id(&o,&c,40));assert(!strcmp(t.trace,"DmIEuNI2")&&t.id==40);cases++;
    t=base;t.method=16800;o=ops(&t);assert(marvel_original_animation_id_source_data_changed(&o,&c));assert(!strcmp(t.trace,"BmGEuX")&&t.texture==-1&&t.index==8);cases++;
    t=base;t.method=16786;o=ops(&t);assert(marvel_original_animation_id_invalidate_cache(&o,&c));assert(!strcmp(t.trace,"mEu")&&t.index==8);cases++;
    t=base;t.method=99;o=ops(&t);assert(!marvel_original_animation_id_invalidate_cache(&o,&c));assert(!strcmp(t.trace,"m"));cases++;
    MarvelOriginalAnimationIDRef ref;
    t=base;o=ops(&t);assert(marvel_original_animation_id_get_root_animation_data(&o,&c,&ref));assert(ref==110&&!strcmp(t.trace,"Fssv"));cases++;
    t=base;t.source=0;o=ops(&t);assert(marvel_original_animation_id_get_root_animation_data(&o,&c,&ref));assert(ref==20&&!strcmp(t.trace,"Fsdd"));cases++;
    t=base;t.source=t.data=0;o=ops(&t);assert(marvel_original_animation_id_get_root_animation_data(&o,&c,&ref));assert(!ref&&!strcmp(t.trace,"Fsd"));cases++;
    int32_t out;bool found;
    t=base;t.empty=true;o=ops(&t);assert(marvel_original_animation_id_try_get_anim_id(&o,&c,&out,&found));assert(out==-1&&!found&&!strcmp(t.trace,"Je"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animation_id_get_anim_id(&o,&c,&out));assert(out==8&&!strcmp(t.trace,"KJenn"));cases++;
    const T miss={.source=10,.data=20,.id=30,.index=-1,.method=17052,.lookup=0};
    t=miss;o=ops(&t);assert(marvel_original_animation_id_try_get_anim_id(&o,&c,&out,&found));assert(out==-1&&!found&&t.index==-1&&!strcmp(t.trace,"JenFssvkilN"));cases++;
    const T success={.source=10,.data=20,.id=30,.index=-1,.method=17052,.lookup=7,.found=true};
    const char*find_trace="JenFssvkiln";
    t=success;o=ops(&t);assert(marvel_original_animation_id_try_get_anim_id(&o,&c,&out,&found));assert(out==7&&found&&!strcmp(t.trace,find_trace));cases++;
    for(unsigned n=1;n<=strlen(find_trace);n++){
        t=success;t.fail=n;o=ops(&t);assert(!marvel_original_animation_id_try_get_anim_id(&o,&c,&out,&found));assert(t.n==n&&!strncmp(t.trace,find_trace,n));cases++;
    }
    t=miss;t.source=t.data=0;o=ops(&t);assert(marvel_original_animation_id_try_get_anim_id(&o,&c,&out,&found));assert(!found&&!strcmp(t.trace,"JenFsdN"));cases++;
    t=base;o=ops(&t);assert(marvel_original_animation_id_is_valid(&o,&c,&found));assert(found&&!strcmp(t.trace,"HeJenn"));cases++;
    t=base;t.empty=true;o=ops(&t);assert(marvel_original_animation_id_is_valid(&o,&c,&found));assert(!found&&!strcmp(t.trace,"He"));cases++;
    printf("PASS %u original shared animation ID host cases\n",cases);
}
