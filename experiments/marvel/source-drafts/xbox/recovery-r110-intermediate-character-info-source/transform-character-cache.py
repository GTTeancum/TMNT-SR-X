from pathlib import Path
import sys
r=Path(sys.argv[1]); p=r/'egr-stage/experiments/marvel'
def sub(f,a,b):
 x=p/f;s=x.read_text();assert s.count(a)==1,(f,a[:80],s.count(a));x.write_text(s.replace(a,b))
H='marvel_product_process_ctor.h'; C='marvel_product_process_ctor.c'; G='marvel_stage01_product_global_data.c'; GH='marvel_stage01_product_global_data.h'
sub(H,'} MarvelSourcePopupWarningCache;', '''} MarvelSourcePopupWarningCache;
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
typedef struct MarvelSourceCharacterFirstCache {
 char key[192],cache_key[192],filename[192],basename[192];
 size_t raw_extent,decoded_extent;
 MarvelCookedBytes source;
 const struct MarvelOriginalBinaryReader*reader;
 MarvelSourceObjectCacheItem*item;
 const void*object;
 uint64_t content,identity;
 unsigned phase;
 bool nested_locked,failed;
} MarvelSourceCharacterFirstCache;
#endif''')
sub(H,' bool (*owns_actual_character_first_probe)(void*,const MarvelProductProcessCtor*,const char*);',''' bool (*owns_actual_character_first_probe)(void*,const MarvelProductProcessCtor*,const char*);
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 bool (*owns_actual_character_load)(void*,const MarvelProductProcessCtor*);
 bool (*owns_actual_character_read_return)(void*,const MarvelProductProcessCtor*,const void*,uint64_t);
#endif''')
sub(H,' char character_first_manifest[256];bool character_first_manifest_live,character_first_manifest_complete;', ''' char character_first_manifest[256];bool character_first_manifest_live,character_first_manifest_complete;
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 MarvelSourceCharacterFirstCache character_cache;
#endif''')
sub(H,'bool marvel_product_process_character_first_manifest(MarvelProductProcessCtor*,const char*);','''bool marvel_product_process_character_first_manifest(MarvelProductProcessCtor*,const char*);
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
bool marvel_product_process_character_begin(MarvelProductProcessCtor*,const char*,const char*,size_t);
bool marvel_product_process_character_owns_raw(const MarvelProductProcessCtor*,MarvelCookedBytes);
bool marvel_product_process_character_read(MarvelProductProcessCtor*);
bool marvel_product_process_character_publish(MarvelProductProcessCtor*,const void*,uint64_t);
bool marvel_product_process_character_owns(const MarvelProductProcessCtor*,const void*,uint64_t);
bool marvel_product_process_character_abort(MarvelProductProcessCtor*);
#endif''')
sub(C,' if(p->character_first_manifest_live)return m->initialized', '''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 if(p->character_cache.nested_locked)return m->initialized&&manager==p->typed_global.manager&&p->character_cache.phase==1&&
   p->paris_object_scope==1&&!strcmp(path,p->character_first_manifest)&&popup_source_scope(p)&&
   p->source->owns_actual_character_load&&p->source->owns_actual_character_load(p->source->ctx,p);
#endif
 if(p->character_first_manifest_live)return m->initialized''')
sub(C,'bool marvel_product_process_popup_menu_end(MarvelProductProcessCtor*p,bool read_ok){','''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
static bool character_load_scope(const MarvelProductProcessCtor*p){
 return p&&popup_source_scope(p)&&p->popup_menu_phase==3&&p->character_first_manifest_complete&&!p->character_first_manifest_live&&
  p->info_cache.phase==6&&!p->info_cache.nested_locked&&!p->character_cache.failed&&p->source->owns_actual_character_load&&
  p->source->owns_actual_character_load(p->source->ctx,p);
}
static bool character_unlock(MarvelProductProcessCtor*p){
 if(!p->character_cache.nested_locked)return false;
 p->character_cache.nested_locked=false;return SDL_UnlockMutex(p->paris_content_monitor)==0;
}
bool marvel_product_process_character_abort(MarvelProductProcessCtor*p){
 if(!p||p->thread!=SDL_ThreadID()||!p->character_cache.nested_locked||!p->paris_content_monitor)return false;
 bool ok=character_unlock(p);p->character_cache.failed=true;p->failed=true;return ok;
}
static bool character_fail(MarvelProductProcessCtor*p){
 if(p&&p->character_cache.nested_locked)(void)marvel_product_process_character_abort(p);
 if(p){p->character_cache.failed=true;p->failed=true;}return false;
}
bool marvel_product_process_character_begin(MarvelProductProcessCtor*p,const char*filename,const char*key,size_t extent){
 if(!character_load_scope(p)||!filename||!key||!extent||p->character_cache.phase||p->paris_object_scope!=1||
    p->typed_global.loaded.count!=278||p->typed_global.stack.count!=280||p->typed_global.stack.rows[279]!=p->info_cache.item||
    p->fna_global.loaded_count!=270||p->fna_global.disposable_count!=270||p->content->count!=10||
    !marvel_product_process_info_owns_texture(p,p->info_cache.object,p->info_cache.identity))return false;
 MarvelSourceCharacterFirstCache*s=&p->character_cache;char expected[256],ek[192];
 size_t n=strlen(filename);if(n<=5||n>=sizeof s->filename||strchr(filename,'/')||strchr(filename,'\\\\')||strcmp(filename+n-5,".zpbn"))return false;
 int w=snprintf(expected,sizeof expected,"D:/Content/Characters/%s",filename);
 int k=snprintf(ek,sizeof ek,"Characters/%.*s",(int)n-5,filename);
 if(w<=0||(size_t)w>=sizeof expected||k<=0||(size_t)k>=sizeof ek||strcmp(expected,p->character_first_manifest)||strcmp(ek,key))return false;
 memcpy(s->filename,filename,n+1);memcpy(s->basename,filename,n-5);memcpy(s->key,key,(size_t)k+1);
 for(size_t i=0;i<=(size_t)k;i++){unsigned char ch=key[i];s->cache_key[i]=(char)(ch>='A'&&ch<='Z'?ch+32:ch);}
 s->raw_extent=extent;
 const MarvelSourceObjectCacheItem*prior=NULL;
 if(!marvel_source_object_cache_lookup(&p->typed_global,s->cache_key,&prior)||prior||SDL_TryLockMutex(p->paris_content_monitor))return character_fail(p);
 s->nested_locked=true;
 if(!source_asset_notice(p,"CharacterInfo",s->basename,false)||
  !marvel_source_object_cache_begin(&p->typed_global,s->cache_key,s->basename,SDL_GetTicks(),&s->item)||
  s->item->parent!=p->info_cache.item)return character_fail(p);
 s->phase=1;
 /* Actual second .zpbn probe within #9777, distinct from #1106 FileExists. */
 if(!sc_probe(p,p->character_first_manifest,true))return character_fail(p);
 s->phase=2;return true;
}
bool marvel_product_process_character_owns_raw(const MarvelProductProcessCtor*p,MarvelCookedBytes k){
 if(!character_load_scope(p))return false;const MarvelSourceCharacterFirstCache*s=&p->character_cache;
 return s->phase==2&&s->nested_locked&&p->paris_object_scope==1&&s->item&&
  p->typed_global.stack.count==281&&p->typed_global.stack.rows[280]==s->item&&!s->item->object&&!s->source.data&&
  marvel_cooked_string_equals(k,s->key);
}
bool marvel_product_process_character_read(MarvelProductProcessCtor*p){
 if(!p||!marvel_product_process_character_owns_raw(p,sc_bytes(p->character_cache.key)))return false;
 MarvelSourceCharacterFirstCache*s=&p->character_cache;MarvelOriginalBinaryReaders*b=p->globals->binary_readers;
 if(!b||b->process!=p||b->monitor!=p->paris_content_monitor||
    !marvel_stage01_product_global_content_read_exact_character(p->content,s->filename,s->key,s->raw_extent,&s->source)||
    !marvel_stage01_product_global_content_owns(p->content,sc_bytes(s->key),s->source,p->generation)||!sc_identity(p,&s->content))return character_fail(p);
 s->decoded_extent=s->source.size;
 p->paris_object_scope=2;MarvelCookedReader input={.bytes=s->source};MarvelCookedBytes tag={0};
 if(!marvel_cooked_string(&input,&tag)||!marvel_cooked_string_equals(tag,"ParisSerializer.CharacterInfoReadWriter"))return character_fail(p);
 s->reader=marvel_original_binary_readers_retained(b,tag);
 if(!s->reader||s->reader->reader_type.assembly!=3||s->reader->reader_type.type_def!=155||
    s->reader->linked_type.assembly!=1||s->reader->linked_type.type_def!=201||
    !marvel_original_binary_readers_owns_registered(b,s->reader))return character_fail(p);
 s->phase=3;return true;
}
bool marvel_product_process_character_owns(const MarvelProductProcessCtor*p,const void*object,uint64_t id){
 if(!same_thread(p))return false;const MarvelSourceCharacterFirstCache*s=&p->character_cache;const MarvelSourceObjectCacheItem*i=NULL;
 return s->phase==4&&!s->failed&&object&&id&&object==s->object&&id==s->identity&&s->item&&s->item->parent==p->info_cache.item&&
  p->typed_global.stack.count>=281&&p->typed_global.stack.rows[280]==s->item&&
  marvel_source_object_cache_lookup(&p->typed_global,s->cache_key,&i)&&i==s->item&&i->object==object&&i->object_identity==id&&
  s->content&&s->content!=id&&s->source.size==s->decoded_extent&&
  marvel_original_binary_readers_owns_registered(p->globals->binary_readers,s->reader)&&
  marvel_stage01_product_global_content_owns(p->content,sc_bytes(s->key),s->source,p->generation);
}
bool marvel_product_process_character_publish(MarvelProductProcessCtor*p,const void*object,uint64_t id){
 if(!character_load_scope(p))return false;MarvelSourceCharacterFirstCache*s=&p->character_cache;
 if(s->phase!=3||!s->nested_locked||p->paris_object_scope!=2||!object||!id||id==s->content||s->object||
    !p->source->owns_actual_character_read_return||!p->source->owns_actual_character_read_return(p->source->ctx,p,object,id)||
    !marvel_original_binary_readers_owns_registered(p->globals->binary_readers,s->reader))return character_fail(p);
 /* #10502 normal return restores previous scope1; #9777 then actual Obj/Time and DONE. No FNA/disposable. */
 p->paris_object_scope=1;s->object=object;s->identity=id;
 uint64_t start=s->item->started_ms;
 if(!marvel_source_object_cache_publish(&p->typed_global,s->item,object,id,start+(uint32_t)(SDL_GetTicks()-(uint32_t)start))||
  !source_asset_notice(p,"CharacterInfo",s->basename,true))return character_fail(p);
 s->phase=4;
 if(p->typed_global.loaded.count!=279||p->typed_global.stack.count!=281||p->fna_global.loaded_count!=270||
    p->fna_global.disposable_count!=270||!marvel_product_process_character_owns(p,object,id)||!character_unlock(p))return character_fail(p);
 return true;
}
#endif
bool marvel_product_process_popup_menu_end(MarvelProductProcessCtor*p,bool read_ok){''')
sub(C,' if(p->info_cache.nested_locked)(void)marvel_product_process_info_abort(p);',''' if(p->info_cache.nested_locked)(void)marvel_product_process_info_abort(p);
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 if(p->character_cache.nested_locked)(void)marvel_product_process_character_abort(p);
#endif''')
sub(GH,'bool marvel_stage01_product_global_content_read_exact_saving(MarvelStage01ProductGlobalContent*,MarvelCookedBytes*);','''bool marvel_stage01_product_global_content_read_exact_saving(MarvelStage01ProductGlobalContent*,MarvelCookedBytes*);
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
bool marvel_stage01_product_global_content_read_exact_character(MarvelStage01ProductGlobalContent*,const char*,const char*,size_t,MarvelCookedBytes*);
#endif''')
# Exact digest table only; no original/derived bytes. Table sorted for validation, no enumeration order.
rows=(Path(__file__).parent/'character-source-hashes.inc').read_text()
sub(G,'done:return SDL_UnlockMutex(c->lock)==0&&ok;\n}\n#endif','''done:return SDL_UnlockMutex(c->lock)==0&&ok;
}
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
typedef struct CharacterActualDigest {const char*filename;size_t raw,decoded;const char*raw_sha,*decoded_sha;} CharacterActualDigest;
static const CharacterActualDigest character_digests[]={
'''+rows+'''};
typedef struct CharacterExactPull {
 MarvelXboxOwnedFiles native;MarvelCookedFileOps source;MarvelSourceSHA256 sha;
 char path[192];const CharacterActualDigest*digest;bool complete;
} CharacterExactPull;
static bool character_exact_open(void*u,const char*path,void**h){
 CharacterExactPull*p=u;return path&&!strcmp(path,p->path)&&marvel_source_sha256_begin(&p->sha)&&p->source.open_relative(p->source.ctx,path,h);
}
static bool character_exact_pull(void*u,void*h,void*buf,size_t cap,size_t*n){
 CharacterExactPull*p=u;return p->source.pull(p->source.ctx,h,buf,cap,n)&&(!*n||marvel_source_sha256_append(&p->sha,buf,*n));
}
static void character_exact_close(void*u,void*h){CharacterExactPull*p=u;p->source.close(p->source.ctx,h);}
static bool character_exact_ok(void*u){
 CharacterExactPull*p=u;uint8_t h[32];return p->source.visit_ok&&p->source.visit_ok(p->source.ctx)&&
  p->native.bytes_read==p->digest->raw&&marvel_source_sha256_end(&p->sha,h)&&(p->complete=saving_exact_sha(p->digest->raw_sha,h));
}
bool marvel_stage01_product_global_content_read_exact_character(MarvelStage01ProductGlobalContent*c,const char*filename,const char*n,size_t extent,MarvelCookedBytes*out){
 if(!filename||!n||!out||out->data||out->size||!content_live(c)||!c->lock)return false;
 const CharacterActualDigest*row=NULL;for(size_t i=0;i<sizeof character_digests/sizeof *character_digests;i++)if(!strcmp(filename,character_digests[i].filename))row=character_digests+i;
 if(!row||extent!=row->raw||strlen(filename)<=5)return false;
 CharacterExactPull p={.native={.compressed_limit=extent},.digest=row};char kbuf[192];
 int z=snprintf(p.path,sizeof p.path,"Characters/%s",filename);int w=snprintf(kbuf,sizeof kbuf,"Characters/%.*s",(int)strlen(filename)-5,filename);
 if(z<=0||(size_t)z>=sizeof p.path||w<=0||(size_t)w>=sizeof kbuf||strcmp(kbuf,n)||SDL_LockMutex(c->lock))return false;
 MarvelCookedBytes k=key(n);bool ok=false;size_t slot=0;MarvelStage01ProductGlobalFile*f=NULL;
 if(!c->ops->owns_global_load(c->ops->ctx,c->generation,k)||!content_live(c)||c->count!=10||!global_key_probe(c,n,&slot,&f)||f||c->count>=160)goto done;
 uint8_t*b=malloc(row->decoded+1);if(!b)goto done;
 p.source=marvel_xbox_owned_file_ops(&p.native);
 MarvelCookedFileOps file={&p,character_exact_open,character_exact_pull,character_exact_close,character_exact_ok};
 MarvelCookedBytes v={0};uint8_t digest[32];
 if(marvel_cooked_open_typed(k,&file,c->path,sizeof c->path,b,row->decoded+1,c->window,sizeof c->window,&v)!=MARVEL_COOKED_CONTENT_OK||
    !p.complete||v.data!=b||v.size!=row->decoded||v.size>SIZE_MAX-c->source_bytes){free(b);goto done;}
 marvel_source_sha256(v.data,v.size,digest);
 if(!saving_exact_sha(row->decoded_sha,digest)){free(b);goto done;}
 f=c->files+c->count;memcpy(f->key,n,strlen(n)+1);f->bytes=v;memcpy(f->sha256,digest,32);
 c->source_bytes+=v.size;++c->count;c->key_index[slot]=(uint16_t)c->count;*out=v;ok=true;
done:return SDL_UnlockMutex(c->lock)==0&&ok;
}
#endif
#endif''')
