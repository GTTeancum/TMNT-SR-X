#include "marvel_source_input_manager_init_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSet{unsigned n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{unsigned pos;};
struct MarvelSourceInputActionCollection{unsigned n;};
struct MarvelSourceInputActionEnumerator{unsigned n;};
struct MarvelSourceInputDirectionCollection{unsigned n;};
struct MarvelSourceInputDirectionEnumerator{unsigned n,pos;};
struct MarvelSourceDirectionAction{unsigned n;};
struct MarvelSourceDirectionScalarId{unsigned n;};
struct MarvelSourceScalarId{unsigned n;};
struct MarvelSourceDirectionActionNameArray{unsigned n;};
struct MarvelSourceInputSetName{unsigned n;};
struct MarvelSourceDirectionContextManager{int n;};
struct MarvelSourceScalarRepeatMap{unsigned n;};
struct MarvelSourceInputActionSetHandleValue{int n;};
struct MarvelSourceLogicalSteamInputHandle{unsigned n;};
struct MarvelSourceInputActionNameModifierMap{int n;};
struct MarvelSourceRecordedDirectionData{int n;};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSet sets[]={{0},{1}};
static const MarvelSourceInputActionSetList registry={1};
static const MarvelSourceInputActionCollection actions[]={{0},{1}};
static const MarvelSourceInputDirectionCollection dirs[]={{0},{1}};
static const MarvelSourceDirectionAction actors[]={{0},{1}};
static const MarvelSourceDirectionScalarId axis_ids[]={{0},{1}};
static const MarvelSourceScalarId scalar_ids[]={{0},{1}};
static const MarvelSourceDirectionActionNameArray arrays[]={{0},{1}};
static const MarvelSourceInputSetName names[]={{0},{1}},first={2};
static const MarvelSourceDirectionContextManager context={1};
static MarvelSourceScalarRepeatMap maps[]={{0},{1}};
static const MarvelSourceInputActionSetHandleValue handle={1};
static const MarvelSourceLogicalSteamInputHandle logical[]={{0},{1}};
static const MarvelSourceInputActionNameModifierMap modifiers={1};
static const MarvelSourceRecordedDirectionData recorded={1};
typedef struct F{
    unsigned depth,set_begins,set_disposes,set_currents,scalar_begins,scalar_disposes,dir_begins,dir_disposes,dir_current,active;
    unsigned name_reads[2][4],reserved,axis_writes,logical_calls,logical_stores,recorded_count;
    bool empty_registry,no_dirs,second_fail,bad_owner,action_open,dir_open,manager_route;
    MarvelSourceInputSetEnumerator enum_stack[3];
    MarvelSourceInputActionEnumerator ae;
    MarvelSourceInputDirectionEnumerator de;
    const MarvelSourceInputSetName *current[2];
    char order[8];unsigned order_n;
}F;
static bool read_registry(void*x,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**out){(void)x;assert(m==&manager);*out=&registry;return true;}
static bool begin_sets(void*x,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**out){F*f=x;assert(l==&registry&&f->depth<3);MarvelSourceInputSetEnumerator *e=&f->enum_stack[f->depth++];e->pos=0;*out=e;++f->set_begins;return true;}
static bool move_set(void*x,MarvelSourceInputSetEnumerator*e,bool*out){F*f=x;assert(f->depth&&e==&f->enum_stack[f->depth-1]);*out=!f->empty_registry&&e->pos<2;return true;}
static bool current_set(void*x,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**out){F*f=x;assert(f->depth&&e==&f->enum_stack[f->depth-1]&&e->pos<2);*out=&sets[e->pos++];++f->set_currents;return true;}
static bool dispose_sets(void*x,MarvelSourceInputSetEnumerator*e){F*f=x;assert(f->depth&&e==&f->enum_stack[f->depth-1]&&!f->action_open);if(f->manager_route&&f->depth==1)assert(!f->dir_open);--f->depth;++f->set_disposes;return true;}
static bool get_actions(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**out){(void)x;assert(s==&sets[s->n]);*out=&actions[s->n];return true;}
static bool begin_actions(void*x,const MarvelSourceInputActionCollection*a,MarvelSourceInputActionEnumerator**out){F*f=x;assert(a==&actions[a->n]&&!f->action_open);f->ae.n=a->n;f->action_open=true;++f->scalar_begins;*out=&f->ae;return true;}
static bool move_action(void*x,MarvelSourceInputActionEnumerator*e,bool*out){F*f=x;assert(f->action_open&&e==&f->ae);*out=false;return true;}
static bool dispose_actions(void*x,MarvelSourceInputActionEnumerator*e){F*f=x;assert(f->action_open&&e==&f->ae);f->action_open=false;++f->scalar_disposes;return true;}
static bool get_dirs(void*x,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**out){(void)x;assert(s==&sets[s->n]);*out=&dirs[s->n];return true;}
static bool begin_dirs(void*x,const MarvelSourceInputDirectionCollection*d,MarvelSourceInputDirectionEnumerator**out){F*f=x;assert(!f->dir_open&&d==&dirs[d->n]);f->de.n=d->n;f->de.pos=0;f->dir_open=true;++f->dir_begins;*out=&f->de;return true;}
static bool move_dir(void*x,MarvelSourceInputDirectionEnumerator*e,bool*out){F*f=x;assert(f->dir_open&&e==&f->de);*out=!f->no_dirs&&e->pos==0;return true;}
static bool current_dir(void*x,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**out){F*f=x;assert(e==&f->de&&f->dir_open&&e->pos==0);++e->pos;f->active=e->n;*out=&actors[f->active];++f->dir_current;f->order[f->order_n++]=(char)('0'+f->active);return true;}
static bool dispose_dirs(void*x,MarvelSourceInputDirectionEnumerator*e){F*f=x;assert(e==&f->de&&f->dir_open);f->dir_open=false;++f->dir_disposes;return true;}
static bool read_names(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceDirectionActionNameArray**out){F*f=x;assert(f->dir_open&&a==&actors[f->active]);*out=&arrays[f->active];return true;}
static bool get_name(void*x,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName**out){F*f=x;assert(a==&arrays[f->active]&&i>=0&&i<4);unsigned k=f->name_reads[f->active][i]++;*out=i==0?(k?&names[f->active]:&first):0;return true;}
static bool reserve_axis(void*x,const MarvelSourceDirectionScalarId**out){F*f=x;++f->reserved;*out=&axis_ids[f->active];return true;}
static bool qualify_axis(void*x,const MarvelSourceDirectionScalarId*i,const MarvelSourceScalarId**out){F*f=x;assert(i==&axis_ids[f->active]);*out=&scalar_ids[f->active];return true;}
static void idcheck(F*f,const MarvelSourceScalarId*i){assert(i==&scalar_ids[f->active]);}
static bool convert(void*x,uint64_t n,const MarvelSourceInputActionSetHandleValue**out){(void)x;assert(n==0);*out=&handle;return true;}
static bool store_handle(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputActionSetHandleValue*h){F*f=x;idcheck(f,i);assert(h==&handle);return true;}
static bool new_map(void*x,MarvelSourceScalarRepeatMap**out){F*f=x;*out=&maps[f->active];return true;}
static bool store_map(void*x,const MarvelSourceScalarId*i,MarvelSourceScalarRepeatMap*m){F*f=x;idcheck(f,i);assert(m==&maps[f->active]);return true;}
static bool obj(void*x,const MarvelSourceScalarId*i){F*f=x;idcheck(f,i);return true;}
static bool write_id(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName*n){F*f=x;idcheck(f,i);assert(n==&names[f->active]);f->current[f->active]=n;return true;}
static bool read_id(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**out){F*f=x;idcheck(f,i);*out=f->current[f->active];return true;}
static bool raise(void*x,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*out){F*f=x;idcheck(f,i);assert(p<=MARVEL_SOURCE_INPUT_PROPERTY_SET);*out=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return true;}
static bool body(void*x,const MarvelSourceScalarId*i,MarvelSourceInputSetIdBody*out){F*f=x;idcheck(f,i);*out=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;return true;}
static bool singleton(void*x,const MarvelSourceInputActionManager**out){(void)x;*out=&manager;return true;}
static bool cast(void*x,const MarvelSourceScalarId*i){F*f=x;idcheck(f,i);return true;}
static bool write_action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction*a){F*f=x;idcheck(f,i);assert(!a);return true;}
static bool read_action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**out){F*f=x;idcheck(f,i);*out=0;return true;}
static bool write_set(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*s){F*f=x;idcheck(f,i);assert(!s);return true;}
static bool read_logical(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;idcheck(f,i);++f->logical_calls;*out=0;return !(f->active==1&&f->second_fail);}
static bool empty(void*x,const MarvelSourceScalarId*i,bool*out){F*f=x;idcheck(f,i);*out=false;return true;}
static bool lower(void*x,const MarvelSourceInputSetName*n,const MarvelSourceInputSetName**out){F*f=x;assert(n==&names[f->active]);*out=n;return true;}
static bool read_mods(void*x,const MarvelSourceInputActionNameModifierMap**out){(void)x;*out=&modifiers;return true;}
static bool has_mod(void*x,const MarvelSourceInputActionNameModifierMap*m,const MarvelSourceInputSetName*n,bool*out){F*f=x;assert(m==&modifiers&&n==&names[f->active]);*out=false;return true;}
static bool reserve_logical(void*x,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;*out=&logical[f->active];return true;}
static bool logical_obj(void*x,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;assert(h==&logical[f->active]);return true;}
static bool logical_name(void*x,const MarvelSourceLogicalSteamInputHandle*h,const MarvelSourceInputSetName*n){F*f=x;assert(h==&logical[f->active]&&n==&names[f->active]);return true;}
static bool logical_source(void*x,const MarvelSourceLogicalSteamInputHandle*h,int32_t source){F*f=x;assert(h==&logical[f->active]&&source==3);return true;}
static bool write_logical(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;idcheck(f,i);assert(h==&logical[f->active]);++f->logical_stores;return true;}
static bool write_axis(void*x,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis p,const MarvelSourceDirectionScalarId*i){F*f=x;assert(a==&actors[f->active]&&p==MARVEL_SOURCE_DIRECTION_UP&&i==&axis_ids[f->active]);++f->axis_writes;return true;}
static bool get_context(void*x,const MarvelSourceDirectionContextManager**out){(void)x;*out=&context;return true;}
static bool get_editor(void*x,const MarvelSourceDirectionContextManager*c,bool*out){(void)x;assert(c==&context);*out=false;return true;}
static bool resolve(void*x,const MarvelSourceDirectionAction*a,MarvelSourceDirectionActionInitBody*out){F*f=x;assert(a==&actors[f->active]);*out=f->active?MARVEL_SOURCE_DIRECTION_ACTION_INIT_RECORDED:MARVEL_SOURCE_DIRECTION_ACTION_INIT_BASE;return true;}
static bool construct_recorded(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceRecordedDirectionData**out){F*f=x;assert(a==&actors[1]&&f->axis_writes==2);*out=&recorded;return true;}
static bool write_recorded(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceRecordedDirectionData*r){F*f=x;assert(a==&actors[1]&&r==&recorded);++f->recorded_count;return true;}
static unsigned checks;
static void run(F f,bool manager_route,bool expected,unsigned set_begins,unsigned scalar_begins,unsigned dir_begins,unsigned visited,unsigned writes,unsigned logical_stores,unsigned recorded_count,const char *order){
    f.manager_route=manager_route;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_action;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.read_action_sets=read_registry;owner.begin_sets=begin_sets;owner.move_next_set=move_set;owner.current_set=current_set;owner.dispose_sets=dispose_sets;owner.get_actions=get_actions;owner.begin_actions=begin_actions;owner.move_next_action=move_action;owner.dispose_actions=dispose_actions;
    MarvelSourceInputActionLookupOps q={0};q.actionset=&owner;q.read_id_name=read_id;q.get_directions=get_dirs;q.begin_directions=begin_dirs;q.move_next_direction=move_dir;q.current_direction=current_dir;q.dispose_directions=dispose_dirs;
    MarvelSourceInputIdBindingOps b={&q,write_id,raise,0,body,singleton,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps sc={&b,new_map,store_map,obj,0};
    MarvelSourceInputActionIdCtorOps ic={&sc,convert,store_handle,0};
    MarvelSourceLogicalSteamInputHandleOps h={&owner,logical_obj,lower,0,logical_name,0,logical_source};
    MarvelSourceScalarLogicalHandleUpdateOps u={&b,&h,read_logical,empty,0,0,read_mods,has_mod,0,0,0,reserve_logical,write_logical};
    MarvelSourceInputDirectionOps d={0};d.ctx=&f;
    MarvelSourceDirectionActionSetBindingOps bind={&d,&b,0,0,qualify_axis};
    MarvelSourceDirectionInitOps direction={&bind,read_names,get_name,0,0,write_axis,get_context,get_editor,0,0,resolve,construct_recorded,write_recorded};
    MarvelSourceBaseInputActionCtorOps bc={0};bc.owner=&owner;
    MarvelSourceDirectionActionCtorOps ac={&direction,&bc,0,0,0,0};
    MarvelSourceDirectionActionIdCompositionOps composition={&ac,&ic,&u,reserve_axis};
    MarvelSourceInputActionInitOps init={&q,0};
    if(f.bad_owner)bind.scalar_binding=0;
    MarvelSourceInputManagerInitCompositionOps m={&init,&composition};
    bool ok=manager_route?marvel_source_input_action_manager_init_composed(&m,&manager):marvel_source_input_action_set_init_composed(&m,&sets[0]);
    assert(ok==expected&&f.depth==0&&!f.action_open&&!f.dir_open&&f.set_begins==set_begins&&f.set_disposes==set_begins&&f.scalar_begins==scalar_begins&&f.scalar_disposes==scalar_begins&&f.dir_begins==dir_begins&&f.dir_disposes==dir_begins&&f.dir_current==visited&&f.axis_writes==writes&&f.logical_stores==logical_stores&&f.recorded_count==recorded_count&&f.reserved==visited&&!strcmp(f.order,order));
    ++checks;
}
int main(void){
    F f={0};run(f,true,true,5,8,2,2,2,2,1,"01");
    run(f,false,true,2,4,1,1,1,1,0,"0");
    f.second_fail=true;run(f,true,false,5,8,2,2,1,1,0,"01");f.second_fail=false;
    f.empty_registry=true;run(f,true,true,1,0,0,0,0,0,0,"");f.empty_registry=false;
    f.no_dirs=true;run(f,true,true,1,0,2,0,0,0,0,"");f.no_dirs=false;
    f.bad_owner=true;run(f,true,false,0,0,0,0,0,0,0,"");
    printf("PASS %u direct original InputActionManager Init composition checks\n",checks);
}
