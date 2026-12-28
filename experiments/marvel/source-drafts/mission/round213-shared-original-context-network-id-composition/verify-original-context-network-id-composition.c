#include "marvel_original_context_network_id_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static unsigned checks;
#define T(x) do{assert(x);++checks;}while(0)
static int objects[12];
static const char empty[]="",type_name[]="ActualDerivedContext",prop_id[]="ID",prop_empty[]="IsEmpty";
static MarvelOriginalRepresentativeRef R(const void*p){return (MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static MarvelOriginalRepresentativeRef obj(int n){return R(objects+n);}
typedef struct F{
 char trace[128];size_t n,fail;bool swap,wrong_token,bad_target,deny_network,deny_context;
 MarvelOriginalRepresentativeRef field,raw[2];unsigned channels[2],indexes[2],writes[2];const char*name;
}F;
static F reset(void){F f={0};f.name=type_name;return f;}
static bool step(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;return f->n!=f->fail;}
static bool owns_ctx(void*p,const MarvelOriginalContextConstructorRef*r){F*f=p;return !f->deny_context&&mscc_same(r->context,obj(0))&&mscc_same(r->actual_constructor_occurrence,obj(1));}
static int which(MarvelOriginalRepresentativeRef r){assert(mscc_same(r,obj(2))||mscc_same(r,obj(3)));return r.object==objects+3;}
static bool owns_collection(void*p,MarvelOriginalRepresentativeRef r){(void)p;return mscc_same(r,obj(2))||mscc_same(r,obj(3));}
static bool owns_network(void*p,MarvelOriginalRepresentativeRef r){return !((F*)p)->deny_network&&owns_collection(p,r);}
static bool alloc(void*p,const MarvelOriginalContextConstructorRef*r,MarvelOriginalRepresentativeRef*out){assert(owns_ctx(p,r));*out=obj(2);return step(p,'N');}
static bool write_field(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef id){F*f=p;assert(mscc_same(r,obj(0))&&mscc_same(id,obj(2)));f->field=id;return step(f,'P');}
static bool base(void*p,MarvelOriginalRepresentativeRef r){F*f=p;assert(mscc_same(r,obj(0)));if(f->swap)f->field=obj(3);return step(f,'B');}
static bool read_field(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(mscc_same(r,obj(0)));*out=f->field;return step(f,'R');}
static bool type(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){assert(mscc_same(r,obj(0)));*out=obj(4);return step(p,'Y');}
static bool name(void*p,MarvelOriginalRepresentativeRef r,MarvelOriginalRepresentativeRef*out){F*f=p;assert(mscc_same(r,obj(4)));*out=R(f->name);return step(p,'M');}
static MarvelOriginalRepresentativeRef token(MarvelOriginalRepresentativeRef name){return !name.object?obj(5):name.object==empty?obj(6):obj(7);}
static bool value(void*p,const MarvelOriginalContextConstructorRef*r,MarvelOriginalRepresentativeRef n,MarvelOriginalCollectionValue*out){F*f=p;assert(owns_ctx(p,r)&&mscc_same(n,R(f->name)));out->token=f->wrong_token?obj(8):token(n);return step(f,'S');}
static bool owns_value(void*p,const MarvelOriginalContextConstructorRef*r,MarvelOriginalRepresentativeRef n,MarvelOriginalCollectionValue v){return owns_ctx(p,r)&&mscc_same(n,R(((F*)p)->name))&&mscc_same(v.token,token(n));}
static bool channel(void*p,MarvelOriginalRepresentativeRef id,uint8_t v){F*f=p;assert(v==255);if(!step(f,'H'))return false;++f->channels[which(id)];return true;}
static bool index_write(void*p,MarvelOriginalRepresentativeRef id,int32_t v){F*f=p;assert(v==-1);if(!step(f,'I'))return false;++f->indexes[which(id)];return true;}
static bool object_ctor(void*p,MarvelOriginalRepresentativeRef id){assert(which(id)==0);return step(p,'O');}
static bool default_value(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){assert(which(id)==0);out->token=obj(6);return step(p,'D');}
static bool target(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionStringSetTarget*out){F*f=p;(void)which(id);*out=f->bad_target?MARVEL_ORIGINAL_COLLECTION_STRING_SET_BASE:MARVEL_ORIGINAL_COLLECTION_STRING_SET_NETWORK_CHANNEL_ID;return step(f,'T');}
static bool current(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=p;out->token=token(f->raw[which(id)]);return step(f,'K');}
static bool inequality(void*p,MarvelOriginalCollectionValue a,MarvelOriginalCollectionValue b,bool*out){*out=!mscc_same(a.token,b.token);return step(p,'q');}
static bool write_id(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue v){F*f=p;int i=which(id);if(!step(f,'W'))return false;++f->writes[i];f->raw[i]=mscc_same(v.token,obj(5))?R(NULL):mscc_same(v.token,obj(6))?R(empty):R(type_name);return true;}
static bool literal(void*p,MarvelOriginalCollectionProperty prop,MarvelOriginalRepresentativeRef*out){*out=R(prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?prop_id:prop_empty);return step(p,prop==MARVEL_ORIGINAL_COLLECTION_PROPERTY_ID?'i':'s');}
static bool str_equal(void*p,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){*out=a.object&&b.object&&!strcmp(a.object,b.object);return step(p,'e');}
static bool get_id(void*p,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=p;*out=f->raw[which(id)];return step(p,'g');}
static bool empty_literal(void*p,MarvelOriginalCollectionValue*out){out->token=obj(6);return step(p,'z');}
int main(void){
 F f=reset();MarvelOriginalContextConstructorRef r={obj(0),obj(1)};
 MarvelOriginalCollectionIdEmptyOps getter={.ctx=&f,.owns_collection_id=owns_collection,.read_id_value=current};
 MarvelOriginalCollectionStringOps collection={.setter={.collection={.ctx=&f,.owns_collection_id=owns_collection,.write_id_value=write_id,.get_default_value=default_value}},.owns_string_raise=owns_collection,.get_property_literal=literal,.source_string_equal=str_equal,.virtual_get_id=get_id,.get_empty_string_literal=empty_literal,.resolve_virtual_set_target=target,.owns_indexed_id=owns_collection,.write_index=index_write,.base_object_ctor=object_ctor,.owns_network_channel_id=owns_network,.write_channel=channel,.indexed_getter=&getter,.source_string_inequality=inequality};
 MarvelOriginalContextNetworkIdOps o={&f,owns_ctx,alloc,write_field,base,read_field,type,name,value,owns_value,&collection};
 const char*trace="NHIODTKqHIWiiegsieiiegPBRYMSTKqHIWiiegsieiieg";
 T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 T(!strcmp(f.trace,trace));T(f.channels[0]==3&&f.indexes[0]==3&&f.writes[0]==2&&mscc_same(f.raw[0],R(type_name)));
 for(size_t i=1;i<=strlen(trace);i++){f=reset();f.fail=i;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(f.n==i&&!strncmp(f.trace,trace,i));}
 f=reset();f.swap=true;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(mscc_same(f.raw[0],R(empty))&&mscc_same(f.raw[1],R(type_name))&&f.channels[0]==2&&f.channels[1]==1);
 f=reset();f.name=empty;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(f.channels[0]==2&&f.writes[0]==1&&mscc_same(f.raw[0],R(empty)));
 f=reset();f.name=NULL;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);T(mscc_same(f.raw[0],R(empty))&&f.channels[0]==4&&f.writes[0]==3);
 f=reset();f.wrong_token=true;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(f.writes[0]==1&&f.trace[f.n-1]=='S');
 f=reset();f.bad_target=true;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(!strcmp(f.trace,"NHIODT"));
 f=reset();f.deny_network=true;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE);T(!strcmp(f.trace,"N"));
 f=reset();f.deny_context=true;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 f=reset();getter.ctx=NULL;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);getter.ctx=&f;
 r.actual_constructor_occurrence.lifetime++;T(marvel_original_context_construct_with_shared_network_id(&r,&o)==MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE&&!f.n);
 printf("PASS %u Context NetworkChannelID direct source composition checks\n",checks);
}
