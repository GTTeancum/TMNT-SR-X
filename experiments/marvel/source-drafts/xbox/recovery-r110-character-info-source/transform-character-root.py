from pathlib import Path
import sys
r=Path(sys.argv[1]); p=r/'egr-stage/experiments/marvel'
def sub(f,a,b):
 x=p/f;s=x.read_text();assert s.count(a)==1,(f,a[:80],s.count(a));x.write_text(s.replace(a,b))
G='marvel_stage01_product_global_data.c'; GH='marvel_stage01_product_global_data.h'; R='marvel_product_native_context_main.c'
sub(GH,' bool (*first_character_source_gate)(void*,const struct MarvelStage01ProductGlobalData*,const char*,const char*,size_t,size_t);',''' bool (*first_character_source_gate)(void*,const struct MarvelStage01ProductGlobalData*,const char*,const char*,size_t,size_t);
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 bool (*first_character_after_append)(void*,const struct MarvelStage01ProductGlobalData*,const MarvelStage01CharacterInfo*,bool);
#endif''')
sub(G,'''        (void)d->ops->first_character_source_gate(d->ops->ctx,d,first,d->character_keys[0],count,first_size);''','''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
        if(d->ops->first_character_after_append){
            if(!d->ops->first_character_source_gate(d->ops->ctx,d,first,d->character_keys[0],count,first_size)||
               !d->character[0].character_info||!d->character[0].fields||!d->character_source[0].data||
               d->character[0].source.data!=d->character_source[0].data||d->character[0].source.size!=d->character_source[0].size)return fail(d);
            /* Actual #1106 typed return stloc at0x63, then Disabled getter
               and same retained CharacterManager list Add iff false. */
            const MarvelCookedRoleField*disabled=marvel_stage01_character_info_field(d->character,"Disabled");
            if(!disabled||disabled->kind!=MARVEL_ROLE_BOOL)return fail(d);
            if(!disabled->value.flag){d->ordered[0]=d->character;++d->character_count;}
            (void)d->ops->first_character_after_append(d->ops->ctx,d,d->character,disabled->value.flag);
            return fail(d); /* next file not entered by this exact prefix */
        }
#endif
        (void)d->ops->first_character_source_gate(d->ops->ctx,d,first,d->character_keys[0],count,first_size);''')
sub(R,'volatile uint32_t marvel_smoke_record[1152];','''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
volatile uint32_t marvel_smoke_record[1216];
#else
volatile uint32_t marvel_smoke_record[1152];
#endif''')
sub(R,' marvel_smoke_record[2]=0x50435031u; /* PCP1 actual Player/Save ctor before CharacterInfo */','''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 marvel_smoke_record[2]=0x43495031u; /* CIP1 actual typed first CharacterInfo */
#else
 marvel_smoke_record[2]=0x50435031u; /* PCP1 actual Player/Save ctor before CharacterInfo */
#endif''')
sub(R,' bool player_init_editor,character_directory_reached,character_probe_live,character_first_exists,character_prefix_captured;',''' bool player_init_editor,character_directory_reached,character_probe_live,character_first_exists,character_prefix_captured;
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 bool character_load_live,character_typed_returned,character_append_captured;
 /* Helper source owner inserted by the exact independently reviewed constructor patch. */
#endif''')
sub(R,' if(a->globals.binary_process&&key(k,"Animations/Menu/Saving/Saving"))','''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 if(a->character_load_live)return marvel_product_process_character_owns_raw(&a->process,k);
#endif
 if(a->globals.binary_process&&key(k,"Animations/Menu/Saving/Saving"))''')
sub(R,'static bool character_prefix_gate(void*u,const MarvelStage01ProductGlobalData*d,const char*name,const char*key,size_t count,size_t extent){','''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
static bool character_typed_scope(void*u,const MarvelProductProcessCtor*p){
 NativeApp*a=u;
 if(!a||p!=&a->process||!a->character_load_live||!a->character_prefix_captured||marvel_smoke_record[976]!=100||
    !character_prefix_player_scope(a,&a->player_saves)||!a->character_first_exists||!a->character_directory_reached||
    !a->singletons.character||a->data.character_manager!=a->singletons.character||a->globals.character_singleton||
    atomic_load_explicit(&a->globals.character_read_published,memory_order_acquire)||a->data.character_count||
    a->data.inventory_complete||a->data.characters_loaded||a->initial.player_count||a->player_saves.registered||
    p->fna_global.loaded_count!=270||p->fna_global.disposable_count!=270||
    p->popup_menu_phase!=3||p->info_cache.nested_locked||p->character_cache.failed)return false;
 return p->character_cache.phase<4&&p->typed_global.loaded.count==278&&
   (p->character_cache.phase==0?p->typed_global.stack.count==280:p->typed_global.stack.count==281);
}
static bool character_typed_return(void*u,const MarvelProductProcessCtor*p,const void*object,uint64_t id);
static bool character_typed_load(NativeApp*a,const char*name,const char*key,size_t extent);
static bool character_after_append(void*u,const MarvelStage01ProductGlobalData*d,const MarvelStage01CharacterInfo*object,bool disabled){
 NativeApp*a=u;MarvelProductProcessCtor*p=&a->process;const MarvelSourceCharacterFirstCache*s=&p->character_cache;
 if(!a->character_typed_returned||a->character_load_live||a->character_append_captured||d!=&a->data||object!=d->character||
    !character_prefix_player_scope(a,&a->player_saves)||!marvel_product_process_character_owns(p,object,object->character_info)||
    p->paris_object_scope!=1||s->nested_locked||s->phase!=4||p->typed_global.loaded.count!=279||p->typed_global.stack.count!=281||
    p->fna_global.loaded_count!=270||p->fna_global.disposable_count!=270||p->content->count!=11||
    d->character_count!=(disabled?0:1)||d->ordered[0]!=(disabled?NULL:object)||
    !d->character_source_list_identity||d->characters_loaded||d->inventory_complete||a->globals.character_singleton||
    a->player_saves.registered||a->initial.player_count)return false;
 uint32_t*w=marvel_smoke_record+1152;
 w[1]=object->character_info;w[2]=s->content;w[3]=s->raw_extent;w[4]=s->source.size;w[5]=object->count;
 w[6]=s->reader->identity;w[7]=s->reader->reader_type.assembly;w[8]=s->reader->reader_type.type_def;
 w[9]=s->reader->linked_type.assembly;w[10]=s->reader->linked_type.type_def;
 w[11]=s->phase;w[12]=p->paris_object_scope;w[13]=p->typed_global.loaded.count;w[14]=p->typed_global.stack.count;
 w[15]=p->fna_global.loaded_count;w[16]=p->fna_global.disposable_count;w[17]=p->content->count;
 w[18]=d->character_source_list_identity;w[19]=disabled;w[20]=d->character_count;
 w[21]=d->character_source_files[0].identity;w[22]=a->globals.character_singleton;w[23]=a->player_saves.registered;
 w[24]=a->initial.player_count;w[25]=s->item->parent==p->info_cache.item;w[26]=s->item->object==object;w[27]=!s->nested_locked;
 /* The exact independently reviewed helper fills w28..63 with its actual source receipts. */
 a->character_append_captured=true;w[0]=100;return true;
}
#endif
static bool character_prefix_gate(void*u,const MarvelStage01ProductGlobalData*d,const char*name,const char*key,size_t count,size_t extent){''')
sub(R,''' a->character_prefix_captured=true;w[0]=100;
 /* Actual first #1106 typed source CharacterInfo LoadContent occurrence,''',''' a->character_prefix_captured=true;w[0]=100;
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 return character_typed_load(a,name,key,extent);
#endif
 /* Actual first #1106 typed source CharacterInfo LoadContent occurrence,''')
sub(R,' a->process_ops.owns_actual_character_first_probe=character_prefix_manifest_owner;',''' a->process_ops.owns_actual_character_first_probe=character_prefix_manifest_owner;
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 a->process_ops.owns_actual_character_load=character_typed_scope;
 a->process_ops.owns_actual_character_read_return=character_typed_return;
#endif''')
sub(R,' ,.owns_character_directory=character_prefix_directory,.first_character_fileexists=character_prefix_fileexists,.first_character_source_gate=character_prefix_gate',''' ,.owns_character_directory=character_prefix_directory,.first_character_fileexists=character_prefix_fileexists,.first_character_source_gate=character_prefix_gate
#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
 ,.first_character_after_append=character_after_append
#endif''')
sub(R,'      a->character_prefix_captured&&marvel_smoke_record[976]==100&&a->singletons.player&&a->singletons.character&&','''#ifdef TMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX
      a->character_append_captured&&marvel_smoke_record[1152]==100&&a->character_typed_returned&&!a->character_load_live&&
#endif
      a->character_prefix_captured&&marvel_smoke_record[976]==100&&a->singletons.player&&a->singletons.character&&''')
x=r/'build.py';s=x.read_text();a=" a.add_argument('--original-player-save-character-prefix-regression',action='store_true',help='actual original PlayerManager SaveGame ctor before first typed CharacterInfo source read, no input/write')";assert s.count(a)==1;s=s.replace(a,a+"\n a.add_argument('--original-characterinfo-typed-prefix',action='store_true',help='actual first registered CharacterInfo source typed load and list append, no input/write')")
a=" if p.original_player_save_character_prefix_regression:flags+=['-DTMNX_MARVEL_PLAYER_SAVE_CHARACTER_PREFIX_REGRESSION']";assert s.count(a)==1;s=s.replace(a,a+"\n if p.original_characterinfo_typed_prefix:flags+=['-DTMNX_MARVEL_CHARACTERINFO_TYPED_PREFIX']")
x.write_text(s)
