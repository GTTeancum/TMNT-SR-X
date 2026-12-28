#include "marvel_original_context_stack_queries.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int manager=1,list=2,row=3,ctx_ref=4,content=5,path=6,global=7,empty=8,sentinel=9,services=10;
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
typedef struct F{char t[32];unsigned n,fail,reads,counts;int32_t first,last;bool null_row,null_field,null_global,deny;const void *next,*service;}F;
static bool V(F*f,char c){f->t[f->n++]=c;return f->n!=f->fail;}
static bool owns(void*v,MarvelOriginalRepresentativeRef x){F*f=v;return !f->deny&&x.object==&manager&&x.lifetime==1;}
static bool read_list(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalRepresentativeRef*out){F*f=v;assert(x.object==&manager);if(!V(f,'L'))return false;++f->reads;*out=R(&list);return true;}
static bool count(void*v,MarvelOriginalRepresentativeRef x,int32_t*out){F*f=v;assert(x.object==&list);if(!V(f,'N'))return false;*out=f->counts++?f->last:f->first;return true;}
static bool item(void*v,MarvelOriginalRepresentativeRef x,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=v;assert(x.object==&list&&f->reads==3&&f->counts==2&&i==f->last-1);if(!V(f,'I')||i<0)return false;*out=R(f->null_row?NULL:&row);return true;}
static bool field(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalContextInfoField k,MarvelOriginalRepresentativeRef*out){F*f=v;assert(x.object==&row);if(!V(f,'F'))return false;*out=R(f->null_field?NULL:k==MARVEL_ORIGINAL_CONTEXT_INFO_CONTEXT?&ctx_ref:k==MARVEL_ORIGINAL_CONTEXT_INFO_CONTENT?&content:&path);return true;}
static bool glob(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalRepresentativeRef*out){F*f=v;assert(x.object==&manager);if(!V(f,'G'))return false;*out=R(f->null_global?NULL:&global);return true;}
static bool emp(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;if(!V(f,'E'))return false;*out=R(&empty);return true;}
static bool next(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalRepresentativeRef*out){F*f=v;assert(x.object==&manager);if(!V(f,'X'))return false;*out=R(f->next);return true;}
static bool serv(void*v,MarvelOriginalRepresentativeRef x,MarvelOriginalRepresentativeRef*out){F*f=v;assert(x.object==&manager);if(!V(f,'S'))return false;*out=R(f->service);return true;}
static bool eq(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;assert(a.object==f->next&&b.object==&empty);if(!V(f,'Q'))return false;*out=a.object==b.object;return true;}
static MarvelOriginalContextStackOps ops(F*f){return (MarvelOriginalContextStackOps){.ctx=f,.owns_manager=owns,.read_context_info_list=read_list,.list_count=count,.list_item=item,.read_context_info_field=field,.read_global_content=glob,.get_empty_string_literal=emp,.read_next_context=next,.read_services=serv,.source_string_equal=eq};}
static unsigned checks;
static void check(F f,MarvelOriginalContextInfoField k,const char*t,MarvelOriginalRepresentativeResult status,const void*value){MarvelOriginalContextStackOps o=ops(&f);MarvelOriginalRepresentativeRef out=R(&sentinel);assert(marvel_original_context_manager_get_field(R(&manager),&o,k,&out)==status&&!strcmp(t,f.t)&&out.object==value);++checks;}
int main(void){const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavail=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;const MarvelOriginalContextInfoField C=MARVEL_ORIGINAL_CONTEXT_INFO_CONTEXT,G=MARVEL_ORIGINAL_CONTEXT_INFO_CONTENT,P=MARVEL_ORIGINAL_CONTEXT_INFO_PATH;F f={.first=3,.last=2};check(f,C,"LNLLNIF",yes,&ctx_ref);check(f,G,"LNLLNIF",yes,&content);check(f,P,"LNLLNIF",yes,&path);check((F){0},C,"LN",yes,NULL);check((F){0},G,"LNG",yes,&global);check((F){0},P,"LNE",yes,&empty);f.null_row=true;check(f,C,"LNLLNI",yes,NULL);check(f,G,"LNLLNIG",yes,&global);f.null_global=true;check(f,G,"LNLLNIG",yes,NULL);check(f,P,"LNLLNIE",yes,&empty);f=(F){.first=1,.last=1,.null_field=true};check(f,C,"LNLLNIF",yes,NULL);check(f,G,"LNLLNIFG",yes,&global);check(f,P,"LNLLNIFE",yes,&empty);check((F){.first=1,.last=0},C,"LNLLNI",no,&sentinel);check((F){.deny=true},C,"",unavail,&sentinel);const char*full="LNLLNIFG";for(unsigned i=1;i<=strlen(full);++i){char t[16]={0};memcpy(t,full,i);f.fail=i;check(f,G,t,no,&sentinel);}
 MarvelOriginalContextStackOps o=ops(&f);MarvelOriginalRepresentativeRef out=R(&sentinel);bool loaded=false;int32_t n=-1;
 f=(F){.first=3};assert(marvel_original_context_manager_get_count(R(&manager),&o,&n)==yes&&n==3&&!strcmp(f.t,"LN"));++checks;
 f=(F){.first=3,.last=2};assert(marvel_original_context_manager_get_current_info(R(&manager),&o,&out)==yes&&out.object==&row&&!strcmp(f.t,"LNLLNI"));++checks;
 f=(F){.next=&empty};assert(marvel_original_context_manager_get_loaded(R(&manager),&o,&loaded)==yes&&loaded&&!strcmp(f.t,"XEQ"));++checks;
 f=(F){.next=&path};assert(marvel_original_context_manager_get_loaded(R(&manager),&o,&loaded)==yes&&!loaded&&!strcmp(f.t,"XEQ"));++checks;
 f=(F){0};assert(marvel_original_context_manager_get_loaded(R(&manager),&o,&loaded)==yes&&!loaded&&!strcmp(f.t,"XEQ"));++checks;
 for(unsigned i=1;i<=3;i++){f=(F){.next=&empty,.fail=i};loaded=false;assert(marvel_original_context_manager_get_loaded(R(&manager),&o,&loaded)==no&&!loaded&&f.n==i&&!strncmp(f.t,"XEQ",i));++checks;}
 f=(F){.service=&services};assert(marvel_original_context_manager_get_services(R(&manager),&o,&out)==yes&&out.object==&services&&!strcmp(f.t,"S"));++checks;
 f=(F){0};assert(marvel_original_context_manager_get_services(R(&manager),&o,&out)==yes&&!out.object&&!strcmp(f.t,"S"));++checks;
 f=(F){.next=&path};assert(marvel_original_context_manager_get_next_context(R(&manager),&o,&out)==yes&&out.object==&path&&!strcmp(f.t,"X"));++checks;
 f=(F){.null_global=true};assert(marvel_original_context_manager_get_global_content(R(&manager),&o,&out)==yes&&!out.object&&!strcmp(f.t,"G"));++checks;
 printf("PASS %u shared context stack and raw getter checks\n",checks);}
