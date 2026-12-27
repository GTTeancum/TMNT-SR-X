#!/usr/bin/env python3
"""Exact R54 source-only process frame transformation; never modifies baseline."""
import sys,hashlib
from pathlib import Path
p=Path(sys.argv[1]);out=Path(sys.argv[2]);assert p.resolve()!=out.resolve();out.mkdir(parents=True,exist_ok=False)
def load(n):return(p/n).read_text()
def r(s,a,b,n=1):
    assert s.count(a)==n,(a,s.count(a))
    return s.replace(a,b)
xh=load('marvel_stage01_xbox_menu_input.h');xh=r(xh,'    bool swap_accept_cancel;\n} MarvelXboxMenuVisit;','    bool swap_accept_cancel;\n    uint64_t source_player_manager;\n} MarvelXboxMenuVisit;');xh=r(xh,'} MarvelXboxMenuSourceOps;','    bool (*owns_player_tick_visit)(void *,const MarvelXboxMenuVisit *);\n} MarvelXboxMenuSourceOps;')
xc=load('marvel_stage01_xbox_menu_input.c')
xc=r(xc,'a->swap_accept_cancel==b->swap_accept_cancel;','a->swap_accept_cancel==b->swap_accept_cancel&&a->source_player_manager==b->source_player_manager;')
xc=r(xc,'static bool live(MarvelXboxMenuInputOwner *o,uint64_t controller)','static bool visit_scope(const MarvelXboxMenuSourceOps*s,const MarvelXboxMenuVisit*v)\n{return v->source_player_manager ? (!v->source_context&&s->owns_player_tick_visit&&s->owns_player_tick_visit(s->ctx,v)) : v->source_context!=0;}\nstatic bool live(MarvelXboxMenuInputOwner *o,uint64_t controller)')
xc=r(xc,'same_visit(&current,&o->active)&&','same_visit(&current,&o->active)&&visit_scope(o->source,&current)&&')
xc=r(xc,'if(!sample||!live(o,c))return false;','if(!sample||!live(o,c)||o->active.source_player_manager)return false;')
xc=r(xc,'if(!out||!s||!live(o,c)||s->visit!=o->sample.visit','if(!out||!s||!live(o,c)||o->active.source_player_manager||s->visit!=o->sample.visit')
xc=r(xc,'!v.visit||!v.source_context||','!v.visit||!visit_scope(source,&v)||')
xc=r(xc,'if(!o||!a||!out||!live(o,o->active.controller)||','if(!o||!a||!out||(just&&o->active.source_player_manager)||!live(o,o->active.controller)||')
mh=load('marvel_stage01_source_controller_owner.h')
mh=r(mh,'} MarvelSourceControllerOwnerOps;','    bool (*owns_player_tick_visit)(void *,uint64_t actual_manager,uint64_t controller,uint64_t visit);\n} MarvelSourceControllerOwnerOps;')
mh=r(mh,'} MarvelSourceControllerOwner;','    uint64_t player_tick_manager;\n} MarvelSourceControllerOwner;')
mh=r(mh,'void marvel_source_controller_end','bool marvel_source_controller_begin_player_tick(MarvelSourceControllerOwner *,uint64_t manager,uint64_t visit);\nvoid marvel_source_controller_end')
mc=load('marvel_stage01_source_controller_owner.c')
mc=r(mc,'static bool read_visit(void *ctx,uint64_t controller,MarvelXboxMenuVisit *v)','static bool owns_frame(MarvelSourceControllerOwner*o)\n{return o->player_tick_manager ? (!o->context&&!o->logical_keyboard&&o->ops->owns_player_tick_visit&&o->ops->owns_player_tick_visit(o->ops->ctx,o->player_tick_manager,o->id,o->visit)):o->ops->owns_context_visit(o->ops->ctx,o->context,o->visit);}\nstatic bool read_visit(void *ctx,uint64_t controller,MarvelXboxMenuVisit *v)')
mc=r(mc,'controller!=o->id||!o->ops->owns_context_visit(o->ops->ctx,o->context,o->visit)','controller!=o->id||!owns_frame(o)')
mc=r(mc,'.native_seat=o->native_seat,.swap_accept_cancel=false}', '.native_seat=o->native_seat,.swap_accept_cancel=false,.source_player_manager=o->player_tick_manager}')
mc=r(mc,'static bool owns(void *ctx,const MarvelXboxMenuVisit *v,','static bool player_visit(void*ctx,const MarvelXboxMenuVisit*v)\n{MarvelSourceControllerOwner*o=ctx;return o&&v&&o->live&&!o->failed&&o->frame_active&&o->player_tick_manager&&v->source_player_manager==o->player_tick_manager&&v->controller==o->id&&v->visit==o->visit&&!v->source_context&&owns_frame(o);}\nstatic bool owns(void *ctx,const MarvelXboxMenuVisit *v,')
mc=r(mc,'.virtual_buttons=virtual_buttons,.axis_just=axis_just}', '.virtual_buttons=virtual_buttons,.axis_just=axis_just,.owns_player_tick_visit=player_visit}')
mc=r(mc,'o->failed||o->frame_active||(!context&&!o->logical_keyboard)','o->failed||o->frame_active||o->player_tick_manager||(!context&&!o->logical_keyboard)')
mc=r(mc,'void marvel_source_controller_end(MarvelSourceControllerOwner *o)\n{if(o){o->frame_active=false;marvel_stage01_xbox_menu_input_retire(&o->input);}}','''bool marvel_source_controller_begin_player_tick(MarvelSourceControllerOwner*o,uint64_t manager,uint64_t visit)
{
    if(!o||!o->live||o->failed||!o->id||!manager||o->logical_keyboard||o->frame_active||o->player_tick_manager||!visit||visit<=o->visit||
       !o->ops->owns_player_tick_visit||!o->ops->owns_player_tick_visit(o->ops->ctx,manager,o->id,visit))return fail(o);
    o->context=0;o->player_tick_manager=manager;o->visit=visit;o->frame_active=true;
    return marvel_stage01_xbox_menu_input_begin(&o->input,&o->source,o->catalog,o->id)||fail(o);
}
void marvel_source_controller_end(MarvelSourceControllerOwner *o)
{if(o){o->frame_active=false;o->player_tick_manager=0;marvel_stage01_xbox_menu_input_retire(&o->input);}}''')
mc=r(mc,'visit<=o->last_source_tick||!isfinite(dt)','visit<=o->last_source_tick||(o->player_tick_manager&&!owns_frame(o))||!isfinite(dt)')
mc=r(mc,'if(!o||!o->frame_active||o->failed||visit!=o->visit||!x||!y)','if(!o||!o->frame_active||o->failed||o->player_tick_manager||visit!=o->visit||!x||!y)',2)
gh=load('marvel_stage01_source_gameplay_controller.h')
gh=r(gh,'} MarvelSourceGameplayControllerOps;','    bool (*owns_actual_player_tick_visit)(void *,uint64_t controller,uint64_t manager,uint64_t visit);\n} MarvelSourceGameplayControllerOps;')
gc=load('marvel_stage01_source_gameplay_controller.c')
gc=r(gc,'        !o->ops->owns_actual_controller_visit(o->ops->ctx,c,o->menu->context,o->menu->visit)||','        !(o->menu->player_tick_manager ? (!o->menu->context&&o->ops->owns_actual_player_tick_visit&&o->ops->owns_actual_player_tick_visit(o->ops->ctx,c,o->menu->player_tick_manager,o->menu->visit)) : o->ops->owns_actual_controller_visit(o->ops->ctx,c,o->menu->context,o->menu->visit))||')
gc=r(gc,'if(!out||!valid(o,c)||o->menu->logical_keyboard)','if(!out||!valid(o,c)||o->menu->logical_keyboard||o->menu->player_tick_manager)')
gc=r(gc,'if(!x||!y||!valid(o,c)||o->menu->logical_keyboard)','if(!x||!y||!valid(o,c)||o->menu->logical_keyboard||o->menu->player_tick_manager)')
for n,h,c,hs,cs in [('xbox_menu_input',xh,xc,'eb3816c877f6aa7bb08344b27b4b78f29c2d4467cbf9805620f0e65e3794a86a','c240026394094329de9b9353a372b25f781015dc777202b7ea8346781b7662d3'),('source_controller_owner',mh,mc,'a5dfdac76919c9b1f22efa8484e11544f1b4933c521478cfa19769b7c414c67c','8eac13e44f6a9623b7119df8de34d1f6bda7897ec8f4573d4293771d0835a112'),('source_gameplay_controller',gh,gc,'9538bb5546f732d436e2276297224ceed71a949854198d5763cd9ef55779f599','da5225a87dae5258b90fb74e3b2a62d25dc505fd41c26fcb2c65c62d376b98b0')]:
    for ext,s,expected in [('h',h,hs),('c',c,cs)]:
        raw=s.encode();assert hashlib.sha256(raw).hexdigest()==expected
        (out/('marvel_stage01_'+n+'.'+ext)).write_bytes(raw)
