from pathlib import Path
import sys
p=Path(sys.argv[1])
def edit(f,fn):
 x=p/f;s=x.read_text();t=fn(s);assert t!=s,f;x.write_text(t)
def rep(s,a,b):
 assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
def duplicate(s,start,end,func):
 a=s.index(start);b=s.index(end,a);return s[:b]+func(s[a:b])+s[b:]
def menu(s):
 return s.replace('game_','menu_').replace('GameSettings','MenuSettings').replace('GAME_SETTINGS','MENU_SETTINGS').replace('gamesettings','menusettings')
def pc(s):
 s=rep(s,'!p->source->read_actual_game_object||!p->source->complete_actual_game_create_or_load||','!p->source->read_actual_game_object||!p->source->complete_actual_game_create_or_load||\n    !p->source->read_actual_menu_object||!p->source->complete_actual_menu_create_or_load||')
 s=duplicate(s,'static bool manifest_game_scope(','static int manifest_bg_row(',lambda x:menu(x).replace('p->engine_create_or_load_complete','p->game_create_or_load_complete'))
 a='   m->initialized&&p->engine_manifest_reached&&!p->game_manifest_reached;'
 s=rep(s,a,a+'\n if(manifest_menu_scope(p))return manager==p->typed_global.manager&&!strcmp(path,"D:/Content/Global/MenuSettings.zpbn")&&\n   m->initialized&&p->game_manifest_reached&&!p->menu_manifest_reached;')
 def trans(x):
  x=menu(x).replace('p->engine_create_or_load_complete','p->game_create_or_load_complete').replace('p->engine_manifest_reached','p->game_manifest_reached')
  x=x.replace('const MarvelSourceObjectCacheItem*engine=NULL;','const MarvelSourceObjectCacheItem*engine=NULL,*game=NULL;')
  x=x.replace('p->globals->game.data','p->globals->data->menu_source.data').replace('p->globals->game.size','p->globals->data->menu_source.size')
  x=x.replace('p->typed_global.loaded.count!=1||p->typed_global.stack.count!=1||p->content->count!=1||','p->typed_global.loaded.count!=2||p->typed_global.stack.count!=2||p->content->count!=2||')
  x=x.replace('engine!=p->engine_cache_item||','engine!=p->engine_cache_item||\n   !marvel_source_object_cache_lookup(&p->typed_global,"global/gamesettings",&game)||game!=p->game_cache_item||\n   p->typed_global.stack.rows[0]!=engine||p->typed_global.stack.rows[1]!=game||game->parent!=engine||\n   p->globals->ctor[MARVEL_CTOR_GAME_SETTINGS]!=p->game_binary_identity||')
  return x
 return duplicate(s,'bool marvel_product_process_game_owns_global_write(','bool marvel_product_process_bind_global_json_cache(',trans)
edit('marvel_product_process_ctor.c',pc)
def ph(s):
 for a in [' bool (*read_actual_game_object)(void*,const MarvelProductProcessCtor*,const void**,uint64_t*);\n bool (*complete_actual_game_create_or_load)(void*,const MarvelProductProcessCtor*,uint64_t);\n',' MarvelSourceObjectCacheItem *game_cache_item;\n uint64_t game_binary_identity;\n bool game_binary_input,game_binary_read,game_binary_complete,game_manifest_reached,game_global_write,game_global_value,game_create_or_load_complete;\n']:
  s=rep(s,a,a+menu(a))
 return duplicate(s,'bool marvel_product_process_game_owns_global_write(','/* Same process source manifest FileExists',menu)
edit('marvel_product_process_ctor.h',ph)
edit('marvel_product_settings_ctor.h',lambda s:rep(rep(s,'*game_filename;','*game_filename,*menu_filename;'),'engine_game_loaded,game_game_loaded;','engine_game_loaded,game_game_loaded,menu_game_loaded;'))
edit('marvel_product_settings_ctor.c',lambda s:rep(s,' case MARVEL_CTOR_MENU_SETTINGS:return id==s->menu_id',''' case MARVEL_CTOR_MENU_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
  if(s->globals->binary_process&&s->globals->ctor[v]&&
    (!s->globals->binary_process->menu_create_or_load_complete||!s->menu_filename||strcmp(s->menu_filename,"MenuSettings")||!s->menu_game_loaded))return false;
#endif
  return id==s->menu_id'''))
edit('marvel_stage01_product_global_data.c',lambda s:rep(s,'bool marvel_stage01_product_global_menu_load(','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_menu_source_read(MarvelStage01ProductGlobalData*d){
 return live(d)&&!d->menu_source.data&&read(d,"Global/MenuSettings",262144,&d->menu_source);
}
bool marvel_stage01_product_global_menu_source_decode(MarvelStage01ProductGlobalData*d){
 return live(d)&&d->menu_source.data&&marvel_stage01_product_global_content_owns(d->content,key("Global/MenuSettings"),d->menu_source,d->generation)&&
   marvel_cooked_boot_menu_settings(d->menu_source,&d->menu);
}
#endif
bool marvel_stage01_product_global_menu_load('''))
edit('marvel_stage01_product_global_data.h',lambda s:rep(s,'bool marvel_stage01_product_global_menu_load(','''#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
bool marvel_stage01_product_global_menu_source_read(MarvelStage01ProductGlobalData*);
bool marvel_stage01_product_global_menu_source_decode(MarvelStage01ProductGlobalData*);
#endif
bool marvel_stage01_product_global_menu_load('''))
edit('marvel_stage01_product_global_services.c',lambda s:rep(s,'        case MARVEL_CTOR_MENU_SETTINGS:\n','''        case MARVEL_CTOR_MENU_SETTINGS:
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
            if(s->binary_process){
                MarvelProductProcessCtor*p=s->binary_process;
                if(p->globals!=s||!marvel_product_process_menu_input_begin(p))return fail(s);
                bool ok=marvel_stage01_product_global_menu_source_read(s->data)&&
                    marvel_product_process_menu_binary_begin(p,s->data->menu_source)&&
                    marvel_stage01_product_global_menu_source_decode(s->data)&&
                    s->ops->ctor_visit(s->ops->ctx,v,s->data->menu_source,&p->menu_binary_identity)&&p->menu_binary_identity&&
                    s->ops->owns_ctor(s->ops->ctx,v,p->menu_binary_identity);
                if(!marvel_product_process_menu_input_end(p,ok)||!marvel_product_process_menu_create_or_load_finish(p))return fail(s);
                s->ctor[v]=p->menu_binary_identity;
                if(!s->ops->owns_ctor(s->ops->ctx,v,s->ctor[v]))return fail(s);
                continue;
            }
#endif
'''))
def rt(s):
 s=rep(s,'marvel_product_process_game_owns_global_write(&a->process,v)||','marvel_product_process_game_owns_global_write(&a->process,v)||marvel_product_process_menu_owns_global_write(&a->process,v)||')
 s=rep(s,'(step!=MARVEL_CTOR_GAME_SETTINGS||!p->engine_create_or_load_complete))','(step!=MARVEL_CTOR_GAME_SETTINGS||!p->engine_create_or_load_complete)&&\n    (step!=MARVEL_CTOR_MENU_SETTINGS||!p->game_create_or_load_complete))')
 s=duplicate(s,'static bool actual_game_object(','static bool game_death_settings(',lambda x:menu(x).replace('&a->data.game','&a->data.menu').replace('actual_game_object','actual_menu_object'))
 x=s[s.index('static bool complete_engine_create_or_load('):s.index('static bool actual_game_object(')]
 x=x.replace('engine_','menu_').replace('EngineSettings','MenuSettings').replace('ENGINE_SETTINGS','MENU_SETTINGS').replace('complete_engine_create_or_load','complete_menu_create_or_load')
 x=x.replace('/* #18381 actual filename backing set, #18382 inherited GameLoaded\n    literal ret (MenuSettings has no override). GameSettings has a\n    real override and this source tail must never qualify that class. */','/* Original MenuSettings inherits literal GlobalSettings.GameLoaded #18382. */')
 s=rep(s,'static bool actual_game_object(',x+'static bool actual_game_object(')
 s=rep(s,' a->process_ops.complete_actual_game_create_or_load=complete_game_create_or_load;',' a->process_ops.complete_actual_game_create_or_load=complete_game_create_or_load;\n a->process_ops.read_actual_menu_object=actual_menu_object;\n a->process_ops.complete_actual_menu_create_or_load=complete_menu_create_or_load;')
 return s
edit('marvel_product_native_context_main.c',rt)
