#include "marvel_original_damage_type_id_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct{char log[128];unsigned n,fail,writes;bool empty;int32_t index,count;unsigned wanted,values[3];MarvelOriginalRepresentativeRef result;int id,val,localval,defaultval,address,local,settings,list,row[3],str[5];}F;
static MarvelOriginalRepresentativeRef ref(const void*p){return(MarvelOriginalRepresentativeRef){p,1};}
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
#define ID F*f=x;assert(id.object==&f->id&&id.lifetime==1)
static bool own_lookup(void*x,MarvelOriginalRepresentativeRef id,uint64_t visit){ID;assert(visit==9);return mark(f,'Q');}
static bool claim(void*x,MarvelOriginalRepresentativeRef id,uint64_t visit,const MarvelOriginalCollectionIdEmptyOps*o){ID;assert(visit==9&&o->ctx==f);return mark(f,'C');}
static bool owns_id(void*x,MarvelOriginalRepresentativeRef id){ID;return true;}
static bool value(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){ID;if(!mark(f,'V'))return false;out->token=ref(&f->val);return true;}
static bool box(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue v,MarvelOriginalRepresentativeRef*out){ID;if(!mark(f,'B'))return false;if(v.token.object==&f->val)*out=f->empty?(MarvelOriginalRepresentativeRef){0}:ref(&f->str[f->wanted]);else if(v.token.object==&f->localval)*out=(MarvelOriginalRepresentativeRef){0};else {assert(v.token.object==&f->defaultval);*out=ref(&f->str[0]);}return true;}
static bool address(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){ID;if(!mark(f,'A'))return false;out->token=ref(&f->address);return true;}
static bool local(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){ID;if(!mark(f,'l'))return false;out->token=ref(&f->local);return true;}
static bool read_local(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalCollectionValue*out){ID;assert(a.token.object==&f->local);if(!mark(f,'r'))return false;out->token=ref(&f->localval);return true;}
static bool copy(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress from,MarvelOriginalCollectionAddress to){ID;assert(from.token.object==&f->address&&to.token.object==&f->local);return mark(f,'X');}
static bool default_value(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){ID;if(!mark(f,'d'))return false;out->token=ref(&f->defaultval);return true;}
static bool compare(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalRepresentativeRef b,int32_t*out){ID;assert(a.token.object==&f->local&&b.object==&f->str[0]);if(!mark(f,'e'))return false;*out=1;return true;}
static bool index_read(void*x,MarvelOriginalRepresentativeRef id,int32_t*out){ID;if(!mark(f,'I'))return false;*out=f->index;return true;}
static bool index_write(void*x,MarvelOriginalRepresentativeRef id,int32_t v){ID;if(!mark(f,'W'))return false;f->index=v;++f->writes;return true;}
static bool settings(void*x,MarvelOriginalRepresentativeRef*out){F*f=x;if(!mark(f,'S'))return false;*out=ref(&f->settings);return true;}
static bool types(void*x,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef*out){F*f=x;assert(s.object==&f->settings);if(!mark(f,'L'))return false;*out=ref(&f->list);return true;}
static bool count(void*x,MarvelOriginalRepresentativeRef l,int32_t*out){F*f=x;assert(l.object==&f->list);if(!mark(f,'N'))return false;*out=f->count;return true;}
static bool item(void*x,MarvelOriginalRepresentativeRef l,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=x;assert(l.object==&f->list);if(!mark(f,'J')||i<0||i>=f->count)return false;*out=ref(&f->row[i]);return true;}
static bool name(void*x,MarvelOriginalRepresentativeRef row,MarvelOriginalRepresentativeRef*out){F*f=x;const int*r=row.object;assert(r>=f->row&&r<f->row+3);if(!mark(f,'M'))return false;*out=ref(&f->str[f->values[r-f->row]]);return true;}
static bool id_name(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){ID;if(!mark(f,'Y'))return false;*out=ref(&f->str[f->wanted]);return true;}
static bool eq(void*x,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=x;if(!mark(f,'='))return false;*out=a.object==b.object&&a.lifetime==b.lifetime;return true;}
#undef ID
static bool run(F*f){MarvelOriginalCollectionIdEmptyOps e={.ctx=f,.owns_collection_id=owns_id,.read_id_value=value,.source_box=box,.get_id_address=address,.init_default_local=local,.read_address_value=read_local,.copy_value_to_local=copy,.get_default_value=default_value,.source_compare_to=compare};MOOriginalDamageTypeLookupOps p={.ctx=f,.empty=&e,.owns_lookup=own_lookup,.claim_is_empty=claim,.read_index=index_read,.write_index=index_write,.game_settings=settings,.damage_types=types,.list_count=count,.list_item=item,.damage_type_name=name,.virtual_get_id=id_name,.string_equality=eq};return marvel_original_damage_type_id_get(&p,ref(&f->id),9,&f->result);}
static unsigned tests;
static void check(F f,bool ok,const char*t,int32_t index,int result,unsigned writes){f.result=ref(&f.settings);assert(run(&f)==ok&&!strcmp(f.log,t)&&f.index==index&&f.writes==writes);assert(f.result.object==(result==-2?&f.settings:result<0?NULL:&f.row[result]));++tests;}
int main(void){F f={.index=-1,.count=3,.wanted=1,.values={1,2,1}};const char*full="QCVBAlrBXdBeISLNSLJMY=WSLNSLJMY=SLNSLJMY=WSLNISLIJ";check(f,true,full,2,2,2);
 for(unsigned i=1;i<=strlen(full);++i){F q=f;q.fail=i;q.result=ref(&q.settings);assert(!run(&q)&&q.n==i&&!strncmp(q.log,full,i)&&q.result.object==&q.settings);++tests;}
 f.index=1;check(f,true,"QCVBAlrBXdBeIISLIJ",1,1,0);
 f.index=-2;check(f,false,"QCVBAlrBXdBeIISLIJ",-2,-2,0);
 f.index=-1;f.count=0;check(f,true,"QCVBAlrBXdBeISLNI",-1,-1,0);
 f.empty=true;check(f,true,"QCVB",-1,-1,0);
 printf("PASS %u shared original DamageTypeID runtime lookup host cases\n",tests);return 0;}
