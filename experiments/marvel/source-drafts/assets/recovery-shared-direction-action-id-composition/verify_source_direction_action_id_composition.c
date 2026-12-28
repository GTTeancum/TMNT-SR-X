#include "marvel_source_direction_action_id_composition.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceDirectionAction{int n;};
struct MarvelSourceDirectionScalarId{unsigned n;};
struct MarvelSourceScalarId{unsigned n;};
struct MarvelSourceDirectionActionNameArray{unsigned n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceDirectionContextManager{int n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
struct MarvelSourceScalarRepeatMap{unsigned n;};
struct MarvelSourceInputActionSetHandleValue{int n;};
struct MarvelSourceLogicalSteamInputHandle{unsigned n;};
struct MarvelSourceInputActionNameModifierMap{int n;};
struct MarvelSourceBaseInputAction{int n;};
struct MarvelSourceInputActionLocId{int n;};
struct MarvelSourceRecordedDirectionData{int n;};
static const MarvelSourceDirectionAction action={1};
static const MarvelSourceDirectionScalarId axis_ids[]={{0},{1},{2},{3}};
static const MarvelSourceScalarId scalar_ids[]={{0},{1},{2},{3}};
static const MarvelSourceDirectionActionNameArray arrays[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9},{10},{11}};
static const MarvelSourceInputSetName empty={0},names[]={{1},{2},{3},{4}};
static const MarvelSourceDirectionContextManager context={1};
static const MarvelSourceInputActionManager manager={1};
static const MarvelSourceInputActionSetList registry={1};
static MarvelSourceInputSetEnumerator enumerator={1};
static MarvelSourceScalarRepeatMap maps[]={{0},{1},{2},{3}};
static const MarvelSourceInputActionSetHandleValue handle={1};
static const MarvelSourceLogicalSteamInputHandle logical[]={{0},{1},{2},{3}};
static const MarvelSourceInputActionNameModifierMap mods={1};
static const MarvelSourceBaseInputAction base={1};
static const MarvelSourceInputActionLocId loc={1};
static const MarvelSourceRecordedDirectionData recorded={1};
static const MarvelSourceDirectionAxis order[]={MARVEL_SOURCE_DIRECTION_UP,MARVEL_SOURCE_DIRECTION_DOWN,MARVEL_SOURCE_DIRECTION_LEFT,MARVEL_SOURCE_DIRECTION_RIGHT};
typedef struct F{
    unsigned idx,reserved,axis_writes,arrays_read,name_reads[4],array_items,base_steps,handle_converts,repeat_maps,field_writes,logical_calls,logical_children,recorded_ctor,recorded_store;
    bool ctor_mode,editor,serializing,recordable,fail_owner,array_written;
    int fail_axis;
    const MarvelSourceInputSetName *current[4];
    const MarvelSourceDirectionActionNameArray *last_array;
    const MarvelSourceDirectionScalarId *published[4];
}F;
static void checkid(F*f,const MarvelSourceScalarId*i){assert(i==&scalar_ids[f->idx]);}
static bool reserve(void*x,const MarvelSourceDirectionScalarId**out){F*f=x;if(f->ctor_mode)f->idx=f->reserved;assert(f->idx<4);++f->reserved;*out=&axis_ids[f->idx];return true;}
static bool qualify(void*x,const MarvelSourceDirectionScalarId*i,const MarvelSourceScalarId**out){F*f=x;assert(i==&axis_ids[f->idx]);*out=&scalar_ids[f->idx];return true;}
static bool convert(void*x,uint64_t n,const MarvelSourceInputActionSetHandleValue**out){F*f=x;assert(n==0);++f->handle_converts;*out=&handle;return true;}
static bool handle_store(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputActionSetHandleValue*h){F*f=x;checkid(f,i);assert(h==&handle);return true;}
static bool map_ctor(void*x,MarvelSourceScalarRepeatMap**out){F*f=x;*out=&maps[f->idx];return true;}
static bool map_store(void*x,const MarvelSourceScalarId*i,MarvelSourceScalarRepeatMap*m){F*f=x;checkid(f,i);assert(m==&maps[f->idx]);++f->repeat_maps;return true;}
static bool id_object(void*x,const MarvelSourceScalarId*i){F*f=x;checkid(f,i);return true;}
static bool default_body(void*x,const MarvelSourceScalarId*i,MarvelSourceInputDefaultStringBody*out){F*f=x;checkid(f,i);*out=MARVEL_SOURCE_INPUT_DEFAULT_COLLECTION_STRING;return true;}
static bool empty_string(void*x,const MarvelSourceInputSetName**out){(void)x;*out=&empty;return true;}
static bool id_write(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName*n){F*f=x;checkid(f,i);f->current[f->idx]=n;++f->field_writes;return true;}
static bool id_read(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**out){F*f=x;checkid(f,i);*out=f->current[f->idx];return true;}
static bool raise(void*x,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*out){F*f=x;checkid(f,i);assert(p<=MARVEL_SOURCE_INPUT_PROPERTY_SET);*out=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return true;}
static bool set_body(void*x,const MarvelSourceScalarId*i,MarvelSourceInputSetIdBody*out){F*f=x;checkid(f,i);*out=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;return true;}
static bool get_manager(void*x,const MarvelSourceInputActionManager**out){(void)x;*out=&manager;return true;}
static bool cast(void*x,const MarvelSourceScalarId*i){F*f=x;checkid(f,i);return true;}
static bool read_registry(void*x,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**out){(void)x;assert(m==&manager);*out=&registry;return true;}
static bool begin(void*x,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**out){(void)x;assert(l==&registry);*out=&enumerator;return true;}
static bool move(void*x,MarvelSourceInputSetEnumerator*e,bool*out){(void)x;assert(e==&enumerator);*out=false;return true;}
static bool dispose(void*x,MarvelSourceInputSetEnumerator*e){(void)x;assert(e==&enumerator);return true;}
static bool write_action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction*a){F*f=x;checkid(f,i);assert(!a);return true;}
static bool read_action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**out){F*f=x;checkid(f,i);*out=0;return true;}
static bool write_set(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*a){F*f=x;checkid(f,i);assert(!a);return true;}
static bool read_logical(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;checkid(f,i);++f->logical_calls;if(f->fail_axis==(int)f->idx)return false;*out=0;return true;}
static bool isempty(void*x,const MarvelSourceScalarId*i,bool*out){F*f=x;checkid(f,i);*out=f->current[f->idx]==&empty;return true;}
static bool lower(void*x,const MarvelSourceInputSetName*n,const MarvelSourceInputSetName**out){F*f=x;assert(n==f->current[f->idx]&&n!=&empty);*out=n;return true;}
static bool read_mods(void*x,const MarvelSourceInputActionNameModifierMap**out){(void)x;*out=&mods;return true;}
static bool has_mod(void*x,const MarvelSourceInputActionNameModifierMap*m,const MarvelSourceInputSetName*n,bool*out){F*f=x;assert(m==&mods&&n==f->current[f->idx]);*out=false;return true;}
static bool reserve_logical(void*x,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;*out=&logical[f->idx];return true;}
static bool logical_object(void*x,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;assert(h==&logical[f->idx]);return true;}
static bool logical_name(void*x,const MarvelSourceLogicalSteamInputHandle*h,const MarvelSourceInputSetName*n){F*f=x;assert(h==&logical[f->idx]&&n==f->current[f->idx]);return true;}
static bool logical_source(void*x,const MarvelSourceLogicalSteamInputHandle*h,int32_t source){F*f=x;assert(h==&logical[f->idx]&&source==3);return true;}
static bool store_logical(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;checkid(f,i);assert(h==&logical[f->idx]);++f->logical_children;return true;}
static bool axis_write(void*x,const MarvelSourceDirectionAction*a,MarvelSourceDirectionAxis p,const MarvelSourceDirectionScalarId*i){F*f=x;assert(a==&action&&p==order[f->idx]&&i==&axis_ids[f->idx]&&f->current[f->idx]);f->published[f->idx]=i;++f->axis_writes;return true;}
static bool read_names(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceDirectionActionNameArray**out){F*f=x;assert(a==&action&&f->arrays_read<12);*out=f->last_array=&arrays[f->arrays_read++];return true;}
static bool get_item(void*x,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName**out){
    F*f=x;assert(a==f->last_array&&i>=0&&i<4&&f->name_reads[i]<2);f->idx=(unsigned)i;
    unsigned call=f->name_reads[i]++; /* Up reread actual second String, Down null skips, Left reread null, Right both name3. */
    *out=i==0?(call?&names[1]:&names[0]):i==1?0:i==2?(call?0:&names[2]):&names[3];return true;
}
static bool ctx(void*x,const MarvelSourceDirectionContextManager**out){(void)x;*out=&context;return true;}
static bool editor(void*x,const MarvelSourceDirectionContextManager*c,bool*out){F*f=x;assert(c==&context);*out=f->editor;return true;}
static bool serializing(void*x,const MarvelSourceInputActionManager*m,bool*out){F*f=x;assert(m==&manager);*out=f->serializing;return true;}
static bool qualify_base(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceBaseInputAction**out){F*f=x;assert(a==&action&&f->axis_writes==4&&f->base_steps==0);++f->base_steps;*out=&base;return true;}
static bool loc_ctor(void*x,const MarvelSourceInputActionLocId**out){F*f=x;assert(f->base_steps++==1);*out=&loc;return true;}
static bool loc_store(void*x,const MarvelSourceBaseInputAction*b,const MarvelSourceInputActionLocId*l){F*f=x;assert(b==&base&&l==&loc&&f->base_steps++==2);return true;}
static bool base_ctor(void*x,const MarvelSourceBaseInputAction*b){F*f=x;assert(b==&base&&f->base_steps++==3);return true;}
static bool new_names(void*x,int32_t n,const MarvelSourceDirectionActionNameArray**out){F*f=x;assert(n==4&&f->base_steps==4);*out=&arrays[0];return true;}
static bool write_names(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceDirectionActionNameArray*p){F*f=x;assert(a==&action&&p==&arrays[0]);f->array_written=true;return true;}
static bool write_item(void*x,const MarvelSourceDirectionActionNameArray*a,int32_t i,const MarvelSourceInputSetName*n){F*f=x;assert(a==f->last_array&&i==(int32_t)f->array_items&&n==&empty);++f->array_items;return true;}
static bool resolve(void*x,const MarvelSourceDirectionAction*a,MarvelSourceDirectionActionInitBody*out){F*f=x;assert(a==&action);*out=f->recordable?MARVEL_SOURCE_DIRECTION_ACTION_INIT_RECORDED:MARVEL_SOURCE_DIRECTION_ACTION_INIT_BASE;return true;}
static bool record_ctor(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceRecordedDirectionData**out){F*f=x;assert(a==&action&&f->axis_writes==3);++f->recorded_ctor;*out=&recorded;return true;}
static bool record_store(void*x,const MarvelSourceDirectionAction*a,const MarvelSourceRecordedDirectionData*r){F*f=x;assert(a==&action&&r==&recorded);++f->recorded_store;return true;}
static unsigned checks;
static void run(F f,int route,bool expected,unsigned reserved,unsigned writes,unsigned logical_calls,unsigned children,unsigned recorded_count){
    f.ctor_mode=route<=1;
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_action;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.read_action_sets=read_registry;owner.begin_sets=begin;owner.move_next_set=move;owner.dispose_sets=dispose;
    MarvelSourceInputActionLookupOps q={0};q.actionset=&owner;q.read_id_name=id_read;
    MarvelSourceInputIdBindingOps b={&q,id_write,raise,empty_string,set_body,get_manager,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps sc={&b,map_ctor,map_store,id_object,default_body};
    MarvelSourceInputActionIdCtorOps ic={&sc,convert,handle_store,0};
    MarvelSourceLogicalSteamInputHandleOps h={&owner,logical_object,lower,0,logical_name,0,logical_source};
    MarvelSourceScalarLogicalHandleUpdateOps u={&b,&h,read_logical,isempty,0,0,read_mods,has_mod,0,0,0,reserve_logical,store_logical};
    MarvelSourceInputDirectionOps d={0};d.ctx=&f;
    MarvelSourceDirectionActionSetBindingOps bind={&d,&b,0,0,qualify};
    MarvelSourceDirectionInitOps init={&bind,read_names,get_item,write_item,0,axis_write,ctx,editor,serializing,0,resolve,record_ctor,record_store};
    MarvelSourceBaseInputActionCtorOps base_ops={&owner,loc_ctor,loc_store,base_ctor,0};
    MarvelSourceDirectionActionCtorOps action_ops={&init,&base_ops,0,qualify_base,new_names,write_names};
    MarvelSourceDirectionActionIdCompositionOps o={&action_ops,&ic,&u,reserve};
    if(f.fail_owner)sc.binding=0;
    bool ok=route==0?marvel_source_direction_action_ctor_composed(&o,&action):
        route==1?marvel_source_recordable_direction_action_ctor_composed(&o,&action):
        route==2?marvel_source_direction_action_init_actions_composed(&o,&action):
        route==3?marvel_source_direction_action_virtual_init_composed(&o,&action):
                 marvel_source_direction_action_set_actions_composed(&o,&action,&arrays[0]);
    assert(ok==expected&&f.reserved==reserved&&f.axis_writes==writes&&f.logical_calls==logical_calls&&f.logical_children==children&&f.recorded_ctor==recorded_count&&f.recorded_store==recorded_count);
    if(expected&&route<=1){assert(f.base_steps==4&&f.handle_converts==4&&f.repeat_maps==4&&f.current[0]==&empty&&f.current[3]==&empty);assert(f.array_written==f.editor&&f.array_items==(f.editor?4u:0u));}
    if(expected&&route>=2&&writes==3){assert(f.name_reads[0]==2&&f.name_reads[1]==1&&f.name_reads[2]==2&&f.name_reads[3]==2);assert(f.current[0]==&names[1]&&f.current[1]==0&&f.current[2]==&empty&&f.current[3]==&names[3]);}
    ++checks;
}
int main(void){
    F f={0};f.fail_axis=-1;run(f,0,true,4,4,0,0,0);run(f,1,true,4,4,0,0,0);
    f.editor=true;run(f,0,true,4,4,0,0,0);f.editor=false;
    run(f,2,true,3,3,3,2,0);run(f,3,true,3,3,3,2,0);
    f.recordable=true;run(f,3,true,3,3,3,2,1);f.recordable=false;
    run(f,4,true,0,0,0,0,0);
    f.editor=true;f.serializing=true;run(f,4,true,3,3,3,2,0);f.editor=false;f.serializing=false;
    f.fail_axis=2;run(f,2,false,2,1,2,1,0);
    f.fail_axis=-1;f.fail_owner=true;run(f,0,false,0,0,0,0,0);
    printf("PASS %u direct original direction action ID composition checks\n",checks);
}
