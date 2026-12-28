#include "marvel_original_context_lifecycle.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[8];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[20];int n,fail,lose;bool own,base,ctor;MarvelOriginalRepresentativeRef msg,type;}F;
static F reset(void){F f={0};f.own=true;f.base=true;f.ctor=true;return f;}
static bool step(F*f,char c){f->log[f->n++]=c;if(f->lose==f->n)f->own=false;return f->fail!=f->n;}
static bool owns(void*p,const MarvelOriginalContextDisposalRef*r){return ((F*)p)->own&&same(r->context,R(0))&&same(r->actual_occurrence,R(1));}
static bool ownbase(void*p,const MarvelOriginalContextDisposalRef*r){return ((F*)p)->base&&owns(p,r);}
static bool dispose(void*p,MarvelOriginalRepresentativeRef r,bool b){assert(same(r,R(0)));return step(p,b?'D':'d');}
static bool suppression(void*p,MarvelOriginalRepresentativeRef r){assert(same(r,R(0)));return step(p,'S');}
static bool fin(void*p,MarvelOriginalRepresentativeRef r){assert(same(r,R(0)));return step(p,'F');}
static bool ownmsg(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&same(r,R(0));}
static bool readmsg(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(0)));*out=f->msg;return step(f,'G');}
static bool writemsg(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef in){F*f=p;assert(same(r,R(0)));f->msg=in;return step(f,'W');}
static bool ownstatic(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&same(r,R(2));}
static bool ownctor(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef occ){return ownstatic(p,r)&&((F*)p)->ctor&&same(occ,R(3));}
static bool typehandle(void*p,uint32_t token,MarvelOriginalRepresentativeRef*out){assert(token==UINT32_C(0x02000c05));*out=R(4);return step(p,'T');}
static bool readtype(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(2)));*out=f->type;return step(f,'G');}
static bool writetype(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){F*f=p;assert(same(r,R(2)));f->type=v;return step(f,'W');}
int main(void){
 F f=reset();MarvelOriginalContextDisposalRef r={R(0),R(1)};
 MarvelOriginalContextDisposalOps o={&f,owns,dispose,suppression,fin,ownbase};
 T(marvel_original_context_dispose_base(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.n);f.base=false;T(marvel_original_context_dispose_base(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 f=reset();T(marvel_original_context_dispose(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"DS"));
 f=reset();T(marvel_original_context_finalize(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"dF"));
 for(int i=1;i<=2;i++){f=reset();f.fail=i;T(marvel_original_context_dispose(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);f=reset();f.lose=i;T(marvel_original_context_dispose(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 f=reset();f.fail=1;T(marvel_original_context_finalize(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"dF"));
 f=reset();f.fail=2;T(marvel_original_context_finalize(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"dF"));
 f=reset();f.lose=1;T(marvel_original_context_finalize(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"d"));
 f=reset();f.lose=2;T(marvel_original_context_finalize(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"dF"));
 f=reset();o.virtual_dispose=NULL;T(marvel_original_context_finalize(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.n);o.virtual_dispose=dispose;
 f=reset();o.base_finalize=NULL;T(marvel_original_context_finalize(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.n);o.base_finalize=fin;
 f=reset();r.actual_occurrence.lifetime++;T(marvel_original_context_dispose(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);r.actual_occurrence=R(1);
 MarvelOriginalContextMessageOps m={&f,ownmsg,readmsg,writemsg};MarvelOriginalRepresentativeRef out=R(7),null={0};
 f=reset();T(marvel_original_context_get_current_message(R(0),&m,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,null)&&!strcmp(f.log,"G"));
 f=reset();T(marvel_original_context_set_current_message(R(0),&m,R(5))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(f.msg,R(5)));T(marvel_original_context_get_current_message(R(0),&m,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,R(5)));T(!strcmp(f.log,"WG"));
 T(marvel_original_context_set_current_message(R(0),&m,null)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(f.msg,null));
 f=reset();out=R(7);f.fail=1;T(marvel_original_context_get_current_message(R(0),&m,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,R(7)));
 f=reset();f.msg=R(5);f.msg.lifetime=0;T(marvel_original_context_get_current_message(R(0),&m,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,R(7)));
 f=reset();f.lose=1;T(marvel_original_context_set_current_message(R(0),&m,R(5))==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==1);
 f=reset();T(marvel_original_context_set_current_message(R(1),&m,R(5))==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 MarvelOriginalContextValidationTypeOps v={&f,ownstatic,ownctor,typehandle,readtype,writetype};
 f=reset();T(marvel_original_context_static_construct(R(2),R(3),&v)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.log,"TW")&&same(f.type,R(4)));
 T(marvel_original_context_get_default_validation_type(R(2),&v,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,R(4)));T(!strcmp(f.log,"TWG"));
 T(marvel_original_context_set_default_validation_type(R(2),&v,null)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(f.type,null));
 T(marvel_original_context_get_default_validation_type(R(2),&v,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&same(out,null));
 for(int i=1;i<=2;i++){f=reset();f.fail=i;T(marvel_original_context_static_construct(R(2),R(3),&v)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);f=reset();f.lose=i;T(marvel_original_context_static_construct(R(2),R(3),&v)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 f=reset();f.ctor=false;T(marvel_original_context_static_construct(R(2),R(3),&v)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 f=reset();T(marvel_original_context_static_construct(R(2),R(4),&v)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 f=reset();out=R(7);f.lose=1;T(marvel_original_context_get_default_validation_type(R(2),&v,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&same(out,R(7)));
 printf("PASS %u original shared Context lifecycle checks\n",checks);
}
