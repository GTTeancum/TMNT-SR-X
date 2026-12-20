#include "player_light_gate.h"

bool marvel_player_should_attack(MarvelPlayerAttackGate info,float swap_ttl,float *attack_ttl)
{
    if (!attack_ttl || !info.authority || info.ko || info.room_exit ||
        !info.has_control || swap_ttl>0.0f || !(*attack_ttl>0.0f))
        return false;
    *attack_ttl=0.0f;
    return true;
}

bool marvel_player_try_start_attack(MarvelPlayerAttackGate info,bool resolved_candidate,
                                    int32_t authored_cost,bool power,
                                    MarvelPlayerConsumeEnergy consume,void *ctx,
                                    bool *accepted)
{
    if(!accepted)return false;
    *accepted=false;
    if(!info.authority||!resolved_candidate||info.spawn_dropping)return true;
    bool live_accepted=false;
    if(!consume||!consume(ctx,authored_cost,power,&live_accepted))return false;
    *accepted=live_accepted;
    return true;
}
