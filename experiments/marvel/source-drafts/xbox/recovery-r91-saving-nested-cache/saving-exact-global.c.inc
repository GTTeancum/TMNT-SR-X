#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
/* Original Saving Animator2dData .zpbn, exact raw digest accumulated
 * during the same original read, not a second independent filesystem trip. */
typedef struct SavingExactPull {
 MarvelXboxOwnedFiles native;
 MarvelCookedFileOps source;
 MarvelSourceSHA256 sha;
 bool complete;
} SavingExactPull;
static bool saving_exact_sha(const char*s,const uint8_t h[32]){
 static const char hex[]="0123456789abcdef";
 for(unsigned i=0;i<32;i++)if(s[2*i]!=hex[h[i]>>4]||s[2*i+1]!=hex[h[i]&15])return false;
 return true;
}
static bool saving_exact_open(void*u,const char*path,void**h){
 SavingExactPull*p=u;
 return path&&!strcmp(path,"Animations/Menu/Saving/Saving.zpbn")&&marvel_source_sha256_begin(&p->sha)&&p->source.open_relative(p->source.ctx,path,h);
}
static bool saving_exact_pull(void*u,void*h,void*buf,size_t cap,size_t*n){
 SavingExactPull*p=u;return p->source.pull(p->source.ctx,h,buf,cap,n)&&(!*n||marvel_source_sha256_append(&p->sha,buf,*n));
}
static void saving_exact_close(void*u,void*h){SavingExactPull*p=u;p->source.close(p->source.ctx,h);}
static bool saving_exact_ok(void*u){
 SavingExactPull*p=u;uint8_t h[32];
 return p->source.visit_ok&&p->source.visit_ok(p->source.ctx)&&p->native.bytes_read==243&&
  marvel_source_sha256_end(&p->sha,h)&&(p->complete=saving_exact_sha("a0cf957fe2a57fa2b25e6a50516f5926ba3db60da0f1d2b75f682ec2f6ed6b5e",h));
}
bool marvel_stage01_product_global_content_read_exact_saving(MarvelStage01ProductGlobalContent*c,MarvelCookedBytes*out){
 static const char n[]="Animations/Menu/Saving/Saving";MarvelCookedBytes k=key(n);
 if(!out||out->data||out->size||!content_live(c)||!c->lock||SDL_LockMutex(c->lock))return false;
 bool ok=false;size_t slot=0;MarvelStage01ProductGlobalFile*f=NULL;
 if(!c->ops->owns_global_load(c->ops->ctx,c->generation,k)||!content_live(c)||c->count!=8||
    !global_key_probe(c,n,&slot,&f)||f||c->count>=160)goto done;
 uint8_t*b=malloc(1378);if(!b)goto done;
 SavingExactPull p={.native={.compressed_limit=243}};p.source=marvel_xbox_owned_file_ops(&p.native);
 MarvelCookedFileOps file={&p,saving_exact_open,saving_exact_pull,saving_exact_close,saving_exact_ok};
 MarvelCookedBytes v={0};uint8_t digest[32];
 if(marvel_cooked_open_typed(k,&file,c->path,sizeof c->path,b,1378,c->window,sizeof c->window,&v)!=MARVEL_COOKED_CONTENT_OK||
    !p.complete||v.data!=b||v.size!=1377||v.size>SIZE_MAX-c->source_bytes){free(b);goto done;}
 marvel_source_sha256(v.data,v.size,digest);
 if(!saving_exact_sha("8fad53c08387b04d78c86ec8cfbf8aa79d5b762da0e53f819b22e4b5a340c816",digest)){free(b);goto done;}
 f=c->files+c->count;memcpy(f->key,n,sizeof n);f->bytes=v;memcpy(f->sha256,digest,32);
 c->source_bytes+=v.size;++c->count;c->key_index[slot]=(uint16_t)c->count;*out=v;ok=true;
done:return SDL_UnlockMutex(c->lock)==0&&ok;
}
#endif
