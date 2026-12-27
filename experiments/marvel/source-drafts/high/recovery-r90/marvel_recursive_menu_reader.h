#ifndef MARVEL_RECURSIVE_MENU_READER_H
#define MARVEL_RECURSIVE_MENU_READER_H
#include "marvel_original_main_gamemenu.h"
#include "marvel_product_menu_control_runtime.h"
#include "marvel_source_identity_time.h"
#ifdef TMNX_MARVEL_MAIN_GAMEMENU_SOURCE
typedef struct MarvelRecursiveMenuReader MarvelRecursiveMenuReader;
struct MarvelProductBootRenderer;
typedef enum MarvelRecursiveDialogVisit {
 MRDV_LOC_INDEX=1,MRDV_LOC_VALUE,MRDV_RENDER_PARSE,MRDV_RENDER_FONT_EXISTS,MRDV_RENDER_FONT_GET,
 MRDV_BUTTON_SET,MRDV_BUTTON_MEASURE,MRDV_RENDER_PLAY_POS,MRDV_RENDER_END_POS
} MarvelRecursiveDialogVisit;
typedef enum MarvelRecursiveMenuType {MRM_GROUP=1,MRM_BOX,MRM_NINE,MRM_ANIM,MRM_DIALOG,MRM_SELECTION} MarvelRecursiveMenuType;
typedef struct MarvelRecursiveMenuValue {uint64_t identity;const MarvelOriginalBinaryReader*reader;MarvelCookedBytes tag,id;const void*source;} MarvelRecursiveMenuValue;
typedef struct MarvelRecursiveMenuEmptyList {uint64_t identity;void*rows;size_t count,capacity;} MarvelRecursiveMenuEmptyList;
typedef struct MarvelRecursiveDialogLineColor {size_t key;bool has_value;uint8_t rgba[4];} MarvelRecursiveDialogLineColor;
typedef struct MarvelRecursiveMenuRow {
 MarvelNativeMenuControl *control;
 const MarvelFrontendNode *typed;
 const MarvelOriginalBinaryReader *reader;
 MarvelRecursiveMenuType type;
 MarvelRecursiveMenuEmptyList dependencies,hits,ctor_properties;
 MarvelRecursiveMenuValue ctor_priority,override_priority,ctor_start_anim,ctor_animation_texture;
 uint64_t children_identity,properties_identity,animator_identity;
 MarvelCookedGuid ctor_guid,id;
 int64_t ctor_time,disposed_time;
 MarvelCookedBytes properties[64],name,texture_path,animation_path;
 size_t prop_count,child_count,child_capacity,field_count;
 struct MarvelRecursiveMenuRow **children;
 MarvelRecursiveMenuValue priority,values[34];
 MarvelFrontendField fields[34];
 /* Distinct source constructors and actual native subtype backing. */
 uint64_t dialog_identity,dialog_loc,dialog_text_loc,dialog_font,dialog_sound,dialog_arrow;
 MarvelRecursiveMenuEmptyList dialog_lines,dialog_end_colors,dialog_choices;
 Animator dialog_more_arrow;
 float dialog_box[2],dialog_offset[2],dialog_line[2],dialog_position[2],dialog_text_speed,dialog_pad_y,dialog_pad_size;
 uint8_t dialog_text_color[4],dialog_shade[4],dialog_outline[4];
 int32_t dialog_case;
 bool dialog_inner_initialized,dialog_interactive;
 uint64_t select_animators[4],select_ids[4],select_move,select_confirm;
 MarvelRecursiveMenuEmptyList select_temp_items,select_items;
 uint64_t select_source_identity[2];
 const void*select_source_data[2];
 MarvelCookedBytes select_source_path[2];
 float select_offset[2],select_cursor_offset[2],select_off_offset[2],select_arrow_offset[2];
 int32_t select_padding[4];
 uint8_t select_cursor_color[4],select_off_color[4];
 bool select_offset_list,select_ready,select_show,select_loop,select_draw_over,select_play_confirm;
 unsigned dialog_reset_phase;
 /* Actual nonempty original LegalLines source LocID/FontID cache and
    source Dlg.Play/ParseText/GoToEndOfBlock values. */
 MarvelCookedBytes dialog_loc_id,dialog_font_name;
 int32_t dialog_loc_index,dialog_font_index;
 uint64_t dialog_font_current_identity,dialog_loc_selection_serial;
 const struct MarvelProductBootRenderer*dialog_renderer;
 const MarvelNativeFontManager*dialog_fonts;
 unsigned dialog_loc_lookups,dialog_loc_reads,dialog_renderer_reads,dialog_font_lookups,dialog_source_plays,dialog_render_updates,dialog_source_measures;
 MarvelRecursiveDialogVisit dialog_source_visit;
 float dialog_render_start[2],dialog_render_end[2],dialog_global_offset[2],dialog_arrow_pos[2],dialog_arrow_position[2],dialog_cursor_position[2];
 float dialog_wait_duration,dialog_delay_letter;
 uint64_t dialog_play_controller;
 const void *dialog_auto_advance,*dialog_choice_list,*dialog_callback;
 bool dialog_auto_pad,dialog_center_vertical,dialog_will_have_more;

 bool dialog_resize,dialog_cleared,selection_default_loaded,selection_authored_loaded;
 float position[3],initial[3],anim_position[2],anim_scale,blink_time;
 bool active,start_active,visible,focus,dirty,disposed,constructed,base_read,read_complete,end_read;
 bool anim_messages,anim_screen_visible,anim_audible,align_screen,anim_hflip,anim_vflip,anim_data_initialized;
 unsigned blink_type,blink_texture;
 uint8_t anim_color[4],blink_color[4],box_color[4],outline[4],nine_tint[4];
 int32_t box_dimensions[4];bool stretch_middle;
 const void*scene,*creator,*source_texture,*source_animation;
 uint64_t texture_identity,animation_identity;
 size_t data_size,written;
 unsigned saved_scope;
 uint8_t *serialized;
} MarvelRecursiveMenuRow;
typedef enum MarvelRecursiveMenuVisit {MRMV_CTOR=1,MRMV_UNLINK,MRMV_NINE_TEXTURE,MRMV_ANIMATION_PATH,MRMV_ANIMATOR_INIT,MRMV_END_WRITE,MRMV_DIALOG_RESET,MRMV_SELECTION_ENGINE,MRMV_SELECTION_DEFAULT,MRMV_SELECTION_CURSOR} MarvelRecursiveMenuVisit;
typedef struct MarvelRecursiveMenuOps {
 void*ctx;
 bool(*owns_root)(void*,const MarvelRecursiveMenuReader*);
 /* Actual same process shared source GUID authority, authentic constructor
    scope; no fixed GUID or authored GUID reused for original ctor. */
 bool(*new_guid)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedGuid*);
 bool(*unlink)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*);
 /* Exact reached original typed texture and Animator2dData source
    managers plus native resource; raw/native lease alone insufficient. */
 bool(*load_nine)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes,const void**,uint64_t*,const MarvelNativeControllerTexture**,MarvelProductMenuTextureContent**);
 bool(*owns_nine)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelNativeControllerTexture*,const MarvelProductMenuTextureContent*);
 bool(*load_anim)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,MarvelCookedBytes,const void**,uint64_t*,MarvelFrontendAnimLease*);
 bool(*owns_anim)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes,const void*,uint64_t,const MarvelFrontendAnimLease*);
 /* Original #16898 Animator.Init calls actual same source
    Animator2dData.Init #16988 after SetAnimationData/audio restore. */
 bool(*init_anim_data)(void*,const MarvelRecursiveMenuReader*,MarvelRecursiveMenuRow*,const void*,uint64_t,const MarvelFrontendAnimLease*);
 /* Actual current source #10504 FindReadWriterForClassType on same
    retained instance, independent of earlier ReadTypeReader. */
 bool(*owns_write_reader)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,const MarvelOriginalBinaryReader*);
 /* Original #14726 ContextManager.EditorMode and #14728 when resize is
    set. Actual source visit must prove same current Dialog and unattached
    _parent (serialized Children.Add does not run Init/set_Parent). */
 bool(*read_dialog_editor)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,bool*editor);
 bool(*owns_dialog_parent_query)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*);
 /* Actual #15327 getter, exact retained EngineSettings.GameCursor.
    Both ensuing load_anim/owns_anim callbacks are real typed source cache
    visits, distinguished by current recursive visit. */
 bool(*read_default_cursor)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelCookedBytes*);
 /* Actual original #11547 / #15534 singleton occurrences. Return
    genuine same source process Loc/Renderer/FontManager owners. The
    reader independently proves the actual retained source collections.
    Button getter is the actual #15596 CurrentController read, not
    a fresh input sample. Existing DialogOps sets the same backing. */
 bool(*read_dialog_loc_singleton)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelRecursiveDialogVisit,const MarvelOriginalLocOwner**);
 bool(*read_dialog_renderer_singleton)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelRecursiveDialogVisit,const struct MarvelProductBootRenderer**,const MarvelNativeFontManager**);
 bool(*read_dialog_button_controller)(void*,const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,const struct MarvelProductBootRenderer*,uint64_t*);

} MarvelRecursiveMenuOps;
struct MarvelRecursiveMenuReader {
 const MarvelRecursiveMenuOps*ops;
 MarvelOriginalMainGameMenu*root;
 MarvelProductMenuControlRuntime*controls;
 MarvelProductMenuPresenterOwner*presenter;
 MarvelNativeMenuTree*tree;
 MarvelRecursiveMenuRow rows[MARVEL_NATIVE_MENU_NODES];
 const MarvelMainMenuReadEvent*event;
 const void*subject;
 MarvelRecursiveMenuRow*current;
 MarvelRecursiveMenuVisit visit;
 size_t blocked_ordinal,completed,constructed;
 bool prepared,running,failed;
};
MarvelRecursiveMenuType marvel_recursive_menu_type(MarvelCookedBytes);
bool marvel_recursive_menu_split_properties(MarvelRecursiveMenuRow*,MarvelCookedBytes);
/* Native source Write(false)+EndWrite output, using actual retained
   sidecar fields and actual child list, never a wire body memcpy. */
bool marvel_recursive_menu_serialize(MarvelRecursiveMenuRow*);
bool marvel_recursive_menu_prepare(MarvelRecursiveMenuReader*,const MarvelRecursiveMenuOps*,MarvelOriginalMainGameMenu*,MarvelProductMenuControlRuntime*,MarvelProductMenuPresenterOwner*);
bool marvel_recursive_menu_run(MarvelRecursiveMenuReader*,MarvelOriginalMainGameMenu*,const MarvelNativeMenuArtOps*);
bool marvel_recursive_menu_owns_event(const MarvelRecursiveMenuReader*,const MarvelOriginalMainGameMenu*,const MarvelMainMenuReadEvent*,const void*,const MarvelOriginalBinaryReader*);
/* Actual source setter occurrence, exact source key on real native row.
   Asset root uses this in addition to same process typed cache authority. */
/* Exact root scopes for actual ContextManager.EditorMode/parent query and
   EngineSettings.Singleton respectively. Phase1 first editor, phase2
   ResetText actual PlayerManager/Stop, phase3 second editor, phase4 parent. */
bool marvel_recursive_menu_owns_dialog_visit(const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,unsigned phase);
bool marvel_recursive_menu_owns_dialog_source_visit(const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelRecursiveDialogVisit);
bool marvel_recursive_menu_owns_default_cursor_getter(const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*);
bool marvel_recursive_menu_owns_asset_visit(const MarvelRecursiveMenuReader*,const MarvelRecursiveMenuRow*,MarvelRecursiveMenuVisit,MarvelCookedBytes);
bool marvel_recursive_menu_owns_completed(const MarvelRecursiveMenuReader*,const MarvelOriginalMainGameMenu*,const MarvelNativeMenuTree*);
#endif
#endif
