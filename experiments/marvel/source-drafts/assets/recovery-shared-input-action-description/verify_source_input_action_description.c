#include "marvel_source_input_action_description.h"
#include <assert.h>
#include <stdio.h>
struct MarvelSourceScalarAction{int n;};
struct MarvelSourceBaseInputAction{int n;};
struct MarvelSourceInputPlayerManager{int n;};
struct MarvelSourceInputPlayerList{int n;};
struct MarvelSourceInputManager{int n;};
struct MarvelSourceActionCustomInputArray{int n;};
struct MarvelSourceDirectionInputs{int n;};
struct MarvelSourceDirectionEnumerator{int n;};
struct MarvelSourceDirectionInputData{int n;};
struct MarvelSourceActionDefaultInputCollection{int n;};
struct MarvelSourceHeldDescriptionEnumerator{int n;};
struct MarvelSourceHeldDescriptionArgs{int n;};
struct MarvelSourceInputSetName{int n;};
static const MarvelSourceScalarAction action={1};
static const MarvelSourceBaseInputAction base={1};
static const MarvelSourceInputPlayerManager pm={1};
static const MarvelSourceInputPlayerList pl={1};
static const MarvelSourceInputManager im={1};
static const MarvelSourceActionCustomInputArray arr={1};
static const MarvelSourceDirectionInputs list={1};
static MarvelSourceDirectionEnumerator enumerator={1};
static MarvelSourceHeldDescriptionEnumerator hen={1};
static MarvelSourceHeldDescriptionArgs args={1};
static const MarvelSourceActionDefaultInputCollection wrapper={1};
static const MarvelSourceDirectionInputData rows[]={{0},{1}};
static const MarvelSourceInputSetName literals[]={{0},{1},{2},{3},{4},{5}},row_lit={6},prefix={7},row_part={8},row_text={9},text[]={ {10},{11} },name={12},name2={13},delay_text={14},repeat_text={15},result={16},sentinel={17};
typedef struct F{unsigned rows,visited,source_reads,parts,append,disposed,default_calls,wrapper_calls,name_reads,stores,delay_reads,repeat_reads;
    bool held,empty_name,fail_row,fail_format,fail_dispose;
} F;
static bool player_manager(void*x,const MarvelSourceInputPlayerManager**out){F*f=x;assert(!f->held);++f->default_calls;*out=&pm;return true;}
static bool players(void*x,const MarvelSourceInputPlayerManager*p,const MarvelSourceInputPlayerList**out){(void)x;assert(p==&pm);*out=&pl;return true;}
static bool count_players(void*x,const MarvelSourceInputPlayerList*p,int32_t*out){(void)x;assert(p==&pl);*out=0;return true;}
static bool manager(void*x,const MarvelSourceInputManager**out){(void)x;*out=&im;return true;}
static bool button(void*x,const MarvelSourceInputManager*p,int32_t t,int32_t*out){F*f=x;assert(!f->held&&p==&im&&t==11);*out=7;return true;}
static bool array(void*x,const MarvelSourceScalarAction*a,const MarvelSourceActionCustomInputArray**out){(void)x;assert(a==&action);*out=&arr;return true;}
static bool at(void*x,const MarvelSourceActionCustomInputArray*a,int32_t t,const MarvelSourceDirectionInputs**out){(void)x;assert(a==&arr&&t==7);*out=&list;return true;}
static bool count(void*x,const MarvelSourceDirectionInputs*l,int32_t*out){(void)x;assert(l==&list);*out=1;return true;}
static bool get_wrapper(void*x,const MarvelSourceScalarAction*a,const MarvelSourceActionDefaultInputCollection**out){F*f=x;assert(a==&action&&f->held);++f->wrapper_calls;*out=&wrapper;return true;}
static bool begin(void*x,const MarvelSourceDirectionInputs*l,MarvelSourceDirectionEnumerator**out){F*f=x;assert(!f->held&&l==&list);*out=&enumerator;return true;}
static bool move(void*x,MarvelSourceDirectionEnumerator*e,bool*out){F*f=x;assert(e==&enumerator);*out=f->visited<f->rows;return true;}
static bool current(void*x,MarvelSourceDirectionEnumerator*e,const MarvelSourceDirectionInputData**out){F*f=x;assert(e==&enumerator&&f->visited<f->rows);*out=&rows[f->visited++];return true;}
static bool dispose(void*x,MarvelSourceDirectionEnumerator*e){F*f=x;assert(e==&enumerator);++f->disposed;return !f->fail_dispose;}
static bool begin_held(void*x,const MarvelSourceActionDefaultInputCollection*w,MarvelSourceHeldDescriptionEnumerator**out){F*f=x;assert(f->held&&w==&wrapper);*out=&hen;return true;}
static bool move_held(void*x,MarvelSourceHeldDescriptionEnumerator*e,bool*out){F*f=x;assert(e==&hen);*out=f->visited<f->rows;return true;}
static bool current_held(void*x,MarvelSourceHeldDescriptionEnumerator*e,const MarvelSourceDirectionInputData**out){F*f=x;assert(e==&hen&&f->visited<f->rows);*out=&rows[f->visited++];return true;}
static bool dispose_held(void*x,MarvelSourceHeldDescriptionEnumerator*e){F*f=x;assert(e==&hen);++f->disposed;return !f->fail_dispose;}
static bool row_source(void*x,const MarvelSourceDirectionInputData*d,int32_t*out){F*f=x;assert(d==&rows[f->visited-1]);++f->source_reads;*out=d->n?4:0;return !f->fail_row;}
static bool row_format(void*x,MarvelSourceInputDataSourceFormat t,int32_t n,const MarvelSourceInputSetName**out){(void)x;assert(t==MARVEL_SOURCE_INPUT_DATA_FORMAT_DESCRIPTION&&(n==0||n==4));*out=&prefix;return true;}
static bool row_field(void*x,const MarvelSourceDirectionInputData*d,MarvelSourceInputDataEditorField p,int32_t*out){(void)x;assert(d==&rows[0]&&p==MARVEL_SOURCE_INPUT_DATA_BUTTON);*out=9;return true;}
static bool row_enum(void*x,MarvelSourceInputDataEditorField p,int32_t v,const MarvelSourceInputSetName**out){(void)x;assert(p==MARVEL_SOURCE_INPUT_DATA_BUTTON&&v==9);*out=&row_part;return true;}
static bool row_literal(void*x,MarvelSourceInputDataLiteral p,const MarvelSourceInputSetName**out){(void)x;assert(p==MARVEL_SOURCE_INPUT_DATA_LITERAL_UNKNOWN);*out=&row_lit;return true;}
static bool row_concat(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputSetName*q,const MarvelSourceInputSetName**out){F*f=x;assert(p==&prefix&&q==(f->visited==1?&row_part:&row_lit));++f->parts;*out=&row_text;return true;}
static bool literal(void*x,MarvelSourceActionDescriptionLiteral l,const MarvelSourceInputSetName**out){(void)x;assert(l>=0&&l<=MARVEL_SOURCE_HELD_DESC_N2);*out=&literals[l];return true;}
static bool concat(void*x,const MarvelSourceInputSetName*p,const MarvelSourceInputSetName*q,const MarvelSourceInputSetName*r,const MarvelSourceInputSetName**out){F*f=x;assert(p==(f->append?&text[f->append-1]:&literals[0])&&q==&row_text&&r==&literals[1]);*out=&text[f->append++];return true;}
static bool qualify(void*x,const MarvelSourceScalarAction*a,const MarvelSourceBaseInputAction**out){(void)x;assert(a==&action);*out=&base;return true;}
static bool get_name(void*x,const MarvelSourceBaseInputAction*b,const MarvelSourceInputSetName**out){F*f=x;assert(b==&base);*out=f->empty_name?0:f->name_reads?&name2:&name;++f->name_reads;return true;}
static bool isempty(void*x,const MarvelSourceInputSetName*n,bool*out){F*f=x;assert(n==(f->empty_name?0:&name));*out=f->empty_name;return true;}
static bool get_type(void*x,const MarvelSourceBaseInputAction*b,int32_t*out){(void)x;assert(b==&base);*out=17;return true;}
static bool scalar_format(void*x,const MarvelSourceInputSetName*fmt,const MarvelSourceInputSetName*n,int32_t t,const MarvelSourceInputSetName*p,const MarvelSourceInputSetName**out){F*f=x;assert(fmt==&literals[3]&&n==(f->empty_name?&literals[2]:&name2)&&t==17&&p==(f->rows?&text[f->rows-1]:&literals[0]));*out=&result;return !f->fail_format;}
static bool initial(void*x,const MarvelSourceScalarAction*a,float*out){F*f=x;assert(a==&action);++f->delay_reads;*out=.25f;return true;}
static bool repeat(void*x,const MarvelSourceScalarAction*a,float*out){F*f=x;assert(a==&action);++f->repeat_reads;*out=.08f;return true;}
static bool new_args(void*x,int32_t n,MarvelSourceHeldDescriptionArgs**out){F*f=x;assert(f->held&&n==5&&f->disposed==1);*out=&args;return true;}
static bool store_str(void*x,MarvelSourceHeldDescriptionArgs*a,int32_t i,const MarvelSourceInputSetName*n){F*f=x;assert(a==&args&&(unsigned)i==f->stores);assert(i==0?n==(f->empty_name?&literals[2]:&name2):i==2?n==&delay_text:i==3?n==&repeat_text:n==(f->rows?&text[f->rows-1]:&literals[0]));++f->stores;return true;}
static bool store_type(void*x,MarvelSourceHeldDescriptionArgs*a,int32_t i,int32_t t){F*f=x;assert(a==&args&&i==1&&f->stores==1&&t==17);++f->stores;return true;}
static bool single(void*x,float v,const MarvelSourceInputSetName*n,const MarvelSourceInputSetName**out){(void)x;assert(n==&literals[5]);assert(v==.25f||v==.08f);*out=v==.25f?&delay_text:&repeat_text;return true;}
static bool held_format(void*x,const MarvelSourceInputSetName*fmt,MarvelSourceHeldDescriptionArgs*a,const MarvelSourceInputSetName**out){F*f=x;assert(fmt==&literals[4]&&a==&args&&f->stores==5);*out=&result;return !f->fail_format;}
static unsigned checks;
static void run(F f,bool expected){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;owner.get_manager_singleton=manager;
    MarvelSourceActionInputBindingsOps bind={0};bind.owner=&owner;bind.get_button_type=button;bind.read_custom_array=array;bind.get_custom_at=at;bind.list_count=count;bind.get_default_inputs=get_wrapper;
    MarvelSourceActionDefaultControllerOps def={0};def.bindings=&bind;def.get_player_manager=player_manager;def.get_players=players;def.players_count=count_players;
    MarvelSourceBaseInputActionCtorOps bc={0};bc.owner=&owner;
    MarvelSourceInputActionCtorOps ctor={0};ctor.base=&bc;ctor.bindings=&bind;ctor.qualify_scalar_base=qualify;
    MarvelSourceBaseInputActionMetadataOps bm={0};bm.base=&bc;bm.read_name=get_name;bm.read_type=get_type;
    MarvelSourceInputActionRetainedMetadataOps retained={&ctor,0,0};
    MarvelSourceHeldActionCtorOps hc={0};hc.base=&ctor;hc.metadata=&bm;hc.read_initial_delay=initial;hc.read_repeat_delay=repeat;
    MarvelSourceInputActionEdgeOps edge={0};edge.owner=&owner;edge.get_input_source=row_source;
    MarvelSourceInputButtonMappingOps mapping={0};mapping.bindings=&bind;mapping.edges=&edge;
    MarvelSourceInputActionManagerCtorOps mgr={0};mgr.owner=&owner;
    MarvelSourceInputDataMetadataOps md={0};md.mapping=&mapping;md.manager=&mgr;md.read_editor_field=row_field;
    MarvelSourceInputDataDescriptionOps row={&md,row_literal,row_format,row_enum,row_concat};
    MarvelSourceInputDirectionOps direction={0};direction.ctx=&f;direction.begin_inputs=begin;direction.move_next_input=move;direction.get_current_input=current;direction.dispose_inputs=dispose;
    MarvelSourceInputActionDescriptionOps o={&def,&retained,&bm,&hc,&row,&direction,literal,concat,isempty,scalar_format,begin_held,move_held,current_held,dispose_held,new_args,store_str,store_type,single,held_format};
    const MarvelSourceInputSetName *out=&sentinel;
    bool ok=f.held?marvel_source_held_action_description(&o,&action,&out):marvel_source_input_action_description(&o,&action,&out);
    assert(ok==expected&&out==(ok?&result:&sentinel)&&f.disposed==1&&f.default_calls==(f.held?0u:1u)&&f.wrapper_calls==(f.held?1u:0u));
    if(expected)assert(f.append==f.rows&&f.parts==f.rows&&f.source_reads==2*f.rows&&f.name_reads==(f.empty_name?1u:2u)&&f.delay_reads==(f.held?1u:0u)&&f.repeat_reads==(f.held?1u:0u));
    ++checks;
}
int main(void){
    F f={0};f.rows=2;run(f,true);f.empty_name=true;run(f,true);
    f.held=true;run(f,true);f.empty_name=false;run(f,true);
    f.rows=0;run(f,true);f.held=false;run(f,true);
    f.rows=2;f.fail_row=true;run(f,false);f.held=true;run(f,false);
    f.fail_row=false;f.fail_dispose=true;run(f,false);f.held=false;run(f,false);
    f.fail_dispose=false;f.fail_format=true;run(f,false);f.held=true;run(f,false);
    printf("PASS %u original InputAction description metadata checks\n",checks);
}
