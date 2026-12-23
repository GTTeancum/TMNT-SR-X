#include "marvel_original_localization.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
/* Original Game LocData..cctor #3662, names and locale prefixes in source order. */
const MarvelOriginalLocLanguageInfo marvel_original_loc_languages[MARVEL_ORIGINAL_LANGUAGE_COUNT]={
 {"English","English","en","Global\\Loc\\English"},
 {"French","Français","fr","Global\\Loc\\French"},
 {"Japanese","日本語","ja","Global\\Loc\\Japanese"},
 {"German","Deutsch","de","Global\\Loc\\German"},
 {"Chinese","中文","cn","Global\\Loc\\Chinese"},
 {"Spanish","Español (ES)","sp","Global\\Loc\\Spanish"},
 {"SpanishLATAM","Español (LATAM)","sp-lat","Global\\Loc\\SpanishLATAM"},
 {"Italian","Italiano","it","Global\\Loc\\Italian"},
 {"PortugueseBR","Português BR","pt-br","Global\\Loc\\PortugueseBR"},
 {"Korean","한국어","kr","Global\\Loc\\Korean"},
 {"ChineseTrad","繁體中文","zh-hant","Global\\Loc\\ChineseTrad"},
 {"Russian","Русский","ru","Global\\Loc\\Russian"},
 {"Ukranian","Українська","uk","Global\\Loc\\Ukranian"},
};
static bool eq(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
static bool same(MarvelCookedBytes a,const char*b){return b&&a.size==strlen(b)&&(!a.size||(a.data&&!memcmp(a.data,b,a.size)));}
bool marvel_original_loc_load(MarvelOriginalLocOwner*o,size_t which,MarvelCookedBytes decoded,uint64_t gen){
 if(!o||which!=o->loaded||which>=MARVEL_ORIGINAL_LANGUAGE_COUNT||!gen||o->initialized||(o->loaded&&o->generation!=gen))return false;
 MarvelCookedReader r={.bytes=decoded};MarvelCookedBytes tag;int32_t count;
 if(!marvel_cooked_string(&r,&tag)||!marvel_cooked_string_equals(tag,"Paris.Engine.Serializer.ListListStringSerializer")||
    !marvel_cooked_i32(&r,&count)||count<=0||count>100000)return false;
 if(which&&o->languages[0].count!=(size_t)count)return false;
 MarvelOriginalLocRow*rows=calloc((size_t)count,sizeof *rows);if(!rows)return false;
 for(int32_t i=0;i<count;i++){
  int32_t n;
  if(!marvel_cooked_i32(&r,&n)||n!=2||!marvel_cooked_string(&r,&rows[i].id)||!rows[i].id.size||
    !marvel_cooked_string(&r,&rows[i].value))goto fail;
  if(which){
   if(!eq(rows[i].id,o->languages[0].rows[i].id))goto fail;
  }else for(int32_t j=0;j<i;j++)if(eq(rows[i].id,rows[j].id))goto fail;
 }
 if(r.at!=decoded.size)goto fail;
 o->languages[which]=(MarvelOriginalLocLanguage){decoded,rows,(size_t)count,gen};o->loaded++;
 o->generation=gen;o->selected=-1;return true;
fail:free(rows);return false;
}
bool marvel_original_loc_source_closure(const MarvelOriginalLocOwner*o){
 if(!o||o->loaded!=MARVEL_ORIGINAL_LANGUAGE_COUNT||!o->generation||!o->languages[0].count)return false;
 for(size_t i=0;i<o->loaded;i++)if(!o->languages[i].rows||!o->languages[i].source.data||
    o->languages[i].count!=o->languages[0].count||o->languages[i].source_generation!=o->generation)return false;
 return true;
}
int marvel_original_loc_os_index(MarvelCookedBytes os){
 /* Original LocManager.Init scans all source locales and updates candidate
  * whenever actual OS locale StartsWith(prefix), retaining the last match. */
 if(!os.data&&os.size)return -1;
 int selected=0;
 for(int i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++){
  const char*p=marvel_original_loc_languages[i].locale;size_t n=strlen(p);
  if(n&&os.size>=n&&!memcmp(os.data,p,n))selected=i;
 }
 return selected;
}
int marvel_original_loc_named_index(MarvelCookedBytes name){
 for(int i=0;i<MARVEL_ORIGINAL_LANGUAGE_COUNT;i++)if(same(name,marvel_original_loc_languages[i].id))return i;
 return -1;
}
static bool owns(const MarvelOriginalLocOwner*o,const MarvelOriginalLocRuntimeOps*ops){
 if(!marvel_original_loc_source_closure(o)||!ops||!ops->owns_source)return false;
 for(size_t i=0;i<o->loaded;i++)if(!ops->owns_source(ops->ctx,marvel_original_loc_languages[i].source_key,o->languages[i].source,o->generation))return false;
 return true;
}
bool marvel_original_loc_select(MarvelOriginalLocOwner*o,int index,const MarvelOriginalLocRuntimeOps*ops){
 if(index<0||index>=MARVEL_ORIGINAL_LANGUAGE_COUNT||!owns(o,ops)||!ops->set_japanese||!ops->send_language_changed)return false;
 if(o->initialized&&o->selected==index)return true;
 o->selected=index;
 if(!ops->set_japanese(ops->ctx,index==2)||!ops->send_language_changed(ops->ctx)){
  o->initialized=false;return false;
 }
 o->initialized=true;return true;
}
bool marvel_original_loc_live(const MarvelOriginalLocOwner*o,const MarvelOriginalLocRuntimeOps*ops){
 return o&&o->initialized&&o->selected>=0&&o->selected<MARVEL_ORIGINAL_LANGUAGE_COUNT&&owns(o,ops);
}
int marvel_original_loc_index(const MarvelOriginalLocOwner*o,MarvelCookedBytes id){
 if(!o||!o->loaded||!id.size||!id.data)return -1;
 for(size_t i=0;i<o->languages[0].count;i++)if(eq(o->languages[0].rows[i].id,id))return i<=INT_MAX?(int)i:-1;
 return -1;
}
bool marvel_original_loc_read(const MarvelOriginalLocOwner*o,const MarvelOriginalLocRuntimeOps*ops,MarvelCookedBytes id,char*missing,size_t cap,MarvelCookedBytes*out){
 if(!out||!marvel_original_loc_live(o,ops)||(!id.data&&id.size))return false;
 /* LocID.GetString empty explicitly returns empty; found indexes use the
  * actual selected table. Original missing ID includes source literal prefix. */
 if(!id.size){*out=(MarvelCookedBytes){NULL,0};return true;}
 int idx=marvel_original_loc_index(o,id);
 if(idx>=0){*out=o->languages[o->selected].rows[idx].value;return true;}
 const char prefix[]="INVALID STRING: ";
 if(!missing||cap<sizeof prefix||id.size>cap-sizeof prefix)return false;
 memcpy(missing,prefix,sizeof prefix-1);memcpy(missing+sizeof prefix-1,id.data,id.size);
 *out=(MarvelCookedBytes){(const uint8_t*)missing,sizeof prefix-1+id.size};missing[out->size]=0;return true;
}
void marvel_original_loc_release(MarvelOriginalLocOwner*o){
 if(!o)return;
 for(size_t i=0;i<o->loaded;i++)free(o->languages[i].rows);
 memset(o,0,sizeof *o);o->selected=-1;
}
