/* Host-only actual source input catalog/default mapping and callback
 * order regression. Stdin is privately decoded original Player.zpbn.
 * The held controls and controller/list provider are UNIT TEST fixtures,
 * never a physical hardware observation or live player proof. */
#include "marvel_stage01_native_player_move_controller.h"
#include <stdio.h>
#include <string.h>

static uint8_t payload[65536],changed[65536];
static MarvelCookedPlayerInputAction actions[64];
static MarvelCookedPlayerInputData inputs[128];
static MarvelCookedPlayerInputDirection dirs[16];
static MarvelCookedPlayerInputCatalog c={.actions=actions,.inputs=inputs,.directions=dirs,
    .action_capacity=64,.input_capacity=128,.direction_capacity=16};
static unsigned visits;
static bool use_custom,just_reset_right;
static bool owns(void *ctx,MarvelGameplayController controller,const MarvelCookedPlayerInputCatalog *v)
{return ctx==&c&&v==&c&&controller.value==77;}
static bool family(void *ctx,MarvelGameplayController controller,MarvelLocalPadFamily *out)
{if (ctx!=&c||controller.value!=77)return false;*out=MARVEL_PAD_FAMILY_XBOX;return true;}
static bool ref(void *ctx,MarvelGameplayController controller,MarvelGameplayMoveVisit visit,
                MarvelGameplayRefSlot role,MarvelStage01EffectiveDirectionRef *out)
{
    if (ctx!=&c||controller.value!=77||visit.value!=1)return false;
    unsigned slot=role==MARVEL_GAMEPLAY_MOVE_ANALOG?0:1;
    if ((slot==0&&visits!=0)||(slot==1&&visits!=4)) return false;
    const char *name=slot==0?"PlayerMoveAnalog":"PlayerMoveDigital";
    for (size_t i=0;i<c.direction_count;++i) {
        if (!marvel_cooked_string_equals(dirs[i].name,name))continue;
        *out=(MarvelStage01EffectiveDirectionRef){.ref={slot+1},.direction=&dirs[i]};
        return true;
    }
    return false;
}
static bool component(void *ctx,MarvelGameplayActionRef at,unsigned slot,
                      MarvelStage01EffectiveMoveComponent *out)
{
    const unsigned order[]={3,2,0,1};
    if (ctx!=&c||visits>=8||slot!=order[visits%4]||at.value!=visits/4+1) return false;
    const unsigned group=visits/4;
    ++visits;
    const char *name=group==0?"PlayerMoveAnalog":"PlayerMoveDigital";
    for (size_t i=0;i<c.direction_count;++i) {
        if (!marvel_cooked_string_equals(dirs[i].name,name))continue;
        const MarvelCookedPlayerInputAction *a=c.actions+dirs[i].action[slot];
        if (just_reset_right&&group==0&&slot==3) {
            *out=(MarvelStage01EffectiveMoveComponent){.action=a,.was_just_reset=true};
            return true;
        }
        *out=(MarvelStage01EffectiveMoveComponent){.action=a,
            .winner={.source=use_custom?MARVEL_SPECIAL_BINDING_CUSTOM:MARVEL_SPECIAL_BINDING_AUTHORED,
                     .list={.ordered_list=c.inputs+a->first_input,.count=a->input_count}}};
        return true;
    }
    return false;
}
int main(void)
{
    size_t n=fread(payload,1,sizeof payload,stdin),bad=0;
    if (!n||!feof(stdin)||!marvel_cooked_player_input_catalog_read((MarvelCookedBytes){payload,n},&c,&bad)||
        !marvel_stage01_verify_default_move_catalog(&c)) return 1;
    puts("Actual original typed default Xbox movement list signatures verified");
    const MarvelStage01MoveControllerOps ops={.ctx=&c,.owns_catalog=owns,.gamepad_family=family,
        .read_direction_ref=ref,.read_component=component};
    const MarvelPadHistoryActivePair prefix={.slot=0,.current_value={1}};
    const MarvelXboxRawHistoryOrigin origin={.visit=&prefix,.role=MARVEL_XBOX_RAW_HISTORY_CURRENT,
        .logical_slot=0,.controller={77},.stored_operand={1},
        .accepted={.scan_epoch=1,.attachment_generation=1,.instance=0,.left_x=32767,.physical_held=1}};
    const MarvelStage01DpadBits test_bits={1,2,4,8};
    MarvelGameplayMoveOperand out[2];
    if (!marvel_stage01_native_move_operands(&c,&ops,(MarvelGameplayController){77},(MarvelGameplayMoveVisit){1},
           &prefix,&origin,test_bits,out)||visits!=8||out[0].right<.99f||out[1].up!=1.f) return 2;
    puts("Host fixture: source Right/Left/Up/Down visits and held analog/digital values verified");
    visits=0;just_reset_right=true;
    if (!marvel_stage01_native_move_operands(&c,&ops,(MarvelGameplayController){77},(MarvelGameplayMoveVisit){1},
           &prefix,&origin,test_bits,out)||visits!=8||out[0].right!=0.f||out[1].up!=1.f) return 3;
    puts("Host fixture: original early WasJustReset zero without list read verified");
    visits=0;just_reset_right=false;use_custom=true;
    if (marvel_stage01_native_move_operands(&c,&ops,(MarvelGameplayController){77},(MarvelGameplayMoveVisit){1},
           &prefix,&origin,test_bits,out)) return 4;
    puts("Host fixture: custom winner refuses rather than defaults");
    /* Exact source InputData code change parses as an authored variant but
     * must not qualify the original default mapping leaf. */
    size_t at=0;
    for (size_t i=0;i<c.action_count;++i)
        if (marvel_cooked_string_equals(actions[i].name,"PlayerMoveAnalogRight"))
            at=(size_t)(c.inputs[actions[i].first_input].body.data-payload)+24u;
    if (!at||at+4>n) return 5;
    memcpy(changed,payload,n);
    changed[at]=13;
    if (!marvel_cooked_player_input_catalog_read((MarvelCookedBytes){changed,n},&c,&bad)||
        marvel_stage01_verify_default_move_catalog(&c)) return 6;
    puts("Changed authored axis code is parsed but default mapping qualification refuses");
    return 0;
}
