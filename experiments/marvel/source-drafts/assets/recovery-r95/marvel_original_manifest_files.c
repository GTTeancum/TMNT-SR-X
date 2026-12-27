#include "marvel_original_manifest_files.h"
#include "marvel_source_sha256.h"
#include <stdlib.h>
#include <string.h>
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
enum {MANIFEST_BYTES=164660, SLOTS=8192, MAX_PATH=512, VALUE_MAX=192};
static const char sha[]="9673a7b827a1ea8ef41be62af268ad97c3183e6ee93b684ccc88da4719c31c00";
typedef struct List {char *text;uint32_t *offsets;size_t count,used;unsigned rooted;} List;
typedef struct Cursor {MarvelCookedBytes bytes;size_t at;} Cursor;
static bool digest(MarvelCookedBytes b){
 static const char hex[]="0123456789abcdef";uint8_t h[32];
 if(!b.data||b.size!=MANIFEST_BYTES)return false;
 marvel_source_sha256(b.data,b.size,h);
 for(size_t i=0;i<32;i++)if(sha[2*i]!=hex[h[i]>>4]||sha[2*i+1]!=hex[h[i]&15])return false;
 return true;
}
static void white(Cursor*c){while(c->at<c->bytes.size){unsigned u=c->bytes.data[c->at];if(u!=' '&&u!='\t'&&u!='\r'&&u!='\n')break;c->at++;}}
static bool punct(Cursor*c,unsigned u){white(c);return c->at<c->bytes.size&&c->bytes.data[c->at++]==u;}
/* Exact source Newtonsoft list values use only ASCII with escaped backslash.
 * Reject any other wire escape rather than interpret unsupported row forms. */
static bool string(Cursor*c,char*out,size_t cap){
 if(!out||cap<2||!punct(c,'"'))return false;
 size_t n=0;
 while(c->at<c->bytes.size){
  unsigned u=c->bytes.data[c->at++];
  if(u=='"'){out[n]=0;return n!=0;}
  if(u=='\\'){if(c->at>=c->bytes.size||c->bytes.data[c->at++]!='\\')return false;}
  if(u<32||u>=127||n+1>=cap)return false;
  out[n++]=(char)u;
 }
 return false;
}
static bool letter(char c){return (c>='A'&&c<='Z')||(c>='a'&&c<='z');}
static bool rooted(const char*s){return s&&strlen(s)>=3&&letter(s[0])&&s[1]==':'&&(s[2]=='/'||s[2]=='\\');}
/* Canonical internal source slash form; same original Windows normalized
 * path component identities/case. No case folding, basename or filesystem
 * inventory inference; support only actual canonical path shapes. */
static bool normalize(const char*in,char*out,size_t cap,bool abs,bool allow_root){
 if(!in||!out||strlen(in)>=cap||!strlen(in))return false;
 size_t n=strlen(in);bool r=rooted(in);
 if(abs!=r||(!r&&(in[0]=='/'||in[0]=='\\')))return false;
 for(size_t i=0;i<n;i++){
  unsigned c=(unsigned char)in[i];
  if(c<32||c>=127||(c==':'&&(!r||i!=1)))return false;
  out[i]=(char)(c=='\\'?'/':c);
 }
 out[n]=0;if(r&&n==3)return allow_root;
 size_t k=r?3:0;
 while(k<n){size_t end=k;while(end<n&&out[end]!='/')end++;
  if(end==k||(end-k==1&&out[k]=='.')||(end-k==2&&out[k]=='.'&&out[k+1]=='.'))return false;
  if(end==n)return true;
  k=end+1;
 }
 return false; /* trailing separator except actual drive root */
}
static void list_free(List*l){if(l){free(l->text);free(l->offsets);memset(l,0,sizeof*l);}}
static bool list_parse(MarvelCookedBytes bytes,List*l){
 if(!l||l->text||l->offsets||l->count||!digest(bytes))return false;
 Cursor c={.bytes=bytes};char v[VALUE_MAX],canon[VALUE_MAX];
 static const char type[]="System.Collections.Generic.List\x60""1[[System.String, mscorlib]], mscorlib";
 if(!punct(&c,'{')||!string(&c,v,sizeof v)||strcmp(v,"$type")||!punct(&c,':')||!string(&c,v,sizeof v)||strcmp(v,type)||
    !punct(&c,',')||!string(&c,v,sizeof v)||strcmp(v,"$values")||!punct(&c,':')||!punct(&c,'['))return false;
 l->text=malloc(bytes.size);l->offsets=calloc(MARVEL_ORIGINAL_MANIFEST_COUNT,sizeof*l->offsets);
 if(!l->text||!l->offsets)goto fail;
 for(size_t i=0;i<MARVEL_ORIGINAL_MANIFEST_COUNT;i++){
  if(i&&!punct(&c,','))goto fail;
  if(!string(&c,v,sizeof v)||!normalize(v,canon,sizeof canon,rooted(v),false))goto fail;
  size_t n=strlen(v)+1;
  if(l->used>bytes.size||n>bytes.size-l->used)goto fail;
  l->offsets[i]=(uint32_t)l->used;memcpy(l->text+l->used,v,n);l->used+=n;l->count++;
  if(rooted(v))l->rooted++;
 }
 if(!punct(&c,']')||!punct(&c,'}'))goto fail;
 white(&c);
 if(c.at!=bytes.size||l->rooted!=48||l->used!=138156)goto fail;
 return true;
fail:list_free(l);return false;
}
static uint32_t hash(const char*s){uint32_t h=2166136261u;for(;*s;s++)h=(h^(uint8_t)*s)*16777619u;return h;}
void marvel_original_manifest_index_release(MarvelOriginalManifestIndex*i){if(i){free(i->text);free(i->offsets);free(i->slots);memset(i,0,sizeof*i);}}
static bool allocate_set(MarvelOriginalManifestIndex*i,const List*l,const char*directory,char root[256]){
 if(!i||i->text||i->offsets||i->slots||i->count||!l||l->count!=MARVEL_ORIGINAL_MANIFEST_COUNT||
    !normalize(directory,root,256,true,true))return false;
 size_t n=strlen(root),extra=n+(root[n-1]=='/'?0:1)+strlen("Content/");
 if(extra>SIZE_MAX/MARVEL_ORIGINAL_MANIFEST_COUNT||l->used>SIZE_MAX-extra*MARVEL_ORIGINAL_MANIFEST_COUNT)return false;
 size_t capacity=l->used+extra*MARVEL_ORIGINAL_MANIFEST_COUNT;
 i->text=malloc(capacity);i->offsets=calloc(MARVEL_ORIGINAL_MANIFEST_COUNT,sizeof*i->offsets);
 i->slots=calloc(SLOTS,sizeof*i->slots);i->capacity=capacity;
 if(!i->text||!i->offsets||!i->slots){marvel_original_manifest_index_release(i);return false;}
 return true;
}
static bool add(MarvelOriginalManifestIndex*i,const char*k){
 size_t n=strlen(k)+1;if(i->count>=MARVEL_ORIGINAL_MANIFEST_COUNT||i->used>i->capacity||n>i->capacity-i->used)return false;
 uint32_t slot=hash(k)&(SLOTS-1);
 for(unsigned probe=0;probe<SLOTS;probe++,slot=(slot+1)&(SLOTS-1)){
  uint32_t x=i->slots[slot];
  if(x){if(x>i->count||!strcmp(i->text+i->offsets[x-1],k))return false;continue;}
  i->offsets[i->count]=(uint32_t)i->used;memcpy(i->text+i->used,k,n);i->used+=n;i->slots[slot]=(uint32_t)++i->count;return true;
 }
 return false;
}
/* Precisely source Path.Combine(CurrentDirectory, "Content",
 * NormalizePath(entry)): rooted drive entry discards prior components. */
static bool build_set(MarvelOriginalManifestIndex*i,const List*l,const char*root){
 char k[MAX_PATH],canon[VALUE_MAX];size_t base=strlen(root);bool slash=root[base-1]=='/';
 for(size_t j=0;j<l->count;j++){
  const char*v=l->text+l->offsets[j];bool r=rooted(v);
  if(!normalize(v,canon,sizeof canon,r,false))return false;
  if(r){if(!add(i,canon))return false;i->rooted_count++;}
  else{
   size_t n=base+(slash?0:1);if(n+8+strlen(canon)>=sizeof k)return false;
   memcpy(k,root,base);if(!slash)k[base]='/';memcpy(k+n,"Content/",8);strcpy(k+n+8,canon);
   if(!add(i,k))return false;
  }
 }
 return i->count==MARVEL_ORIGINAL_MANIFEST_COUNT&&i->rooted_count==48;
}
bool marvel_original_manifest_index(MarvelCookedBytes raw,const char*directory,MarvelOriginalManifestIndex*i){
 if(!i||i->text||i->offsets||i->slots||i->count||i->used||i->capacity||i->rooted_count)return false;
 List l={0};char root[256];if(!list_parse(raw,&l))return false;
 bool ok=allocate_set(i,&l,directory,root)&&build_set(i,&l,root);list_free(&l);
 if(!ok)marvel_original_manifest_index_release(i);
 return ok;
}
bool marvel_original_manifest_contains(const MarvelOriginalManifestIndex*i,const char*path,bool*out){
 char k[MAX_PATH];
 if(!i||!i->text||!i->offsets||!i->slots||i->count!=MARVEL_ORIGINAL_MANIFEST_COUNT||i->rooted_count!=48||
    !out||!normalize(path,k,sizeof k,true,false))return false;
 uint32_t slot=hash(k)&(SLOTS-1);
 for(unsigned probe=0;probe<SLOTS;probe++,slot=(slot+1)&(SLOTS-1)){
  uint32_t x=i->slots[slot];if(!x){*out=false;return true;}
  if(x>i->count||i->offsets[x-1]>=i->used)return false;
  if(!strcmp(i->text+i->offsets[x-1],k)){*out=true;return true;}
 }
 return false;
}
bool marvel_original_manifest_file_exists(MarvelOriginalManifestFiles*m,const MarvelOriginalManifestFilesOps*ops,uint64_t process,uint64_t manager,uint64_t generation,const char*directory,const char*path,bool*out){
 char cwd[256],combined[MAX_PATH];
 if(!m||!ops||m->failed||!process||!manager||!generation||!out||!normalize(directory,cwd,sizeof cwd,true,true)||
    !normalize(path,combined,sizeof combined,true,false)||!ops->owns_visit||!ops->read_manifest||!ops->owns_manifest_read||
    !ops->close_manifest_read||!ops->register_static||!ops->owns_static||
    !ops->owns_visit(ops->ctx,m,process,manager,generation,cwd,combined,!m->initialized))return false;
 if(m->initialized){
  if(m->ops!=ops||m->process!=process||m->generation!=generation||!m->identity||
     !ops->owns_static(ops->ctx,m,process,generation,m->identity))return false;
  return marvel_original_manifest_contains(&m->index,combined,out);
 }
 if(m->ops||m->process||m->generation||m->identity||m->index.text||m->index.offsets||m->index.slots)return false;
 m->ops=ops;m->process=process;m->generation=generation;
 MarvelCookedBytes raw={0};uint64_t stream=0;List l={0};static const char name[]="manifest.json";
 if(!ops->read_manifest(ops->ctx,m,manager,name,&raw,&stream)||!stream){m->failed=true;return false;}
 bool ok=ops->owns_manifest_read(ops->ctx,m,manager,name,raw,stream)&&list_parse(raw,&l);
 /* Actual source finally disposes stream after Deserialize even if rejected. */
 if(!ops->close_manifest_read(ops->ctx,m,manager,raw,stream)||!ok){list_free(&l);m->failed=true;return false;}
 if(!allocate_set(&m->index,&l,cwd,m->source_directory)){list_free(&l);m->failed=true;return false;}
 uint64_t id=0;
 /* Actual static creation/store after source stream disposal, before first
  * actual source normalized Path.Combine/HashSet.Add row. */
 if(!ops->register_static(ops->ctx,m,process,generation,&id)||!id){list_free(&l);m->failed=true;return false;}
 m->identity=id;ok=build_set(&m->index,&l,m->source_directory);list_free(&l);
 if(!ok||!ops->owns_static(ops->ctx,m,process,generation,id)){m->failed=true;return false;}
 m->initialized=true;return marvel_original_manifest_contains(&m->index,combined,out);
}
#endif
