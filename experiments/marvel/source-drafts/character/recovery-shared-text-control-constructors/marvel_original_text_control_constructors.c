#include "marvel_original_text_control_constructors.h"
#define YES MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED
#define NO MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE
#define UNAVAILABLE MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE
static bool fsown(const MarvelFloatStringCtorOps*o,MarvelOriginalRepresentativeRef r){return o&&marvel_original_representative_valid(r)&&o->owns_ctor&&o->owns_ctor(o->ctx,r,17372);}
static bool fsfield(const MarvelFloatStringCtorOps*o,MarvelOriginalRepresentativeRef r,MarvelFloatStringField f){MarvelOriginalRepresentativeRef s={0};return o->literal&&o->literal(o->ctx,r,f,&s)&&marvel_original_representative_valid(s)&&fsown(o,r)&&o->store_string&&o->store_string(o->ctx,r,f,s)&&fsown(o,r);}
MarvelOriginalRepresentativeResult marvel_original_float_string_ctor(const MarvelFloatStringCtorOps*o,MarvelOriginalRepresentativeRef r){if(!fsown(o,r))return UNAVAILABLE;return fsfield(o,r,MARVEL_FLOATSTRING_VALUE)&&fsfield(o,r,MARVEL_FLOATSTRING_FORMAT)&&o->system_object_ctor&&o->system_object_ctor(o->ctx,r)&&fsown(o,r)?YES:NO;}
static bool own(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,unsigned m){return o&&a&&a->object&&a->source_visit&&o->owns_body&&o->owns_body(c,a,m);}
static bool literal(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelTextCtorField f){MarvelOriginalRepresentativeRef r={0};return o->interned_empty&&o->interned_empty(c,a,f,&r)&&marvel_original_representative_valid(r)&&o->store_ref&&o->store_ref(c,a,f,r);}
static bool new_child(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a,MarvelTextCtorField f,MarvelOriginalRepresentativeRef prior[7],unsigned*n){MarvelOriginalRepresentativeRef r={0};MarvelOriginalCollectionValue value={0};MarvelOriginalRepresentativeResult result=UNAVAILABLE;bool named=f==MARVEL_TEXT_LOC;
 if(named&&(!o->confirm_loc_literal||!o->confirm_loc_literal(c,a,&value)||!marvel_original_representative_valid(value.token)))return false;
 if(*n>=7||!o->new_child||!o->new_child(c,a,f,&r)||!marvel_original_representative_valid(r)||!o->owns_child||!o->owns_child(c,a,f,r))return false;
 for(unsigned i=0;i<*n;++i)if(prior[i].object==r.object)return false;
 switch(f){
 case MARVEL_TEXT_FONT:result=marvel_original_font_id_ctor(o->font,r);break;
 case MARVEL_TEXT_LOC:case MARVEL_FLOAT_FORMAT_LOC:result=marvel_original_indexed_ctor_entry(r,o->indexed,MARVEL_ORIGINAL_INDEXED_CTOR_LOC,named,value);break;
 case MARVEL_FLOAT_VALUE_STRING:result=marvel_original_float_string_ctor(o->float_string,r);break;
 case MARVEL_TEXT_COLOR:case MARVEL_TEXT_GRADIENT:case MARVEL_TEXT_OUTLINE:case MARVEL_TEXT_SHADOW:result=marvel_original_optional_color_ctor(o->color,r);break;
 default:return false;
 }
 if(result!=YES||!o->owns_child(c,a,f,r)||!o->store_ref||!o->store_ref(c,a,f,r))return false;
 prior[(*n)++]=r;return true;
}
bool marvel_original_menu_text_ctor_prefix(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){MarvelOriginalRepresentativeRef p[7]={{0}};unsigned n=0;return own(o,c,a,14825)&&literal(o,c,a,MARVEL_TEXT_DISPLAY_CACHE)&&new_child(o,c,a,MARVEL_TEXT_FONT,p,&n)&&new_child(o,c,a,MARVEL_TEXT_COLOR,p,&n)&&new_child(o,c,a,MARVEL_TEXT_GRADIENT,p,&n)&&new_child(o,c,a,MARVEL_TEXT_OUTLINE,p,&n)&&new_child(o,c,a,MARVEL_TEXT_LOC,p,&n)&&new_child(o,c,a,MARVEL_TEXT_SHADOW,p,&n)&&o->store_max_lines&&o->store_max_lines(c,a,INT32_MAX);}
bool marvel_original_float_text_ctor_prefix(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){MarvelOriginalRepresentativeRef p[7]={{0}};unsigned n=0;return own(o,c,a,14734)&&new_child(o,c,a,MARVEL_FLOAT_FORMAT_LOC,p,&n)&&literal(o,c,a,MARVEL_FLOAT_FORMAT)&&new_child(o,c,a,MARVEL_FLOAT_VALUE_STRING,p,&n)&&literal(o,c,a,MARVEL_TEXT_DISPLAY_CACHE)&&new_child(o,c,a,MARVEL_TEXT_FONT,p,&n)&&new_child(o,c,a,MARVEL_TEXT_COLOR,p,&n)&&new_child(o,c,a,MARVEL_TEXT_GRADIENT,p,&n)&&new_child(o,c,a,MARVEL_TEXT_OUTLINE,p,&n)&&new_child(o,c,a,MARVEL_TEXT_SHADOW,p,&n)&&o->store_float_scale&&o->store_float_scale(c,a,1.f);}
static bool base(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){MarvelOriginalAnimatedObjectCall v={0};return o->menu&&o->menu->menu_object_ctor_visit&&o->menu->menu_object_ctor_visit(c,a,&v)&&v.object==a->object&&v.source_visit&&v.source_visit!=a->source_visit&&marvel_original_menu_object_ctor(o->menu,c,&v);}
bool marvel_original_menu_text_ctor_through_base(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){return marvel_original_menu_text_ctor_prefix(o,c,a)&&base(o,c,a);}
bool marvel_original_float_text_ctor(const MarvelTextControlCtorOps*o,void*c,const MarvelOriginalAnimatedObjectCall*a){return marvel_original_float_text_ctor_prefix(o,c,a)&&base(o,c,a);}
#undef YES
#undef NO
#undef UNAVAILABLE
