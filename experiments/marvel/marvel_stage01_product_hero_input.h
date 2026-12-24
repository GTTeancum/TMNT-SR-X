#ifndef MARVEL_STAGE01_PRODUCT_HERO_INPUT_H
#define MARVEL_STAGE01_PRODUCT_HERO_INPUT_H
#include "marvel_stage01_source_hero_runtime.h"
#include "marvel_stage01_product_title_input.h"
/* Production ONLY: same actual original Title AddPlayer controller retained
 * by PlayerManager, real accepted save, published source room, source fixed
 * current Context visit. Class proof/WaitPlayerInfo never provides input. */
typedef struct MarvelStage01ProductHeroInput {
    MarvelSourceHeroRuntime *runtime;
    MarvelProductTitleInput *title;
    void *ctx;
    bool (*read_original_room_exit_direction)(void*,MarvelStage01DetachedBody*,MarvelSourceDirection*);
} MarvelStage01ProductHeroInput;
bool marvel_stage01_product_hero_input_prepare(MarvelStage01ProductHeroInput*,MarvelSourceHeroRuntime*,MarvelProductTitleInput*,void*,
    bool(*)(void*,MarvelStage01DetachedBody*,MarvelSourceDirection*));
/* Exact MarvelSourceHeroRuntimeHooks callback signatures. Composite product
 * hooks.ctx invokes these using its retained member; not an independent pad. */
bool marvel_stage01_product_hero_input_direction(void*,MarvelStage01DetachedBody*,MarvelSourceDirection*);
bool marvel_stage01_product_hero_controller_action(void*,uint64_t,MarvelSourceBufferAction,bool,bool*);
bool marvel_stage01_product_hero_sprint_raw_direction(void*,MarvelStage01DetachedBody*,bool,bool,MarvelSourceDirection*);
bool marvel_stage01_product_hero_sprint_analog_flick(void*,bool*);
#endif
