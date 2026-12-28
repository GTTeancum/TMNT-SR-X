#include "marvel_original_game_object_data_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int ids[16];
static MarvelOriginalRepresentativeRef R(int n){return (MarvelOriginalRepresentativeRef){ids+n,(uint64_t)n+1};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[32];int n,fail,lose,gets,null_get;bool own,mark,pool,active,keep,contains;}F;
static F reset(void){F f={0};f.own=true;f.pool=true;f.contains=true;return f;}
static bool step(F*f,char c){f->trace[f->n++]=c;if(f->n==f->lose)f->own=false;return f->n!=f->fail;}
static bool own(void*p,MarvelOriginalRepresentativeRef r){return ((F*)p)->own&&same(r,R(0));}
static bool ownctor(void*p,const MarvelOriginalGameObjectDataCtorRef*r){return own(p,r->data)&&same(r->actual_constructor_occurrence,R(1));}
#define SIMPLE(name,c) static bool name(void*p,MarvelOriginalRepresentativeRef r){assert(same(r,R(0)));return step(p,c);}
SIMPLE(empty,'E') SIMPLE(sceneowner,'S') SIMPLE(base,'B')
static bool saveable(void*p,MarvelOriginalRepresentativeRef r,bool v){assert(same(r,R(0)));return step(p,v?'+':'-');}
static bool write_actor(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef a){assert(same(r,R(0))&&(same(a,R(2))||!a.object));return step(p,'W');}
static bool actor(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(same(r,R(0)));++f->gets;*out=f->null_get==f->gets?(MarvelOriginalRepresentativeRef){0}:R(1+f->gets);return step(p,'G');}
#define PRED(name,c,field,num) static bool name(void*p,MarvelOriginalRepresentativeRef r,bool*out){F*f=p;assert(same(r,R(num)));*out=f->field;return step(f,c);}
PRED(mark,'M',mark,2) PRED(pool,'P',pool,0) PRED(active,'A',active,3) PRED(keep,'K',keep,4)
static bool names(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(same(r,R(0)));*out=R(5);return step(p,'H');}
static bool objs(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(same(r,R(0)));*out=R(6);return step(p,'L');}
static bool name_contains(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef val,bool*out){F*f=p;assert(same(r,R(5))&&(same(val,R(7))||!val.object));*out=f->contains;return step(f,'C');}
static bool obj_contains(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef val,bool*out){F*f=p;assert(same(r,R(6))&&(same(val,R(2))||!val.object));*out=f->contains;return step(f,'C');}
int main(void){
 F f=reset();MarvelOriginalGameObjectDataCtorRef r={R(0),R(1)};
 MarvelOriginalGameObjectDataCtorOps c={&f,ownctor,empty,saveable,sceneowner,base,write_actor};
 T(marvel_original_game_object_data_construct_default(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"E+SB"));
 f=reset();T(marvel_original_game_object_data_construct(&r,&c,R(2),false)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!strcmp(f.trace,"E+SBW-"));
 for(int i=1;i<=4;i++){f=reset();f.fail=i;T(marvel_original_game_object_data_construct_default(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);f=reset();f.lose=i;T(marvel_original_game_object_data_construct_default(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.n==i);}
 f=reset();r.actual_constructor_occurrence.lifetime++;T(marvel_original_game_object_data_construct_default(&r,&c)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);r.actual_constructor_occurrence=R(1);
 MarvelOriginalGameObjectDataMetadataOps o={&f,own,actor,mark,pool,active,keep};bool b=false;
 f=reset();T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.trace,"GMPGAGK"));
 f=reset();f.mark=true;T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.trace,"GM"));
 f=reset();f.pool=false;T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.trace,"GMP"));
 f=reset();f.active=true;T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.trace,"GMPGA"));
 f=reset();f.keep=true;T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.trace,"GMPGAGK"));
 for(int i=1;i<=7;i++){f=reset();f.fail=i;b=true;T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&f.n==i);f=reset();f.lose=i;T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&f.n==i);}
 for(int i=1;i<=3;i++){f=reset();f.null_get=i;T(marvel_original_game_object_data_should_remove(R(0),&o,&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&f.gets==i&&f.trace[f.n-1]=='G');}
 MarvelOriginalGameObjectLayerMembershipOps l={&f,own,names,name_contains,objs,obj_contains};
 f=reset();T(marvel_original_game_object_layer_is_name_in_use(R(0),&l,R(7),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.trace,"HC"));
 f=reset();f.contains=false;T(marvel_original_game_object_layer_is_name_in_use(R(0),&l,(MarvelOriginalRepresentativeRef){0},&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.trace,"HC"));
 f=reset();T(marvel_original_game_object_layer_is_in_objects_to_tick(R(0),&l,R(2),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&b&&!strcmp(f.trace,"LC"));
 f=reset();f.contains=false;T(marvel_original_game_object_layer_is_in_objects_to_tick(R(0),&l,(MarvelOriginalRepresentativeRef){0},&b)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!b&&!strcmp(f.trace,"LC"));
 for(int i=1;i<=2;i++){f=reset();f.fail=i;b=true;T(marvel_original_game_object_layer_is_name_in_use(R(0),&l,R(7),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&f.n==i);f=reset();f.lose=i;T(marvel_original_game_object_layer_is_in_objects_to_tick(R(0),&l,R(2),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&b&&f.n==i);}
 f=reset();T(marvel_original_game_object_layer_is_in_objects_to_tick(R(8),&l,R(2),&b)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u original GameObjectData logical metadata checks\n",checks);
}
