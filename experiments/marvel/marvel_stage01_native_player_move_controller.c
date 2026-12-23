#include "marvel_stage01_native_player_move_controller.h"

static bool catalog_shape(const MarvelCookedPlayerInputCatalog *c)
{
    return c&&c->accepted_payload.data&&c->accepted_payload.size&&
        c->actions&&c->inputs&&c->directions&&
        c->action_count<=c->action_capacity&&c->input_count<=c->input_capacity&&
        c->direction_count<=c->direction_capacity;
}

static const char *const direction_name[2]={"PlayerMoveAnalog","PlayerMoveDigital"};
static const char *const action_name[2][4]={
    {"PlayerMoveAnalogUp","PlayerMoveAnalogDown","PlayerMoveAnalogLeft","PlayerMoveAnalogRight"},
    {"PlayerMoveDigitalUp","PlayerMoveDigitalDown","PlayerMoveDigitalLeft","PlayerMoveDigitalRight"}
};
/* These observed codes check the source's actual default InputData rows
 * before calling the existing source-derived Marvel GamePad movement leaf.
 * This narrow check does not reinterpret unknown InputData variants or map
 * arbitrary code integers to native KEY_* flags. */
static const uint32_t physical_code[2][4]={{13,14,15,16},{21,22,23,24}};
static const uint32_t keyboard_code[4]={38,40,37,39};

static bool input_row(const MarvelCookedPlayerInputData *r,
                     uint32_t code,uint32_t selector,float threshold)
{
    if (!r||!r->body.data||r->body.size!=34||r->deadzone!=threshold) return false;
    /* Source InputDataReadWriter operands, not guessed byte roles.
     * Exact source default row is required before this restricted reuse. */
    return r->combo_group_index==-1&&
        r->default_axis_left_joycon==10&&r->default_axis_right_joycon==10&&
        r->default_button_left_joycon==17&&r->default_button_right_joycon==17&&
        r->input_id==(int32_t)code&&!r->smooth&&r->input_source==(int32_t)selector&&
        !r->swap_a_and_b;
}
static bool direction_matches(const MarvelCookedPlayerInputCatalog *c,
    const MarvelCookedPlayerInputDirection *d,unsigned group)
{
    if (!catalog_shape(c)||!d||group>1) return false;
    bool belongs=false;
    for (size_t i=0;i<c->direction_count;++i)
        if (d==c->directions+i) belongs=true;
    if (!belongs||!marvel_cooked_string_equals(d->name,direction_name[group])||
        d->type_value!=(group==0?1:0)||d->alternate_action_name.size) return false;
    for (unsigned k=0;k<4;++k) {
        if (d->action[k]>=c->action_count) return false;
        const MarvelCookedPlayerInputAction *a=c->actions+d->action[k];
        if (!marvel_cooked_string_equals(a->name,action_name[group][k])||
            a->type_value!=(group==0?1:0)||a->alternate_action_name.size||
            a->input_count!=(group==0?1u:2u)||
            a->first_input>c->input_count||a->input_count>c->input_count-a->first_input||
            !input_row(c->inputs+a->first_input,physical_code[group][k],
                group==0?1u:0u,.5f))
            return false;
        if (group==1&&!input_row(c->inputs+a->first_input+1,keyboard_code[k],2,.3f))
            return false;
    }
    return true;
}
bool marvel_stage01_verify_default_move_catalog(const MarvelCookedPlayerInputCatalog *c)
{
    if (!catalog_shape(c)) return false;
    const MarvelCookedPlayerInputDirection *dirs[2]={0};
    for (size_t i=0;i<c->direction_count;++i)
        for (unsigned k=0;k<2;++k)
            if (marvel_cooked_string_equals(c->directions[i].name,direction_name[k])) {
                if (dirs[k]) return false;
                dirs[k]=c->directions+i;
            }
    return direction_matches(c,dirs[0],0)&&direction_matches(c,dirs[1],1);
}
static bool bit(uint32_t m) { return m && !(m&(m-1)); }
static bool dpad_valid(MarvelStage01DpadBits b)
{
    return bit(b.up)&&bit(b.down)&&bit(b.left)&&bit(b.right)&&
        !(b.up&(b.down|b.left|b.right))&&!(b.down&(b.left|b.right))&&!(b.left&b.right);
}
typedef struct Group {
    bool present;
    unsigned suppression;
} Group;
static bool read_group(const MarvelCookedPlayerInputCatalog *c,
    const MarvelStage01MoveControllerOps *o,MarvelGameplayController controller,
    MarvelGameplayMoveVisit visit,unsigned group,Group *out)
{
    const MarvelGameplayRefSlot role=group==0?MARVEL_GAMEPLAY_MOVE_ANALOG:MARVEL_GAMEPLAY_MOVE_DIGITAL;
    MarvelStage01EffectiveDirectionRef reached={0};
    if (!o->read_direction_ref(o->ctx,controller,visit,role,&reached)) return false;
    if (!reached.ref.value) {
        if (reached.direction) return false;
        *out=(Group){0}; /* genuine null direction operand, original zero */
        return true;
    }
    if (!direction_matches(c,reached.direction,group)) return false;
    Group result={.present=true};
    /* ParisEngine.InputDirectionAction.GetDirection MethodDef #11822:
     * Right, Left, Up, Down getter effects (not the serialized U/D/L/R
     * storage order); digital ceil/sign is in the existing source leaf. */
    const unsigned query_order[4]={3,2,0,1};
    for (unsigned order=0;order<4;++order) {
        const unsigned k=query_order[order];
        const MarvelCookedPlayerInputAction *expected=c->actions+reached.direction->action[k];
        MarvelStage01EffectiveMoveComponent live={0};
        if (!o->read_component(o->ctx,reached.ref,k,&live)||live.action!=expected)
            return false;
        /* Original InputAction.GetValue WasJustReset early return occurs
         * before GetInputs. Do not require or invent a list in that branch. */
        if (live.was_just_reset) {
            if (live.winner.list.ordered_list||live.winner.list.count) return false;
            result.suppression|=1u<<k;
            continue;
        }
        if (live.winner.source!=MARVEL_SPECIAL_BINDING_AUTHORED||
            live.winner.list.ordered_list!=c->inputs+expected->first_input||
            live.winner.list.count!=expected->input_count)
            return false;
        if (live.suppressed) result.suppression|=1u<<k;
    }
    *out=result;
    return true;
}
static MarvelGameplayMoveOperand operand(MarvelGameplayController c,MarvelGameplayMoveVisit v,
    MarvelGameplayRefSlot role,Group group,MarvelMovementBinding value)
{
    MarvelGameplayMoveOperand o={
        .controller=c,.visit=v,.role=role,
        .observation=group.present?MARVEL_MOVE_OBSERVED_VALUES:MARVEL_MOVE_OBSERVED_ZERO,
        .digital_action_type=value.digital_action_type
    };
    if (group.present) {
        o.right=value.right;o.left=value.left;o.up=value.up;o.down=value.down;
    }
    return o;
}
bool marvel_stage01_native_move_operands(
    const MarvelCookedPlayerInputCatalog *catalog,const MarvelStage01MoveControllerOps *ops,
    MarvelGameplayController controller,MarvelGameplayMoveVisit visit,
    const MarvelPadHistoryActivePair *prefix,const MarvelXboxRawHistoryOrigin *origin,
    MarvelStage01DpadBits dpad,MarvelGameplayMoveOperand out[2])
{
    if (!out||!controller.value||!visit.value||!prefix||!origin||
        !ops||!ops->owns_catalog||!ops->gamepad_family||!ops->read_direction_ref||!ops->read_component||
        !marvel_stage01_verify_default_move_catalog(catalog)||!dpad_valid(dpad)||
        !marvel_xbox_raw_history_matches_operand(origin,prefix,MARVEL_XBOX_RAW_HISTORY_CURRENT,
            controller,prefix->current_value)||
        !origin->accepted.scan_epoch||!origin->accepted.attachment_generation||
        origin->accepted.instance<0||!ops->owns_catalog(ops->ctx,controller,catalog))
        return false;
    MarvelLocalPadFamily family;
    if (!ops->gamepad_family(ops->ctx,controller,&family)||family!=MARVEL_PAD_FAMILY_XBOX)
        return false;
    Group analog,digital;
    if (!read_group(catalog,ops,controller,visit,0,&analog)||
        !read_group(catalog,ops,controller,visit,1,&digital))
        return false;

    const MarvelXboxAcceptedRawPad *sample=&origin->accepted;
    MarvelStockPad source={
        .sdl_left_x=sample->left_x,.sdl_left_y=sample->left_y,
        .dpad_up=(sample->physical_held&dpad.up)!=0,
        .dpad_down=(sample->physical_held&dpad.down)!=0,
        .dpad_left=(sample->physical_held&dpad.left)!=0,
        .dpad_right=(sample->physical_held&dpad.right)!=0,
        .suppressed_analog=analog.suppression,.suppressed_digital=digital.suppression,
        /* Affirmed only after authentic effective authored-list selection,
         * current original family and exact sampled controller above.
         * This calls Marvel's source-derived FNA/default action values,
         * not the native TMNT PlayerInput mapping. */
        .original_local_mapping=true
    };
    MarvelStockPadActions values;
    if (!marvel_player_stock_pad_actions(source,&values)) return false;
    out[0]=operand(controller,visit,MARVEL_GAMEPLAY_MOVE_ANALOG,analog,values.analog);
    out[1]=operand(controller,visit,MARVEL_GAMEPLAY_MOVE_DIGITAL,digital,values.digital);
    return true;
}

bool marvel_stage01_native_local_ground_move(
    const Scene *scene,const MarvelSceneParticipants *participants,const MarvelSceneIdentityOwner *ids,
    const MarvelFixedHeroBinding *fixed,MarvelLocalPlayerInputWitness witness,
    const MarvelLivePlayerGroundMoveVisit *move,const MarvelCookedPlayerInputCatalog *catalog,
    const MarvelStage01MoveControllerOps *ops,const MarvelPadHistoryActivePair *prefix,
    const MarvelXboxRawHistoryOrigin *origin,MarvelStage01DpadBits dpad,
    MarvelLivePlayerGroundMovePlan *out)
{
    SceneObject *receiver=NULL;
    if (!move||!out||!move->receiver||!move->observed.grounded||move->observed.flying||
        !move->observed.has_control||!move->observed.allow_input||
        !marvel_local_player_input_identity(scene,participants,ids,fixed,witness,&receiver)||
        receiver!=move->receiver)
        return false;
    MarvelGameplayMoveOperand operands[2];
    if (!marvel_stage01_native_move_operands(catalog,ops,witness.sampled_controller,
        move->direction_read,prefix,origin,dpad,operands))
        return false;
    return marvel_local_player_ground_move_plan(scene,participants,ids,fixed,witness,
        move,&operands[0],&operands[1],out);
}
