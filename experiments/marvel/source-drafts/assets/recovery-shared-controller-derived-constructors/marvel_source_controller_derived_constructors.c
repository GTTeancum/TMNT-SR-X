#include "marvel_source_controller_derived_constructors.h"
#include "marvel_source_input_button_mapping.h"
static const MarvelSourceInputScalarOps *scalar(const MarvelSourceControllerDerivedCtorOps *o)
{return o&&o->base&&o->base->owner&&o->base->owner->lifecycle?o->base->owner->lifecycle->scalar:0;}
/* #19903 direct TestControllerDisconnection=true, then actual #19893. */
bool marvel_source_menu_controller_ctor(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&c&&o->write_test_disconnection&&o->write_test_disconnection(s->ctx,c,true)&&
        marvel_source_controller_base_ctor(o->base,c);
}
/* #19902 simply calls original MenuController ctor on same source object. */
bool marvel_source_main_controller_ctor(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c)
{return marvel_source_menu_controller_ctor(o,c);}
/* #19944 evaluates Vector2.Zero twice with distinct constructor field
 * stores, then same original MainController ctor. No actual mouse state. */
bool marvel_source_player_controller_ctor(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    MarvelSourceDirectionVector z;
    return s&&c&&o->get_vector2_zero&&o->get_vector2_zero(s->ctx,&z)&&
        o->write_mouse_analog_position&&o->write_mouse_analog_position(s->ctx,c,z)&&
        o->get_vector2_zero(s->ctx,&z)&&o->write_last_mouse_analog_position&&
        o->write_last_mouse_analog_position(s->ctx,c,z)&&marvel_source_main_controller_ctor(o,c);
}
/* #19904/#19905 literal retained logical field, no disconnected test. */
bool marvel_source_menu_controller_get_test_disconnection(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c,bool *out)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    bool v;
    if(!s||!c||!out||!o->read_test_disconnection||!o->read_test_disconnection(s->ctx,c,&v))return false;
    *out=v;return true;
}
bool marvel_source_menu_controller_set_test_disconnection(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c,bool v)
{
    const MarvelSourceInputScalarOps *s=scalar(o);
    return s&&c&&o->write_test_disconnection&&o->write_test_disconnection(s->ctx,c,v);
}
/* #19898 exact MainController base-body index literal zero. No player
 * selection, controller assignment or physical input lookup. */
bool marvel_source_main_controller_get_player_index(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c,int32_t *out)
{if(!scalar(o)||!c||!out)return false;*out=0;return true;}
/* #19942 and #19950 same _inputType direct read + existing original
 * IsInputTypeController (#12077) classification, reread field if true.
 * Menu returns literal0 otherwise; Player calls original Main base body. */
static bool index(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c,int32_t *out,bool player)
{
    int32_t v;
    if(!scalar(o)||!out||!marvel_source_controller_base_get_type(o->base,c,&v))return false;
    if(marvel_source_input_type_is_controller(v)) {
        if(!marvel_source_controller_base_get_type(o->base,c,&v))return false;
        *out=v;return true;
    }
    if(player)return marvel_source_main_controller_get_player_index(o,c,out);
    *out=0;return true;
}
bool marvel_source_menu_controller_get_controller_index(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c,int32_t *out)
{return index(o,c,out,false);}
bool marvel_source_player_controller_get_player_index(const MarvelSourceControllerDerivedCtorOps *o,const MarvelSourceScalarController *c,int32_t *out)
{return index(o,c,out,true);}
