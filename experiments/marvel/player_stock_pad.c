#include "player_stock_pad.h"
#include <math.h>
#include <string.h>

static float square_length(float x,float y)
{
    const volatile float xx=x*x,yy=y*y;
    return xx+yy;
}

static void sdk_fna_left_stick(int16_t rx,int16_t ry,float *x,float *y)
{
    /* SDL2_FNAPlatform divides X and Y by opposite signed divisors.
     * Don't saturate -32768 here: circular normalization is later. */
    float sx=(float)rx/32767.0f;
    float sy=(float)ry/-32767.0f;
    const float radius=(float)sqrt((double)square_length(sx,sy));
    const float dead_zone=0.239532470703125f;
    if (radius<=dead_zone) {
        *x=0.0f; *y=0.0f;
        return;
    }
    const volatile float scaled_radius=(radius-dead_zone)/(1.0f-dead_zone);
    const float remap=scaled_radius/radius;
    sx*=remap;
    sy*=remap;
    const float sum=square_length(sx,sy);
    if (sum>1.0f) {
        const float inv=1.0f/(float)sqrt((double)sum);
        sx*=inv; sy*=inv;
    }
    *x=sx; *y=sy;
}

static float abs_action(float direction,unsigned disabled,unsigned bit)
{
    /* Default movement mappings have Smooth=false and a .5
     * component threshold. Equality is not past the deadzone. */
    if (direction<=0.5f || (disabled&bit))
        return 0.0f;
    return fminf(direction,1.0f);
}

bool marvel_player_stock_pad_actions(MarvelStockPad a,MarvelStockPadActions *r)
{
    if (!r || !a.original_local_mapping ||
        ((a.suppressed_analog|a.suppressed_digital)&~15u))
        return false;
    float x,y;
    sdk_fna_left_stick(a.sdl_left_x,a.sdl_left_y,&x,&y);
    const unsigned u=1,d=2,l=4,right=8;
    r->analog=(MarvelMovementBinding){
        .present=true,.resolved_valid=true,.digital_action_type=false,
        .right=abs_action(x,a.suppressed_analog,right),
        .left=abs_action(-x,a.suppressed_analog,l),
        .up=abs_action(y,a.suppressed_analog,u),
        .down=abs_action(-y,a.suppressed_analog,d)
    };
    r->digital=(MarvelMovementBinding){
        .present=true,.resolved_valid=true,.digital_action_type=true,
        .right=a.dpad_right&&!(a.suppressed_digital&right)?1.0f:0.0f,
        .left=a.dpad_left&&!(a.suppressed_digital&l)?1.0f:0.0f,
        .up=a.dpad_up&&!(a.suppressed_digital&u)?1.0f:0.0f,
        .down=a.dpad_down&&!(a.suppressed_digital&d)?1.0f:0.0f
    };
    return true;
}

float marvel_player_fna_sdl_trigger(int16_t sample)
{
    const float fna_deadzone = 30.0f/255.0f;
    const volatile float axis = (float)sample/32767.0f;
    /* Circular-mode triggers exclude their own scalar deadzone. For
       negative values the later [0,1] clamp also produces zero. */
    if (axis<=fna_deadzone)
        return 0.0f;
    const volatile float outside = axis-fna_deadzone;
    const float v = outside/(1.0f-fna_deadzone);
    return v>1.0f ? 1.0f : v;
}

MarvelFnaCircularLeftSample marvel_player_fna_sdl_circular_left_sample(
    int16_t left_x,int16_t left_y,int16_t left_trigger)
{
    MarvelFnaCircularLeftSample value;
    sdk_fna_left_stick(left_x,left_y,&value.stick_x,&value.stick_y);
    value.trigger=marvel_player_fna_sdl_trigger(left_trigger);
    return value;
}

float marvel_player_trigger_value(float current,float previous,float deadzone,
                                  bool just_pressed,bool use_magnitude)
{
    /* The old-value boundary is strict too. An old value at the
       deadzone is not an eligible press edge. */
    if (!(current>deadzone) || (just_pressed && !(previous<deadzone)))
        return 0.0f;
    return use_magnitude ? current : 1.0f;
}

bool marvel_local_pad_family_from_observed_guid(int32_t logical_slot,
    MarvelPadGuidObservation observation, const char *guid, size_t len,
    MarvelLocalPadFamily *out)
{
    if (!out || logical_slot < 0 || logical_slot > 5)
        return false;
    if (observation != MARVEL_PAD_GUID_OBSERVED_STRING || !guid)
        return false;

    /* Instance String.Equals: a null receiver is not an observed nonmatch. */
    MarvelLocalPadFamily family = MARVEL_PAD_FAMILY_XBOX;
    if (len == 8) {
        if (!memcmp(guid,"4c05c405",8) || !memcmp(guid,"4c05cc09",8))
            family = MARVEL_PAD_FAMILY_PS4;
        else if (!memcmp(guid,"4c05e60c",8))
            family = MARVEL_PAD_FAMILY_PS5;
        else if (!memcmp(guid,"7e050920",8))
            family = MARVEL_PAD_FAMILY_SWITCH_PRO;
    }
    *out = family;
    return true;
}

static MarvelSpecialBindingObservation observe_binding_list(const MarvelSpecialBindingOps *ops,
    void *ctx,const void *action,MarvelLocalPadFamily family,MarvelSpecialBindingSource source,
    MarvelSpecialBindingList *list)
{
    *list=(MarvelSpecialBindingList){0};
    const MarvelSpecialBindingObservation observed=ops->read(ctx,action,family,source,list);
    if (observed==MARVEL_SPECIAL_BINDING_LIST && list->ordered_list &&
        (source!=MARVEL_SPECIAL_BINDING_CUSTOM || list->count<=INT32_MAX))
        return observed;
    if (observed==MARVEL_SPECIAL_BINDING_KNOWN_NULL && !list->ordered_list && !list->count)
        return observed;
    return MARVEL_SPECIAL_BINDING_UNAVAILABLE;
}

MarvelSpecialBindingObservation marvel_player_select_bindings(const MarvelSpecialBindingOps *ops,
    void *ctx,const void *action,MarvelLocalPadFamily family,MarvelInputBindingSelection *out)
{
    if (!ops || !ops->read || !action || !out ||
        (family!=MARVEL_PAD_FAMILY_XBOX && family!=MARVEL_PAD_FAMILY_PS4 &&
         family!=MARVEL_PAD_FAMILY_PS5 && family!=MARVEL_PAD_FAMILY_SWITCH_PRO))
        return MARVEL_SPECIAL_BINDING_UNAVAILABLE;

    MarvelInputBindingSelection choice={.source=MARVEL_SPECIAL_BINDING_CUSTOM};
    MarvelSpecialBindingObservation observed=
        observe_binding_list(ops,ctx,action,family,choice.source,&choice.list);
    if (observed!=MARVEL_SPECIAL_BINDING_LIST)
        return MARVEL_SPECIAL_BINDING_UNAVAILABLE;

    if (!choice.list.count) {
        choice.source=MARVEL_SPECIAL_BINDING_ALTERNATE;
        observed=observe_binding_list(ops,ctx,action,family,choice.source,&choice.list);
        if (observed==MARVEL_SPECIAL_BINDING_UNAVAILABLE)
            return observed;
        if (observed==MARVEL_SPECIAL_BINDING_KNOWN_NULL)
            choice.source=MARVEL_SPECIAL_BINDING_AUTHORED;

        /* The first alternate field read selects the branch. On the
           nonnull branch the original returns a fresh field read, even
           if that second alternate is now null or empty. */
        observed=observe_binding_list(ops,ctx,action,family,choice.source,&choice.list);
        if (observed==MARVEL_SPECIAL_BINDING_UNAVAILABLE)
            return observed;
    }
    *out=choice;
    return observed;
}

bool marvel_player_special_observe_binding(const MarvelSpecialBindingOps *ops,
    void *ctx,const void *action,MarvelLocalPadFamily family,bool *active)
{
    if (!ops || !ops->evaluate || !active)
        return false;
    MarvelInputBindingSelection choice;
    if (marvel_player_select_bindings(ops,ctx,action,family,&choice)!=MARVEL_SPECIAL_BINDING_LIST)
        return false;

    bool result;
    if (!ops->evaluate(ctx,action,choice.source,choice.list.ordered_list,&result))
        return false;
    *active=result;
    return true;
}
