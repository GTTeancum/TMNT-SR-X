#ifndef MARVEL_PLAYER_LIGHT_GATE_H
#define MARVEL_PLAYER_LIGHT_GATE_H
#include <stdbool.h>
#include <stdint.h>

typedef struct MarvelPlayerAttackGate {
    bool authority,ko,room_exit,has_control,spawn_dropping;
} MarvelPlayerAttackGate;

/* Return whether the live result was obtained; report gameplay acceptance separately. */
typedef bool (*MarvelPlayerConsumeEnergy)(void *,int32_t,bool,bool *accepted);

/* Original Player.ShouldAttack call when reached by its actual FSM.
 * Keep UpdateBackBuffers, swap priority elsewhere, heavy attacks, and
 * the state transition separate; no general promise that this call runs
 * on every input press. */
bool marvel_player_should_attack(MarvelPlayerAttackGate info,float team_swap_ttl,
                                 float *normal_attack_ttl);

/* Original Player.TryStartAttack. Resolve the authored candidate first.
 * Even a zero-cost resolved attack goes through the live energy callback.
 * Return false for an unavailable result, not a gameplay rejection.
 * False does not authorize replay: the input may already be consumed. */
bool marvel_player_try_start_attack(MarvelPlayerAttackGate info,bool resolved_candidate,
                                    int32_t authored_cost,bool power,
                                    MarvelPlayerConsumeEnergy consume,void *ctx,
                                    bool *accepted);
#endif
