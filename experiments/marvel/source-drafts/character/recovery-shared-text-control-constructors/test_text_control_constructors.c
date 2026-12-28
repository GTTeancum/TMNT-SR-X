#include "marvel_original_text_control_constructors.h"
#define main canonical_indexed_fixture_main
#include "verify-original-collection-string-raise.c"
#undef main
static const int fs_obj=11,other_child=12,zero_text=13,format_text=14;
typedef struct T {F f;char trace[48];unsigned n,reserved,stores;int fail;} T;
static void tr(T*t,char ch){assert(t->n+1<sizeof t->trace);t->trace[t->n++]=ch;t->trace[t->n]=0;}
static bool fontown(void*x,MarvelOriginalRepresentativeRef id,unsigned m){return m==16192&&owns_collection(x,id);}
static bool locown(void*x,MarvelOriginalRepresentativeRef id,MarvelOriginalIndexedCtorClass k,bool named){return owns_collection(x,id)&&k==MARVEL_ORIGINAL_INDEXED_CTOR_LOC&&!named;}
static bool fown(void*x,MarvelOriginalRepresentativeRef id,unsigned m){(void)x;return same(id,R(&fs_obj))&&m==17372;}
static bool fl(void*x,MarvelOriginalRepresentativeRef id,MarvelFloatStringField f,MarvelOriginalRepresentativeRef*r){T*t=x;assert(same(id,R(&fs_obj)));tr(t,f==MARVEL_FLOATSTRING_VALUE?'0':'F');*r=R(f==MARVEL_FLOATSTRING_VALUE?&zero_text:&format_text);return true;}
static bool fs(void*x,MarvelOriginalRepresentativeRef id,MarvelFloatStringField f,MarvelOriginalRepresentativeRef r){T*t=x;(void)id;assert(same(r,R(f==MARVEL_FLOATSTRING_VALUE?&zero_text:&format_text)));tr(t,f==MARVEL_FLOATSTRING_VALUE?'v':'f');return true;}
static bool fb(void*x,MarvelOriginalRepresentativeRef id){T*t=x;(void)id;tr(t,'B');return false;}
static bool own_text(void*x,const MarvelOriginalAnimatedObjectCall*a,unsigned m){T*t=x;assert(a->object==33);if(t->fail==1)return false;tr(t,m==14825?'M':'T');return m==14825||m==14734;}
static bool em(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelTextCtorField f,MarvelOriginalRepresentativeRef*r){T*t=x;(void)a;assert(f==MARVEL_TEXT_DISPLAY_CACHE||f==MARVEL_FLOAT_FORMAT);tr(t,'E');*r=R(empty_string);return true;}
static bool reserve(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelTextCtorField f,MarvelOriginalRepresentativeRef*r){T*t=x;(void)a;++t->reserved;tr(t,f==MARVEL_TEXT_FONT?'I':f==MARVEL_FLOAT_FORMAT_LOC?'L':f==MARVEL_FLOAT_VALUE_STRING?'V':'C');if(t->fail==2){*r=R(NULL);return true;}*r=R(t->reserved==1?&id_obj:t->fail==3?&id_obj:f==MARVEL_FLOAT_VALUE_STRING?&fs_obj:&other_child);return true;}
static bool owns_child(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelTextCtorField f,MarvelOriginalRepresentativeRef r){T*t=x;(void)a;(void)f;return t->fail!=4&&marvel_original_representative_valid(r);}
static bool store(void*x,const MarvelOriginalAnimatedObjectCall*a,MarvelTextCtorField f,MarvelOriginalRepresentativeRef r){T*t=x;(void)a;assert(marvel_original_representative_valid(r));++t->stores;tr(t,f==MARVEL_TEXT_DISPLAY_CACHE||f==MARVEL_FLOAT_FORMAT?'e':'s');return true;}
int main(void){T t={.f={.indexed=true}};MarvelOriginalCollectionIdEmptyOps getter={.ctx=&t.f,.owns_collection_id=owns_collection,.read_id_value=typed_get};MarvelOriginalCollectionStringOps c=ops;c.setter.collection.ctx=&t.f;c.setter.collection.get_default_value=default_value;c.owns_indexed_id=owns_indexed;c.owns_network_channel_id=owns_network;c.owns_cosmic_cube_id=owns_cosmic;c.write_index=index_write;c.write_channel=channel_write;c.base_object_ctor=object_ctor;c.indexed_getter=&getter;c.source_string_inequality=inequality;MarvelOriginalFontIdOps font={&c,fontown};MarvelOriginalIndexedCtorEntryOps loc={&c,locown};MarvelFloatStringCtorOps fo={&t,fown,fl,fs,fb};MarvelTextControlCtorOps o={.font=&font,.indexed=&loc,.float_string=&fo,.owns_body=own_text,.interned_empty=em,.new_child=reserve,.owns_child=owns_child,.store_ref=store};MarvelOriginalAnimatedObjectCall a={33,1};unsigned cases=0;
#define CK(q,s) do{assert((q)&&strcmp(t.trace,(s))==0);++cases;}while(0)
CK(marvel_original_float_string_ctor(&fo,R(&fs_obj))==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,"0vFfB");
t=(T){0};CK(marvel_original_float_string_ctor(&fo,R(NULL))==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE,"");
t=(T){.f={.indexed=true}};CK(!marvel_original_menu_text_ctor_prefix(&o,&t,&a)&&t.f.writes==1&&t.stores==2,"MEeIsC");
t=(T){.f={.indexed=true}};CK(!marvel_original_float_text_ctor_prefix(&o,&t,&a)&&t.f.writes==1&&t.stores==2,"TLsEeV0vFfB");
t=(T){.f={.indexed=true},.fail=1};CK(!marvel_original_menu_text_ctor_through_base(&o,&t,&a),"");
t=(T){.f={.indexed=true},.fail=2};CK(!marvel_original_menu_text_ctor_prefix(&o,&t,&a)&&t.stores==1,"MEeI");
t=(T){.f={.indexed=true},.fail=3};CK(!marvel_original_menu_text_ctor_prefix(&o,&t,&a)&&t.stores==2,"MEeIsC");
t=(T){.f={.indexed=true},.fail=4};CK(!marvel_original_float_text_ctor(&o,&t,&a)&&t.stores==0,"TL");
t=(T){.f={.indexed=true},.fail=3};CK(!marvel_original_float_text_ctor(&o,&t,&a)&&t.stores==2,"TLsEeV");
t=(T){.f={.indexed=true}};{MarvelTextControlCtorOps missing=o;missing.font=NULL;CK(!marvel_original_menu_text_ctor_prefix(&missing,&t,&a)&&t.stores==1,"MEeI");}
printf("PASS %u text control bounded source constructor checks\n",cases);return 0;}
