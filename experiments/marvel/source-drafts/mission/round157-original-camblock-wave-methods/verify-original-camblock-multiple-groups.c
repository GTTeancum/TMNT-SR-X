#include "marvel_original_camblock_wave.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalCamBlock{int token;};static MarvelOriginalCamBlock self={1};
struct MarvelOriginalContextManager{int token;};static const MarvelOriginalContextManager cm={1};
struct MarvelOriginalWaveList{int token;};static const MarvelOriginalWaveList waves={1};
struct MarvelOriginalGameObjectPoolManager{int token;};static const MarvelOriginalGameObjectPoolManager pool={1};
struct MarvelOriginalSourceString{const char*text;};static const MarvelOriginalSourceString id1={"A"},id2={"A"};
struct MarvelOriginalGroupId{const MarvelOriginalSourceString*name;};static const MarvelOriginalGroupId g0={&id1},g1={&id2};
struct MarvelOriginalWaveInfo{const MarvelOriginalGroupId*group;int32_t mask;};static const MarvelOriginalWaveInfo rows[]={{&g0,1},{&g1,1},{&g1,2},{&g0,1},{&g1,2}};
struct MarvelOriginalDuplicateIndexList{int32_t values[8];unsigned n;};
struct MarvelOriginalWaveToDuplicate{const MarvelOriginalGroupId*group;int32_t size;};
struct MarvelOriginalWaveDuplicateList{MarvelOriginalWaveToDuplicate*rows[8];unsigned n;};
struct MarvelOriginalWaveDuplicateEnumerator{unsigned i;};
struct MarvelOriginalDuplicateClosure{MarvelOriginalCamBlock*self;int32_t i;const MarvelOriginalDuplicatePredicate*pred;};
struct MarvelOriginalDuplicatePredicate{const MarvelOriginalWaveDuplicateGroupOps*ops;const MarvelOriginalDuplicateClosure*closure;MarvelOriginalDuplicatePredicateFn fn;};
typedef struct F{char trace[2048];size_t n,fail;bool editor;int32_t count;unsigned allocated,delegate_count,published,disposed;MarvelOriginalDuplicateIndexList idx;MarvelOriginalDuplicateClosure closure;MarvelOriginalDuplicatePredicate pred;MarvelOriginalWaveToDuplicate rec[8];MarvelOriginalWaveDuplicateList needs;MarvelOriginalWaveDuplicateEnumerator enumerator;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
static bool new_closure(void*v,MarvelOriginalDuplicateClosure**out){F*f=v;FAIL('N');*out=&f->closure;return true;}
static bool write_self(void*v,MarvelOriginalDuplicateClosure*c,MarvelOriginalCamBlock*s){F*f=v;assert(c==&f->closure&&s==&self);FAIL('S');c->self=s;return true;}
static bool read_self(void*v,const MarvelOriginalDuplicateClosure*c,MarvelOriginalCamBlock**out){F*f=v;assert(c==&f->closure);FAIL('s');*out=c->self;return true;}
static bool write_i(void*v,MarvelOriginalDuplicateClosure*c,int32_t i){F*f=v;assert(c==&f->closure);FAIL('W');c->i=i;return true;}
static bool read_i(void*v,const MarvelOriginalDuplicateClosure*c,int32_t*out){F*f=v;assert(c==&f->closure);FAIL('i');*out=c->i;return true;}
static bool read_pred(void*v,const MarvelOriginalDuplicateClosure*c,const MarvelOriginalDuplicatePredicate**out){F*f=v;assert(c==&f->closure);FAIL('p');*out=c->pred;return true;}
static bool new_pred(void*v,const MarvelOriginalWaveDuplicateGroupOps*o,const MarvelOriginalDuplicateClosure*c,MarvelOriginalDuplicatePredicateFn fn,const MarvelOriginalDuplicatePredicate**out){F*f=v;assert(c==&f->closure&&fn);FAIL('D');++f->delegate_count;f->pred=(MarvelOriginalDuplicatePredicate){o,c,fn};*out=&f->pred;return true;}
static bool write_pred(void*v,MarvelOriginalDuplicateClosure*c,const MarvelOriginalDuplicatePredicate*p){F*f=v;assert(c==&f->closure&&p==&f->pred);FAIL('P');c->pred=p;return true;}
static bool context(void*v,const MarvelOriginalContextManager**out){F*f=v;FAIL('C');*out=&cm;return true;}
static bool editor(void*v,const MarvelOriginalContextManager*p,bool*out){F*f=v;assert(p==&cm);FAIL('E');*out=f->editor;return true;}
static bool new_needs(void*v,MarvelOriginalWaveDuplicateList**out){F*f=v;FAIL('L');*out=&f->needs;return true;}
static bool get_indexes(void*v,MarvelOriginalCamBlock*s,MarvelOriginalDuplicateIndexList**out){F*f=v;assert(s==&self);FAIL('x');*out=&f->idx;return true;}
static bool contains(void*v,MarvelOriginalDuplicateIndexList*l,int32_t i,bool*out){F*f=v;assert(l==&f->idx);FAIL('k');*out=false;for(unsigned j=0;j<l->n;++j)if(l->values[j]==i)*out=true;return true;}
static bool add_index(void*v,MarvelOriginalDuplicateIndexList*l,int32_t i){F*f=v;assert(l==&f->idx&&l->n<8);FAIL('+');l->values[l->n++]=i;return true;}
static bool wave_list(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveList**out){F*f=v;assert(s==&self);FAIL('w');*out=&waves;return true;}
static bool wave_count(void*v,const MarvelOriginalWaveList*l,int32_t*out){F*f=v;assert(l==&waves);FAIL('c');*out=f->count;return true;}
static bool wave_item(void*v,const MarvelOriginalWaveList*l,int32_t i,const MarvelOriginalWaveInfo**out){F*f=v;assert(l==&waves&&i>=0&&i<f->count);FAIL('a');*out=&rows[i];return true;}
static bool wave_group(void*v,const MarvelOriginalWaveInfo*w,const MarvelOriginalGroupId**out){F*f=v;FAIL('g');*out=w->group;return true;}
static bool group_name(void*v,const MarvelOriginalGroupId*g,const MarvelOriginalSourceString**out){F*f=v;FAIL('n');*out=g->name;return true;}
static bool string_equal(void*v,const MarvelOriginalSourceString*a,const MarvelOriginalSourceString*b,bool*out){F*f=v;FAIL('=');*out=(a==b)||(a&&b&&!strcmp(a->text,b->text));return true;}
static bool available(void*v,const MarvelOriginalWaveInfo*w,int32_t*out){F*f=v;FAIL('d');*out=w->mask;return true;}
static bool find(void*v,MarvelOriginalWaveDuplicateList*l,const MarvelOriginalDuplicatePredicate*p,MarvelOriginalWaveToDuplicate**out){F*f=v;assert(l==&f->needs&&p==&f->pred);FAIL('F');*out=NULL;for(unsigned i=0;i<l->n;++i){bool match;if(!p->fn(p->ops,v,p->closure,l->rows[i],&match))return false;if(match){*out=l->rows[i];break;}}return true;}
static bool new_rec(void*v,MarvelOriginalWaveToDuplicate**out){F*f=v;assert(f->allocated<8);FAIL('R');*out=&f->rec[f->allocated++];return true;}
static bool read_group(void*v,const MarvelOriginalWaveToDuplicate*r,const MarvelOriginalGroupId**out){F*f=v;FAIL('G');*out=r->group;return true;}
static bool write_group(void*v,MarvelOriginalWaveToDuplicate*r,const MarvelOriginalGroupId*g){F*f=v;FAIL('H');r->group=g;return true;}
static bool read_size(void*v,const MarvelOriginalWaveToDuplicate*r,int32_t*out){F*f=v;FAIL('Z');*out=r->size;return true;}
static bool write_size(void*v,MarvelOriginalWaveToDuplicate*r,int32_t size){F*f=v;FAIL('U');r->size=size;return true;}
static bool add_need(void*v,MarvelOriginalWaveDuplicateList*l,MarvelOriginalWaveToDuplicate*r){F*f=v;assert(l==&f->needs&&l->n<8);FAIL('A');l->rows[l->n++]=r;return true;}
static bool open_needs(void*v,MarvelOriginalWaveDuplicateList*l,MarvelOriginalWaveDuplicateEnumerator**out){F*f=v;assert(l==&f->needs);FAIL('O');*out=&f->enumerator;return true;}
static bool move(void*v,MarvelOriginalWaveDuplicateEnumerator*e,bool*out){F*f=v;assert(e==&f->enumerator);FAIL('m');*out=e->i++<f->needs.n;return true;}
static bool current(void*v,MarvelOriginalWaveDuplicateEnumerator*e,const MarvelOriginalWaveToDuplicate**out){F*f=v;assert(e==&f->enumerator);FAIL('b');*out=f->needs.rows[e->i-1];return true;}
static bool dispose(void*v,MarvelOriginalWaveDuplicateEnumerator*e){F*f=v;assert(e==&f->enumerator);++f->disposed;return visit(f,'!');}
static bool pool_get(void*v,const MarvelOriginalGameObjectPoolManager**out){F*f=v;FAIL('Q');*out=&pool;return true;}
static bool pool_add(void*v,const MarvelOriginalGameObjectPoolManager*p,const MarvelOriginalGroupId*g,int32_t size,bool has_seed,int32_t seed){F*f=v;assert(p==&pool&&!has_seed&&seed==0&&g==f->needs.rows[f->published]->group&&size==f->needs.rows[f->published]->size);FAIL('T');++f->published;return true;}
static const MarvelOriginalWaveDuplicateGroupOps ops={.duplicate={.wave={.get_waves=wave_list,.list_count=wave_count,.list_item=wave_item,.read_available_difficulty=available},.get_group_id=wave_group,.get_id=group_name,.source_string_equal=string_equal},.new_closure=new_closure,.closure_write_self=write_self,.closure_read_self=read_self,.closure_write_i=write_i,.closure_read_i=read_i,.closure_read_predicate=read_pred,.new_predicate=new_pred,.closure_write_predicate=write_pred,.get_context_manager=context,.get_editor_mode=editor,.new_needs_list=new_needs,.get_duplicate_indexes=get_indexes,.indexes_contains=contains,.indexes_add=add_index,.needs_find=find,.new_need=new_rec,.need_read_group=read_group,.need_write_group=write_group,.need_read_size=read_size,.need_write_size=write_size,.needs_add=add_need,.open_needs=open_needs,.move_need=move,.current_need=current,.dispose_needs=dispose,.get_pool_manager=pool_get,.add_instanced_group_pool=pool_add};
static bool run(F*f){MarvelOriginalWaveDuplicateGroupOps o=ops;o.duplicate.wave.ctx=f;return marvel_original_camblock_handle_multiple_instance_groups(&o,&self);}
int main(void){
    unsigned checks=0;F f={.editor=true};assert(run(&f)&&!strcmp(f.trace,"NSCE"));++checks;
    f=(F){0};assert(run(&f)&&!strcmp(f.trace,"NSCELWiwcOm!"));++checks;
    f=(F){.count=5,.idx={{3},1}};assert(run(&f));
    assert(f.idx.n==4&&f.idx.values[0]==3&&f.idx.values[1]==1&&f.idx.values[2]==3&&f.idx.values[3]==4);
    assert(f.delegate_count==1&&f.allocated==2&&f.needs.n==2&&f.published==2&&f.disposed==1&&f.rec[0].group==&g0&&f.rec[0].size==2&&f.rec[1].group==&g1&&f.rec[1].size==1);
    assert(strstr(f.trace,"pDPFRwiagHUAx+")&&strstr(f.trace,"pFGswiagZUx+")&&strstr(f.trace,"pFGswiagRwiagHUAx+"));
    assert(strstr(f.trace,"OmbQGZTmbQGZTm!")!=NULL);++checks;
    char full[2048];strcpy(full,f.trace);
    for(size_t i=1;i<=strlen(full);++i){f=(F){.count=5,.idx={{3},1},.fail=i};assert(!run(&f));char p[2048]={0};memcpy(p,full,i);bool opened=false;unsigned disposed=0;for(size_t j=0;j<i;++j){if(full[j]=='O'&&j+1<i)opened=true;if(full[j]=='!'){opened=false;++disposed;}}if(opened){strcat(p,"!");++disposed;}assert(!strcmp(f.trace,p)&&f.disposed==disposed);++checks;}
    printf("PASS %u shared duplicate-group lifecycle checks\n",checks);return 0;
}
