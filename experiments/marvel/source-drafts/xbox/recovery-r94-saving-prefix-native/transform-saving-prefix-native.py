from pathlib import Path
import sys
q=Path(sys.argv[1]);d=Path(__file__).parent;p=q/'egr-stage/experiments/marvel/marvel_product_native_context_main.c';v=p.read_text()
def edit(a,b):
 global v
 assert v.count(a)==1,(a[:80],v.count(a));v=v.replace(a,b)
edit('#if defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)\n', '''#if defined(TMNX_MARVEL_SAVING_SOURCE_PREFIX_REGRESSION)
#if defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE) || defined(TMNX_MARVEL_NATIVE_PORT_SAVE_WRITER) || defined(TMNX_MARVEL_PRODUCT_TITLE_INPUT_BINDING) || defined(TMNX_MARVEL_PRODUCT_MODAL_SOURCE_BINDING) || defined(TMNX_MARVEL_MAIN_ONLY_HANDOFF_REGRESSION) || defined(TMNX_MARVEL_PASSIVE_MAIN_LIFETIME)
#error "Saving source prefix diagnostic is separate, no native Save writer, physical title, or consent"
#endif
#if !defined(TMNX_MARVEL_MAIN_GAMEMENU_SOURCE) || !defined(TMNX_MARVEL_BINARY_READER_SOURCE) || !defined(TMNX_MARVEL_PROLOGUE_PROCESS_SCENE_STATIC)
#error "Saving source prefix requires exact retained source constructor, reader and Scene static authority"
#endif
#endif
#if defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)
''')
edit('#elif defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)\nvolatile uint32_t marvel_smoke_record[664];', '''#elif defined(TMNX_MARVEL_SAVING_SOURCE_PREFIX_REGRESSION)
volatile uint32_t marvel_smoke_record[680];
#elif defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)
volatile uint32_t marvel_smoke_record[664];''')
edit(' bool saving_prefix_scope;',' bool saving_prefix_scope;\n bool saving_prefix_captured;')
edit('static bool no_saving_popup(void*u,const MarvelProductNativeOverlayBoot*b,const MarvelOriginalEarlyPopupCtor*p){(void)u;(void)b;(void)p;return false;}',
 (d/'saving-prefix-receipt.c.inc').read_text()+'''
static bool no_saving_popup(void*u,const MarvelProductNativeOverlayBoot*b,const MarvelOriginalEarlyPopupCtor*p){
#ifdef TMNX_MARVEL_SAVING_SOURCE_PREFIX_REGRESSION
 saving_prefix_capture(u,b,p);
#else
 (void)u;(void)b;(void)p;
#endif
 return false;
}''')
edit('int main(void){\n#ifdef TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE','''int main(void){
#ifdef TMNX_MARVEL_SAVING_SOURCE_PREFIX_REGRESSION
 /* Distinct explicit original source prefix. Real constructor, real
    Renderer.Init and ContextManager.Init until actual unsupported next
    Popup getter. No normal continuation, player selection, Save writer. */
 marvel_smoke_record[0]=REC_MARV;marvel_smoke_record[1]=REC_BOOT;
 marvel_smoke_record[2]=0x53565031u; /* SVP1 */
 NativeApp*a=calloc(1,sizeof*a);actual=a;bool reached=false;
 if(a&&nxIsDriveMounted('D')&&tmnxOriginalStorageStart()){
  a->retained=true;a->generation=++a->serial;a->storage=++a->serial;a->saving_prefix_scope=true;
  if(construct(a)&&initialize_renderer(a)){
    bool complete=prepare_context_storage(a);
    reached=!complete&&a->saving_prefix_captured&&marvel_smoke_record[608]==100&&
      !a->source_early_menu.popup.getter_complete&&!a->disc.early_menu[1].identity&&
      !a->globals.initialize_context_prefix_complete&&!a->boot.prepared;
  }
 }
 receipt(a,false); /* ordinary diagnostic fields only, never normal LOAD */
 if(a){
  marvel_smoke_record[668]=a->saving_prefix_scope;marvel_smoke_record[669]=a->saving_prefix_captured;
  marvel_smoke_record[670]=a->process.early_menu_phase;marvel_smoke_record[671]=a->process.saving_cache.phase;
  marvel_smoke_record[672]=a->saving_source.phase;marvel_smoke_record[673]=a->saving_source.failed;
  marvel_smoke_record[674]=a->source_early_menu.failed;marvel_smoke_record[675]=a->globals.failed;
  marvel_smoke_record[676]=a->saving_guid_visits;marvel_smoke_record[677]=a->process.paris_object_scope;
  marvel_smoke_record[678]=a->process.saving_cache.nested_locked;marvel_smoke_record[679]=a->process.failed;
 }
 /* PASS means only actual named source prefix gate, not REC_LOAD. */
 marvel_smoke_record[1]=reached?0x50415353u:REC_FAIL;
 for(;;)Sleep(1000);
 return 0;
#elif defined(TMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE)''')
p.write_text(v)
# Explicit source selection, independent of compile-only FUT1.
p=q/'build.py';v=p.read_text()
edit(" a.add_argument('--future-original-physical-title-source-compile-only'", " a.add_argument('--original-saving-source-prefix-regression',action='store_true',help='real source constructor/Renderer/Saving through unsupported Popup, no input/write')\n a.add_argument('--future-original-physical-title-source-compile-only'")
edit(" if p.future_prologue_source_compile_only and not p.future_original_physical_title_source_compile_only:a.error('Prologue source scope requires existing hard-blocked future input compile scope')",
''' if p.future_prologue_source_compile_only and not (p.future_original_physical_title_source_compile_only or p.original_saving_source_prefix_regression):a.error('Prologue source scope requires hard-blocked future input compile or distinct Saving prefix diagnostic')
 if p.original_saving_source_prefix_regression:
  if p.future_original_physical_title_source_compile_only or p.original_main_only_handoff or p.original_title_native_producer or p.original_passive_main_lifetime or p.original_stage_save_progress_join:a.error('Saving prefix cannot select physical, writer, passive or Main Progress scope')
  if not (p.original_normal_continuation and p.native_sdl_atomics and p.product_boot_compile and p.original_context_prefix and p.future_prologue_priority_list_source_compile_only):a.error('Saving prefix needs exact original source ABI')
  if any(Path(p.output).with_suffix(ext).exists() for ext in ('.exe','.xbe','.iso','.map')):a.error('Saving prefix requires clean separate native output')''')
edit(' if p.original_title_native_producer or p.future_original_physical_title_source_compile_only:'," if p.original_saving_source_prefix_regression:\n  # Actual link dependency closure of existing common/runtime functions;\n  # no future input or writer macro, no source writer module selected.\n  extra_names.update(('marvel_original_title_producer','marvel_product_postboot_loader','marvel_product_postboot_registry','marvel_product_native_title_input','marvel_product_eula_popup_owner','marvel_product_eula_popup_native','marvel_stage01_product_stage_info_owner','cooked_animation_read'))\n if p.original_title_native_producer or p.future_original_physical_title_source_compile_only:")
edit("      (['-DTMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE'", "      (['-DTMNX_MARVEL_SAVING_SOURCE_PREFIX_REGRESSION'] if p.original_saving_source_prefix_regression else [])+\n      (['-DTMNX_MARVEL_FUTURE_PHYSICAL_TITLE_SOURCE'")
edit(" libs=['libnxdk_automount_d'", " if p.original_saving_source_prefix_regression:roots=['automount_d_drive','marvel_smoke_record'] # real main via CRT, no forced unrelated runtime roots\n libs=['libnxdk_automount_d'")
p.write_text(v)
