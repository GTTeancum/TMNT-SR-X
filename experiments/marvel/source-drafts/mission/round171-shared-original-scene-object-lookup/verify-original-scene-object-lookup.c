#include "marvel_original_scene_object_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[24];bool own,entered,disposed,null_name,null_actor,missing;
 unsigned n,pos,used,failed,actor_reads;char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref s){F *f=v;return f->own&&eq(s,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool objects(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,0)));*out=ref(f,1);return ev(f,'O');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,1)));*out=f->n;return ev(f,'N');}
static bool item(void *v,Ref l,int32_t i,Ref *out){F *f=v;assert(eq(l,ref(f,1))&&i>=0&&(unsigned)i<f->n);f->pos=(unsigned)i;f->actor_reads=0;*out=ref(f,2+i);return ev(f,'I');}
static bool actor(void *v,Ref d,Ref *out){F *f=v;assert(eq(d,ref(f,2+f->pos)));*out=f->null_actor&&f->pos==1&&f->actor_reads==0?(Ref){0}:ref(f,6+f->pos+f->actor_reads*4);++f->actor_reads;return ev(f,'A');}
static bool name(void *v,Ref a,Ref *out){F *f=v;assert(eq(a,ref(f,6+f->pos)));*out=f->null_name&&f->pos==1?(Ref){0}:ref(f,14+f->pos);return ev(f,'S');}
static bool str_eq(void *v,Ref a,Ref b,bool *out){F *f=v;assert(f->null_name?!b.object:eq(b,ref(f,18)));assert(f->null_name&&f->pos==1?!a.object:eq(a,ref(f,14+f->pos)));*out=!f->missing&&f->pos==1;return ev(f,'Q');}
static bool en(void *v,Ref l,Ref *out){F *f=v;assert(eq(l,ref(f,1)));*out=ref(f,20);f->pos=0;f->entered=ev(f,'E');return f->entered;}
static bool next(void *v,Ref e,bool *out){F *f=v;assert(eq(e,ref(f,20)));if(f->actor_reads)++f->pos;f->actor_reads=0;*out=f->pos<f->n;return ev(f,'m');}
static bool current(void *v,Ref e,Ref *out){F *f=v;assert(eq(e,ref(f,20)));*out=ref(f,2+f->pos);return ev(f,'c');}
static bool dispose(void *v,Ref e){F *f=v;assert(eq(e,ref(f,20))&&!f->disposed);f->disposed=true;return ev(f,'F');}
static MarvelOriginalSceneObjectLookupOps ops(F *f){return (MarvelOriginalSceneObjectLookupOps){f,owns,objects,count,item,actor,name,str_eq,en,next,current,dispose};}
static MarvelOriginalRepresentativeResult invoke(int mode,F *f,MarvelOriginalSceneObjectLookupOps *o,Ref *out)
{
 Ref target=mode==2?(f->null_actor?(Ref){0}:ref(f,f->missing?19:7)):(f->null_name?(Ref){0}:ref(f,18));
 if(mode==0)return marvel_original_scene_get_data_by_name(ref(f,0),o,target,out);
 if(mode==1)return marvel_original_scene_get_object_by_name(ref(f,0),o,target,out);
 return marvel_original_scene_find_object(ref(f,0),o,target,out);
}
static unsigned run(F base,int mode,const char *trace,int expected)
{
 F f=base;MarvelOriginalSceneObjectLookupOps o=ops(&f);Ref out={0};
 assert(invoke(mode,&f,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,expected<0?(Ref){0}:ref(&f,expected))&&!strcmp(f.trace,trace));unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
   F t=base;t.failed=i;o=ops(&t);Ref sentinel=ref(&t,23);out=sentinel;
   assert(invoke(mode,&t,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,sentinel)&&!strncmp(t.trace,trace,i));
   if(t.entered)assert(t.disposed);
   ++passed;
 }
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true,.n=3},0,"ONOIASQONOIASQ",3);
 passed+=run((F){.own=true,.n=3},1,"ONOIASQONOIASQA",11);
 passed+=run((F){.own=true,.n=3,.null_name=true},1,"ONOIASQONOIASQA",11);
 passed+=run((F){.own=true,.n=0},0,"ON",-1);
 passed+=run((F){.own=true,.n=2,.missing=true},1,"ONOIASQONOIASQON",-1);
 passed+=run((F){.own=true,.n=3},2,"OEmcAmcAAF",11);
 passed+=run((F){.own=true,.n=3,.null_actor=true},2,"OEmcAmcAAF",11);
 passed+=run((F){.own=true,.n=2,.missing=true},2,"OEmcAmcAmF",-1);
 F f={.own=true,.n=2,.null_actor=true};MarvelOriginalSceneObjectLookupOps o=ops(&f);Ref out=ref(&f,23);
 assert(invoke(0,&f,&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,ref(&f,23))&&!strcmp(f.trace,"ONOIASQONOIA"));++passed;
 printf("PASS %u original shared Scene lookup cases\n",passed);return 0;
}
