#include "marvel_original_optional_color_id.h"
#define main canonical_empty_fixture_main
#include "verify-original-collection-id-empty.c"
#undef main
static const int optional=21,new_color=22;
typedef struct T {F e;unsigned reads,stores,ctorcalls,namedcalls;bool missing,swap;MarvelOriginalRepresentativeRef named;MarvelOriginalOptionalColorValue fallback;} T;
static bool own_opt(void*x,MarvelOriginalRepresentativeRef id,unsigned m){(void)x;return same(id,R(&optional))&&(m>=17331&&m<=17337);}
static bool nn(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*r){T*t=x;assert(same(id,R(&optional)));++t->ctorcalls;*r=t->missing?R(NULL):R(&id_obj);return true;}
static bool gn(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*r){T*t=x;assert(same(id,R(&optional)));++t->reads;*r=t->swap&&t->reads==2?R(&new_color):t->named;return true;}
static bool sn(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef r){T*t=x;(void)id;++t->stores;t->named=r;return true;}
static bool gc(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalOptionalColorValue*r){T*t=x;(void)id;*r=t->fallback;return true;}
static bool sc(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalOptionalColorValue r){T*t=x;(void)id;++t->stores;t->fallback=r;return true;}
static bool w(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalOptionalColorValue*r){(void)x;(void)id;r->packed=0x1234;return true;}
static bool base(void*x,MarvelOriginalRepresentativeRef id){T*t=x;(void)id;++t->ctorcalls;return false;}
static bool named(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef r,MarvelOriginalOptionalColorValue*out){T*t=x;(void)id;++t->namedcalls;assert(same(r,t->swap?R(&new_color):R(&id_obj)));if(t->missing)return false;out->packed=0xa5;return true;}
int main(void){const MarvelOriginalRepresentativeResult ok=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavailable=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;T t={0};MarvelOriginalCollectionIdEmptyOps e=ops;e.ctx=&t.e;MarvelOriginalOptionalColorOps o={&t,NULL,&e,own_opt,nn,gn,sn,gc,sc,w,base,named};MarvelOriginalRepresentativeRef id=R(&optional),r=R(&new_color);MarvelOriginalOptionalColorValue color={0};unsigned cases=0;
#define CK(q) do{assert(q);++cases;}while(0)
CK(marvel_original_optional_color_get_named(&o,id,&r)==ok&&!r.object&&!r.lifetime);
CK(marvel_original_optional_color_set_named(&o,id,R(&id_obj))==ok&&same(t.named,R(&id_obj)));
CK(marvel_original_optional_color_set_named(&o,id,R(NULL))==ok&&!t.named.object);
CK(marvel_original_optional_color_set_fallback(&o,id,(MarvelOriginalOptionalColorValue){0x1122})==ok&&marvel_original_optional_color_get_fallback(&o,id,&color)==ok&&color.packed==0x1122);
t=(T){.e={.init_null=true},.named=R(&id_obj),.fallback={0x44}};CK(marvel_original_optional_color_get_color(&o,id,&color)==ok&&color.packed==0x44&&t.reads==1&&t.namedcalls==0&&!strcmp(t.e.trace,"rb"));
t=(T){.e={.local_null=true,.expect_local=true,.compare=1},.named=R(&id_obj),.swap=true};CK(marvel_original_optional_color_get_color(&o,id,&color)==ok&&color.packed==0xa5&&t.reads==2&&t.namedcalls==1);
t=(T){.e={.local_null=true,.expect_local=true,.compare=1},.named=R(&id_obj),.missing=true};color.packed=0x99;CK(marvel_original_optional_color_get_color(&o,id,&color)==no&&color.packed==0x99&&t.namedcalls==1);
t=(T){0};CK(marvel_original_optional_color_get_color(&o,id,&color)==no&&color.packed==0x99&&t.reads==1);
t=(T){.missing=true};CK(marvel_original_optional_color_ctor(&o,id)==no&&t.ctorcalls==1&&t.stores==0);
t=(T){0};CK(marvel_original_optional_color_ctor(&o,id)==no&&t.ctorcalls==1&&t.stores==0);
CK(marvel_original_color_id_ctor(NULL,R(&id_obj),false,(MarvelOriginalCollectionValue){0})==unavailable);
CK(marvel_original_optional_color_get_named(&o,R(NULL),&r)==unavailable);
printf("PASS %u optional color retained logical source checks\n",cases);return 0;}
