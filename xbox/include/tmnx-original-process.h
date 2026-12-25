#ifndef TMNX_ORIGINAL_PROCESS_H
#define TMNX_ORIGINAL_PROCESS_H
#include <stdbool.h>
/* Native source platform leaves: no input injected, no save data mutation. */
bool tmnxOriginalPreRendererInputStart(void);
bool tmnxOriginalPreRendererInputReady(void);
bool tmnxOriginalPreRendererInputScan(void);
/* Mount the existing authorized native diagnostic save slot at the reached
 * source SaveSystem.Init, refuse any preexisting U: owner. */
bool tmnxOriginalStorageStart(void);
bool tmnxOriginalStorageOwns(void);
#endif
