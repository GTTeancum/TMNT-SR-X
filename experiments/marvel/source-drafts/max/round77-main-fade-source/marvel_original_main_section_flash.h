#ifndef MARVEL_ORIGINAL_MAIN_SECTION_FLASH_H
#define MARVEL_ORIGINAL_MAIN_SECTION_FLASH_H
#include <stdbool.h>
/* Exact original StateFadeToSection #1868 Tick prefix, only the title
 * visible / nextState3 branch writes timer and PressStart.Visible. */
typedef struct MarvelOriginalMainSectionFlash {
 float timer;
 bool write,visible;
} MarvelOriginalMainSectionFlash;
bool marvel_original_main_section_flash(float,float,bool,unsigned,MarvelOriginalMainSectionFlash*);
#endif
