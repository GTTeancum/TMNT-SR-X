#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
/* FNA-independent original BinaryContentManager #10497 ctor source
 * ContextManager.Singleton.EditorMode on the already constructed actual
 * process manager, before later Player/GameInfo/Character singletons. */
static bool actual_binary_reader_editor(void*u,const MarvelProductProcessCtor*p,const MarvelOriginalBinaryReaders*r,bool*out){
 NativeApp*a=u;MarvelProductContextSnapshot s={0};bool observed=true;
 if(!root(a)||!out||p!=&a->process||r!=&a->binary_readers||a->globals.binary_readers!=r||
    a->globals.binary_process!=p||!a->platform.no_startup_args||
    a->globals.ctor[MARVEL_CTOR_DEBUG_SETTINGS]!=a->debug_epic.debug||!a->debug_epic.ops||
    !a->debug_epic.ops->read_actual_editor_mode||!marvel_original_binary_readers_owns_editor_getter(r,p)||
    !marvel_product_global_services_ctor_current(&a->globals,MARVEL_CTOR_ENGINE_SETTINGS)||
    a->globals.ctor[MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT]!=p->context||!p->context||
    !marvel_product_process_ctor_owns((void*)p,MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,p->context)||
    !marvel_product_context_state_read(&p->source_context_state,&s)||s.manager!=p->context||s.generation!=p->generation||
    s.context||s.worker||s.worker_alive||s.handed_off||
    !a->debug_epic.ops->read_actual_editor_mode(a->debug_epic.ops->ctx,&observed)||observed!=s.editor)return false;
 *out=observed;return true;
}
#endif
