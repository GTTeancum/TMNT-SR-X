#ifndef MARVEL_LOGO_CTOR_SHELL_SCOPE_H
#define MARVEL_LOGO_CTOR_SHELL_SCOPE_H
#include <stdbool.h>
#include <stdint.h>
/* Exact original #20079 local Content/Path store precedes Context ctor;
   scalar scope only after actual row/ticket/worker/type proof. */
static inline bool marvel_logo_ctor_shell_scope(bool shell,bool assigned,bool registered,bool context_present,bool manager_present,uint64_t manager_id,bool path_matches,bool initial,uint64_t prior){
 return shell&&assigned&&!registered&&!context_present&&manager_present&&manager_id&&path_matches&&initial&&!prior;
}
#endif
