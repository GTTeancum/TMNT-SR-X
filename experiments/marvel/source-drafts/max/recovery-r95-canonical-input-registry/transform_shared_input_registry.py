#!/usr/bin/env python3
"""Exact opt-in source C/H transform, never modifies active stage."""
import sys,hashlib
from pathlib import Path
p,q,out=map(Path,sys.argv[1:4]);assert out.resolve() not in (p.resolve(),q.resolve());out.mkdir(parents=True,exist_ok=False)
def load(name,core=False):return ((q if core else p)/name).read_text()
def r(s,a,z,k=1):
    assert s.count(a)==k,(a,s.count(a))
    return s.replace(a,z)
mh=load('marvel_stage01_source_controller_owner.h',True)
mh=r(mh,'} MarvelSourceControllerOwnerOps;','    bool (*read_actual_shared_reset)(void *,uint64_t,const MarvelSourceMenuAction *,bool *);\n    bool (*tick_actual_shared_action)(void *,uint64_t,const MarvelSourceMenuAction *);\n} MarvelSourceControllerOwnerOps;')
mh=r(mh,'} MarvelSourceControllerOwner;','    const MarvelSourceMenuAction *shared_read_action,*shared_tick_action;\n    bool shared_tick_source_live;\n} MarvelSourceControllerOwner;')
mc=load('marvel_stage01_source_controller_owner.c',True)
mc=r(mc,'    *reset=r->just_reset;*priority=false;*inputs=NULL;*n=0;','''    if(o->ops->read_actual_shared_reset){
        if(o->shared_read_action||!owns_frame(o))return false;
        o->shared_read_action=a;
        bool ok=o->ops->read_actual_shared_reset(o->ops->ctx,o->id,a,reset);
        o->shared_read_action=NULL;if(!ok)return false;
    }else *reset=r->just_reset;
    *priority=false;*inputs=NULL;*n=0;''')
mc=r(mc,'!ops->read_override_present||!ops->read_priority_absent','(!!ops->read_actual_shared_reset!=!!ops->tick_actual_shared_action)||!ops->read_override_present||!ops->read_priority_absent')
mc=r(mc,'MarvelSourceControllerAction *r=runtime(o,a);if(!r)return fail(o);\n    r->just_reset=true;', 'MarvelSourceControllerAction *r=runtime(o,a);if(!r||o->ops->read_actual_shared_reset)return fail(o);\n    r->just_reset=true;')
mc=r(mc,'bool marvel_source_controller_action_tick(MarvelSourceControllerOwner *o,const MarvelSourceMenuAction *a,float dt)','''static bool shared_tick(MarvelSourceControllerOwner*o,const MarvelSourceMenuAction*a)
{
    if(!o->shared_tick_source_live||o->shared_tick_action||!owns_frame(o)||!o->ops->tick_actual_shared_action)return false;
    o->shared_tick_action=a;
    bool ok=o->ops->tick_actual_shared_action(o->ops->ctx,o->id,a);
    o->shared_tick_action=NULL;return ok;
}
bool marvel_source_controller_action_tick(MarvelSourceControllerOwner *o,const MarvelSourceMenuAction *a,float dt)''')
mc=r(mc,'    r->just_reset=false;\n    if(r->repeat.active){','    if(o->ops->tick_actual_shared_action){if(!shared_tick(o,a))return fail(o);}else r->just_reset=false;\n    if(r->repeat.active){')
start=mc.index('bool marvel_source_controller_source_tick(');end=mc.index('bool marvel_source_controller_menu_move(',start)
part=mc[start:end]
part=r(part,'visit<=o->last_source_tick||','visit<=o->last_source_tick||o->shared_tick_source_live||')
part=r(part,'if(!d||d->type_value!=0)return fail(o);','if(!d||d->type_value!=0)return fail(o);\n    o->shared_tick_source_live=o->ops->tick_actual_shared_action!=NULL;')
part=r(part,'if(d->action[i]>=o->catalog->action_count)return fail(o);','if(d->action[i]>=o->catalog->action_count)goto bad;')
part=r(part,'        MarvelSourceMenuRepeat*r=o->direction_repeat+i;','        if(o->ops->tick_actual_shared_action&&!shared_tick(o,a))goto bad;\n        MarvelSourceMenuRepeat*r=o->direction_repeat+i;')
part=r(part,'if(!o->ops->held_value(o->ops->ctx,&o->input,a,false,&held)||!isfinite(held))return fail(o);','if(!o->ops->held_value(o->ops->ctx,&o->input,a,false,&held)||!isfinite(held))goto bad;')
part=r(part,'if(!a||!marvel_source_controller_action_tick(o,a,dt))return fail(o);','if(!a||!marvel_source_controller_action_tick(o,a,dt))goto bad;')
part=r(part,'    o->last_source_tick=visit;return true;','    o->shared_tick_source_live=false;o->last_source_tick=visit;return true;\nbad:o->shared_tick_source_live=false;return fail(o);')
mc=mc[:start]+part+mc[end:]
gh=load('marvel_stage01_source_gameplay_controller.h',True)
gh=r(gh,'} MarvelSourceGameplayControllerOps;','    bool (*read_actual_shared_reset)(void *,uint64_t,const MarvelCookedPlayerInputAction *,bool *);\n    bool (*tick_actual_shared_action)(void *,uint64_t,const MarvelCookedPlayerInputAction *);\n} MarvelSourceGameplayControllerOps;')
gh=r(gh,'} MarvelSourceGameplayController;','    const MarvelCookedPlayerInputAction *shared_read_action,*shared_tick_action;\n} MarvelSourceGameplayController;')
gc=load('marvel_stage01_source_gameplay_controller.c',True)
gc=r(gc,'!p->owns_original_action_sets||!p->owns_actual_controller_visit','(!!p->read_actual_shared_reset!=!!p->tick_actual_shared_action)||\n        (!!p->read_actual_shared_reset!=!!m->ops->read_actual_shared_reset)||!p->owns_original_action_sets||!p->owns_actual_controller_visit')
gc=r(gc,'if(!r)return fail(o);r->was_just_reset=true;','if(!r||o->ops->read_actual_shared_reset)return fail(o);r->was_just_reset=true;')
gc=r(gc,'    if(r->was_just_reset)return true; /* source early branch before GetInputs */','''    bool reset=false;
    if(o->ops->read_actual_shared_reset){
        if(o->shared_read_action)return false;
        o->shared_read_action=a;
        bool ok=o->ops->read_actual_shared_reset(o->ops->ctx,o->controller,a,&reset);
        o->shared_read_action=NULL;if(!ok)return false;
    }else reset=r->was_just_reset;
    if(reset)return true; /* source early branch before GetInputs */''')
gc=r(gc,'    for(size_t i=0;i<sizeof order/sizeof *order;++i)o->action[order[i]].was_just_reset=false;','''    for(size_t i=0;i<sizeof order/sizeof *order;++i){
        if(o->ops->tick_actual_shared_action){
            if(o->shared_tick_action)return fail(o);
            const MarvelCookedPlayerInputAction*a=o->catalog->actions+order[i];
            o->shared_tick_action=a;
            bool ok=o->ops->tick_actual_shared_action(o->ops->ctx,o->controller,a);
            o->shared_tick_action=NULL;if(!ok)return fail(o);
        }else o->action[order[i]].was_just_reset=false;
    }''')
ih=load('marvel_stage01_source_input_registry.h')
ih=r(ih,'#include "cooked_boot_settings.h"','#include "cooked_boot_settings.h"\n#include "marvel_source_input_reset_atomic.h"')
ih=r(ih,'    bool override_present,priority_present,was_just_reset;','    bool override_present,priority_present;\n    atomic_bool was_just_reset;')
ih=r(ih,'    bool ready,settings_ready,failed,visual_readonly,source_product_ctor;','    bool ready,settings_ready,visual_readonly,source_product_ctor,shared_reset_bound;\n    atomic_bool failed;')
ih=r(ih,'bool marvel_source_input_registry_bind_controller','''bool marvel_source_input_registry_bind_shared_resets(MarvelSourceInputRegistry *,void *,
    bool(*owns_actual_binding)(void *,const MarvelSourceInputRegistry *));
bool marvel_source_input_shared_menu_reset_read(void *,uint64_t,const MarvelSourceMenuAction *,bool *);
bool marvel_source_input_shared_menu_reset_tick(void *,uint64_t,const MarvelSourceMenuAction *);
bool marvel_source_input_shared_player_reset_read(void *,uint64_t,const MarvelCookedPlayerInputAction *,bool *);
bool marvel_source_input_shared_player_reset_tick(void *,uint64_t,const MarvelCookedPlayerInputAction *);
bool marvel_source_input_registry_bind_controller''')
ic=load('marvel_stage01_source_input_registry.c')
ic=r(ic,'o->record[o->record_count++]=(MarvelSourceInputRecord){.identity=++*serial,.action=a,.menu_action=m};return true;','MarvelSourceInputRecord*row=o->record+o->record_count++;\n    *row=(MarvelSourceInputRecord){.identity=++*serial,.action=a,.menu_action=m};\n    atomic_init(&row->was_just_reset,false);return true;')
ic=r(ic,'bool marvel_source_input_registry_bind_controller(MarvelSourceInputRegistry*o,MarvelSourceControllerOwner*c)','''bool marvel_source_input_registry_bind_shared_resets(MarvelSourceInputRegistry*o,void*ctx,
    bool(*owns_actual_binding)(void*,const MarvelSourceInputRegistry*))
{
    if(!settings(o)||o->visual_readonly||!o->source_product_ctor||o->shared_reset_bound||
       o->controller||o->gameplay||o->record_count!=32||!ctx||!owns_actual_binding||!owns_actual_binding(ctx,o))return false;
    o->shared_reset_bound=true;return true;
}
bool marvel_source_input_registry_bind_controller(MarvelSourceInputRegistry*o,MarvelSourceControllerOwner*c)''')
ic=r(ic,'||c->catalog!=&o->menu||!c->id)return fail(o);','||c->catalog!=&o->menu||!c->id||!c->ops||\n       (!!c->ops->read_actual_shared_reset!=o->shared_reset_bound)||\n       (!!c->ops->tick_actual_shared_action!=o->shared_reset_bound))return fail(o);')
ic=r(ic,'    for(size_t i=0;i<17;++i)c->actions[i].just_reset=o->record[i].was_just_reset;','    if(!o->shared_reset_bound)for(size_t i=0;i<17;++i)c->actions[i].just_reset=o->record[i].was_just_reset;')
ic=r(ic,'||g->catalog!=&o->player)return fail(o);','||g->catalog!=&o->player||!g->ops||\n       (!!g->ops->read_actual_shared_reset!=o->shared_reset_bound)||\n       (!!g->ops->tick_actual_shared_action!=o->shared_reset_bound))return fail(o);')
ic=r(ic,'    o->gameplay=g;for(size_t i=0;i<15;++i)g->action[i].was_just_reset=o->record[17+i].was_just_reset;return true;','    o->gameplay=g;if(!o->shared_reset_bound)for(size_t i=0;i<15;++i)g->action[i].was_just_reset=o->record[17+i].was_just_reset;return true;')
ic=r(ic,'    for(size_t i=0;i<32;++i)o->record[i].was_just_reset=reset;','''    if(o->shared_reset_bound){
        for(size_t i=0;i<32;++i){
            if(reset)marvel_source_input_reset_source(&o->record[i].was_just_reset);
            else marvel_source_input_tick_source(&o->record[i].was_just_reset);
        }
        return true;
    }
    for(size_t i=0;i<32;++i)o->record[i].was_just_reset=reset;''')
ic=r(ic,' for(size_t i=0;i<17;++i)o->record[i].was_just_reset=true;',''' if(o->shared_reset_bound){
  for(size_t i=0;i<17;++i)marvel_source_input_reset_source(&o->record[i].was_just_reset);
  return true;
 }
 for(size_t i=0;i<17;++i)o->record[i].was_just_reset=true;''')
ic+='''\nbool marvel_source_input_shared_menu_reset_read(void*ctx,uint64_t c,const MarvelSourceMenuAction*a,bool*out)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=menu_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!out||!o->controller->frame_active||o->controller->shared_read_action!=a)return false;
    *out=marvel_source_input_reset_read(&r->was_just_reset);return true;
}
bool marvel_source_input_shared_menu_reset_tick(void*ctx,uint64_t c,const MarvelSourceMenuAction*a)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=menu_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!o->controller->frame_active||!o->controller->shared_tick_source_live||o->controller->shared_tick_action!=a)return false;
    marvel_source_input_tick_source(&r->was_just_reset);return true;
}
bool marvel_source_input_shared_player_reset_read(void*ctx,uint64_t c,const MarvelCookedPlayerInputAction*a,bool*out)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=player_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!out||!o->gameplay||o->gameplay->controller!=c||
       !o->controller->frame_active||o->gameplay->shared_read_action!=a)return false;
    *out=marvel_source_input_reset_read(&r->was_just_reset);return true;
}
bool marvel_source_input_shared_player_reset_tick(void*ctx,uint64_t c,const MarvelCookedPlayerInputAction*a)
{
    MarvelSourceInputRegistry*o=ctx;MarvelSourceInputRecord*r=player_record(o,c,a);
    if(!o||!o->shared_reset_bound||!r||!o->gameplay||o->gameplay->controller!=c||
       !o->controller->frame_active||o->gameplay->shared_tick_action!=a)return false;
    marvel_source_input_tick_source(&r->was_just_reset);return true;
}
'''
pc=load('marvel_product_eula_popup_native.c')
pc=r(pc,' rec->was_just_reset=true;runtime->just_reset=true;',' marvel_source_input_reset_source(&rec->was_just_reset);if(!i->shared_reset_bound)runtime->just_reset=true;')
for name,s,sha in [('marvel_stage01_source_controller_owner.c',mc,'3a8a7b3652b1e4272dc49c57cea07048d944f7e37e706d15c0ccb92387f11ffa'),('marvel_stage01_source_controller_owner.h',mh,'c00bf94627ddac71f8492f8cc24856f85294439caa0ff686277600a421fc19d3'),('marvel_stage01_source_gameplay_controller.c',gc,'9b2c3c7fd24218d0070a7be68f31d845380caa7feb467ce9f8cdd3a105da0ef4'),('marvel_stage01_source_gameplay_controller.h',gh,'aaa805bd34488e173ae80d085362ab23c154478eafcef032957ca0e5324c93af'),('marvel_stage01_source_input_registry.c',ic,'7954920326f585d2349d77dcc7a04efc55a67a737aaad4739418972eb5114945'),('marvel_stage01_source_input_registry.h',ih,'00db75563414b48f8324ed269282c60f0bcd6943beeab8ab51399e5d47aa3086'),('marvel_product_eula_popup_native.c',pc,'a95e538036933f13d20d83834728af402e7ff09745172de1403e6420e644412e')]:
    data=s.encode();assert hashlib.sha256(data).hexdigest()==sha
    (out/name).write_bytes(data)
