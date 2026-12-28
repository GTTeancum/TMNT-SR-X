#include "marvel_source_actionset_save_read_traversal.h"
#include <stdio.h>
#include <assert.h>
#include <string.h>
struct MarvelSourceInputSaveReader{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSet{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
struct MarvelSourceInputActionCollection{int n;};
struct MarvelSourceInputActionEnumerator{int n;};
struct MarvelSourceInputDirectionCollection{int n;};
struct MarvelSourceInputDirectionEnumerator{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceDirectionAction{int n;};
static const MarvelSourceInputSaveReader reader={1};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSet set={1},tmp_set={2};
static const MarvelSourceInputActionSetList sets={1};
static MarvelSourceInputSetEnumerator es={1};
static const MarvelSourceInputActionCollection ca={1},empty_a={2};
static MarvelSourceInputActionEnumerator ea={1};
static const MarvelSourceInputDirectionCollection cd={1},empty_d={2};
static MarvelSourceInputDirectionEnumerator ed={1};
static const MarvelSourceInputSetName names[]={{1},{2},{3},{4},{5},{6}};
static const MarvelSourceScalarAction action={1},tmp_action={2};
static const MarvelSourceDirectionAction direction={1},tmp_direction={2};
typedef struct F{
    int32_t counts[5];const MarvelSourceInputSetName *names[8];unsigned ci,ni,mc,ac,dc,n,fail,read_a,read_d,temp_s,temp_a,temp_d;
    bool empty_a,empty_d;
    char trace[160];
}F;
static bool v(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool integer(void*x,const MarvelSourceInputSaveReader*r,int32_t*out){F*f=x;assert(r==&reader&&f->ci<5);if(!v(f,'#'))return false;*out=f->counts[f->ci++];return true;}
static bool string(void*x,const MarvelSourceInputSaveReader*r,const MarvelSourceInputSetName**out){F*f=x;assert(r==&reader&&f->ni<8);if(!v(f,'s'))return false;*out=f->names[f->ni++];return true;}
static bool reg(void*x,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**out){F*f=x;assert(m==&manager);if(!v(f,'M'))return false;*out=&sets;return true;}
static bool bs(void*x,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**out){F*f=x;assert(l==&sets);if(!v(f,'B'))return false;f->mc=0;*out=&es;return true;}
static bool ms(void*x,MarvelSourceInputSetEnumerator*e,bool*out){F*f=x;assert(e==&es);if(!v(f,'>'))return false;*out=f->mc++==0;return true;}
static bool cs(void*x,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**out){F*f=x;assert(e==&es);if(!v(f,'S'))return false;*out=&set;return true;}
static bool ds(void*x,MarvelSourceInputSetEnumerator*e){F*f=x;assert(e==&es);return v(f,'Z');}
static bool sn(void*x,const MarvelSourceInputActionSet*p,const MarvelSourceInputSetName**out){F*f=x;assert(p==&set);if(!v(f,'n'))return false;*out=&names[0];return true;}
static bool eq(void*x,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool*out){F*f=x;if(!v(f,'='))return false;*out=a==b;return true;}
static bool compare(void*x,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool ignore,int32_t*out){F*f=x;assert(ignore);if(!v(f,'='))return false;*out=a==b?0:1;return true;}
static bool ga(void*x,const MarvelSourceInputActionSet*p,const MarvelSourceInputActionCollection**out){F*f=x;assert(p==&set||p==&tmp_set);if(!v(f,'A'))return false;*out=p==&set?&ca:&empty_a;return true;}
static bool ba(void*x,const MarvelSourceInputActionCollection*p,MarvelSourceInputActionEnumerator**out){F*f=x;assert(p==&ca||p==&empty_a);if(!v(f,'b'))return false;f->empty_a=p==&empty_a;f->ac=0;*out=&ea;return true;}
static bool ma(void*x,MarvelSourceInputActionEnumerator*e,bool*out){F*f=x;assert(e==&ea);if(!v(f,'>'))return false;*out=!f->empty_a&&f->ac++==0;return true;}
static bool aa(void*x,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**out){F*f=x;assert(e==&ea);if(!v(f,'a'))return false;*out=&action;return true;}
static bool da(void*x,MarvelSourceInputActionEnumerator*e){F*f=x;assert(e==&ea);return v(f,'z');}
static bool an(void*x,const MarvelSourceScalarAction*p,const MarvelSourceInputSetName**out){F*f=x;assert(p==&action);if(!v(f,'n'))return false;*out=&names[1];return true;}
static bool gd(void*x,const MarvelSourceInputActionSet*p,const MarvelSourceInputDirectionCollection**out){F*f=x;assert(p==&set||p==&tmp_set);if(!v(f,'D'))return false;*out=p==&set?&cd:&empty_d;return true;}
static bool bd(void*x,const MarvelSourceInputDirectionCollection*p,MarvelSourceInputDirectionEnumerator**out){F*f=x;assert(p==&cd||p==&empty_d);if(!v(f,'b'))return false;f->empty_d=p==&empty_d;f->dc=0;*out=&ed;return true;}
static bool md(void*x,MarvelSourceInputDirectionEnumerator*e,bool*out){F*f=x;assert(e==&ed);if(!v(f,'>'))return false;*out=!f->empty_d&&f->dc++==0;return true;}
static bool dd(void*x,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**out){F*f=x;assert(e==&ed);if(!v(f,'d'))return false;*out=&direction;return true;}
static bool zd(void*x,MarvelSourceInputDirectionEnumerator*e){F*f=x;assert(e==&ed);return v(f,'z');}
static bool dn(void*x,const MarvelSourceDirectionAction*p,const MarvelSourceInputSetName**out){F*f=x;assert(p==&direction);if(!v(f,'n'))return false;*out=&names[2];return true;}
static bool ns(void*x,const MarvelSourceInputActionSet**out){F*f=x;if(!v(f,'T'))return false;++f->temp_s;*out=&tmp_set;return true;}
static bool na(void*x,const MarvelSourceScalarAction**out){F*f=x;if(!v(f,'t'))return false;++f->temp_a;*out=&tmp_action;return true;}
static bool nd(void*x,const MarvelSourceDirectionAction**out){F*f=x;if(!v(f,'u'))return false;++f->temp_d;*out=&tmp_direction;return true;}
static bool ra(void*x,const MarvelSourceScalarAction*p,const MarvelSourceInputSaveReader*r,int32_t ver){F*f=x;assert(r==&reader&&ver==-17&&(p==&action||p==&tmp_action));assert((f->names[f->ni-1]==&names[1]&&f->temp_s==0)?p==&action:p==&tmp_action);if(!v(f,'R'))return false;++f->read_a;return true;}
static bool rd(void*x,const MarvelSourceDirectionAction*p,const MarvelSourceInputSaveReader*r,int32_t ver){F*f=x;assert(r==&reader&&ver==-17&&(p==&direction||p==&tmp_direction));assert((f->names[f->ni-1]==&names[2]&&f->temp_s==0)?p==&direction:p==&tmp_direction);if(!v(f,'Q'))return false;++f->read_d;return true;}
static unsigned checks;
static void run(F f,bool mgr,const char*trace,bool expected,unsigned sa,unsigned aa_count,unsigned dd_count,unsigned ar,unsigned dr){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps o={0};o.lifecycle=&l;o.read_action_sets=reg;o.begin_sets=bs;o.move_next_set=ms;o.current_set=cs;o.dispose_sets=ds;o.get_actions=ga;o.begin_actions=ba;o.move_next_action=ma;o.current_action=aa;o.dispose_actions=da;
    MarvelSourceInputActionLookupOps q={0};q.actionset=&o;q.get_set_name=sn;q.string_equals=eq;q.get_scalar_name=an;q.compare_name=compare;q.get_directions=gd;q.begin_directions=bd;q.move_next_direction=md;q.current_direction=dd;q.dispose_directions=zd;q.get_direction_name=dn;
    MarvelSourceInputSaveReadTraversalOps p={&q,integer,string,ns,na,nd,ra,rd};
    bool ok=mgr?marvel_source_input_action_manager_read_save(&p,&manager,&reader,-17):marvel_source_input_action_set_read_save(&p,&set,&reader,-17);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.temp_s==sa&&f.temp_a==aa_count&&f.temp_d==dd_count&&f.read_a==ar&&f.read_d==dr);++checks;
}
int main(void){
    F f={0};f.counts[0]=1;f.counts[1]=1;f.counts[2]=1;f.names[0]=&names[0];f.names[1]=&names[1];f.names[2]=&names[2];
    run(f,true,"#sMB>Sn=Z#sAb>an=zR#sDb>dn=zQ",true,0,0,0,1,1);
    f.names[0]=&names[3];run(f,true,"#sMB>Sn=>ZT#sAb>ztR#sDb>zuQ",true,1,1,1,1,1);
    f.names[0]=&names[0];f.names[1]=&names[4];f.names[2]=&names[5];
    run(f,true,"#sMB>Sn=Z#sAb>an=>ztR#sDb>dn=>zuQ",true,0,1,1,1,1);
    f.fail=21;run(f,true,"#sMB>Sn=Z#sAb>an=>ztR",false,0,1,0,0,0);f.fail=0;
    f.counts[0]=-1;run(f,true,"#",true,0,0,0,0,0);
    f.counts[0]=-1;f.counts[1]=-5;run(f,false,"##",true,0,0,0,0,0);
    f.counts[0]=0;f.counts[1]=1;f.names[0]=&names[2];run(f,false,"##sDb>dn=zQ",true,0,0,0,0,1);
    f.fail=11;run(f,false,"##sDb>dn=zQ",false,0,0,0,0,0);
    printf("PASS %u original actionset read traversal checks\n",checks);
}
