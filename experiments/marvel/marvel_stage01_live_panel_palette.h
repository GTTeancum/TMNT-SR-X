#ifndef MARVEL_STAGE01_LIVE_PANEL_PALETTE_H
#define MARVEL_STAGE01_LIVE_PANEL_PALETTE_H
#include "marvel_stage01_source_palette_selection.h"
#include "marvel_stage01_source_selection_panel.h"
typedef struct MarvelLivePanelPaletteOps {
    void *ctx;
    /* Same actual source Panel and source method visit; source controller
     * action admission already executed by marvel_source_panel_tick. */
    bool (*owns_update_character_info)(void *,const MarvelSourcePanelRead *,unsigned slot,int32_t character_index);
    bool (*owns_change_palette)(void *,const MarvelSourcePanelRead *,unsigned slot,int delta);
    bool (*play_original_palette_sound)(void *,const MarvelSourcePanelRead *); /* MenuSettings.PaletteChangeSound, source channel -1 */
    bool (*clear_showing_selection_animation)(void *,const MarvelSourcePanelRead *);
    bool (*update_original_hero_icons)(void *,const MarvelSourcePanelRead *);
    bool (*invoke_original_selection_change)(void *,const MarvelSourcePanelRead *,unsigned panel_index);
} MarvelLivePanelPaletteOps;
typedef struct MarvelLivePanelPalette {
    MarvelSourceSelectionPanel *panel;
    MarvelSourceSaveOwner *save;
    const MarvelSourcePaletteSettings *settings;
    const MarvelCharacterPaletteOwner *palettes;
    const MarvelSourcePaletteListOps *list_ops;
    const MarvelLivePanelPaletteOps *ops;
    MarvelSourcePaletteList available;
    uint64_t last_change;
    unsigned available_slot;
    int32_t available_character;
    bool ready,failed;
} MarvelLivePanelPalette;
bool marvel_live_panel_palette_prepare(MarvelLivePanelPalette *,MarvelSourceSelectionPanel *,
    MarvelSourceSaveOwner *,const MarvelSourcePaletteSettings *,const MarvelCharacterPaletteOwner *,
    const MarvelSourcePaletteListOps *,const MarvelLivePanelPaletteOps *);
/* At original UpdateCharacterInfo #1745, first clear previous list then
 * actual GetUnlockedPalettes and exact Animator2dData.PaletteNames order.
 * Character index is the reached source method operand, not chosen here. */
bool marvel_live_panel_palette_update(MarvelLivePanelPalette *,const MarvelSourcePanelRead *,unsigned slot,int32_t character_index);
/* At actual UpdateCharacterSelection #1746 candidate local fixed HeroInfo
 * unassigned/invalid branch, source writes PaletteIndex=1 before #1745.
 * Does not change CharacterIndex, confirm a hero or choose a roster. */
bool marvel_live_panel_palette_reset_candidate(MarvelLivePanelPalette *,const MarvelSourcePanelRead *,unsigned slot);
/* Exact MARVEL_PANEL_CHANGE_PALETTE effect #1750 in original state1.
 * Original order: SoundID, same HeroInfo PaletteIndex, show=false, icons,
 * actual SelectionChange callback. Genuine same list index is a no-op. */
bool marvel_live_panel_palette_change(MarvelLivePanelPalette *,const MarvelSourcePanelRead *,unsigned slot,int delta);
#endif
