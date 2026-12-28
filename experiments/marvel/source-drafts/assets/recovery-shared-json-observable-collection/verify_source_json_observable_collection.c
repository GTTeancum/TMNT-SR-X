#include "marvel_source_json_observable_collection.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceObservableCollectionType{int n;};
struct MarvelSourceObservableCollection{int n;};
struct MarvelSourceObservableList{int n;};
struct MarvelSourceObservableView{int n;};
struct MarvelSourceObservableValue{int n;};
struct MarvelSourceObservableListEnumerator{int n;};
struct MarvelSourceObservableViewEnumerator{int n;};
struct MarvelSourceObservableChangedDelegate{int n;};
struct MarvelSourceObservableListInterfaceEnumerator{int n;};
static const MarvelSourceObservableCollectionType types[]={{1},{2},{3}};
static const MarvelSourceObservableCollection wrapper={1};
static const MarvelSourceObservableList lists[]={{0},{1},{2},{3}};
static const MarvelSourceObservableView views[]={{0},{1},{2},{3}};
static const MarvelSourceObservableValue val={1};
static MarvelSourceObservableListEnumerator le={1};
static MarvelSourceObservableViewEnumerator ve={1};
static const MarvelSourceObservableChangedDelegate delegate={1};
static const MarvelSourceObservableListInterfaceEnumerator iface={1};
typedef struct F{
    unsigned n,fail,lr,cr,ni,disposed,adds,clears,stores;
    bool sync,null_view,null_list,list_removed,view_removed,subscribed;
    const MarvelSourceObservableList *last_l;
    const MarvelSourceObservableView *last_v;
    const MarvelSourceObservableCollectionType *type;
    char trace[64];
}F;
static bool v(F*f,char c){assert(f->n+2<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool new_list(void*x,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableList**out){F*f=x;assert(t==f->type);if(!v(f,'L'))return false;*out=&lists[0];return true;}
static bool new_coll(void*x,const MarvelSourceObservableCollectionType*t,const MarvelSourceObservableView**out){F*f=x;assert(t==f->type);if(!v(f,'C'))return false;*out=&views[0];return true;}
static bool write_list(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableList*l){F*f=x;assert(c==&wrapper&&l==&lists[0]);if(!v(f,'l'))return false;++f->stores;return true;}
static bool write_coll(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableView*w){F*f=x;assert(c==&wrapper&&w==&views[0]);if(!v(f,'c'))return false;++f->stores;return true;}
static bool read_list(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableList**out){F*f=x;assert(c==&wrapper&&f->lr<4);if(!v(f,'I'))return false;*out=f->last_l=f->null_list?0:&lists[f->lr++];return true;}
static bool read_coll(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableView**out){F*f=x;assert(c==&wrapper&&f->cr<4);if(!v(f,'V'))return false;*out=f->last_v=f->null_view?0:&views[f->cr++];return true;}
static bool read_sync(void*x,const MarvelSourceObservableCollection*c,bool*out){F*f=x;assert(c==&wrapper);if(!v(f,'G'))return false;*out=f->sync;return true;}
static bool write_sync(void*x,const MarvelSourceObservableCollection*c,bool b){F*f=x;assert(c==&wrapper);if(!v(f,b?'T':'F'))return false;f->sync=b;return true;}
static bool object(void*x,const MarvelSourceObservableCollection*c){F*f=x;assert(c==&wrapper);return v(f,'O');}
static bool make_delegate(void*x,const MarvelSourceObservableCollection*c,const MarvelSourceObservableChangedDelegate**out){F*f=x;assert(c==&wrapper);if(!v(f,'D'))return false;*out=&delegate;return true;}
static bool subscribe(void*x,const MarvelSourceObservableView*w,const MarvelSourceObservableChangedDelegate*d){F*f=x;assert(w==f->last_v&&d==&delegate);if(!v(f,'U'))return false;f->subscribed=true;return true;}
static bool clear_list(void*x,const MarvelSourceObservableList*l){F*f=x;assert(l==f->last_l);if(!v(f,'k'))return false;++f->clears;return true;}
static bool clear_coll(void*x,const MarvelSourceObservableView*c){F*f=x;assert(c==f->last_v);if(!v(f,'K'))return false;++f->clears;return true;}
static bool add_list(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableValue*p){F*f=x;assert(l==f->last_l&&(p==&val||!p));if(!v(f,'a'))return false;++f->adds;return true;}
static bool add_coll(void*x,const MarvelSourceObservableView*c,const MarvelSourceObservableValue*p){F*f=x;assert(c==f->last_v&&(p==&val||!p));if(!v(f,'A'))return false;++f->adds;return true;}
static bool remove_list(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableValue*p,bool*out){F*f=x;assert(l==f->last_l&&p==&val);if(!v(f,'r'))return false;*out=f->list_removed;return true;}
static bool remove_coll(void*x,const MarvelSourceObservableView*c,const MarvelSourceObservableValue*p,bool*out){F*f=x;assert(c==f->last_v&&p==&val);if(!v(f,'R'))return false;*out=f->view_removed;return true;}
static bool count(void*x,const MarvelSourceObservableList*l,int32_t*out){F*f=x;assert(l==f->last_l);if(!v(f,'N'))return false;*out=17;return true;}
static bool readonly(void*x,const MarvelSourceObservableList*l,bool*out){F*f=x;assert(l==f->last_l);if(!v(f,'Q'))return false;*out=true;return true;}
static bool item(void*x,const MarvelSourceObservableList*l,int32_t a,const MarvelSourceObservableValue**out){F*f=x;assert(l==f->last_l&&a==-5);if(!v(f,'i'))return false;*out=0;return true;}
static bool indexof(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableValue*p,int32_t*out){F*f=x;assert(l==f->last_l&&p==&val);if(!v(f,'j'))return false;*out=-1;return true;}
static bool contains(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableValue*p,bool*out){F*f=x;assert(l==f->last_l&&p==&val);if(!v(f,'q'))return false;*out=false;return true;}
static bool begin_list(void*x,const MarvelSourceObservableList*l,MarvelSourceObservableListEnumerator**out){F*f=x;assert(l==f->last_l);if(!v(f,'b'))return false;*out=&le;return true;}
static bool move_list(void*x,MarvelSourceObservableListEnumerator*e,bool*out){F*f=x;assert(e==&le);if(!v(f,'m'))return false;*out=f->ni++<2;return true;}
static bool current_list(void*x,MarvelSourceObservableListEnumerator*e,const MarvelSourceObservableValue**out){F*f=x;assert(e==&le&&f->ni<=2);if(!v(f,'p'))return false;*out=f->ni==1?&val:0;return true;}
static bool dispose_list(void*x,MarvelSourceObservableListEnumerator*e){F*f=x;assert(e==&le);++f->disposed;return v(f,'d');}
static bool begin_coll(void*x,const MarvelSourceObservableView*w,MarvelSourceObservableViewEnumerator**out){F*f=x;assert(w==f->last_v);if(!v(f,'B'))return false;*out=&ve;return true;}
static bool move_coll(void*x,MarvelSourceObservableViewEnumerator*e,bool*out){F*f=x;assert(e==&ve);if(!v(f,'M'))return false;*out=f->ni++<2;return true;}
static bool current_coll(void*x,MarvelSourceObservableViewEnumerator*e,const MarvelSourceObservableValue**out){F*f=x;assert(e==&ve&&f->ni<=2);if(!v(f,'P'))return false;*out=f->ni==1?&val:0;return true;}
static bool dispose_coll(void*x,MarvelSourceObservableViewEnumerator*e){F*f=x;assert(e==&ve);++f->disposed;return v(f,'E');}
static bool get_interface(void*x,const MarvelSourceObservableList*l,const MarvelSourceObservableListInterfaceEnumerator**out){F*f=x;assert(l==f->last_l);if(!v(f,'J'))return false;*out=&iface;return true;}
static unsigned checks;
static void run(F f,int route,const char*trace,bool expected,bool sync,unsigned adds,unsigned clears,unsigned disposed,bool result){
    MarvelSourceJsonObservableCollectionOps o={&f,f.type,new_list,write_list,read_list,new_coll,write_coll,read_coll,read_sync,write_sync,object,make_delegate,subscribe,clear_list,clear_coll,add_list,add_coll,remove_list,remove_coll,count,readonly,item,indexof,contains,begin_list,move_list,current_list,dispose_list,begin_coll,move_coll,current_coll,dispose_coll,get_interface};
    const MarvelSourceObservableList *l=&lists[3];const MarvelSourceObservableView *w=&views[3];const MarvelSourceObservableValue *p=&val;
    const MarvelSourceObservableListInterfaceEnumerator *ie=0;
    int32_t i=-99;bool r=true;
    bool ok=route==0?marvel_source_json_observable_collection_ctor(&o,&wrapper):
        route==1?marvel_source_json_observable_sync_collection_to_list(&o,&wrapper):
        route==2?marvel_source_json_observable_sync_list_to_collection(&o,&wrapper):
        route==3?marvel_source_json_observable_on_collection_changed(&o,&wrapper):
        route==4?marvel_source_json_observable_add(&o,&wrapper,&val):
        route==5?marvel_source_json_observable_clear(&o,&wrapper):
        route==6?marvel_source_json_observable_remove(&o,&wrapper,&val,&r):
        route==7?marvel_source_json_observable_get_list(&o,&wrapper,&l):
        route==8?marvel_source_json_observable_get_collection(&o,&wrapper,&w):
        route==9?marvel_source_json_observable_count(&o,&wrapper,&i):
        route==10?marvel_source_json_observable_is_read_only(&o,&wrapper,&r):
        route==11?marvel_source_json_observable_get_item(&o,&wrapper,-5,&p):
        route==12?marvel_source_json_observable_index_of(&o,&wrapper,&val,&i):
                  route==13?marvel_source_json_observable_contains(&o,&wrapper,&val,&r):
                  marvel_source_json_observable_get_enumerator(&o,&wrapper,&ie);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.sync==sync&&f.adds==adds&&f.clears==clears&&f.disposed==disposed);
    if(route==0&&expected)assert(f.stores==2&&f.subscribed);
    if(route==6||route==10||route==13)assert(r==(expected?result:true));
    if(route==7)assert(l==(expected?(f.null_list?0:&lists[0]):&lists[3]));
    if(route==8)assert(w==(expected?(f.null_view?0:&views[0]):&views[3]));
    if(route==9)assert(i==(expected?17:-99));
    if(route==11)assert(p==(expected?0:&val));
    if(route==12)assert(i==(expected?-1:-99));
    if(route==14)assert(ie==(expected?&iface:0));
    ++checks;
}
int main(void){
    F f={0};f.type=&types[0];run(f,0,"LlCcTOVDU",true,true,0,0,0,false);
    f.type=&types[1];run(f,0,"LlCcTOVDU",true,true,0,0,0,false);
    f.null_view=true;run(f,0,"LlCcTOVD",false,true,0,0,0,false);f.null_view=false;
    f.type=&types[2];run(f,1,"G",true,false,0,0,0,false);run(f,3,"G",true,false,0,0,0,false);
    f.sync=true;run(f,1,"GFVKIbmpVAmpVAmdT",true,true,2,1,1,false);
    run(f,2,"GFIkVBMPIaMPIaMET",true,true,2,1,1,false);
    run(f,3,"GFIkVBMPIaMPIaMET",true,true,2,1,1,false);
    f.fail=9;run(f,1,"GFVKIbmpVd",false,false,0,1,1,false);
    f.fail=0;run(f,4,"IaVA",true,true,2,0,0,false);run(f,5,"IkVK",true,true,0,2,0,false);
    f.list_removed=false;run(f,6,"Ir",true,true,0,0,0,false);
    f.list_removed=true;run(f,6,"IrVR",true,true,0,0,0,false);
    f.view_removed=true;run(f,6,"IrVR",true,true,0,0,0,true);
    run(f,7,"I",true,true,0,0,0,false);run(f,8,"V",true,true,0,0,0,false);
    f.null_list=true;run(f,7,"I",true,true,0,0,0,false);run(f,4,"I",false,true,0,0,0,false);f.null_list=false;
    run(f,9,"IN",true,true,0,0,0,false);run(f,10,"IQ",true,true,0,0,0,true);
    run(f,11,"Ii",true,true,0,0,0,false);run(f,12,"Ij",true,true,0,0,0,false);run(f,13,"Iq",true,true,0,0,0,false);
    run(f,14,"IJ",true,true,0,0,0,false);
    f.fail=2;run(f,14,"IJ",false,true,0,0,0,false);
    printf("PASS %u original generic observable collection checks\n",checks);
    return 0;
}
