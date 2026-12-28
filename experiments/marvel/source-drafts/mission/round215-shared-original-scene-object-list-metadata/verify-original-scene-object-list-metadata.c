#include "marvel_original_scene_object_list_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[30];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool eq(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char log[128];size_t n,fail,lose;bool own,saving,null_source,null_actor,null_second_actor,null_properties;int index,actor_reads,adds,scope;MarvelOriginalRepresentativeRef written,added[3];}F;
static F reset(void){F f={0};f.own=true;f.saving=true;f.index=-1;f.scope=2;return f;}
static bool step(F*f,char c){f->log[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&eq(r,R(0));}
static bool saving(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(0)));*out=f->saving;return step(f,'S');}
static bool list(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(0)));*out=f->null_source?(MarvelOriginalRepresentativeRef){0}:R(1);return step(f,'L');}
static bool write(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef v){F*f=p;assert(eq(r,R(0)));f->written=v;return step(f,'W');}
static bool newlist(void*p,MarvelOriginalRepresentativeRef*out){*out=R(2);return step(p,'C');}
static bool enumerator(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(eq(r,R(1)));*out=R(3);return step(p,'E');}
static bool next(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(eq(r,R(3)));*out=++f->index<3;return step(f,'N');}
static bool current(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(3))&&f->index>=0&&f->index<3);*out=R(4+f->index);f->actor_reads=0;return step(f,'D');}
static bool dispose(void*p,MarvelOriginalRepresentativeRef r){assert(eq(r,R(3)));return step(p,'F');}
static bool actor(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(r,R(4+f->index)));bool second=f->actor_reads++!=0;*out=(second?f->null_second_actor:f->null_actor)?(MarvelOriginalRepresentativeRef){0}:R(7+f->index*2+(second?1:0));return step(f,'A');}
static bool scope(void*p,int32_t*out){F*f=p;*out=f->scope+f->index;return step(f,'Q');}
static bool properties(void*p,MarvelOriginalRepresentativeRef a,int32_t sc,bool b,MarvelOriginalRepresentativeRef*out){F*f=p;assert(eq(a,R(7+f->index*2))&&sc==f->scope+f->index&&b);*out=f->null_properties?(MarvelOriginalRepresentativeRef){0}:R(13+f->index);return step(f,'P');}
static bool base(void*p,MarvelOriginalRepresentativeRef a,bool*out){F*f=p;assert(eq(a,R(8+f->index*2)));*out=f->index!=0;return step(f,'B');}
static bool count(void*p,MarvelOriginalRepresentativeRef r,int32_t*out){F*f=p;assert(eq(r,R(13+f->index)));*out=f->index;return step(f,'K');}
static bool add(void*p,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef d){F*f=p;assert(eq(l,R(2))&&eq(d,R(4+f->index)));if(!step(f,'+'))return false;f->added[f->adds++]=d;return true;}
int main(void){
 F f=reset();MarvelOriginalSceneObjectListMetadataOps o={&f,own,saving,list,write,newlist,enumerator,next,current,dispose,actor,scope,properties,base,count,add};
 MarvelOriginalRepresentativeRef out=R(29),null={0};f.saving=false;
 T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(1))&&!strcmp(f.log,"SL"));
 f=reset();f.saving=false;f.null_source=true;T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,null)&&!strcmp(f.log,"SL"));
 f=reset();const char*trace="SCLENDAQPAB+NDAQPABKNDAQPABK+NF";
 T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(out,R(2)));T(!strcmp(f.log,trace));T(f.adds==2&&eq(f.added[0],R(4))&&eq(f.added[1],R(6)));
 for(size_t i=1;i<=strlen(trace);i++){
  f=reset();out=R(29);f.fail=i;T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,R(29)));T(!strncmp(f.log,trace,i));T(f.n==i+((i>4&&i<strlen(trace))?1u:0u));if(i>4)T(f.log[f.n-1]=='F');
  f=reset();f.lose=i;T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&eq(out,R(29)));T(f.n==i&&!strncmp(f.log,trace,i));
 }
 f=reset();f.null_source=true;T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"SCL"));
 f=reset();f.null_actor=true;T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"SCLENDAQF"));
 f=reset();f.null_second_actor=true;T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"SCLENDAQPAF"));
 f=reset();f.null_properties=true;T(marvel_original_scene_get_game_object_list(R(0),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!strcmp(f.log,"SCLENDAQPAB+NDAQPABF")&&f.adds==1);
 f=reset();T(marvel_original_scene_set_game_object_list(R(0),&o,R(9))==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(f.written,R(9))&&!strcmp(f.log,"W"));
 f=reset();T(marvel_original_scene_set_game_object_list(R(0),&o,null)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&eq(f.written,null)&&!strcmp(f.log,"W"));
 f=reset();T(marvel_original_scene_get_game_object_list(R(1),&o,&out)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original Scene object-list metadata checks\n",checks);
}
