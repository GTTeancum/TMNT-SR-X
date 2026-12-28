#include "marvel_original_path_string_helpers.h"
#define DO(name,...) do{if(!o->name||!o->name(o->ctx,__VA_ARGS__))return false;}while(0)
static bool own(const MOOriginalPathStringOps*o,const MOOriginalPathStringCall*c,unsigned m)
{return o&&c&&c->source_visit&&o->owns_body&&o->owns_body(o->ctx,c,m);}
bool mo_original_path_normalize(const MOOriginalPathStringOps*o,const MOOriginalPathStringCall*c,MOOriginalPathStringRef*out){
 if(!out||!own(o,c,12517))return false;
 uint16_t alt,dir;MOOriginalPathStringRef result=0;
 DO(get_platform_char,c,0x0a0007afu,&alt);DO(get_platform_char,c,0x0a000245u,&dir);
 if(!c->input)return false;
 DO(replace_char,c,c->input,alt,dir,&result);if(!result)return false;*out=result;return true;
}
static bool folder(const MOOriginalPathStringOps*o,const MOOriginalPathStringCall*c,MOOriginalPathStringRef input,MOOriginalPathStringRef*out){
 uint16_t dir;int32_t index;MOOriginalPathStringRef result=0;
 DO(get_platform_char,c,0x0a000245u,&dir);if(!input)return false;
 DO(last_index_of_char,c,input,dir,&index);
 if(index==-1){*out=input;return true;}
 if(index<0||index==INT32_MAX)return false;
 DO(substring,c,input,0,index+1,&result);if(!result)return false;*out=result;return true;
}
bool mo_original_path_get_folder_safe(const MOOriginalPathStringOps*o,const MOOriginalPathStringCall*c,MOOriginalPathStringRef*out){
 if(!out||!own(o,c,12510))return false;
 MOOriginalPathStringCall child={0};DO(claim_normalize_child,c,0x0001,12517,&child);
 if(child.input!=c->input||!child.source_visit)return false;
 MOOriginalPathStringRef normalized=0;
 return mo_original_path_normalize(o,&child,&normalized)&&folder(o,c,normalized,out);
}
bool mo_original_path_get_folder(const MOOriginalPathStringOps*o,const MOOriginalPathStringCall*c,MOOriginalPathStringRef*out){return out&&own(o,c,12512)&&folder(o,c,c->input,out);}
bool mo_original_path_get_filename(const MOOriginalPathStringOps*o,const MOOriginalPathStringCall*c,bool remove_extension,MOOriginalPathStringRef*out){
 if(!out||!own(o,c,12511))return false;
 MOOriginalPathStringRef result=0;
 if(remove_extension){DO(get_file_name_without_extension,c,c->input,&result);}else{DO(get_file_name,c,c->input,&result);}
 *out=result;return true;
}
#undef DO
