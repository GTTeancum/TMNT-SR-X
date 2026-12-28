#include "marvel_original_attack_list_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalStandardAttackRef Ref;
typedef struct{char log[64];unsigned n,fail,visits,inits;bool null_items;Ref name,captured,names[3],result;MOAttackLookupCall call;}F;
static bool mark(F*f,char c){assert(f->n+1<sizeof f->log);f->log[f->n++]=c;f->log[f->n]=0;return f->n!=f->fail;}
static bool own(void*x,const MOAttackLookupCall*q,Ref n){F*f=x;assert(q==&f->call&&n==f->name);return mark(f,'Q');}
static bool closure(void*x,const MOAttackLookupCall*q,Ref*out){F*f=x;assert(q==&f->call);if(!mark(f,'C'))return false;*out=21;return true;}
static bool store(void*x,Ref c,Ref n){F*f=x;assert(c==21&&n==f->name);if(!mark(f,'W'))return false;f->captured=n;return true;}
static bool items(void*x,const MOAttackLookupCall*q,Ref*out){F*f=x;assert(q==&f->call);if(!mark(f,'I'))return false;*out=f->null_items?0:22;return true;}
static bool predicate(void*x,const MOAttackLookupCall*q,Ref c,unsigned method,Ref*out){F*f=x;assert(q==&f->call&&c==21&&method==11059);if(!mark(f,'P'))return false;*out=23;return true;}
static bool own_pred(void*x,const MOAttackLookupPredicateCall*q,Ref r){F*f=x;assert(q->closure==21&&q->source_visit==100+f->visits&&r==30+f->visits);return mark(f,'q');}
static bool attack_name(void*x,const MOAttackLookupPredicateCall*q,Ref r,Ref*out){F*f=x;assert(q->closure==21&&r>=30&&r<=32);if(!mark(f,'N'))return false;*out=f->names[r-30];return true;}
static bool captured(void*x,const MOAttackLookupPredicateCall*q,Ref*out){F*f=x;assert(q->closure==21);if(!mark(f,'R'))return false;*out=f->captured;return true;}
static bool eq(void*x,Ref l,Ref r,bool*out){F*f=x;assert(r==f->captured);if(!mark(f,'E'))return false;*out=l==r;return true;}
static bool find(void*x,const MOAttackLookupCall*q,Ref list,Ref pred,const MOOriginalAttackLookupOps*p,Ref*out){F*f=x;assert(q==&f->call&&list==22&&pred==23&&p->ctx==f);if(!mark(f,'F'))return false;for(unsigned i=0;i<3;++i){bool same;MOAttackLookupPredicateCall c={21,100+i};if(!marvel_original_attack_list_lookup_predicate(p,&c,30+i,&same))return false;++f->visits;if(same){*out=30+i;return true;}}*out=0;return true;}
static bool init(void*x,const MOAttackLookupCall*q,Ref row){F*f=x;assert(q==&f->call&&row>=30&&row<=32);if(!mark(f,'A'))return false;++f->inits;return true;}
static bool run(F*f){f->call=(MOAttackLookupCall){11,12};MOOriginalAttackLookupOps p={.ctx=f,.owns_lookup=own,.new_display_class=closure,.store_captured_name=store,.items=items,.new_predicate=predicate,.list_find=find,.attack_init_virtual=init,.owns_predicate=own_pred,.attack_name_virtual=attack_name,.read_captured_name=captured,.string_equality=eq};return marvel_original_attack_list_get_attack(&p,&f->call,f->name,&f->result);}
static unsigned tests;
static void check(F f,bool ok,const char*t,Ref result,unsigned visits,unsigned inits){f.result=999;assert(run(&f)==ok&&!strcmp(f.log,t)&&f.result==result&&f.visits==visits&&f.inits==inits);++tests;}
int main(void){F f={.name=7,.names={5,7,7}};const char*t="QCWIPFqNREqNREA";check(f,true,t,31,2,1);
 for(unsigned i=1;i<=strlen(t);++i){F q=f;q.fail=i;q.result=999;assert(!run(&q)&&q.n==i&&!strncmp(q.log,t,i)&&q.result==999);++tests;}
 f.name=9;check(f,true,"QCWIPFqNREqNREqNRE",0,3,0);
 f.name=0;f.names[0]=0;check(f,true,"QCWIPFqNREA",30,1,1);
 f.null_items=true;check(f,false,"QCWIP",999,0,0);
 printf("PASS %u shared original AttackList.GetAttack host cases\n",tests);return 0;}
