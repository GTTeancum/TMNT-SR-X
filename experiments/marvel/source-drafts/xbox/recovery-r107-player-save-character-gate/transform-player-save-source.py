#!/usr/bin/env python3
from pathlib import Path
import sys
q=Path(sys.argv[1]);p=q/'egr-stage/experiments/marvel'
def one(s,a,b):
 if s.count(a)!=1:raise ValueError('anchor '+a[:100])
 return s.replace(a,b,1)
a=p/'marvel_product_player_save_registry.h';s=a.read_text()
s=one(s,'} MarvelProductPlayerSaveRegistryOps;',''' /* Optional exact source #10325 Init ordering: EditorMode once, actual
    EngineSettings.MaxPlayers before each loop condition, actual SaveSystem
    Singleton and reflected source SaveType before each constructor. */
 bool (*read_init_editor)(void*,const struct MarvelProductPlayerSaveRegistry*,bool*);
 bool (*read_init_max_players)(void*,const struct MarvelProductPlayerSaveRegistry*,unsigned,unsigned*);
 bool (*read_init_save_system)(void*,const struct MarvelProductPlayerSaveRegistry*,unsigned,uint64_t*);
} MarvelProductPlayerSaveRegistryOps;''')
a.write_text(s)
a=p/'marvel_product_player_save_registry.c';s=a.read_text()
s=one(s,'r->source_manager_messages=true;\n for(unsigned i=0;i<4;++i){','''r->source_manager_messages=true;
 bool source_order=r->ops->read_init_editor||r->ops->read_init_max_players||r->ops->read_init_save_system;
 if(source_order){
  bool editor=true;
  if(!r->ops->read_init_editor||!r->ops->read_init_max_players||!r->ops->read_init_save_system||
     !r->ops->read_init_editor(r->ops->ctx,r,&editor)||editor)return fail(r);
 }
 for(unsigned i=0;;++i){
    unsigned max=4;uint64_t save_system=0;
    if(source_order&&(!r->ops->read_init_max_players(r->ops->ctx,r,i,&max)||max!=4))return fail(r);
    if(i>=max)break;
    if(source_order&&(!r->ops->read_init_save_system(r->ops->ctx,r,i,&save_system)||!save_system))return fail(r);''')
a.write_text(s)
a=p/'marvel_stage01_product_global_data.h';s=a.read_text()
s=one(s,'} MarvelStage01ProductGlobalDataOps;',''' /* Distinct source-only actual #1106 GetFiles snapshot then first
    FileExists/path/typed CharacterInfo call boundary; false stops before
    legacy raw read and no CharacterManager publication. */
 bool (*first_character_fileexists)(void*,const struct MarvelStage01ProductGlobalData*,const char*,size_t,size_t);
 bool (*first_character_source_gate)(void*,const struct MarvelStage01ProductGlobalData*,const char*,const char*,size_t,size_t);
} MarvelStage01ProductGlobalDataOps;''')
# ensure forward struct declaration visible
s=one(s,'typedef struct MarvelStage01ProductGlobalDataOps {','struct MarvelStage01ProductGlobalData;\ntypedef struct MarvelStage01ProductGlobalDataOps {')
a.write_text(s)
a=p/'marvel_stage01_product_global_data.c';s=a.read_text()
s=one(s,'d->character_manager=actual_manager;\n    WIN32_FIND_DATAA row={0};','''d->character_manager=actual_manager;
    if(d->ops->first_character_source_gate){
        if(!d->ops->first_character_fileexists)return fail(d);
        /* Actual original #1106 DirectoryInfo.GetFiles snapshot before
           visiting any individual source file. Native enumeration order
           is retained (never sort or infer first from an inventory). */
        WIN32_FIND_DATAA ent={0};HANDLE f=FindFirstFileA("D:\\\\Marvel\\\\Characters\\\\*",&ent);
        if(f==INVALID_HANDLE_VALUE)return fail(d);
        char first[192]={0};size_t count=0,first_size=0;bool valid=true;
        do{
            if(!strcmp(ent.cFileName,".")||!strcmp(ent.cFileName,".."))continue;
            size_t z=strlen(ent.cFileName);
            if(count>=15||z<=5||z>=sizeof first||strcmp(ent.cFileName+z-5,".zpbn")||
               (ent.dwFileAttributes&FILE_ATTRIBUTE_DIRECTORY)||ent.nFileSizeHigh||!ent.nFileSizeLow||
               strchr(ent.cFileName,'/')||strchr(ent.cFileName,'\\\\')){valid=false;break;}
            if(!count){memcpy(first,ent.cFileName,z+1);first_size=ent.nFileSizeLow;}
            ++count;
        }while(FindNextFileA(f,&ent));
        DWORD error=GetLastError();
        if(!FindClose(f)||!valid||error!=ERROR_NO_MORE_FILES||count!=15||!first_size)return fail(d);
        if(!d->ops->first_character_fileexists(d->ops->ctx,d,first,count,first_size))return fail(d);
        size_t n=strlen(first);
        int w=snprintf(d->character_keys[0],sizeof d->character_keys[0],"Characters/%.*s",(int)n-5,first);
        if(w<=0||(size_t)w>=sizeof d->character_keys[0])return fail(d);
        (void)d->ops->first_character_source_gate(d->ops->ctx,d,first,d->character_keys[0],count,first_size);
        /* This narrow diagnostic has no typed CharacterInfo owner;
           never enter raw fallback or publish incomplete CharacterManager. */
        return fail(d);
    }
    WIN32_FIND_DATAA row={0};''')
a.write_text(s)
a=p/'marvel_product_process_ctor.h';s=a.read_text()
s=one(s,'bool (*owns_actual_info_texture)(void*,const MarvelProductProcessCtor*,const void*,uint64_t,bool);','''bool (*owns_actual_info_texture)(void*,const MarvelProductProcessCtor*,const void*,uint64_t,bool);
 bool (*owns_actual_character_first_probe)(void*,const MarvelProductProcessCtor*,const char*);''')
s=one(s,'MarvelSourcePopupWarningCache info_cache;','MarvelSourcePopupWarningCache info_cache;\n char character_first_manifest[256];bool character_first_manifest_live,character_first_manifest_complete;')
s=one(s,'bool marvel_product_process_info_abort(MarvelProductProcessCtor*);','bool marvel_product_process_info_abort(MarvelProductProcessCtor*);\nbool marvel_product_process_character_first_manifest(MarvelProductProcessCtor*,const char*);')
a.write_text(s)
a=p/'marvel_product_process_ctor.c';s=a.read_text()
s=one(s,'if(p->info_cache.nested_locked)return m->initialized&&info_manifest(p,manager,path);','''if(p->info_cache.nested_locked)return m->initialized&&info_manifest(p,manager,path);
 if(p->character_first_manifest_live)return m->initialized&&manager==p->typed_global.manager&&
   !strcmp(path,p->character_first_manifest)&&popup_source_scope(p)&&p->source->owns_actual_character_first_probe&&
   p->source->owns_actual_character_first_probe(p->source->ctx,p,path);''')
s=one(s,'bool marvel_product_process_popup_menu_end(MarvelProductProcessCtor*p,bool read_ok){','''bool marvel_product_process_character_first_manifest(MarvelProductProcessCtor*p,const char*filename){
 if(!p||!filename||!popup_source_scope(p)||p->popup_menu_phase!=3||p->paris_object_scope!=1||
    p->character_first_manifest_live||p->character_first_manifest_complete||p->info_cache.phase!=6||p->info_cache.nested_locked||
    !p->source->owns_actual_character_first_probe||strchr(filename,'/')||strchr(filename,'\\\\'))return false;
 size_t n=strlen(filename);if(n<=5||strcmp(filename+n-5,".zpbn"))return false;
 int w=snprintf(p->character_first_manifest,sizeof p->character_first_manifest,"D:/Content/Characters/%s",filename);
 if(w<=0||(size_t)w>=sizeof p->character_first_manifest)return false;
 p->character_first_manifest_live=true;
 bool ok=sc_probe(p,p->character_first_manifest,true);
 p->character_first_manifest_live=false;p->character_first_manifest_complete=ok;return ok;
}
bool marvel_product_process_popup_menu_end(MarvelProductProcessCtor*p,bool read_ok){''')
a.write_text(s)
