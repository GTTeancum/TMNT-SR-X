#include "marvel_native_participant_start_game.h"

MarvelNativeParticipantStartGameResult marvel_native_participant_start_game(
    const MarvelNativeParticipantStartGameOps *ops, MarvelHeroIdentity participant)
{
    if (!ops || !participant || !ops->inherited_start_game || !ops->read_heroes ||
        !ops->begin || !ops->move_next || !ops->read_current || !ops->dispose ||
        !ops->set_combo_points || !ops->read_game_mode || !ops->set_score ||
        !ops->start_level_virtual)
        return MARVEL_PARTICIPANT_START_GAME_UNAVAILABLE;
    if (!ops->inherited_start_game(ops->ctx, participant))
        return MARVEL_PARTICIPANT_START_GAME_INCOMPLETE;

    MarvelHeroIdentity list = 0, cursor = 0;
    if (!ops->read_heroes(ops->ctx, participant, &list) || !list ||
        !ops->begin(ops->ctx, list, &cursor) || !cursor)
        return MARVEL_PARTICIPANT_START_GAME_INCOMPLETE;

    bool finished = false;
    for (;;) {
        bool have = false;
        if (!ops->move_next(ops->ctx, cursor, &have))
            break;
        if (!have) {
            finished = true;
            break;
        }
        MarvelHeroIdentity hero = 0, save = 0;
        if (!ops->read_current(ops->ctx, cursor, &hero) || !ops->read_save ||
            !ops->read_save(ops->ctx, participant, &save) || !hero ||
            !ops->start_hero_game || !ops->start_hero_game(ops->ctx, hero, save))
            break;
    }
    const bool disposed = ops->dispose(ops->ctx, cursor);
    if (!finished || !disposed)
        return MARVEL_PARTICIPANT_START_GAME_INCOMPLETE;

    int32_t game_mode = 0;
    if (!ops->set_combo_points(ops->ctx, participant, 0) ||
        !ops->read_game_mode(ops->ctx, &game_mode) ||
        !ops->set_score(ops->ctx, participant, 0) ||
        !ops->start_level_virtual(ops->ctx, participant))
        return MARVEL_PARTICIPANT_START_GAME_INCOMPLETE;
    return MARVEL_PARTICIPANT_START_GAME_COMPLETE;
}
