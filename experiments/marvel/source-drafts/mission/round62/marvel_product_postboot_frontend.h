#ifndef MARVEL_PRODUCT_POSTBOOT_FRONTEND_H
#define MARVEL_PRODUCT_POSTBOOT_FRONTEND_H
#include "marvel_product_postboot_root_binding.h"
#include "marvel_product_menu_context.h"
/* Exact new MissionSelect/CharacterSelect native object, distinct from old
 * Boot Main. Actual subtype methods and its own native controls stay owned by
 * their concrete source provider. No state/selection/default roster inserted. */
typedef struct MarvelProductPostbootFrontend MarvelProductPostbootFrontend;
typedef struct MarvelProductPostbootFrontendOps {
 void *ctx;
 bool (*owns_actual_allocation)(void*,const MarvelProductPostbootFrontend*);
 bool (*construct_subtype_prefix)(void*,MarvelProductPostbootFrontend*);
 bool (*read_actual_menu)(void*,const MarvelProductPostbootInfo*,const char*,uint64_t*,MarvelCookedBytes*);
 bool (*bind_actual_typed_menu)(void*,const MarvelProductPostbootInfo*,uint64_t,const MarvelFrontendMenu*);
 const MarvelNativeMenuArtOps* (*art)(void*,MarvelProductPostbootFrontend*);
 /* Original subtype Init and Reset tails after actual base MenuContext.
    Must own real dynamic controls, source FSM state and actual GameInfo. */
 bool (*init_subtype_tail)(void*,MarvelProductPostbootFrontend*);
 bool (*reset_subtype_tail)(void*,MarvelProductPostbootFrontend*);
 bool (*owns_subtype_init_reset)(void*,const MarvelProductPostbootFrontend*);
 /* Exact actual nested LoadContent occurrence, not a broad path grant. */
 bool (*owns_nested_load_visit)(void*,const MarvelProductPostbootFrontend*,const void*,MarvelCookedBytes);
} MarvelProductPostbootFrontendOps;
struct MarvelProductPostbootFrontend {
 MarvelProductPostbootRootBinding *binding;
 const MarvelProductPostbootFrontendOps *ops;
 const MarvelProductMenuContextOps *menu_ops;
 const MarvelProductPostbootInfo *info;
 MarvelNYNativeContextKind kind;
 MarvelProductMenuContext menu;
 MarvelFrontendMenu typed;
 MarvelFrontendNode *nodes;
 MarvelFrontendField *fields;
 MarvelNativeMenuTree tree;
 uint64_t menu_content;
 unsigned phase;
 const void *nested_visit;
 MarvelCookedBytes menu_visit,nested_key;
 bool prepared,constructed,entered,load_returned,focused,failed;
};
bool marvel_product_postboot_frontend_prepare(MarvelProductPostbootFrontend*,MarvelProductPostbootRootBinding*,MarvelNYNativeContextKind,const MarvelProductPostbootFrontendOps*,const MarvelProductMenuContextOps*);
/* Registry phase2 actual Context ctor; phase30 actual subtype Init then Reset. */
bool marvel_product_postboot_frontend_construct(void*,const MarvelProductPostbootInfo*,const void**);
bool marvel_product_postboot_frontend_owns_object(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_enter(void*,MarvelNYNativeContextKind,uint64_t,uint64_t);
/* Direct actual MenuContext ownership callbacks. No old Boot Main scope. */
bool marvel_product_postboot_frontend_owns_menu_context(void*,const MarvelProductMenuContext*);
bool marvel_product_postboot_frontend_owns_menu_constructor(void*,const MarvelProductMenuContext*);
bool marvel_product_postboot_frontend_owns_menu_init(void*,const MarvelProductMenuContext*);
/* Direct base callbacks installed on the actual source MenuContext Ops. */
bool marvel_product_postboot_frontend_base_init(void*,const MarvelProductMenuContext*);
bool marvel_product_postboot_frontend_base_reset(void*,const MarvelProductMenuContext*);
bool marvel_product_postboot_frontend_owns_base_visit(void*,uint64_t,MarvelNYNativeContextKind,unsigned);
bool marvel_product_postboot_frontend_owns_init_reset(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_load(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_regain_focus(void*,const MarvelProductPostbootInfo*);
bool marvel_product_postboot_frontend_owns_menu_visit(void*,const MarvelProductPostbootInfo*,MarvelCookedBytes);
/* Nested source load only at actual independently authenticated occurrence.
 * Character panels are actual SubMenuControl.Read -> set_MenuPath forced
 * reloads during typed ctor, not lazy Init. Scope must be balanced. */
bool marvel_product_postboot_frontend_begin_nested(MarvelProductPostbootFrontend*,const void*,MarvelCookedBytes);
bool marvel_product_postboot_frontend_end_nested(MarvelProductPostbootFrontend*,const void*);
#endif
