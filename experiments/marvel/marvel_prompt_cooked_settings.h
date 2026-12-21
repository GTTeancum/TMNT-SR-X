#ifndef MARVEL_PROMPT_COOKED_SETTINGS_H
#define MARVEL_PROMPT_COOKED_SETTINGS_H
#include "cooked_game_settings.h"
#include <string.h>

/* Borrowed selected GameSettings key plus its two raw authored prompt clocks.
 * No source selection, path expansion, default, clamp or active timer. */
typedef struct {
    MarvelCookedBytes key;
    float hold_delay, hold_duration;
} MarvelPromptCookedSettings;

typedef struct {
    MarvelPromptCookedSettings value;
    unsigned seen;
} MarvelPromptCookedSettingsRead;

static inline bool marvel_prompt_cooked_settings_field(void *opaque,
                                                      const MarvelCookedGlobalField *f)
{
    MarvelPromptCookedSettingsRead *read = opaque;
    if (f->list || strcmp(f->owner,"GameSettings"))
        return true;
    unsigned bit;
    if (!strcmp(f->name,"SpecialHUDAnimationSet"))
        bit = 1;
    else if (!strcmp(f->name,"SpecialTeamUpHoldDelay"))
        bit = 2;
    else if (!strcmp(f->name,"SpecialTeamUpHoldDuration"))
        bit = 4;
    else
        return true;
    if ((read->seen & bit) || f->index || f->width != 1 ||
        f->wire_type.data || f->wire_type.size)
        return false;
    if (bit == 1) {
        if (f->kind != MARVEL_GLOBAL_STRING || !f->u.text[0].data)
            return false;
        read->value.key = f->u.text[0];
    } else {
        if (f->kind != MARVEL_GLOBAL_F32)
            return false;
        if (bit == 2)
            read->value.hold_delay = f->u.floats[0];
        else
            read->value.hold_duration = f->u.floats[0];
    }
    read->seen |= bit;
    return true;
}

/* Caller retains the actual authenticated settings input. Publish all
 * three only on the same exact EOF; leave output unchanged on refusal. */
static inline MarvelCookedGameSettingsResult marvel_prompt_cooked_settings_read(
    MarvelCookedBytes input, MarvelPromptCookedSettings *out,
    MarvelCookedGameSettingsIssue *issue)
{
    if (!out) {
        if (issue) *issue = (MarvelCookedGameSettingsIssue){0};
        return MARVEL_GAME_SETTINGS_REJECTED;
    }
    MarvelPromptCookedSettingsRead read = {0};
    const MarvelCookedGameSettingsOps ops = {.ctx=&read, .field=marvel_prompt_cooked_settings_field};
    const MarvelCookedGameSettingsResult result =
        marvel_cooked_game_settings_read(input,&ops,NULL,issue);
    if (result != MARVEL_GAME_SETTINGS_OK)
        return result;
    if (read.seen != 7) {
        if (issue) issue->at = input.size;
        return MARVEL_GAME_SETTINGS_REJECTED;
    }
    *out = read.value;
    return MARVEL_GAME_SETTINGS_OK;
}
#endif
