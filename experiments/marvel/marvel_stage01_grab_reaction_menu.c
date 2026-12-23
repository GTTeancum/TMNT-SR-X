#include "marvel_stage01_grab_reaction_menu.h"
#include <string.h>

#define KEY(s) ((MarvelCookedBytes){(const uint8_t *)(s),sizeof(s)-1u})
static bool same(MarvelCookedBytes a,MarvelCookedBytes b)
{
    return a.size==b.size&&(!a.size||(a.data&&b.data&&!memcmp(a.data,b.data,a.size)));
}
static bool tag(MarvelCookedReader *r,const char *name)
{
    MarvelCookedBytes s;
    return marvel_cooked_string(r,&s)&&marvel_cooked_string_equals(s,name);
}
/* GameObject2d's bounded stored length includes its own four bytes.
 * Parse each child's actual nested bound before parent Id/Name/pose. */
static bool object_begin(MarvelCookedReader *outer,const char *expected,
    MarvelCookedObjectPrefix *p,MarvelCookedReader *payload,int32_t child_count)
{
    int32_t n,children;
    return marvel_cooked_string(outer,&p->reader_name)&&
        marvel_cooked_string_equals(p->reader_name,expected)&&
        marvel_cooked_i32(outer,&n)&&n>=4&&
        marvel_cooked_read_bytes(outer,(size_t)(n-4),&payload->bytes)&&
        marvel_cooked_string(payload,&p->instance_properties)&&
        marvel_cooked_i32(payload,&children)&&children==child_count;
}
static bool object_base_after_children(MarvelCookedReader *r,MarvelCookedObjectPrefix *p)
{
    return marvel_cooked_guid(r,&p->id)&&marvel_cooked_string(r,&p->name)&&
        marvel_cooked_f32(r,&p->x)&&marvel_cooked_f32(r,&p->y)&&marvel_cooked_f32(r,&p->z)&&
        tag(r,"ParisSerializer.RenderPriorityIDReadWriter")&&
        marvel_cooked_string(r,&p->render_priority)&&marvel_cooked_flag(r,&p->starts_active);
}
/* OptionalColorIDReadWriter #1745: typed four-byte default Color and
 * nested ColorID #1733 whose indexed-string base #1925 reads one ID. */
static bool optional_color(MarvelCookedReader *r,MarvelStage01OptionalColor *p)
{
    MarvelCookedBytes rgba;
    if(!tag(r,"ParisSerializer.OptionalColorIDReadWriter")||
       !marvel_cooked_read_bytes(r,4,&rgba)||
       !tag(r,"ParisSerializer.ColorIDReadWriter")||
       !marvel_cooked_string(r,&p->named_color))return false;
    memcpy(p->when_empty,rgba.data,4);return true;
}
/* Original MenuTextControlReadWriter #2129 ordered derived fields. */
static bool button_tail(MarvelCookedReader *r,MarvelStage01GrabReactionMenu *a)
{
    return marvel_cooked_i32(r,&a->text_case)&&optional_color(r,&a->drop_shadow)&&
       marvel_cooked_f32(r,&a->drop_shadow_offset[0])&&
       marvel_cooked_f32(r,&a->drop_shadow_offset[1])&&
       marvel_cooked_flag(r,&a->keep_in_safe_frame)&&marvel_cooked_i32(r,&a->line_break_size)&&
       optional_color(r,&a->outline)&&marvel_cooked_string(r,&a->override_string)&&
       marvel_cooked_f32(r,&a->scale)&&marvel_cooked_string(r,&a->localization_id)&&
       marvel_cooked_i32(r,&a->alignment)&&optional_color(r,&a->text_color)&&
       tag(r,"ParisSerializer.FontIDReadWriter")&&marvel_cooked_string(r,&a->font_id)&&
       optional_color(r,&a->text_gradient);
}
bool marvel_stage01_grab_menu_read(MarvelCookedBytes key,MarvelCookedBytes bytes,
    MarvelStage01GrabReactionMenu *out)
{
    if(!out||!marvel_cooked_string_equals(key,"Menu\\Project\\GrabReaction")||!bytes.data)
        return false;
    MarvelStage01GrabReactionMenu a={.exact_key=key,.exact_payload=bytes};
    MarvelCookedReader outer={bytes,0},group={0},button={0};
    int32_t roots;
    if(!tag(&outer,"ParisSerializer.GameMenuReadWriter")||
       !marvel_cooked_i32(&outer,&roots)||roots!=1||
       !object_begin(&outer,"ParisSerializer.GroupControlReadWriter",&a.group,&group,1)||
       !object_begin(&group,"ParisSerializer.MenuTextControlReadWriter",&a.button,&button,0)||
       !object_base_after_children(&button,&a.button)||
       !marvel_cooked_string_equals(a.button.name,"ButtonToPress")||
       !button_tail(&button,&a)||button.at!=button.bytes.size||
       !object_base_after_children(&group,&a.group)||group.at!=group.bytes.size||
       outer.at!=outer.bytes.size||
       !memcmp(a.group.id.identity,a.button.id.identity,sizeof a.group.id.identity))
        return false;
    *out=a;return true;
}
bool marvel_stage01_grab_menu_bind(const MarvelStage01GrabReactionMenu *source,
    const MarvelStage01GrabMenuOwnerOps *o,MarvelStage01GrabMenuLease *out)
{
    if(!source||!source->exact_payload.data||!source->exact_payload.size||
       !marvel_cooked_string_equals(source->exact_key,"Menu\\Project\\GrabReaction")||
       !marvel_cooked_string_equals(source->button.reader_name,"ParisSerializer.MenuTextControlReadWriter")||
       !marvel_cooked_string_equals(source->button.name,"ButtonToPress")||
       !o||!out||!o->owns_original_source||!o->observe_loaded_original_menu||
       !o->observe_original_control||!o->owns_live_menu_control||
       !o->owns_original_source(o->ctx,source))return false;
    MarvelStage01GrabMenuLease l={.typed_source=source};
    MarvelStage01GrabMenuLoaded *m=&l.menu;
    MarvelStage01GrabMenuControl *c=&l.control;
    if(!o->observe_loaded_original_menu(o->ctx,source,m)||
       m->typed_source!=source||!m->actual_game_menu||!m->content_owner||
       !m->menu_resource||!m->menu_lease||!m->source_artifact||!m->native_artifact||!m->generation||
       !o->observe_original_control(o->ctx,m,KEY("ButtonToPress"),c)||
       !c->menu_text_control||!c->actual_menu_text_control||
       c->actual_game_menu!=m->actual_game_menu||c->parent_menu_resource!=m->menu_resource||
       !c->control_resource||!c->control_lease||!c->generation||
       !same(c->name,source->button.name)||
       memcmp(c->authored_control_id.identity,source->button.id.identity,sizeof source->button.id.identity)||
       !o->owns_live_menu_control(o->ctx,source,m,c))return false;
    *out=l;return true;
}
bool marvel_stage01_grab_menu_lease_matches(const MarvelStage01GrabMenuLease *l,
    const MarvelStage01GrabMenuOwnerOps *o)
{
    if(!l||!l->typed_source)return false;
    MarvelStage01GrabMenuLease fresh={0};
    if(!marvel_stage01_grab_menu_bind(l->typed_source,o,&fresh))return false;
    return fresh.menu.content_owner==l->menu.content_owner&&
           fresh.menu.menu_resource==l->menu.menu_resource&&fresh.menu.menu_lease==l->menu.menu_lease&&
           fresh.menu.source_artifact==l->menu.source_artifact&&fresh.menu.native_artifact==l->menu.native_artifact&&
           fresh.menu.generation==l->menu.generation&&fresh.menu.actual_game_menu==l->menu.actual_game_menu&&
           fresh.control.parent_menu_resource==l->control.parent_menu_resource&&
           fresh.control.control_resource==l->control.control_resource&&fresh.control.control_lease==l->control.control_lease&&
           fresh.control.generation==l->control.generation&&
           fresh.control.actual_menu_text_control==l->control.actual_menu_text_control;
}
