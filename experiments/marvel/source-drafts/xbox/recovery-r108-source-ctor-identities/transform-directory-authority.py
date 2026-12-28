#!/usr/bin/env python3
from pathlib import Path
import sys
p=Path(sys.argv[1])/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_stage01_product_global_data.h';s=a.read_text()
s=one(s,'bool (*first_character_fileexists)(void*,const struct MarvelStage01ProductGlobalData*,const char*,size_t,size_t);','''bool (*owns_character_directory)(void*,const struct MarvelStage01ProductGlobalData*,const char*,const char*);
 bool (*first_character_fileexists)(void*,const struct MarvelStage01ProductGlobalData*,const char*,size_t,size_t);''')
a.write_text(s)
a=p/'marvel_stage01_product_global_data.c';s=a.read_text()
s=one(s,'if(!d->ops->first_character_fileexists||d->character_source_list_identity','if(!d->ops->owns_character_directory||!d->ops->first_character_fileexists||d->character_source_list_identity')
s=one(s,'d->character_source_list_identity=++*d->serial;\n        /* Actual #1106 DirectoryInfo','''d->character_source_list_identity=++*d->serial;
        /* Original #1099 same ContextManager.GlobalContentManager
           GetFilePath(Characters), exact logical vs native placement. */
        if(!d->ops->owns_character_directory(d->ops->ctx,d,"D:/Content/Characters","D:/Marvel/Characters"))return fail(d);
        /* Actual #1106 DirectoryInfo''')
a.write_text(s)
a=p/'marvel_product_native_context_main.c';s=a.read_text()
s=one(s,'bool player_init_editor,character_probe_live,character_first_exists,character_prefix_captured;','bool player_init_editor,character_directory_reached,character_probe_live,character_first_exists,character_prefix_captured;')
s=one(s,'static bool character_prefix_manifest_owner(void*u,const MarvelProductProcessCtor*p,const char*path){','''static bool character_prefix_directory(void*u,const MarvelStage01ProductGlobalData*d,const char*logical,const char*native){
 NativeApp*a=u;MarvelProductContextSnapshot state={0};MarvelProductContentContext content={0};
 if(!a||d!=&a->data||!logical||strcmp(logical,"D:/Content/Characters")||!native||strcmp(native,"D:/Marvel/Characters")||
    a->character_directory_reached||!character_prefix_player_scope(a,&a->player_saves)||!a->singletons.character||
    d->character_manager!=a->singletons.character||a->globals.character_singleton||!d->character_source_list_identity||
    d->character_directory_identity||d->character_files_identity||d->character_files_count||
    !marvel_product_context_state_read(&a->process.source_context_state,&state)||state.manager!=a->process.context||
    state.context||state.worker||state.worker_alive||state.handed_off||state.use_global_content||state.serializing||
    !marvel_product_frontend_disc_read_context(&a->disc,&content)||!content.global||content.context||
    content.manager!=a->process.typed_global.manager)return false;
 a->character_directory_reached=true;return true;
}
static bool character_prefix_manifest_owner(void*u,const MarvelProductProcessCtor*p,const char*path){''')
s=one(s,'!d->character_source_list_identity||!d->character_directory_identity||!d->character_files_identity||','!a->character_directory_reached||!d->character_source_list_identity||!d->character_directory_identity||!d->character_files_identity||')
s=one(s,'identity[51]=(uint32_t)d->character_source_files[0].identity;identity[52]=s->player_index;identity[0]=100;','identity[51]=(uint32_t)d->character_source_files[0].identity;identity[52]=s->player_index;identity[53]=a->character_directory_reached;identity[0]=100;')
s=one(s,',.first_character_fileexists=character_prefix_fileexists',',.owns_character_directory=character_prefix_directory,.first_character_fileexists=character_prefix_fileexists')
a.write_text(s)
