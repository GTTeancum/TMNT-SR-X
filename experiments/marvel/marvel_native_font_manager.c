#include "marvel_native_font_manager.h"
#include <stdlib.h>
#include <string.h>
#include <limits.h>
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));}
bool marvel_native_font_manager_prepare(MarvelNativeFontManager*m,MarvelCookedBytes list,uint64_t gen,size_t budget){
 if(!m||m->fonts||!gen||!budget)return false;
 MarvelCookedBytes*paths=calloc(4096,sizeof *paths);MarvelOriginalFontList l={0};
 if(!paths)return false;
 bool ok=marvel_original_font_list_read(list,paths,4096,&l);free(paths);
 if(!ok||!l.count||l.count>4096)return false;
 m->fonts=calloc(l.count+1u,sizeof *m->fonts);if(!m->fonts)return false;
 m->capacity=m->authored_list_count=l.count;m->generation=gen;m->list_source=list;m->total_cache_budget=budget;return true;
}
bool marvel_native_font_manager_prepare_next(MarvelNativeFontManager*m,MarvelCookedBytes manifest,MarvelCookedBytes font,size_t budget){
 if(!m||!m->fonts||m->prepared_count>=m->capacity||m->initialized||
    budget>m->total_cache_budget-m->allocated_cache_budget)return false;
 MarvelNativePagedFont*f=m->fonts+m->prepared_count;
 if(!marvel_native_paged_font_prepare(f,manifest,m->list_source,font,m->generation,budget))return false;
 if(f->font_index!=m->prepared_count||!same(f->font_list_source,m->list_source)){
  marvel_native_paged_font_release_unloaded(f);return false;
 }
 m->allocated_cache_budget+=budget;m->prepared_count++;return true;
}
bool marvel_native_font_manager_add_debug_commit(MarvelNativeFontManager*m,size_t budget){
 if(!marvel_native_font_manager_live(m)||m->debug_added||m->frame_open||
    m->capacity!=m->authored_list_count||budget>m->total_cache_budget-m->allocated_cache_budget)return false;
 MarvelNativePagedFont*f=m->fonts+m->capacity;
 if(!f->prepared||f->font_index!=SIZE_MAX||!f->font_key||strcmp(f->font_key,"Fonts\\DebugSettings")||
    f->cache_budget!=budget||f->source_generation!=m->generation||!same(f->font_list_source,m->list_source)||
    !marvel_native_paged_font_source_closure(f)||!marvel_native_paged_font_init(f))return false;
 m->debug_added=true;++m->capacity;++m->prepared_count;m->allocated_cache_budget+=budget;
 return marvel_native_font_manager_live(m);
}
bool marvel_native_font_manager_source_closure(MarvelNativeFontManager*m){
 if(!m||!m->fonts||m->prepared_count!=m->capacity||!m->generation)return false;
 for(size_t i=0;i<m->prepared_count;i++)if(!marvel_native_paged_font_source_closure(m->fonts+i))return false;
 return true;
}
bool marvel_native_font_manager_init(MarvelNativeFontManager*m){
 if(!m||m->initialized||!marvel_native_font_manager_source_closure(m))return false;
 for(size_t i=0;i<m->prepared_count;i++)if(!marvel_native_paged_font_init(m->fonts+i))return false;
 m->initialized=true;return marvel_native_font_manager_live(m);
}
bool marvel_native_font_manager_live(const MarvelNativeFontManager*m){
 if(!m||!m->initialized||!m->fonts||m->prepared_count!=m->capacity||
   m->capacity!=m->authored_list_count+(m->debug_added?1u:0u))return false;
 for(size_t i=0;i<m->prepared_count;i++)if(!marvel_native_paged_font_live(m->fonts+i)||m->fonts[i].font_index!=(i==m->authored_list_count?SIZE_MAX:i)||
    m->fonts[i].source_generation!=m->generation||!same(m->fonts[i].font_list_source,m->list_source))return false;
 return true;
}
size_t marvel_native_font_manager_index(const MarvelNativeFontManager*m,MarvelCookedBytes id){
 if(!m||!m->fonts||!m->prepared_count||(!id.data&&id.size))return SIZE_MAX;
 /* Original FontManager.AddFont #16147 strips basename and last "Settings"
  * from path; GetFontIndex exact string dictionary defaults to index0.
  * FontID empty also returns 0. */
 if(!id.size)return 0;
 for(size_t i=0;i<m->prepared_count;i++){
  const char*base=m->fonts[i].font_key;
  for(const char*p=base;*p;p++)if(*p=='\\'||*p=='/')base=p+1;
  const char *last=NULL,*at=base;
  while((at=strstr(at,"Settings"))!=NULL){last=at;at++;}
  size_t n=last?(size_t)(last-base):strlen(base);
  if(n==id.size&&!memcmp(base,id.data,n))return i;
 }
 return 0;
}
MarvelNativePagedFont*marvel_native_font_manager_get(MarvelNativeFontManager*m,MarvelCookedBytes id){
 if(!marvel_native_font_manager_live(m))return NULL;
 size_t i=marvel_native_font_manager_index(m,id);return i<m->prepared_count?m->fonts+i:NULL;
}
bool marvel_native_font_manager_frame_begin(MarvelNativeFontManager*m){
 if(!marvel_native_font_manager_live(m)||m->frame_open)return false;
 for(size_t i=0;i<m->prepared_count;i++)if(m->fonts[i].frame_open||m->fonts[i].clock==UINT64_MAX)return false;
 for(size_t i=0;i<m->prepared_count;i++)if(!marvel_native_paged_font_frame_begin(m->fonts+i))return false;
 m->frame_open=true;return true;
}
bool marvel_native_font_manager_frame_end(MarvelNativeFontManager*m){
 if(!m||!m->frame_open)return false;
 for(size_t i=0;i<m->prepared_count;i++)if(!m->fonts[i].frame_open)return false;
 for(size_t i=0;i<m->prepared_count;i++)if(!marvel_native_paged_font_frame_end(m->fonts+i))return false;
 m->frame_open=false;return true;
}
bool marvel_native_font_manager_release_unloaded(MarvelNativeFontManager*m){
 if(!m||m->frame_open)return false;
 for(size_t i=0;i<m->prepared_count;i++)if(m->fonts[i].resident_bytes||m->fonts[i].frame_open)return false;
 for(size_t i=0;i<m->prepared_count;i++)if(!marvel_native_paged_font_release_unloaded(m->fonts+i))return false;
 free(m->fonts);memset(m,0,sizeof *m);return true;
}
void marvel_native_font_manager_release(MarvelNativeFontManager*m){
 if(!m||m->frame_open)return;
 for(size_t i=0;i<m->prepared_count;i++)marvel_native_paged_font_release(m->fonts+i);
 free(m->fonts);memset(m,0,sizeof *m);
}
