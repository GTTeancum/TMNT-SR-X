#ifndef MARVEL_SOURCE_INPUT_RESET_ATOMIC_H
#define MARVEL_SOURCE_INPUT_RESET_ATOMIC_H
#include <stdbool.h>
#include <stdatomic.h>
/* Original InputAction.WasJustReset #11769/#11770 is one backing field.
 * Preserve the separate read and conditional write in Tick #11784.
 * Relaxed native accesses remove C data races without imposing a source
 * transaction across distinct ActionID occurrences or worker resets. */
static inline bool marvel_source_input_reset_read(const atomic_bool *flag)
{return atomic_load_explicit(flag,memory_order_relaxed);}
static inline void marvel_source_input_reset_source(atomic_bool *flag)
{atomic_store_explicit(flag,true,memory_order_relaxed);}
static inline void marvel_source_input_tick_source(atomic_bool *flag)
{if(marvel_source_input_reset_read(flag))atomic_store_explicit(flag,false,memory_order_relaxed);}
#endif
