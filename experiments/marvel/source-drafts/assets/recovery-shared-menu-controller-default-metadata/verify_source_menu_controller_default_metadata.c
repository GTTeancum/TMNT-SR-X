#include "marvel_source_menu_controller_default_metadata.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarController{int n;};
struct MarvelSourceInputSetName{unsigned n;};
struct MarvelSourceDirectionId{unsigned n;};
struct MarvelSourceScalarId{unsigned n;};
struct MarvelSourceScalarRepeatMap{unsigned n;};
struct MarvelSourceInputActionSetHandleValue{unsigned n;};
struct MarvelSourceInputActionManager{int n;};
struct MarvelSourceInputActionSetList{int n;};
struct MarvelSourceInputSetEnumerator{int n;};
struct MarvelSourceLogicalSteamInputHandle{unsigned n;};
struct MarvelSourceInputActionNameModifierMap{int n;};
static const MarvelSourceScalarController ctrl={1},replacement={2};
static const MarvelSourceInputSetName names[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9},{10},{11},{12},{13},{14}};
static const MarvelSourceInputSetName menu_name={99};
static const MarvelSourceDirectionId dirs[]={{0},{1}};
static const MarvelSourceScalarId ids[]={{2},{3},{4},{5},{6},{7},{8},{9},{10},{11},{12},{13},{14}};
static MarvelSourceScalarRepeatMap maps[]={{2},{3},{4},{5},{6},{7},{8},{9},{10},{11},{12},{13},{14}};
static const MarvelSourceInputActionSetHandleValue handle={1};
static const MarvelSourceInputActionManager mgr={1};
static const MarvelSourceInputActionSetList list={1};
static MarvelSourceInputSetEnumerator en={1};
static const MarvelSourceLogicalSteamInputHandle children[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9},{10},{11},{12},{13},{14}};
static const MarvelSourceInputActionNameModifierMap mods={1};
typedef struct F {
    unsigned index,published,reserved,zeros,child_stores,total_child_stores,scalar_name_writes,dir_name_writes,set_stores,action_stores,map_stores,conversions,logical_calls,lower_calls;
    int fail_index;
    char fail_step,trace[160];
    unsigned trace_n;
    const MarvelSourceInputSetName *name;
    bool existing,reread_null,final_null,replace,qualify_fail,ctor_fail; unsigned static_reads,controller_reserves,controller_writes,ctor_calls,qualified; const MarvelSourceScalarController *stored,*reset_target;
} F;
static bool step(F*f,char ch){assert(f->trace_n+1<sizeof f->trace);f->trace[f->trace_n++]=ch;return f->fail_index!=(int)f->index||f->fail_step!=ch;}
static bool literal(void*x,MarvelSourceMenuResetIdLiteral l,const MarvelSourceInputSetName**out){F*f=x;assert((unsigned)l==f->published&&f->published<15);f->index=(unsigned)l;f->trace_n=0;memset(f->trace,0,sizeof f->trace);f->zeros=f->child_stores=f->lower_calls=0;f->name=0;if(!step(f,'L'))return false;*out=&names[l];return true;}
static bool reserve_dir(void*x,const MarvelSourceDirectionId**out){F*f=x;assert(f->index<2);if(!step(f,'D'))return false;++f->reserved;*out=&dirs[f->index];return true;}
static bool reserve_scalar(void*x,const MarvelSourceScalarId**out){F*f=x;assert(f->index>=2);if(!step(f,'S'))return false;++f->reserved;*out=&ids[f->index-2];return true;}
static void dir_id(F*f,const MarvelSourceDirectionId*i){assert(f->index<2&&i==&dirs[f->index]);}
static void scalar_id(F*f,const MarvelSourceScalarId*i){assert(f->index>=2&&i==&ids[f->index-2]);}
static bool zero(void*x,MarvelSourceDirectionVector*out){F*f=x;if(!step(f,'z'))return false;++f->zeros;out->x=out->y=0;return true;}
static bool previous(void*x,const MarvelSourceDirectionId*i,MarvelSourceDirectionVector v){F*f=x;dir_id(f,i);assert(f->zeros==1&&v.x==0&&v.y==0);return step(f,'p');}
static bool current(void*x,const MarvelSourceDirectionId*i,MarvelSourceDirectionVector v){F*f=x;dir_id(f,i);assert(f->zeros==2&&v.x==0&&v.y==0);return step(f,'c');}
static bool deadzone(void*x,const MarvelSourceDirectionId*i,float v){F*f=x;dir_id(f,i);assert(v==-1.0f);return step(f,'d');}
static bool dir_object(void*x,const MarvelSourceDirectionId*i){F*f=x;dir_id(f,i);return step(f,'O');}
static bool dir_name(void*x,const MarvelSourceDirectionId*i,const MarvelSourceInputSetName*n){F*f=x;dir_id(f,i);assert(n==&names[f->index]);if(!step(f,'W'))return false;f->name=n;++f->dir_name_writes;return true;}
static bool dir_read(void*x,const MarvelSourceDirectionId*i,const MarvelSourceInputSetName**out){F*f=x;dir_id(f,i);*out=f->name;return step(f,'G');}
static bool dir_raise(void*x,const MarvelSourceDirectionId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*out){F*f=x;dir_id(f,i);assert(p==MARVEL_SOURCE_INPUT_PROPERTY_ID||p==MARVEL_SOURCE_INPUT_PROPERTY_IS_EMPTY);*out=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return step(f,'P');}
static bool dir_body(void*x,const MarvelSourceDirectionId*i,MarvelSourceInputSetIdBody*out){F*f=x;dir_id(f,i);*out=MARVEL_SOURCE_INPUT_SET_ID_COLLECTION_STRING;return step(f,'V');}
static bool singleton(void*x,const MarvelSourceInputActionManager**out){F*f=x;*out=&mgr;return step(f,'M');}
static bool registry(void*x,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**out){F*f=x;assert(m==&mgr);*out=&list;return step(f,'r');}
static bool begin(void*x,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**out){F*f=x;assert(l==&list);*out=&en;return step(f,'b');}
static bool next(void*x,MarvelSourceInputSetEnumerator*e,bool*out){F*f=x;assert(e==&en);*out=false;return step(f,'q');}
static bool dispose(void*x,MarvelSourceInputSetEnumerator*e){F*f=x;assert(e==&en);return step(f,'e');}
static bool dir_action(void*x,const MarvelSourceDirectionId*i,const MarvelSourceDirectionAction*a){F*f=x;dir_id(f,i);assert(!a);if(!step(f,'A'))return false;++f->action_stores;return true;}
static bool convert(void*x,uint64_t n,const MarvelSourceInputActionSetHandleValue**out){F*f=x;assert(n==0);if(!step(f,'h'))return false;++f->conversions;*out=&handle;return true;}
static bool write_handle(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputActionSetHandleValue*h){F*f=x;scalar_id(f,i);assert(h==&handle);return step(f,'H');}
static bool new_map(void*x,MarvelSourceScalarRepeatMap**out){F*f=x;assert(f->index>=2);*out=&maps[f->index-2];return step(f,'t');}
static bool write_map(void*x,const MarvelSourceScalarId*i,MarvelSourceScalarRepeatMap*m){F*f=x;scalar_id(f,i);assert(m==&maps[f->index-2]);if(!step(f,'T'))return false;++f->map_stores;return true;}
static bool scalar_object(void*x,const MarvelSourceScalarId*i){F*f=x;scalar_id(f,i);return step(f,'O');}
static bool scalar_name(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName*n){F*f=x;scalar_id(f,i);assert(n==&names[f->index]);if(!step(f,'W'))return false;f->name=n;++f->scalar_name_writes;return true;}
static bool scalar_read(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**out){F*f=x;scalar_id(f,i);*out=f->name;return step(f,'G');}
static bool scalar_raise(void*x,const MarvelSourceScalarId*i,MarvelSourceInputIdProperty p,MarvelSourceInputRaiseBody*out){F*f=x;scalar_id(f,i);assert(p<=MARVEL_SOURCE_INPUT_PROPERTY_SET);*out=MARVEL_SOURCE_INPUT_RAISE_COLLECTION_STRING;return step(f,'P');}
static bool scalar_body(void*x,const MarvelSourceScalarId*i,MarvelSourceInputSetIdBody*out){F*f=x;scalar_id(f,i);*out=MARVEL_SOURCE_INPUT_SET_ID_ACTION_BASE;return step(f,'V');}
static bool cast(void*x,const MarvelSourceScalarId*i){F*f=x;scalar_id(f,i);return step(f,'K');}
static bool write_action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction*a){F*f=x;scalar_id(f,i);assert(!a);if(!step(f,'A'))return false;++f->action_stores;return true;}
static bool read_action(void*x,const MarvelSourceScalarId*i,const MarvelSourceScalarAction**out){F*f=x;scalar_id(f,i);*out=0;return step(f,'J');}
static bool write_set(void*x,const MarvelSourceScalarId*i,const MarvelSourceInputActionSet*a){F*f=x;scalar_id(f,i);assert(!a);if(!step(f,'B'))return false;++f->set_stores;return true;}
static bool empty(void*x,const MarvelSourceScalarId*i,bool*out){F*f=x;scalar_id(f,i);assert(f->name==&names[f->index]);*out=false;return step(f,'E');}
static bool read_logical(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;scalar_id(f,i);if(!step(f,'U'))return false;++f->logical_calls;*out=0;return true;}
static bool read_mods(void*x,const MarvelSourceInputActionNameModifierMap**out){F*f=x;*out=&mods;return step(f,'m');}
static bool contains(void*x,const MarvelSourceInputActionNameModifierMap*m,const MarvelSourceInputSetName*n,bool*out){F*f=x;assert(m==&mods&&n==&names[f->index]);*out=false;return step(f,'C');}
static bool new_child(void*x,const MarvelSourceLogicalSteamInputHandle**out){F*f=x;*out=&children[f->index];return step(f,'R');}
static bool child_object(void*x,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;assert(h==&children[f->index]);return step(f,'o');}
static bool lower(void*x,const MarvelSourceInputSetName*n,const MarvelSourceInputSetName**out){F*f=x;assert(n==&names[f->index]);if(!step(f,'l'))return false;++f->lower_calls;*out=n;return true;}
static bool child_name(void*x,const MarvelSourceLogicalSteamInputHandle*h,const MarvelSourceInputSetName*n){F*f=x;assert(h==&children[f->index]&&n==&names[f->index]);return step(f,'n');}
static bool child_source(void*x,const MarvelSourceLogicalSteamInputHandle*h,int32_t src){F*f=x;assert(h==&children[f->index]&&src==3);return step(f,'s');}
static bool child_store(F*f,const MarvelSourceLogicalSteamInputHandle*h){assert(h==&children[f->index]&&f->lower_calls==(f->index<2?1u:2u));if(!step(f,'X'))return false;++f->child_stores;++f->total_child_stores;return true;}
static bool dir_child(void*x,const MarvelSourceDirectionId*i,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;dir_id(f,i);return child_store(f,h);}
static bool scalar_child(void*x,const MarvelSourceScalarId*i,const MarvelSourceLogicalSteamInputHandle*h){F*f=x;scalar_id(f,i);return child_store(f,h);}
static bool publish_direction(void*x,const MarvelSourceScalarController*c,MarvelSourceMenuDirectionIdField field,const MarvelSourceDirectionId*i){F*f=x;assert(c==f->reset_target&&(unsigned)field==f->index&&f->child_stores==1&&f->published==f->index);dir_id(f,i);if(!step(f,'!'))return false;++f->published;return true;}
static bool publish_scalar(void*x,const MarvelSourceScalarController*c,MarvelSourceMenuScalarIdField field,const MarvelSourceScalarId*i){F*f=x;assert(c==f->reset_target&&(unsigned)field==f->index-2&&f->child_stores==1&&f->published==f->index);scalar_id(f,i);if(!step(f,'!'))return false;++f->published;return true;}

static bool static_read(void*x,const MarvelSourceScalarController**out){
    F*f=x;++f->static_reads;
    if(f->existing){*out=f->static_reads==1?&ctrl:f->final_null?0:&replacement;return true;}
    if(f->static_reads==1)*out=0;
    else if(f->static_reads==2){*out=f->reread_null?0:f->replace?&replacement:f->stored;f->reset_target=*out;}
    else *out=f->final_null?0:&replacement;
    return true;
}
static bool reserve_controller(void*x,const MarvelSourceScalarController**out){F*f=x;++f->controller_reserves;*out=&ctrl;return true;}
static bool write_controller(void*x,const MarvelSourceScalarController*c){F*f=x;assert(c==&ctrl&&f->ctor_calls==3);++f->controller_writes;f->stored=c;return true;}
static bool qualify(void*x,const MarvelSourceScalarController*c){F*f=x;assert(c==f->reset_target&&f->stored==&ctrl);++f->qualified;return !f->qualify_fail;}
static bool disconnection(void*x,const MarvelSourceScalarController*c,bool b){F*f=x;assert(c==&ctrl&&b&&f->ctor_calls==0);++f->ctor_calls;return true;}
static bool menu(void*x,const MarvelSourceInputSetName**out){F*f=x;assert(f->ctor_calls==1);*out=&menu_name;return true;}
static bool active_set(void*x,const MarvelSourceScalarController*c,const MarvelSourceInputSetName*n){F*f=x;assert(c==&ctrl&&n==&menu_name&&f->ctor_calls==1);++f->ctor_calls;return true;}
static bool ctor_object(void*x,const MarvelSourceScalarController*c){F*f=x;assert(c==&ctrl&&f->ctor_calls==2);++f->ctor_calls;return !f->ctor_fail;}
static unsigned checks;
static void run(F f,bool expected,unsigned pubs,unsigned reads,unsigned controller_writes,unsigned qualified,const MarvelSourceScalarController *result){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;s.read_id_action=read_action;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.read_action_sets=registry;owner.begin_sets=begin;owner.move_next_set=next;owner.dispose_sets=dispose;
    MarvelSourceInputActionLookupOps look={0};look.actionset=&owner;look.read_id_name=scalar_read;
    MarvelSourceInputDirectionIdBindingOps db={&look,dir_object,dir_name,dir_read,dir_raise,0,dir_body,0,singleton,dir_action};
    MarvelSourceInputIdBindingOps sb={&look,scalar_name,scalar_raise,0,scalar_body,singleton,cast,write_action,write_set};
    MarvelSourceScalarIdCtorOps sc={&sb,new_map,write_map,scalar_object,0};
    MarvelSourceInputActionIdCtorOps ic={&sc,convert,write_handle,0};
    MarvelSourceLogicalSteamInputHandleOps ch={&owner,child_object,lower,0,child_name,0,child_source};
    MarvelSourceDirectionIdCtorOps dc={&db,&ch,zero,previous,current,deadzone,new_child,dir_child};
    MarvelSourceScalarLogicalHandleUpdateOps u={&sb,&ch,read_logical,empty,0,0,read_mods,contains,0,0,0,new_child,scalar_child};
    MarvelSourceControllerBaseMetadataOps bm={0};bm.owner=&owner;bm.get_menu_literal=menu;bm.write_active_set_field=active_set;bm.object_ctor=ctor_object;
    MarvelSourceControllerDerivedCtorOps derived={0};derived.base=&bm;derived.write_test_disconnection=disconnection;
    MarvelSourceMenuControllerIdMetadataOps m={0};m.base=&bm;m.id_ctor=&ic;m.write_direction_id=publish_direction;m.write_scalar_id=publish_scalar;
    MarvelSourceMenuControllerIdResetOps r={&m,literal,0,0};
    MarvelSourceMenuNamedIdCompositionOps o={&r,&dc,&ic,&u,reserve_dir,reserve_scalar};
    MarvelSourceMenuControllerDefaultMetadataOps def={&derived,&o,static_read,reserve_controller,write_controller,qualify};
    const MarvelSourceScalarController *out=&ctrl;
    bool ok=marvel_source_menu_controller_get_default(&def,&out);
    assert(ok==expected&&f.published==pubs&&f.static_reads==reads&&f.controller_writes==controller_writes&&f.qualified==qualified&&out==result);
    if(f.existing)assert(f.controller_reserves==0&&f.ctor_calls==0&&f.reserved==0);
    else assert(f.controller_reserves==1&&f.ctor_calls==3);
    ++checks;
}
int main(void){
    F f={0};f.fail_index=-1;
    f.existing=true;run(f,true,0,2,0,0,&replacement);
    f.final_null=true;run(f,true,0,2,0,0,0);
    f.existing=false;f.final_null=false;run(f,true,15,3,1,1,&replacement);
    f.replace=true;run(f,true,15,3,1,1,&replacement);
    f.final_null=true;run(f,true,15,3,1,1,0);
    f.final_null=false;f.replace=false;
    f.reread_null=true;run(f,false,0,2,1,0,&ctrl);f.reread_null=false;
    f.qualify_fail=true;run(f,false,0,2,1,1,&ctrl);f.qualify_fail=false;
    f.ctor_fail=true;run(f,false,0,1,0,0,&ctrl);f.ctor_fail=false;
    f.fail_index=6;f.fail_step='U';run(f,false,6,2,1,1,&ctrl);
    printf("PASS %u complete abstract default controller source metadata checks\n",checks);
}
