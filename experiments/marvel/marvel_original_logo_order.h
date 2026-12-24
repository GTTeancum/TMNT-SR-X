#ifndef MARVEL_ORIGINAL_LOGO_ORDER_H
#define MARVEL_ORIGINAL_LOGO_ORDER_H
#include "marvel_original_audio_event_catalog.h"
/* Source runtime Master prefix order, NOT opaque native event handles.
 * Original public Master event list includes snapshot:/ and uses raw GUID
 * sorted order; all eight actual original Master entries are nonmusic. */
typedef struct {
    const MarvelOriginalAudioCatalog*catalog;
    MarvelCookedBytes manifest;
    int32_t handles[2];
    uint8_t guids[2][16];
    bool accepted;
} MarvelOriginalLogoOrder;
bool marvel_original_logo_order_admit(MarvelOriginalLogoOrder*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes,
    void*,bool (*owns_source_package)(void*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes));
bool marvel_original_logo_source_index(const MarvelOriginalLogoOrder*,const char*source_name,int32_t*source_index,int32_t*opaque_handle);
#endif
