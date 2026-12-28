#include "marvel_source_actionset_combo_lookup.h"
#include <assert.h>
#include <stdio.h>
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputActionEnumerator{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceDirectionInputData{int32_t src,id,g;};
struct MarvelSourceDirectionInputs{const MarvelSourceDirectionInputData *rows[4];int32_t n;};
struct MarvelSourceDirectionEnumerator{const MarvelSourceDirectionInputs *list;int32_t i;};
static const MarvelSourceInputActionSet set={1};
static const MarvelSourceInputActionCollection actions={1};
static MarvelSourceInputActionEnumerator ae={1};
static const MarvelSourceScalarAction as[]={ {1},{2} };
static const MarvelSourceInputSetName name={1};
static const MarvelSourceDirectionInputData c1={0,8,99},c2={0,9,99},u1={0,8,-1},u2={0,9,-1},g1={0,8,0},g2={0,9,0},g3={0,9,3},g4={0,8,4},extra={0,17,0},unsupported={2,8,0};
typedef struct F{const MarvelSourceDirectionInputs *lists[2];unsigned rows,idx,depth,begun,disposed,names,gets,items,src_reads,id_reads,action_dispose;bool fail_read;MarvelSourceDirectionEnumerator es[3];}F;
static bool get_actions(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**out){(void)x;assert(s==&set);*out=&actions;return true;}
static bool begin_actions(void*x,const MarvelSourceInputActionCollection*l,MarvelSourceInputActionEnumerator**out){F*f=x;assert(l==&actions);f->idx=0;*out=&ae;return true;}
static bool move_action(void*x,MarvelSourceInputActionEnumerator*e,bool*out){F*f=x;assert(e==&ae);*out=f->idx<f->rows;if(*out)++f->idx;return true;}
static bool current_action(void*x,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**out){F*f=x;assert(e==&ae&&f->idx>0&&f->idx<=2);*out=&as[f->idx-1];return true;}
static bool dispose_action(void*x,MarvelSourceInputActionEnumerator*e){F*f=x;assert(e==&ae);++f->action_dispose;return true;}
static bool get_name(void*x,const MarvelSourceScalarAction*a,const MarvelSourceInputSetName**out){F*f=x;assert(a==&as[f->idx-1]);++f->names;*out=&name;return true;}
static bool get_inputs(void*x,const MarvelSourceScalarAction*a,int32_t type,const MarvelSourceDirectionInputs**out){F*f=x;assert(a==&as[f->idx-1]&&type==0);++f->gets;*out=f->lists[f->idx-1];return true;}
static bool count(void*x,const MarvelSourceDirectionInputs*l,int32_t*out){(void)x;*out=l->n;return true;}
static bool item(void*x,const MarvelSourceDirectionInputs*l,int32_t i,const MarvelSourceDirectionInputData**out){F*f=x;assert(i==0&&i<l->n);++f->items;*out=l->rows[i];return true;}
static bool begin_inputs(void*x,const MarvelSourceDirectionInputs*l,MarvelSourceDirectionEnumerator**out){F*f=x;assert(f->depth<3);MarvelSourceDirectionEnumerator*e=&f->es[f->depth++];e->list=l;e->i=-1;*out=e;++f->begun;return true;}
static bool move_inputs(void*x,MarvelSourceDirectionEnumerator*e,bool*out){F*f=x;assert(f->depth&&e==&f->es[f->depth-1]);++e->i;*out=e->i<e->list->n;return true;}
static bool current_input(void*x,MarvelSourceDirectionEnumerator*e,const MarvelSourceDirectionInputData**out){F*f=x;assert(f->depth&&e==&f->es[f->depth-1]&&e->i>=0&&e->i<e->list->n);*out=e->list->rows[e->i];return true;}
static bool dispose_inputs(void*x,MarvelSourceDirectionEnumerator*e){F*f=x;assert(f->depth&&e==&f->es[f->depth-1]);--f->depth;++f->disposed;return true;}
static bool source(void*x,const MarvelSourceDirectionInputData*p,int32_t*out){F*f=x;++f->src_reads;if(f->fail_read)return false;*out=p->src;return true;}
static bool id(void*x,const MarvelSourceDirectionInputData*p,int32_t*out){F*f=x;++f->id_reads;*out=p->id;return true;}
static bool group(void*x,const MarvelSourceDirectionInputData*p,int32_t*out){(void)x;*out=p->g;return true;}
static unsigned checks;
static void run(const MarvelSourceDirectionInputs *combo,const MarvelSourceDirectionInputs *a,const MarvelSourceDirectionInputs *b,unsigned rows,const MarvelSourceScalarAction *expected,bool fail,unsigned item_count,unsigned actions_read){
    F f={0};f.lists[0]=a;f.lists[1]=b;f.rows=rows;f.fail_read=fail;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps lc={0};lc.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&lc;o.get_actions=get_actions;o.begin_actions=begin_actions;o.move_next_action=move_action;o.current_action=current_action;o.dispose_actions=dispose_action;
    MarvelSourceInputActionLookupOps q={0};q.actionset=&o;q.get_scalar_name=get_name;
    MarvelSourceActionInputBindingsOps bind={0};bind.owner=&o;bind.list_count=count;
    MarvelSourceInputDirectionOps d={0};d.ctx=&f;d.begin_inputs=begin_inputs;d.move_next_input=move_inputs;d.get_current_input=current_input;d.dispose_inputs=dispose_inputs;
    MarvelSourceInputActionEdgeOps e={0};e.owner=&o;e.input_collections=&d;e.get_inputs=get_inputs;e.get_input_source=source;e.get_input_id=id;e.get_combo_group=group;
    MarvelSourceInputButtonMappingOps map={0};map.bindings=&bind;map.edges=&e;
    MarvelSourceInputSourceBindingOps sb={0};sb.bindings=&bind;
    MarvelSourceActionSetComboLookupOps p={&q,&map,&sb,item};
    const MarvelSourceScalarAction *out=&as[1];
    bool ok=marvel_source_input_set_find_action_by_combo(&p,&set,0,combo,&out);
    assert(ok==!fail&&out==(fail?&as[1]:expected));
    assert(f.depth==0&&f.begun==f.disposed&&f.action_dispose==(combo->n?1u:0u));
    assert(f.names==actions_read&&f.gets==actions_read&&f.items==item_count);++checks;
}
int main(void){
    const MarvelSourceDirectionInputs empty={{0},0},one={{&c1},1},two={{&c1,&c2},2},duplicate={{&c1,&c1},2};
    const MarvelSourceDirectionInputs ungroup={{&u1},1},unmatch={{&u2},1},grouped={{&g1,&g2},2},duplicateg={{&g1,&g1},2},superset={{&g1,&extra},2},g3only={{&g3},1},g4only={{&g4},1},unsupported_only={{&unsupported},1};
    run(&empty,&ungroup,0,1,0,false,0,0);
    run(&two,&ungroup,0,1,&as[0],false,1,1);
    run(&one,&unmatch,&ungroup,2,&as[1],false,2,2);
    run(&two,&grouped,0,1,&as[0],false,0,1);
    run(&duplicate,&duplicateg,0,1,&as[0],false,0,1);
    run(&one,&superset,0,1,0,false,0,1);
    run(&one,&g4only,0,1,0,false,0,1);
    run(&one,&unsupported_only,0,1,0,false,0,1);
    run(&one,0,&ungroup,2,&as[1],false,1,2);
    run(&one,&ungroup,0,1,0,true,0,1);
    const MarvelSourceDirectionInputs second={{&c2},1};run(&second,&g3only,0,1,&as[0],false,0,1);
    printf("PASS %u original combo metadata lookup checks\n",checks);
}
