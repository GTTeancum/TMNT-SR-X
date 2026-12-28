#include "marvel_original_scene_repopulate_groups.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F {
 int ids[24];bool own,empty,objects_live,groups_live,new_type;
 unsigned oi,gi,used,fail_at,added,group_adds,lookup_count,created,groups_entered,groups_disposed,objects_disposed;
 char trace[256];
} F;
static Ref ref(F *f,unsigned i){return (Ref){&f->ids[i],i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void *v,Ref s){F *f=v;return f->own&&eq(s,ref(f,0));}
static bool ev(F *f,char c){assert(f->own&&f->used+1<sizeof(f->trace));f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail_at;}
#define GET(name,in,out,c) static bool name(void *v,Ref a,Ref *r){F *f=v;assert(eq(a,ref(f,in)));*r=ref(f,out);return ev(f,c);}
GET(untagged,0,1,'U')
GET(objects,0,2,'O')
GET(groups,0,3,'G')
GET(types,0,4,'T')
static bool clear_u(void *v,Ref a){F *f=v;assert(eq(a,ref(f,1)));return ev(f,'u');}
static bool clear_t(void *v,Ref a){F *f=v;assert(eq(a,ref(f,4))&&!f->objects_live);return ev(f,'t');}
static bool oe(void *v,Ref a,Ref *r){F *f=v;assert(eq(a,ref(f,2)));*r=ref(f,5);f->objects_live=ev(f,'E');return f->objects_live;}
static bool on(void *v,Ref a,bool *more){F *f=v;assert(eq(a,ref(f,5))&&f->objects_live);*more=!f->empty&&f->oi<3;if(*more)++f->oi;return ev(f,'N');}
static bool oc(void *v,Ref a,Ref *r){F *f=v;assert(eq(a,ref(f,5))&&f->oi);*r=ref(f,6+f->oi);return ev(f,'C');}
static bool go(void *v,Ref d,Ref *r){F *f=v;assert(eq(d,ref(f,6+f->oi)));*r=f->oi==1?(Ref){0}:ref(f,9+f->oi);return ev(f,'A');}
static bool od(void *v,Ref a){F *f=v;assert(eq(a,ref(f,5))&&f->objects_live&&!f->groups_live);f->objects_live=false;++f->objects_disposed;return ev(f,'F');}
static bool ge(void *v,Ref a,Ref *r){F *f=v;assert(eq(a,ref(f,3))&&!f->groups_live);*r=ref(f,13);f->gi=0;f->groups_live=ev(f,'e');if(f->groups_live)++f->groups_entered;return f->groups_live;}
static bool gn(void *v,Ref a,bool *more){F *f=v;assert(eq(a,ref(f,13))&&f->groups_live);*more=f->gi<2;if(*more)++f->gi;return ev(f,'n');}
static bool gc(void *v,Ref a,Ref *r){F *f=v;assert(eq(a,ref(f,13))&&f->gi);*r=ref(f,14+f->gi);return ev(f,'c');}
static bool gm(void *v,Ref g,Ref *r){F *f=v;assert(eq(g,ref(f,14+f->gi)));*r=ref(f,17+f->gi);return ev(f,'m');}
static bool id(void *v,Ref a,MarvelOriginalGroupGuid *r){F *f=v;assert(eq(a,ref(f,9+f->oi)));*r=(MarvelOriginalGroupGuid){.a=f->oi,.b=f->gi};return ev(f,'i');}
static bool has(void *v,Ref g,MarvelOriginalGroupGuid id,bool *out){F *f=v;assert(eq(g,ref(f,17+f->gi))&&id.a==f->oi&&id.b==f->gi);*out=f->oi==2&&f->gi==1;return ev(f,'h');}
static bool gd(void *v,Ref a){F *f=v;assert(eq(a,ref(f,13))&&f->groups_live);f->groups_live=false;++f->groups_disposed;return ev(f,'f');}
static bool ua(void *v,Ref u,Ref d,bool *out){F *f=v;assert(eq(u,ref(f,1))&&eq(d,ref(f,9))&&f->oi==3);*out=false;if(!ev(f,'+'))return false;++f->added;return true;}
static bool count(void *v,Ref g,int32_t *out){F *f=v;assert(eq(g,ref(f,3)));*out=f->empty?0:2;return ev(f,'#');}
static bool item(void *v,Ref g,int32_t i,Ref *out){F *f=v;assert(eq(g,ref(f,3))&&i>=0&&i<2);*out=ref(f,15+i);return ev(f,'j');}
static bool ty(void *v,Ref a,int32_t *out){F *f=v;assert(eq(a,ref(f,15))||eq(a,ref(f,16)));*out=3;return ev(f,'y');}
static bool lookup(void *v,Ref m,int32_t type,bool *found,Ref *out){F *f=v;assert(eq(m,ref(f,4))&&type==3);*found=f->new_type;*out=*found?ref(f,20):(Ref){0};++f->lookup_count;return ev(f,'?');}
static bool nl(void *v,Ref *out){F *f=v;*out=ref(f,20);++f->created;return ev(f,'l');}
static bool ta(void *v,Ref m,int32_t t,Ref l){F *f=v;assert(eq(m,ref(f,4))&&t==3&&eq(l,ref(f,20))&&!f->new_type);if(!ev(f,'a'))return false;f->new_type=true;return true;}
static bool ga(void *v,Ref l,Ref g){F *f=v;assert(eq(l,ref(f,20))&&eq(g,ref(f,15+f->group_adds)));if(!ev(f,'b'))return false;++f->group_adds;return true;}
static MarvelOriginalGroupRepopulateOps ops(F *f){return (MarvelOriginalGroupRepopulateOps){f,owns,untagged,clear_u,objects,oe,on,oc,od,go,groups,ge,gn,gc,gd,gm,id,has,ua,types,clear_t,count,item,ty,lookup,nl,ta,ga};}
static unsigned run(F base,const char *trace,unsigned added,unsigned groups_added)
{
 F f=base;MarvelOriginalGroupRepopulateOps o=ops(&f);
 assert(marvel_original_scene_repopulate_groups(ref(&f,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 assert(!strcmp(f.trace,trace)&&f.added==added&&f.group_adds==groups_added&&f.groups_entered==f.groups_disposed&&!f.objects_live&&!f.groups_live);
 unsigned passed=1;
 for(unsigned i=1;i<=f.used;++i){
  F t=base;t.fail_at=i;o=ops(&t);
  assert(marvel_original_scene_repopulate_groups(ref(&t,0),&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);
  assert(!strncmp(t.trace,trace,i)&&!t.objects_live&&!t.groups_live&&t.groups_entered==t.groups_disposed);++passed;
 }
 return passed;
}
int main(void)
{
 unsigned passed=0;
 passed+=run((F){.own=true,.empty=true},"UuOENFTtG#",0,0);
 passed+=run((F){.own=true},"UuOENCANCAGencmihfNCAGencmihncmihnfU+NFTtG#GjTy?lTyabG#GjTy?bG#",1,2);
 F f={.own=true};MarvelOriginalGroupRepopulateOps o=ops(&f);Ref bad=ref(&f,0);bad.lifetime++;
 assert(marvel_original_scene_repopulate_groups(bad,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.used);++passed;
 printf("PASS %u original shared Scene repopulate groups cases\n",passed);return 0;
}
