#ifndef MARVEL_ORIGINAL_MAIN_SELECTION_LOGIC_H
#define MARVEL_ORIGINAL_MAIN_SELECTION_LOGIC_H
#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
enum {MARVEL_MAIN_SELECTION_PLAN_MAX=30};
typedef struct MarvelOriginalSelectionFlags {bool hidden,disabled;} MarvelOriginalSelectionFlags;
typedef struct MarvelOriginalSelectionPlan {
 int32_t selected[MARVEL_MAIN_SELECTION_PLAN_MAX+1],base[MARVEL_MAIN_SELECTION_PLAN_MAX+1];
 size_t selected_count,base_count;
 int32_t result,result_base;
} MarvelOriginalSelectionPlan;
/* Exact original #15384/#15431 supported source Main/Story branches:
 * loop=true, show_selection=true, OffsetList=1, !AllowSelectingDisabled,
 * nonempty actual list. Records source in-order backing writes, not
 * physical user action or result acceptance. */
bool marvel_original_main_selection_plan(const MarvelOriginalSelectionFlags*,size_t count,int32_t max_shown,int32_t selected,int32_t base,int32_t requested,MarvelOriginalSelectionPlan*);
#endif
