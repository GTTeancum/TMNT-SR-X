#include "marvel_original_game_object_disposed.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[24];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[64];size_t n,fail,lose;bool own,stored,force_read,read_result,parent_denied,parent_lost,old_null,rebind,empty_links;int links_reads,scene_reads,unlinks;MarvelOriginalMessageUnlinkAllOps list;MarvelOriginalGameObjectSceneOps scene;MarvelOriginalParisObjectMessageOps message;}F;
static bool step(F*f,char c){f->trace[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool ownsetter(void*p,const MarvelOriginalGameObjectDisposedRef*r){return ((F*)p)->own&&same(r->object,R(0))&&same(r->actual_setter_occurrence,R(1));}
static bool ownactor(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&same(r,R(0));}
static bool ownsystem(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&same(r,R(2));}
static bool write_disposed(void*p,MarvelOriginalRepresentativeRef r,bool b){F*f=p;assert(same(r,R(0)));f->stored=b;return step(f,b?'W':'w');}
static bool read_disposed(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(same(r,R(0)));*out=f->force_read?f->read_result:f->stored;return step(f,'R');}
static bool singleton(void*p,MarvelOriginalRepresentativeRef*out){*out=R(2);return step(p,'M');}
static bool bindlist(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalMessageUnlinkAllOps**out){F*f=p;assert(same(r,R(2)));*out=&f->list;return step(f,'B');}
static bool links(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(2)));*out=R(3+f->links_reads++);return step(f,'L');}
static bool count(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(same(r,R(2+f->links_reads)));*out=f->empty_links?0:2;return step(f,'C');}
static bool unlink(void*p,MarvelOriginalRepresentativeRef system,int32_t i,MarvelOriginalRepresentativeRef actor){F*f=p;assert(same(system,R(2))&&i==f->unlinks++&&(same(actor,R(0))||!actor.object));return step(f,'U');}
static bool bindscene(void*p,MarvelOriginalRepresentativeRef r,const MarvelOriginalGameObjectSceneOps**out){F*f=p;assert(same(r,R(0)));*out=&f->scene;return step(f,'S');}
static bool readscene(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(0)));bool second=f->scene_reads++!=0;*out=second?(f->rebind?R(8):(MarvelOriginalRepresentativeRef){0}):(f->old_null?(MarvelOriginalRepresentativeRef){0}:R(7));return step(f,'r');}
static bool unregister(void*p,MarvelOriginalRepresentativeRef r,bool b){assert(same(r,R(0))&&!b);return step(p,'u');}
static bool writescene(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef scene){assert(same(r,R(0))&&!scene.object&&!scene.lifetime);return step(p,'s');}
static bool id(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalGroupGuid*out){assert(same(r,R(0)));*out=(MarvelOriginalGroupGuid){0x12345678,2,3,{1,2,3,4,5,6,7,8}};return step(p,'g');}
static bool registerid(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalGroupGuid v){assert(same(r,R(0))&&v.a==0x12345678&&v.b==2&&v.c==3&&v.d[7]==8);return step(p,'i');}
static bool creator(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef c){assert(same(r,R(0))&&!c.object&&!c.lifetime);return step(p,'K');}
static bool now(void*p,MarvelOriginalRepresentativeRef*out){*out=R(9);return step(p,'T');}
static bool time(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){assert(same(r,R(0))&&same(v,R(9)));return step(p,'D');}
static bool parent(void*p,const MarvelOriginalGameObjectCtorBoundary*b,const MarvelOriginalGameObjectDisposedRef*r){F*f=p;return ownsetter(p,r)&&!f->parent_denied&&(!f->parent_lost||!f->n)&&same(b->actual.occurrence,R(10));}
static void reset(F*f){memset(f,0,sizeof *f);f->own=true;f->list=(MarvelOriginalMessageUnlinkAllOps){f,ownsystem,links,count,unlink};f->scene=(MarvelOriginalGameObjectSceneOps){f,ownactor,readscene,unregister,writescene,id,registerid};f->message=(MarvelOriginalParisObjectMessageOps){f,ownactor,singleton,bindlist};}
int main(void){
 F f;reset(&f);MarvelOriginalGameObjectDisposedRef r={R(0),R(1)};
 MarvelOriginalGameObjectDisposedOps o={&f,ownsetter,write_disposed,read_disposed,&f.message,bindscene,creator,now,time};
 const char*full="WRMBLCULCULCSrusrKTD";
 T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,full)&&f.unlinks==2&&f.scene_reads==2);
 for(size_t i=1;i<=strlen(full);i++){reset(&f);f.fail=i;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.trace,full,i));reset(&f);f.lose=i;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i&&!strncmp(f.trace,full,i));}
 reset(&f);T(marvel_original_game_object_set_disposed(&r,&o,false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"wR"));
 reset(&f);f.force_read=true;f.read_result=false;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"WR"));
 reset(&f);f.force_read=true;f.read_result=true;T(marvel_original_game_object_set_disposed(&r,&o,false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.trace[0]=='w'&&!strcmp(f.trace+1,full+1));
 reset(&f);f.old_null=true;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"WRMBLCULCULCSrsrKTD"));
 reset(&f);f.rebind=true;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"WRMBLCULCULCSrusrgiKTD"));
 reset(&f);f.empty_links=true;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"WRMBLCSrusrKTD"));
 reset(&f);T(marvel_original_paris_object_unlink_messages(R(0),&f.message)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"MBLCULCULC"));
 reset(&f);T(marvel_original_message_unlink_all(R(2),&f.list,(MarvelOriginalRepresentativeRef){0})==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"LCULCULC"));
 reset(&f);f.list.ctx=NULL;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"WRMB"));
 reset(&f);f.scene.ctx=NULL;T(marvel_original_game_object_set_disposed(&r,&o,true)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,"WRMBLCULCULCS"));
 reset(&f);MarvelOriginalGameObjectCtorBoundary b={{R(0),R(10)},9330,0xf3,9358,true};MarvelOriginalGameObjectCtorDisposedOps c={&f,parent,&o};
 T(marvel_original_game_object_ctor_disposed_sequence(&b,&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,full));
 reset(&f);f.parent_denied=true;T(marvel_original_game_object_ctor_disposed_sequence(&b,&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 reset(&f);f.parent_lost=true;T(marvel_original_game_object_ctor_disposed_sequence(&b,&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.trace,full));
 reset(&f);b.call_il++;T(marvel_original_game_object_ctor_disposed_sequence(&b,&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);b.call_il--;
 reset(&f);b.actual.occurrence.lifetime++;T(marvel_original_game_object_ctor_disposed_sequence(&b,&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original GameObject2d.Disposed source sequence checks\n",checks);
}
