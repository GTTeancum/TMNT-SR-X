#ifndef MARVEL_MAIN_STORY_OCCURRENCE_GUARD_H
#define MARVEL_MAIN_STORY_OCCURRENCE_GUARD_H
#include <stdbool.h>
#include <stdint.h>
/* Original ContextManager #20065 Popup.Tick precedes current virtual
 * Context.Tick; actual Popup delegate therefore has the new fixed visit,
 * while Main dispatch/Flow.visit remain older. Main.Accept is an actually
 * reached current source visit. Pure boundary check only; native owner
 * additionally proves current object, ticket, worker, thread, control,
 * raw input and actual callback authority. */
static inline bool marvel_main_story_occurrence_visit(bool from_popup,bool popup_gate,uint64_t v,uint64_t dispatch,uint64_t flow)
{
 if(!v)return false;
 return from_popup?popup_gate&&dispatch<v&&flow<v:!popup_gate&&dispatch==v&&flow==v;
}
/* #1856 original raw modal result. This source provider knows actual
 * Popup's typed Yes/No/Cancel result domain only. Other result values fail
 * closed before a mode write; they are not implicitly interpreted as No. */
static inline bool marvel_main_story_supported_result(unsigned result)
{return result==1||result==8||result==32;}
#endif
