from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel/marvel_product_native_context_main.c';v=p.read_text()
def edit(a,b):
 global v
 assert v.count(a)==1,(a[:80],v.count(a));v=v.replace(a,b)
edit('static bool renderer_shader_route(void*u,',(d/'binary-editor-root.c.inc').read_text()+'\nstatic bool renderer_shader_route(void*u,')
edit(' a->process_ops.owns_actual_early_asset_route=early_asset_route;', ''' a->process_ops.owns_actual_early_asset_route=early_asset_route;
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
 a->process_ops.read_actual_binary_reader_editor=actual_binary_reader_editor;
#endif''')
edit('volatile uint32_t marvel_smoke_record[680];','volatile uint32_t marvel_smoke_record[696];')
edit('  marvel_smoke_record[678]=a->process.saving_cache.nested_locked;marvel_smoke_record[679]=a->process.failed;',
'''  marvel_smoke_record[678]=a->process.saving_cache.nested_locked;marvel_smoke_record[679]=a->process.failed;
  /* Actual constructor source receipts (no source replay after failure). */
  marvel_smoke_record[680]=a->binary_readers.prepared;
  marvel_smoke_record[681]=(uint32_t)a->binary_readers.manager_identity;
  marvel_smoke_record[682]=(uint32_t)a->binary_readers.readwriters_identity;
  marvel_smoke_record[683]=(uint32_t)a->binary_readers.linked_types_identity;
  marvel_smoke_record[684]=a->binary_readers.constructed;
  marvel_smoke_record[685]=a->binary_readers.assembly_loaded;
  marvel_smoke_record[686]=(uint32_t)a->binary_readers.count;
  marvel_smoke_record[687]=a->binary_readers.registered;
  marvel_smoke_record[688]=a->binary_readers.engine_read;
  marvel_smoke_record[689]=(uint32_t)a->process.engine_binary_identity;
  marvel_smoke_record[690]=a->process.engine_binary_complete;
  marvel_smoke_record[691]=a->process.engine_create_or_load_complete;
  marvel_smoke_record[692]=a->process.engine_manifest_reached;
  marvel_smoke_record[693]=a->binary_readers.failed;
  marvel_smoke_record[694]=(uint32_t)a->settings.engine_id;
  marvel_smoke_record[695]=a->process.paris_object_scope_initialized;''')
p.write_text(v)
