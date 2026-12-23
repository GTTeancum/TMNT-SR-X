#include "marvel_stage01_hero_initial_components.h"
#include "marvel_stage01_common_runtime.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
static MarvelCookedBytes load(const char*p)
{
    FILE*f=fopen(p,"rb");assert(f);assert(!fseek(f,0,SEEK_END));long n=ftell(f);assert(n>0);
    rewind(f);uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
    return(MarvelCookedBytes){b,(size_t)n};
}
int main(int argc,char**argv)
{
    assert(argc==3);MarvelCookedBytes eng=load(argv[1]),game=load(argv[2]);MarvelCommonRuntimeSettings s;
    assert(marvel_common_runtime_settings_read(eng,game,1,&s));
    Player *carrier=calloc(1,sizeof *carrier);assert(carrier); /* host allocation test only */
    for(int d=0;d<3;d++){
        MarvelSourceCombatRing r={0};assert(marvel_source_combat_ring_init(&r,carrier,&s.common,d));
        assert(r.owner==carrier);
        for(int k=0;k<10;k++){assert(r.slots[k].id==k);assert(r.slots[k].priority==(k<6?0:2));
            assert(r.slots[k].layer==(k<6?(1<<(k/2)):1));assert(r.slots[k].attack_slot==(k<6));}
        printf("source ring difficulty %d slots=%d tokens=%d close/medium/far=%g/%g/%g wait=%g,%g\n",
           d,r.attack_slot_count,r.token_count,r.slots[0].distance,r.slots[2].distance,r.slots[4].distance,
           r.slots[9].offset.x,r.slots[9].offset.y);
        r.slots[0].occupant=&carrier->c;r.slots[0].target_offset.x=1;
        assert(marvel_source_combat_ring_reset(&r,&s.common,d));
        for(int k=0;k<10;k++)assert(!r.slots[k].occupant&&r.slots[k].action==1&&r.slots[k].target_offset.x==0);
        assert(r.token_count>=2);r.cooldowns[0]=.1f;r.cooldowns[1]=.5f;r.cooldown_count=2;
        assert(marvel_source_combat_ring_tick(&r,.2f,true,(Rect){10,20,100,80}));
        assert(r.cooldown_count==1&&r.cooldowns[0]>.29f&&r.cooldowns[0]<.31f);
        assert(r.combat_bounds.x==26&&r.combat_bounds.y==24&&r.combat_bounds.w==68&&r.combat_bounds.h==72);
        assert(marvel_source_combat_ring_tick(&r,.4f,false,(Rect){0}));
        assert(r.cooldown_count==0&&r.combat_bounds.x==26&&r.combat_bounds.h==72);
        marvel_source_combat_ring_release(&r);
    }
    int32_t ids[32];size_t n;
    assert(marvel_stage01_common_message_links(MARVEL_COOKED_STAGE_UNSUPPORTED,true,true,ids,32,&n)&&n==26);
    assert(ids[0]==18&&ids[1]==54&&ids[4]==15&&ids[5]==16&&ids[6]==30&&ids[25]==102);
    assert(marvel_stage01_common_message_links(MARVEL_COOKED_STAGE_ENEMY_RUSHER,false,false,ids,32,&n)&&n==15&&ids[13]==58&&ids[14]==130);
    assert(!marvel_stage01_common_message_links(MARVEL_COOKED_STAGE_CURVE,false,false,ids,32,&n));
    free(carrier);free((void*)eng.data);free((void*)game.data);
    puts("source ring / exact source message link order: PASS");return 0;
}
