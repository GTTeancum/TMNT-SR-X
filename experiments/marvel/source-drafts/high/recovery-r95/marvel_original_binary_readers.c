#include "marvel_original_binary_readers.h"
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
#include "marvel_source_sha256.h"
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static const MarvelOriginalBinaryReaderSpec specs[]={
#include "marvel_original_binary_reader_specs.inc"
};
_Static_assert(sizeof specs/sizeof *specs==MARVEL_BINARY_READER_COUNT,"actual reader census");
static const uint8_t assembly_digest[32]={0x76,0xba,0xb2,0x69,0x2f,0x5c,0xa1,0x25,0xe2,0x4f,0x7d,0xc2,0x0a,0x2e,0xdf,0xfc,0x1e,0xde,0xa9,0xb4,0x79,0xcf,0x2a,0xae,0x98,0x25,0xe5,0xcc,0x98,0xa6,0x44,0xa4};
const MarvelOriginalBinaryReaderSpec *marvel_original_binary_reader_specs(size_t*out){if(out)*out=sizeof specs/sizeof *specs;return specs;}
bool marvel_original_binary_reader_assembly_verify(MarvelCookedBytes b,uint8_t h[32]){
 if(!b.data||b.size!=MARVEL_BINARY_ASSEMBLY_SIZE||!h)return false;
 marvel_source_sha256(b.data,b.size,h);return !memcmp(h,assembly_digest,32);
}
static bool fail(MarvelOriginalBinaryReaders*r){if(r)r->failed=true;return false;}
static bool process_owner(const MarvelOriginalBinaryReaders*r){
 const MarvelProductProcessCtor*p=r?r->process:NULL;
 return r&&r->prepared&&!r->failed&&p&&p->prepared&&!p->failed&&p->source&&p->globals&&p->boot&&
   p->generation==r->generation&&p->globals->generation==r->generation&&p->serial==p->globals->serial&&
   p->source->owns_application(p->source->ctx,p->generation,p->boot);
}
static bool live(const MarvelOriginalBinaryReaders*r){return process_owner(r)&&r->process->thread&&r->process->thread==SDL_ThreadID();}
static bool identity(MarvelOriginalBinaryReaders*r,uint64_t*out){
 if(!live(r)||!out||*out||!marvel_product_global_services_identity_begin(r->process->globals))return false;
 bool ok=*r->process->serial<UINT64_MAX;if(ok)*out=++*r->process->serial;
 return marvel_product_global_services_identity_end(r->process->globals)&&ok;
}
bool marvel_original_binary_readers_prepare(MarvelOriginalBinaryReaders*r,MarvelProductProcessCtor*p){
 if(!r||r->prepared||!p||!p->prepared||p->failed||!p->globals||p->globals->constructed||p->globals->constructor_live||p->thread||p->paris||p->engine_binary_input||p->paris_object_scope_initialized)return false;
 *r=(MarvelOriginalBinaryReaders){.process=p,.generation=p->generation,.prepared=true};
 /* Original ParisEngine source visit has not created the actual thread
    receipt yet. Only storage registration here; live() requires it
    at later actual #9792/#10505/Scene source occurrences. */
 return process_owner(r);
}
static bool engine_scope(const MarvelOriginalBinaryReaders*r,MarvelCookedBytes b,bool read){
 if(!live(r))return false;MarvelProductProcessCtor*p=r->process;SDL_mutex*m=NULL;MarvelProductContextSnapshot s={0};
 static const uint8_t k[]="Global/EngineSettings";
 return p->engine_binary_input&&!p->engine_binary_complete&&p->engine_binary_read==read&&
   p->paris_object_scope_initialized==read&&p->paris_object_scope==(read?2u:0u)&&
   marvel_product_global_services_ctor_current(p->globals,MARVEL_CTOR_ENGINE_SETTINGS)&&
   marvel_product_process_content_monitor_read(p,&m)&&m&&(!r->monitor||r->monitor==m)&&
   p->typed_disc&&p->engine_cache_item&&marvel_source_object_cache_owns_item(&p->typed_global,p->engine_cache_item)&&
   !p->engine_cache_item->object&&!p->engine_cache_item->object_identity&&
   b.data&&b.data==p->globals->engine.data&&b.size==p->globals->engine.size&&
   marvel_stage01_product_global_content_owns(p->content,(MarvelCookedBytes){k,sizeof k-1},b,p->generation)&&
   marvel_product_context_state_read(&p->source_context_state,&s)&&s.generation==p->generation&&s.manager&&s.manager==p->context&&
   p->globals->ctor[MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT]==p->context&&
   !s.context&&!s.ticket&&!s.worker&&!s.worker_alive&&s.use_global_content&&!s.serializing&&!s.editor&&!s.handed_off;
}
bool marvel_original_binary_readers_owns_editor_getter(const MarvelOriginalBinaryReaders*r,const MarvelProductProcessCtor*p){
 return r&&p&&p==r->process&&r->editor_getter_live&&!r->editor_getter_complete&&!r->constructed&&
 r->monitor&&r->manager_identity&&r->readwriters_identity&&r->linked_types_identity&&r->readwriters&&r->linked_types&&
 r->readwriters!=r->linked_types&&r->manager_identity<r->readwriters_identity&&r->readwriters_identity<r->linked_types_identity&&
 !r->count&&!r->linked_count&&!r->assembly_identity&&!r->assembly_loaded&&!r->registered&&
 engine_scope(r,p->globals->engine,false);
}
bool marvel_original_binary_readers_engine_ctor(MarvelOriginalBinaryReaders*r,MarvelCookedBytes b){
 if(!engine_scope(r,b,false)||r->constructed||r->monitor||r->manager_identity||r->readwriters||r->linked_types)return false;
 if(!marvel_product_process_content_monitor_read(r->process,&r->monitor))return fail(r);
 /* #9792 -> #10498 -> #10497, prior to #10502 scope getter.
    Original two dictionaries are separately constructed BEFORE base
    Object and ContextManager.Singleton/EditorMode getter. */
 if(!identity(r,&r->manager_identity))return fail(r);
 r->readwriters=calloc(MARVEL_BINARY_READER_COUNT,sizeof *r->readwriters);
 if(!r->readwriters||!identity(r,&r->readwriters_identity))return fail(r);
 r->linked_types=calloc(MARVEL_BINARY_READER_COUNT,sizeof *r->linked_types);
 if(!r->linked_types||!identity(r,&r->linked_types_identity))return fail(r);
 /* #10497 0x28 ContextManager.Singleton then virtual #20027
    EditorMode at 0x2d. Its existing actual process singleton precedes
    this ctor; the later Player/GameInfo/Character source table does not.
    Editor=true goes to original GetAssemblyList (unsupported here). */
 bool editor=true;MarvelProductProcessCtor*p=r->process;
 r->editor_getter_live=true;
 bool ok=marvel_original_binary_readers_owns_editor_getter(r,p)&&p->source->read_actual_binary_reader_editor&&
  p->source->read_actual_binary_reader_editor(p->source->ctx,p,r,&editor)&&!editor;
 r->editor_getter_live=false;r->editor_getter_complete=ok;
 if(!ok)return fail(r);
 r->constructed=true;return true;
}
static bool original_assembly_load(MarvelOriginalBinaryReaders*r){
 /* Original #10501 File.ReadAllBytes("ParisSerializers.dll"), then
    AppDomain.Load. Native equivalent verifies exact private original
    assembly first and retains compiled source-derived reader metadata.
    No CLR assembly execution, no fabricated replacement source file. */
 if(!live(r)||!r->constructed||!r->editor_getter_complete||r->editor_getter_live||r->assembly_loaded||r->count||r->linked_count||
    !r->process->source_working_directory||strcmp(r->process->source_working_directory,"D:/"))return false;
 extern FILE*tmnx_fopen(const char*,const char*);
 FILE*f=tmnx_fopen("D:/Marvel/ParisSerializers.dll","rb");if(!f)return false;
 uint8_t*b=malloc(MARVEL_BINARY_ASSEMBLY_SIZE);bool ok=b&&fread(b,1,MARVEL_BINARY_ASSEMBLY_SIZE,f)==MARVEL_BINARY_ASSEMBLY_SIZE&&!ferror(f);
 if(ok&&!feof(f))ok=fgetc(f)==EOF&&feof(f)&&!ferror(f);
 if(fclose(f))ok=false;
 if(ok)ok=marvel_original_binary_reader_assembly_verify((MarvelCookedBytes){b,MARVEL_BINARY_ASSEMBLY_SIZE},r->assembly_sha);
 free(b);if(!ok||!identity(r,&r->assembly_identity))return false;
 r->assembly_loaded=true;return true;
}
static bool register_readers(MarvelOriginalBinaryReaders*r){
 if(!live(r)||!r->assembly_loaded||r->registered||r->count||r->linked_count)return false;
 /* #10500 actual GetLoadableTypes order, nongeneric IsSubclassOf.
    All 399 source constructors transitively call only base .ctor.
    #10514 lazily caches exact LinkedClass GetType identity; then original
    linked-Type indexer stores separately. The sole open generic is
    not instantiated here; later closed generic ownership is separate. */
 for(size_t k=0;k<MARVEL_BINARY_READER_COUNT;k++){
  const MarvelOriginalBinaryReaderSpec*s=specs+k;
  MarvelOriginalBinaryReader*x=calloc(1,sizeof*x);
  if(!x||!identity(r,&x->identity)){free(x);return false;}
  x->source=s;x->reader_type=(MarvelOriginalBinaryType){3,s->type_def};x->constructed=true;
  r->readwriters[r->count++]=x;
  x->linked_assembly=s->linked_assembly;x->linked_type_def=s->linked_type_def;
  x->linked_type=(MarvelOriginalBinaryType){s->linked_assembly,s->linked_type_def};x->linked_type_cached=true;
  r->linked_types[r->linked_count++]=x;
 }
 r->registered=true;return true;
}
static bool owns_registered_ref(const MarvelOriginalBinaryReaders*r,const MarvelOriginalBinaryReader*x){
 if(!process_owner(r)||!r->constructed||!r->editor_getter_complete||r->editor_getter_live||!r->assembly_loaded||!r->registered||!r->assembly_identity||!r->manager_identity||!r->readwriters_identity||!r->linked_types_identity||
   !r->readwriters||!r->linked_types||r->readwriters==r->linked_types||r->manager_identity==r->readwriters_identity||
   r->manager_identity==r->linked_types_identity||r->readwriters_identity==r->linked_types_identity||
   r->assembly_identity<=r->linked_types_identity||memcmp(r->assembly_sha,assembly_digest,32)||r->count!=MARVEL_BINARY_READER_COUNT||r->linked_count!=r->count||!x||!x->source||!x->identity||!x->constructed||!x->linked_type_cached)return false;
 for(size_t k=0;k<r->count;k++)if(x==r->readwriters[k])
  return r->linked_types[k]==x&&x->identity>r->assembly_identity&&x->source==specs+k&&x->linked_assembly==specs[k].linked_assembly&&x->linked_type_def==specs[k].linked_type_def&&x->reader_type.assembly==3&&x->reader_type.type_def==specs[k].type_def&&
    x->linked_type.assembly==specs[k].linked_assembly&&x->linked_type.type_def==specs[k].linked_type_def;
 return false;
}
bool marvel_original_binary_readers_owns_registered(const MarvelOriginalBinaryReaders*r,const MarvelOriginalBinaryReader*x){
 return live(r)&&owns_registered_ref(r,x);
}
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
const MarvelOriginalBinaryReader *marvel_original_binary_readers_retained(const MarvelOriginalBinaryReaders*r,MarvelCookedBytes tag){
 if(!process_owner(r)||!r->engine_read||!r->registered||!tag.data||!tag.size)return NULL;
 for(size_t k=0;k<r->count;k++)
  if(marvel_cooked_string_equals(tag,specs[k].name)&&owns_registered_ref(r,r->readwriters[k]))return r->readwriters[k];
 return NULL;
}
#endif
const MarvelOriginalBinaryType *marvel_original_binary_readers_linked_type(const MarvelOriginalBinaryReaders*r,unsigned assembly,unsigned type_def){
 if(!live(r)||!r->registered||!type_def||(assembly!=1&&assembly!=2))return NULL;
 for(size_t k=0;k<r->linked_count;k++){
  const MarvelOriginalBinaryReader*x=r->linked_types[k];
  if(x&&x->linked_type.assembly==assembly&&x->linked_type.type_def==type_def&&marvel_original_binary_readers_owns_registered(r,x))return &x->linked_type;
 }
 return NULL;
}
static const MarvelOriginalBinaryReader*reader(MarvelOriginalBinaryReaders*r,MarvelCookedBytes tag,unsigned type,unsigned linked){
 if(!live(r)||!tag.data||!tag.size)return NULL;
 /* #10505 GetType(tag) in Engine/project first misses for unqualified
    ParisSerializer name; exact retained serializer assembly resolves it.
    #10508 the existing Dictionary<Type,BinaryReadWriter> supplies object.
    No synthetic late per-tag creation in this supported nongeneric route. */
 for(size_t i=0;i<r->count;i++){
  const MarvelOriginalBinaryReader*x=r->readwriters[i];const MarvelOriginalBinaryReaderSpec*s=specs+i;
  if(s->type_def==type&&s->linked_assembly==2&&s->linked_type_def==linked&&
     marvel_cooked_string_equals(tag,s->name)&&marvel_original_binary_readers_owns_registered(r,x))return x;
 }
 return NULL;
}
bool marvel_original_binary_readers_priority_owns(const MarvelOriginalBinaryReaders*r,const MarvelOriginalBinaryReader*x,bool row){
 return marvel_original_binary_readers_owns_engine(r)&&marvel_original_binary_readers_owns_registered(r,x)&&
  x->source->type_def==(row?288:287)&&x->linked_assembly==2&&x->linked_type_def==(row?2954:2953);
}
bool marvel_original_binary_readers_priority_lookup(MarvelOriginalBinaryReaders*r,MarvelCookedBytes tag,bool row,const MarvelOriginalBinaryReader**out){
 if(!marvel_original_binary_readers_owns_engine(r)||!out||*out||!tag.data||!tag.size)return false;
 MarvelProductProcessCtor*p=r->process;SDL_mutex*m=NULL;MarvelCookedBytes b=p->priority_source;
 if(!b.data||!b.size||(uintptr_t)tag.data<(uintptr_t)b.data||(uintptr_t)tag.data-(uintptr_t)b.data>b.size||
  tag.size>b.size-((uintptr_t)tag.data-(uintptr_t)b.data)||!p->priority_input||!p->priority_binary||p->priority_complete||p->paris_object_scope!=2||
  !p->priority_cache_item||p->priority_cache_item->object||p->priority_cache_item->object_identity||
  !marvel_source_object_cache_owns_item(&p->typed_global,p->priority_cache_item)||!marvel_product_process_content_monitor_read(p,&m)||m!=r->monitor||
  !marvel_product_global_services_step_current(p->globals,MARVEL_GLOBAL_RENDERER_INIT)||
  (row?(!p->priority_list.identity||p->priority_list.count>=26):p->priority_list.identity!=0))return false;
 const MarvelOriginalBinaryReader*x=reader(r,tag,row?288:287,row?2954:2953);
 if(!marvel_original_binary_readers_priority_owns(r,x,row))return false;
 *out=x;return true;
}
bool marvel_original_binary_readers_engine_lookup(MarvelOriginalBinaryReaders*r,MarvelCookedBytes b){
 if(!engine_scope(r,b,true)||!r->constructed||r->engine_read||r->registered||r->engine_reader)return false;
 MarvelCookedBytes tag={0};MarvelCookedReader rd={.bytes=b};
 /* #10505 first LoadParisSerializers occurs after #10502 scope2;
    reads the actual serialized type string only after assembly registration. */
 if(!original_assembly_load(r)||!register_readers(r)||!marvel_cooked_string(&rd,&tag)||
    !(r->engine_reader=reader(r,tag,286,2951)))return fail(r);
 r->engine_read=true;return true;
}
bool marvel_original_binary_readers_owns_engine(const MarvelOriginalBinaryReaders*r){
 return live(r)&&r->engine_read&&marvel_original_binary_readers_owns_registered(r,r->engine_reader)&&
   r->engine_reader->source->type_def==286&&r->engine_reader->linked_type_def==2951;
}
static bool scene_scope(const MarvelOriginalBinaryReaders*r,const MarvelPrologueSceneContentLoad*d){
 if(!marvel_original_binary_readers_owns_engine(r)||!d||d->process!=r->process||d->generation!=r->generation||
    !d->prepared||!d->entered||!d->locked||d->failed||d->content_lock!=r->monitor||d->thread!=SDL_ThreadID()||
    !d->visit||!d->cache_item||!d->current.context||!d->current.ticket||d->current.kind!=MARVEL_BOOT_MAIN||
    !d->ops||!d->ops->owns_actual_static_backing(d->ops->ctx,d)||!d->ops->owns_actual_cache_item(d->ops->ctx,d,d->cache_item,false)||
    !d->ops->owns_diagnostic_call(d->ops->ctx,d,d->visit,&d->current))return false;
 MarvelProductContextSnapshot s={0};
 return r->process->engine_binary_complete&&r->process->engine_create_or_load_complete&&
    marvel_product_context_state_read(&r->process->source_context_state,&s)&&s.manager==d->current.manager&&s.context==d->current.context&&
    s.ticket==d->current.ticket&&s.generation==d->generation&&s.actual_source_object==d->current.actual_source_object&&s.kind==MARVEL_BOOT_MAIN&&
    !s.loading&&s.loading_state==5&&!s.serializing&&!s.worker&&!s.worker_alive&&!s.just_done&&!s.exiting&&
    r->process->paris_object_scope==2&&d->saved_binary_scope==3&&
    marvel_prologue_named_content_owns(&d->file,MARVEL_PROLOGUE_NAMED_SCENE,d->file.decoded);
}
bool marvel_original_binary_readers_scene_lookup(MarvelOriginalBinaryReaders*r,MarvelPrologueSceneContentLoad*d,MarvelCookedBytes tag,const void**out){
 MarvelCookedReader rd={0};MarvelCookedBytes actual={0};
 if(!out||*out||!scene_scope(r,d)||d->phase!=MPC_BINARY_SCOPE||d->reader||d->scene||r->scene_reader||r->scene_load||r->scene_visit)return false;
 rd.bytes=d->file.decoded;if(!marvel_cooked_string(&rd,&actual)||actual.data!=tag.data||actual.size!=tag.size)return false;
 const MarvelOriginalBinaryReader*x=reader(r,tag,386,2599);if(!x)return false;
 r->scene_reader=x;r->scene_load=d;r->scene_visit=d->visit;*out=x;return true;
}
bool marvel_original_binary_readers_owns_scene(const MarvelOriginalBinaryReaders*r,const MarvelPrologueSceneContentLoad*d,const void*x){
 return scene_scope(r,d)&&(d->phase==MPC_BINARY_SCOPE||d->phase==MPC_SCENE_CTOR)&&d->reader==x&&
    x&&x==r->scene_reader&&r->scene_load==d&&r->scene_visit==d->visit&&
    marvel_original_binary_readers_owns_registered(r,r->scene_reader)&&r->scene_reader->source->type_def==386&&r->scene_reader->linked_type_def==2599;
}
#endif
