#include "marvel_original_layer_name_validation.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[64];
static MarvelOriginalRepresentativeRef R(int n){return(MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[128];size_t n,fail,lose;bool own,null_active,empty_filename,clear_after_first,null_actor;int scans,active_reads,entry,formats;MarvelOriginalLayerInitOps list;}F;
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(0));}
static bool active(void*p,MarvelOriginalRepresentativeRef*out){F*f=p;*out=f->null_active?(MarvelOriginalRepresentativeRef){0}:R(10+f->active_reads++);return step(f,'s');}
static bool scenelist(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(9+f->active_reads)));*out=R(20+f->active_reads);return step(f,'l');}
static bool empty(void*p,MarvelOriginalRepresentativeRef v,bool*out){*out=eq(v,R(1));return step(p,'E');}
static bool en(void*p,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(l,R(20+f->active_reads))||eq(l,R(40)));*out=R(41+f->scans++);f->entry=-1;return step(f,'N');}
static bool next(void*p,MarvelOriginalRepresentativeRef e,bool*out){F*f=p;assert(eq(e,R(40+f->scans)));*out=++f->entry<1;return step(f,'n');}
static bool current(void*p,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(e,R(40+f->scans))&&f->entry==0);*out=R(50);return step(f,'D');}
static bool dispose(void*p,MarvelOriginalRepresentativeRef e){F*f=p;assert(eq(e,R(40+f->scans)));return step(f,'F');}
static bool actor(void*p,MarvelOriginalRepresentativeRef data,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(data,R(50)));*out=f->null_actor?(MarvelOriginalRepresentativeRef){0}:R(51);return step(f,'A');}
static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(51)));*out=(f->clear_after_first&&f->scans>1)?R(9):f->scans<=2?R(2):f->scans==3?R(3):R(9);return step(f,'M');}
static bool equal(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){*out=eq(a,b);return step(p,'=');}
static bool filename(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(5)));*out=R(6);return step(p,'W');}
static bool filenamepart(void*p,MarvelOriginalRepresentativeRef r,bool strip,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(6))&&strip);*out=f->empty_filename?R(1):R(2);return step(f,'P');}
static bool type(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(5)));*out=R(7);return step(p,'T');}
static bool typename_(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(7)));*out=R(8);return step(p,'U');}
static bool format(void*p,const char*fmt,MarvelOriginalRepresentativeRef base,int32_t i,MarvelOriginalRepresentativeRef*out){F*f=p;assert(!strcmp(fmt,"{0}_{1:000}")&&eq(base,R(2))&&i==++f->formats);*out=R(2+i);return step(f,'+');}
static void reset(F*f){memset(f,0,sizeof*f);f->own=true;f->list=(MarvelOriginalLayerInitOps){.ctx=f,.owns_layer=own,.active_scene=active,.scene_object_list=scenelist};}
int main(void){
 F f;reset(&f);MarvelOriginalLayerNameOps o={&f,own,&f.list,empty,en,next,current,dispose,actor,name,equal,filename,filenamepart,type,typename_,format};
 MarvelOriginalRepresentativeRef out=R(63),null={0};bool used;
 T(marvel_original_layer_is_name_already_used(R(0),&o,null,R(2),&used)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!used&&!f.n);
 reset(&f);T(marvel_original_layer_is_name_already_used(R(0),&o,R(40),R(2),&used)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&used&&!strcmp(f.log,"NnDAM=F"));
 reset(&f);const char*trace="EslNnDAM=FslNnDAM=F+slNnDAM=F+slNnDAM=nF";
 T(marvel_original_layer_validate_object_name(R(0),&o,R(5),R(2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.log,trace))fprintf(stderr,"actual %s\n",f.log);
 T(eq(out,R(4))&&!strcmp(f.log,trace)&&f.scans==4&&f.formats==2);
 for(size_t i=1;i<=strlen(trace);i++){reset(&f);f.fail=i;out=R(63);T(marvel_original_layer_validate_object_name(R(0),&o,R(5),R(2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,R(63))&&!strncmp(f.log,trace,i));reset(&f);f.lose=i;T(marvel_original_layer_validate_object_name(R(0),&o,R(5),R(2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,R(63))&&f.n==i);}
 reset(&f);f.clear_after_first=true;T(marvel_original_layer_validate_object_name(R(0),&o,R(5),R(2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(2))&&!f.formats&&!strcmp(f.log,"EslNnDAM=FslNnDAM=nF"));
 reset(&f);f.null_active=true;T(marvel_original_layer_validate_object_name(R(0),&o,null,null,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null)&&!strcmp(f.log,"Es"));
 reset(&f);f.null_active=true;T(marvel_original_layer_generate_object_name(R(0),&o,R(5),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(2))&&!strcmp(f.log,"WPEEs"));
 reset(&f);f.empty_filename=true;f.null_active=true;T(marvel_original_layer_generate_object_name(R(0),&o,R(5),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(8))&&!strcmp(f.log,"WPETUEs"));
 reset(&f);f.null_active=true;T(marvel_original_layer_validate_object_name(R(0),&o,R(5),R(1),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(2))&&!strcmp(f.log,"EWPEEs"));
 reset(&f);f.null_actor=true;T(marvel_original_layer_validate_object_name(R(0),&o,R(5),R(2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"EslNnDAF"));
 reset(&f);f.list.ctx=NULL;T(marvel_original_layer_validate_object_name(R(0),&o,R(5),R(2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"E"));
 reset(&f);T(marvel_original_layer_generate_object_name(R(0),&o,null,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.n);
 printf("PASS %u original layer name source checks\n",checks);
}
