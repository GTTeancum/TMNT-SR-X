#include "marvel_product_character_grid_move.h"
#include <math.h>
#include <string.h>
static bool fail(MarvelProductCharacterGridMove*r){if(r){r->failed=true;r->live=false;r->occurrence=0;}return false;}
static bool raw_eq(const TmnxOriginalPadSample*a,const TmnxOriginalPadSample*b)
{return a->scan_epoch==b->scan_epoch&&a->attachment_generation==b->attachment_generation&&a->instance==b->instance&&
    a->port==b->port&&a->attached==b->attached&&a->previous_attached==b->previous_attached&&a->current.buttons==b->current.buttons&&
    a->previous.buttons==b->previous.buttons&&!memcmp(a->current.axis,b->current.axis,sizeof a->current.axis)&&
    !memcmp(a->previous.axis,b->previous.axis,sizeof a->previous.axis);}
static bool current(const MarvelProductCharacterGridMove*r)
{
 if(!r||!r->prepared||r->failed||!r->reset||!r->panel||!r->title||!r->runtime||!r->ops||!r->live||
    !marvel_product_character_panel_reset_owns_container(r->reset,r->reset->reset,r->reset->container))return false;
 const MarvelProductPostbootFrontend*f=r->reset->reset->init->frontend;
 const MarvelProductMissionCharacterReceipt*c=r->reset->reset->init->receipt;
 const MarvelProductPostbootRootBinding*b=f->binding;const MarvelStage01ProductApplicationOwner*a=b->app;
 const MarvelProductNativeTitleInput*n=r->title;const MarvelSourceControllerOwner*k=&n->controller;
 MarvelProductPostbootRegistrySnapshot s={0};
 return r->panel->group==r->reset->panels&&r->panel->index<4&&r->panel==r->reset->panels->panel+r->panel->index&&
    r->panel->fsm_state==1&&r->panel->player==c->player&&r->panel->initialized&&!r->panel->disabled&&
    r->runtime==c->runtime&&r->title==c->title&&n->postboot==b&&r->runtime->app==a&&
    marvel_product_native_title_input_owns_process_row(n,c->manager,c->player)&&
    f->entered&&f->focused&&!f->phase&&a->handed_off&&a->in_context_visit&&a->last_context==r->visit&&a->last_dispatch==r->visit&&
    b->loader.source_inflight&&b->loader.last_visit==r->visit&&b->loader.main_thread==SDL_ThreadID()&&
    !b->loader.worker&&!b->loader.thread&&a->contexts&&!a->contexts->pending&&!a->contexts->loader_worker&&
    marvel_product_postboot_registry_read(&b->registry,&s)&&s.loaded&&s.kind==MARVEL_NY_NATIVE_CHARACTER_SELECT&&
    s.source.context==f->info->context&&s.source.ticket==c->ticket&&s.source.actual_source_object==f&&
    !s.source.worker&&!s.source.exiting&&!s.source.postboot_should_render_loading&&s.source.loading_state==5&&
    r->runtime->outer&&r->runtime->outer->outer==r->outer&&marvel_product_native_outer_owns_fixed(r->runtime->outer,r->visit,r->dt)&&
    r->runtime->last_input_fixed==r->visit&&r->runtime->source_scan==r->scan&&r->scan&&
    n->character_worker_rows&&n->character_worker_rows->finished&&!n->mission_scope&&!n->process_worker_ticking&&!n->character_worker_ticking&&
    n->frame_live&&!n->ticking&&n->source_frame==r->visit&&n->source_tick<r->visit&&
    k->frame_active&&!k->player_tick_manager&&k->context==f->info->context&&k->visit==r->visit&&k->id==c->controller&&
    k->native_seat<4&&k->input.live&&k->input.active.source_context==f->info->context&&!k->input.active.source_player_manager&&
    k->input.active.visit==r->visit&&k->input.raw.attached&&k->input.raw.port&&k->input.raw.scan_epoch==r->scan&&
    k->input.raw.attachment_generation==k->attachment_generation&&raw_eq(&k->input.raw,&r->runtime->pads[k->native_seat])&&
    r->ops->owns_actual_visit(r->ops->ctx,r);
}
bool marvel_product_character_grid_move_owns_occurrence(const MarvelProductCharacterGridMove*r,MarvelCharacterGridMoveOccurrence p)
{return current(r)&&p&&r->occurrence==p;}
bool marvel_product_character_grid_move_prepare(MarvelProductCharacterGridMove*r,MarvelProductCharacterPanelReset*z,MarvelProductNativeTitleInput*t,const MarvelProductCharacterGridMoveOps*h)
{
 if(!r||r->prepared||!z||!t||!h||!h->ctx||!h->owns_actual_visit||!h->read_actual_controller||!h->read_actual_menu_move||
    !h->read_actual_selection||!h->read_actual_selected_item||!h->read_actual_count||!h->read_actual_item||
    !h->read_actual_disabled||!h->read_actual_hidden||!h->read_actual_position||!h->read_actual_max_distance||
    !h->read_actual_dot_restriction||!h->set_actual_selection||!h->read_actual_has_changed||!h->update_actual_changed||
    !t->character_worker_rows||!t->character_worker_rows->finished||!z->reset_complete||z->reset->init->receipt->title!=t)return false;
 *r=(MarvelProductCharacterGridMove){.ops=h,.reset=z,.title=t,.runtime=z->reset->init->receipt->runtime,.prepared=true};return true;
}
#define STEP(n,call) do{r->occurrence=MARVEL_CHARACTER_GRID_##n;bool source_ok=(call);r->occurrence=0;if(!source_ok)return false;}while(0)
static bool count(MarvelProductCharacterGridMove*r,size_t*out)
{
 const MarvelProductCharacterGridMoveOps*h=r->ops;
 STEP(COUNT,h->read_actual_count(h->ctx,r,out)&&*out==r->reset->container->grid_count&&*out==15);return true;
}
static bool item(MarvelProductCharacterGridMove*r,size_t i,const void**out)
{
 const MarvelProductCharacterGridMoveOps*h=r->ops;
 if(i>=r->reset->container->grid_count)return false;
 STEP(ITEM,h->read_actual_item(h->ctx,r,i,out)&&*out==r->reset->container->rows[i].item&&*out);return true;
}
static bool position(MarvelProductCharacterGridMove*r,const void*v,float p[2])
{
 const MarvelProductCharacterGridMoveOps*h=r->ops;
 STEP(POSITION,h->read_actual_position(h->ctx,r,v,p)&&isfinite(p[0])&&isfinite(p[1]));return true;
}
static bool next(MarvelProductCharacterGridMove*r,float x,float y,int*out)
{
 const MarvelProductCharacterGridMoveOps*h=r->ops;const void*from=NULL;
 STEP(SELECTED_ITEM,h->read_actual_selected_item(h->ctx,r,&from));
 if(!from){*out=0;return true;} /* literal original null SelectedItem branch */
 int old=-1,best=-1,wrap=-1;
 STEP(SELECTION_SECOND,h->read_actual_selection(h->ctx,r,&old)&&old>=0&&
    (size_t)old<r->reset->container->grid_count&&from==r->reset->container->rows[old].item);
 float at[2],best_dot=.5f,near=0.0f,min_dot=-.5f,far=0.0f;
 if(!position(r,from,at))return false;
 for(size_t i=0;;i++){
    size_t n=0;if(!count(r,&n))return false;if(i>=n)break;if(i==(size_t)old)continue;
    const void*v=NULL;bool disabled=false,hidden=false;
    if(!item(r,i,&v))return false;
    STEP(FLAGS,h->read_actual_disabled(h->ctx,r,v,&disabled));if(disabled)continue;
    STEP(FLAGS,h->read_actual_hidden(h->ctx,r,v,&hidden));if(hidden)continue;
    float pos[2];if(!position(r,v,pos))return false;
    float dx=pos[0]-at[0],dy=pos[1]-at[1];
    float len=(float)sqrt((double)(dx*dx+dy*dy)),limit=0.0f;
    if(!isfinite(len))return false;
    STEP(MAX_DISTANCE,h->read_actual_max_distance(h->ctx,r,&limit)&&isfinite(limit)&&limit>=0);
    if(len>limit)continue;
    /* FNA original LengthSquared then independent NormalizedOrZero
       float sum, Math.Sqrt(double), conv.r4 then reciprocal. */
    float sq=dx*dx+dy*dy;
    float nx=dx,ny=dy;
    if(dx!=0.0f||dy!=0.0f){float inv=1.0f/(float)sqrt((double)(dx*dx+dy*dy));nx*=inv;ny*=inv;}
    float dot=nx*x+ny*y;if(!isfinite(dot)||!isfinite(sq))return false;
    bool use=false;
    if(dot>best_dot){float limit_dot=0;
       STEP(DOT,h->read_actual_dot_restriction(h->ctx,r,&limit_dot)&&limit_dot==0.01f);
       if(dot>limit_dot)use=true;
    }else if(dot==best_dot&&sq<near)use=true;
    if(use){best_dot=dot;near=sq;best=(int)i;}
    use=false;
    if(dot<min_dot){float limit_dot=0;
       STEP(DOT,h->read_actual_dot_restriction(h->ctx,r,&limit_dot)&&limit_dot==0.01f);
       if(dot< -limit_dot)use=true;
    }else if(dot==min_dot&&sq>far)use=true;
    if(use){min_dot=dot;far=sq;wrap=(int)i;}
 }
 *out=best==-1?wrap:best;return true;
}
static bool move(MarvelProductCharacterGridMove*r,float x,float y)
{
 const MarvelProductCharacterGridMoveOps*h=r->ops;int candidate=-1;
 /* #14154..57 base Pressed call is literal ret (#14090..93). */
 STEP(SELECTION_FIRST,h->read_actual_selection(h->ctx,r,&r->old_selection));
 if(!next(r,x,y,&candidate))return false;
 if(candidate!=r->old_selection&&candidate>=0){
    const void*v=NULL;if(!item(r,(size_t)candidate,&v))return false;
    STEP(SET,h->set_actual_selection(h->ctx,r,candidate,v));
 }
 return true;
}
static bool tick(MarvelProductCharacterGridMove*r)
{
 const MarvelProductCharacterGridMoveOps*h=r->ops;uint64_t c=0,d=0;
 STEP(CONTROLLER,h->read_actual_controller(h->ctx,r,&c)&&c==r->panel->player->controller);
 STEP(CONTROLLER,h->read_actual_controller(h->ctx,r,&d)&&d==c);
 STEP(DIRECTION,h->read_actual_menu_move(h->ctx,r,c,d,true,false,r->direction)&&isfinite(r->direction[0])&&isfinite(r->direction[1]));
 /* #1753 source priority X then Y, actual PressedUp maps (0,-1). */
 float x=r->direction[0],y=r->direction[1];
 if(x>0){if(!move(r,1,0))return false;}else if(x<0){if(!move(r,-1,0))return false;}
 else if(y>0){if(!move(r,0,-1))return false;}else if(y<0){if(!move(r,0,1))return false;}
 STEP(CHANGED,h->read_actual_has_changed(h->ctx,r,&r->changed));
 if(r->changed){
    /* Original changed-only synchronous update/delegate/audio, provider
       must execute actual source occurrence or fail closed. */
    STEP(UPDATE,h->update_actual_changed(h->ctx,r));
 }
 return current(r);
}
#undef STEP
bool marvel_product_character_grid_move_tick(MarvelProductCharacterGridMove*r,MarvelProductCharacterPanelSource*p,uint64_t visit,float dt)
{
 if(!r||!r->prepared||r->failed||r->live||!p||!visit||visit<=r->last_visit||!isfinite(dt)||dt<0||
    !r->runtime||!r->runtime->outer||r->runtime->source_scan<=r->last_scan)return fail(r);
 r->panel=p;r->visit=visit;r->outer=r->runtime->outer->outer;r->scan=r->runtime->source_scan;r->dt=dt;
 r->old_selection=-1;r->changed=false;r->live=true;
 if(!current(r)||!tick(r))return fail(r);
 r->live=false;r->last_visit=visit;r->last_scan=r->scan;return true;
}
