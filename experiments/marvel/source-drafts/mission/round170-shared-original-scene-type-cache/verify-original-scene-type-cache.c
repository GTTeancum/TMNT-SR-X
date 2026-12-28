#include "marvel_original_scene_type_cache.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[24];MarvelOriginalSceneCacheRef r;
 bool own,exists,updated,wrong_null;
 unsigned n,used,failed,added,created,updated_writes,pos;
 char trace[128];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,const MarvelOriginalSceneCacheRef *r){F *f=v;return f->own&&eq(r->scene,f->r.scene)&&eq(r->dictionary,f->r.dictionary);}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->failed;}
static bool type(void *v,Ref h,Ref *out){F *f=v;assert(eq(h,ref(f,2)));*out=ref(f,3);return ev(f,'T');}
static bool contains(void *v,Ref d,Ref t,bool *out){F *f=v;assert(eq(d,ref(f,1))&&eq(t,ref(f,3)));*out=f->exists;return ev(f,'C');}
static bool nc(void *v,Ref *out){F *f=v;*out=ref(f,4);++f->created;return ev(f,'N');}
static bool add_cache(void *v,Ref d,Ref t,Ref c){F *f=v;assert(eq(d,ref(f,1))&&eq(t,ref(f,3))&&eq(c,ref(f,4)));if(!ev(f,'A'))return false;f->exists=true;return true;}
static bool get_cache(void *v,Ref d,Ref t,Ref *out){F *f=v;assert(eq(d,ref(f,1))&&eq(t,ref(f,3))&&f->exists);*out=ref(f,5);return ev(f,'G');}
static bool updated(void *v,Ref c,bool *out){F *f=v;assert(eq(c,ref(f,5)));*out=f->updated;return ev(f,'U');}
static bool so(void *v,Ref s,Ref *out){F *f=v;assert(eq(s,ref(f,0)));*out=ref(f,6);return ev(f,'O');}
static bool count(void *v,Ref l,int32_t *out){F *f=v;assert(eq(l,ref(f,6)));*out=f->n;return ev(f,'#');}
static bool item(void *v,Ref l,int32_t i,Ref *out){F *f=v;assert(eq(l,ref(f,6))&&i>=0&&(unsigned)i<f->n);f->pos=i;*out=ref(f,7+i);return ev(f,'I');}
static bool actor(void *v,Ref d,Ref *out){F *f=v;assert(eq(d,ref(f,7+f->pos)));*out=f->pos==1?(Ref){0}:ref(f,11+f->pos);return ev(f,'B');}
static bool instance(void *v,Ref a,Ref t,bool *out){F *f=v;assert(eq(t,ref(f,3)));assert(f->pos==1?!a.object:eq(a,ref(f,11+f->pos)));*out=f->pos==0||f->pos==3||(f->pos==1&&f->wrong_null);return ev(f,'Y');}
static bool co(void *v,Ref c,Ref *out){F *f=v;assert(eq(c,ref(f,5)));*out=ref(f,16);return ev(f,'L');}
static bool add(void *v,Ref l,Ref a){F *f=v;assert(eq(l,ref(f,16))&&eq(a,ref(f,11+f->pos)));if(!ev(f,'a'))return false;++f->added;return true;}
static bool set_updated(void *v,Ref c,bool b){F *f=v;assert(eq(c,ref(f,5))&&b);if(!ev(f,'S'))return false;f->updated=true;++f->updated_writes;return true;}
static MarvelOriginalSceneTypeCacheOps ops(F *f){f->r=(MarvelOriginalSceneCacheRef){ref(f,0),ref(f,1)};return (MarvelOriginalSceneTypeCacheOps){f,owns,type,contains,nc,add_cache,get_cache,updated,so,count,item,actor,instance,co,add,set_updated};}
static unsigned run(F base,const char *trace,unsigned additions,unsigned created,unsigned stores)
{
 F f=base;MarvelOriginalSceneTypeCacheOps o=ops(&f);Ref out={0};
 assert(marvel_original_scene_get_objects_of_type(&f.r,&o,ref(&f,2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,ref(&f,16)));
 assert(!strcmp(f.trace,trace)&&f.added==additions&&f.created==created&&f.updated_writes==stores);unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
   F t=base;t.failed=i;o=ops(&t);Ref sentinel=ref(&t,23);out=sentinel;
   assert(marvel_original_scene_get_objects_of_type(&t.r,&o,ref(&t,2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,sentinel)&&!strncmp(t.trace,trace,i)&&t.used==i);++passed;
 }
 return passed;
}
int main(void){
 unsigned passed=0;
 passed+=run((F){.own=true,.exists=true,.updated=true},"TCGUL",0,0,0);
 passed+=run((F){.own=true},"TCNAGUO#SL",0,1,1);
 passed+=run((F){.own=true,.exists=true,.n=4},"TCGUO#OIBYLaO#OIBYO#OIBYO#OIBYLaO#SL",2,0,1);
 F f={.own=true,.exists=true,.n=2,.wrong_null=true};MarvelOriginalSceneTypeCacheOps o=ops(&f);Ref out=ref(&f,23);
 assert(marvel_original_scene_get_objects_of_type(&f.r,&o,ref(&f,2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,ref(&f,23))&&!strcmp(f.trace,"TCGUO#OIBYLaO#OIBY"));++passed;
 MarvelOriginalSceneCacheRef bad=f.r;bad.dictionary.lifetime++;
 assert(marvel_original_scene_get_objects_of_type(&bad,&o,ref(&f,2),&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE);++passed;
 printf("PASS %u shared original Scene type-cache cases\n",passed);return 0;
}
