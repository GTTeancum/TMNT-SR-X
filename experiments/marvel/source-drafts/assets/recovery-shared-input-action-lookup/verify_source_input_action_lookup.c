#include "marvel_source_input_action_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

/* Abstract source identities and comparison outcomes only. No names or
 * culture model here are original game strings, devices, or actual input. */
struct MarvelSourceScalarId{unsigned id;};
struct MarvelSourceScalarAction{unsigned id;};
struct MarvelSourceDirectionAction{unsigned id;};
struct MarvelSourceInputSetName{unsigned id,group;};
struct MarvelSourceInputActionManager{unsigned id;};
struct MarvelSourceInputActionSet{unsigned id;};
struct MarvelSourceInputActionSetList{unsigned id;};
struct MarvelSourceInputActionCollection{unsigned id;};
struct MarvelSourceInputSetEnumerator{unsigned id;};
struct MarvelSourceInputActionEnumerator{unsigned id;};
struct MarvelSourceInputDirectionCollection{unsigned id;};
struct MarvelSourceInputDirectionEnumerator{unsigned id;};
static const MarvelSourceScalarId inputid={1};
static const MarvelSourceInputActionManager manager={2};
static const MarvelSourceInputActionSetList list={3};
static MarvelSourceInputSetEnumerator sets_enum={4};
static const MarvelSourceInputActionSet sets[]={{0},{1},{2}};
static const MarvelSourceScalarAction scalars[]={{0},{1},{2},{3},{4}};
static const MarvelSourceDirectionAction directions[]={{0},{1},{2},{3},{4}};
static const MarvelSourceInputSetName names[]={{0,0},{1,1},{2,1},{3,3},{4,4},{5,5}};
static const MarvelSourceInputActionCollection scalar_collections[]={{0},{1}};
static const MarvelSourceInputDirectionCollection direction_collections[]={{0},{1}};
static MarvelSourceInputActionEnumerator scalar_enums[]={{0},{1}};
static MarvelSourceInputDirectionEnumerator direction_enums[]={{0},{1}};

typedef struct Fixture {
    unsigned set_count, scalar_counts[2], direction_counts[2], set_next, scalar_next, direction_next, active;
    bool null_list,null_set,null_scalar_collection,null_direction_collection,null_scalar_enum,null_direction_enum;
    const MarvelSourceScalarAction *scalar_rows[4];
    const MarvelSourceDirectionAction *direction_rows[4];
    const MarvelSourceInputSetName *scalar_names[4],*direction_names[4],*set_names[2],*id_name;
    unsigned calls,fail_at,set_disposes,scalar_disposes,direction_disposes;
    char trace[128];
} Fixture;
static bool visit(Fixture*f,char c){assert(f->calls+1<sizeof f->trace);f->trace[f->calls++]=c;f->trace[f->calls]=0;return f->calls!=f->fail_at;}
static bool read_sets(void*ctx,const MarvelSourceInputActionManager*m,const MarvelSourceInputActionSetList**out){Fixture*f=ctx;assert(m==&manager);if(!visit(f,'L'))return false;*out=f->null_list?0:&list;return true;}
static bool begin_sets(void*ctx,const MarvelSourceInputActionSetList*l,MarvelSourceInputSetEnumerator**out){Fixture*f=ctx;assert(l==&list);if(!visit(f,'B'))return false;*out=&sets_enum;return true;}
static bool move_set(void*ctx,MarvelSourceInputSetEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&sets_enum);if(!visit(f,'N'))return false;*out=f->set_next<f->set_count;return true;}
static bool current_set(void*ctx,MarvelSourceInputSetEnumerator*e,const MarvelSourceInputActionSet**out){Fixture*f=ctx;assert(e==&sets_enum&&f->set_next<f->set_count);if(!visit(f,'C'))return false;f->active=f->set_next++;*out=f->null_set?0:&sets[f->active];return true;}
static bool dispose_sets(void*ctx,MarvelSourceInputSetEnumerator*e){Fixture*f=ctx;assert(e==&sets_enum);++f->set_disposes;return visit(f,'X');}
static bool get_actions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputActionCollection**out){Fixture*f=ctx;assert(s==&sets[f->active]);if(!visit(f,'a'))return false;*out=f->null_scalar_collection?0:&scalar_collections[f->active];return true;}
static bool begin_actions(void*ctx,const MarvelSourceInputActionCollection*c,MarvelSourceInputActionEnumerator**out){Fixture*f=ctx;assert(c==&scalar_collections[f->active]);if(!visit(f,'b'))return false;f->scalar_next=0;*out=f->null_scalar_enum?0:&scalar_enums[f->active];return true;}
static bool move_action(void*ctx,MarvelSourceInputActionEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&scalar_enums[f->active]);if(!visit(f,'n'))return false;*out=f->scalar_next<f->scalar_counts[f->active];return true;}
static bool current_action(void*ctx,MarvelSourceInputActionEnumerator*e,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(e==&scalar_enums[f->active]&&f->scalar_next<f->scalar_counts[f->active]);if(!visit(f,'c'))return false;*out=f->scalar_rows[2*f->active+f->scalar_next++];return true;}
static bool dispose_actions(void*ctx,MarvelSourceInputActionEnumerator*e){Fixture*f=ctx;assert(e==&scalar_enums[f->active]);++f->scalar_disposes;return visit(f,'x');}
static bool get_directions(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputDirectionCollection**out){Fixture*f=ctx;assert(s==&sets[f->active]);if(!visit(f,'d'))return false;*out=f->null_direction_collection?0:&direction_collections[f->active];return true;}
static bool begin_directions(void*ctx,const MarvelSourceInputDirectionCollection*c,MarvelSourceInputDirectionEnumerator**out){Fixture*f=ctx;assert(c==&direction_collections[f->active]);if(!visit(f,'e'))return false;f->direction_next=0;*out=f->null_direction_enum?0:&direction_enums[f->active];return true;}
static bool move_direction(void*ctx,MarvelSourceInputDirectionEnumerator*e,bool*out){Fixture*f=ctx;assert(e==&direction_enums[f->active]);if(!visit(f,'m'))return false;*out=f->direction_next<f->direction_counts[f->active];return true;}
static bool current_direction(void*ctx,MarvelSourceInputDirectionEnumerator*e,const MarvelSourceDirectionAction**out){Fixture*f=ctx;assert(e==&direction_enums[f->active]&&f->direction_next<f->direction_counts[f->active]);if(!visit(f,'k'))return false;*out=f->direction_rows[2*f->active+f->direction_next++];return true;}
static bool dispose_directions(void*ctx,MarvelSourceInputDirectionEnumerator*e){Fixture*f=ctx;assert(e==&direction_enums[f->active]);++f->direction_disposes;return visit(f,'y');}
static bool scalar_name(void*ctx,const MarvelSourceScalarAction*a,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(a&&a->id<4);if(!visit(f,'q'))return false;*out=f->scalar_names[a->id];return true;}
static bool direction_name(void*ctx,const MarvelSourceDirectionAction*a,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(a&&a->id<4);if(!visit(f,'p'))return false;*out=f->direction_names[a->id];return true;}
static bool set_name(void*ctx,const MarvelSourceInputActionSet*s,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(s==&sets[f->active]);if(!visit(f,'Q'))return false;*out=f->set_names[f->active];return true;}
static bool id_name(void*ctx,const MarvelSourceScalarId*i,const MarvelSourceInputSetName**out){Fixture*f=ctx;assert(i==&inputid);if(!visit(f,'I'))return false;*out=f->id_name;return true;}
/* These abstract group labels are only stand-ins for the actual provider's
 * returned comparison result. They do not implement String.Compare. */
static bool compare_name(void*ctx,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool ignore,int32_t*out){Fixture*f=ctx;assert(ignore);if(!visit(f,'s'))return false;*out=a&&b?(a->group==b->group?0:5):a==b?0:5;return true;}
static bool equals(void*ctx,const MarvelSourceInputSetName*a,const MarvelSourceInputSetName*b,bool*out){Fixture*f=ctx;if(!visit(f,'E'))return false;*out=a&&b?a->id==b->id:a==b;return true;}
static bool scalar_count(void*ctx,const MarvelSourceInputActionCollection*c,int32_t*out){Fixture*f=ctx;assert(c==&scalar_collections[f->active]);if(!visit(f,'K'))return false;*out=(int32_t)f->scalar_counts[f->active];return true;}
static bool scalar_item(void*ctx,const MarvelSourceInputActionCollection*c,int32_t i,const MarvelSourceScalarAction**out){Fixture*f=ctx;assert(c==&scalar_collections[f->active]);if(!visit(f,'v'))return false;if(i<0||(unsigned)i>=f->scalar_counts[f->active])return false;*out=f->scalar_rows[2*f->active+i];return true;}
static bool direction_item(void*ctx,const MarvelSourceInputDirectionCollection*c,int32_t i,const MarvelSourceDirectionAction**out){Fixture*f=ctx;assert(c==&direction_collections[f->active]);if(!visit(f,'V'))return false;if(i<0||(unsigned)i>=f->direction_counts[f->active])return false;*out=f->direction_rows[2*f->active+i];return true;}
static Fixture fixture(void){Fixture f={0};f.set_count=2;f.scalar_counts[0]=2;f.scalar_counts[1]=2;f.direction_counts[0]=1;f.direction_counts[1]=2;for(unsigned i=0;i<4;++i){f.scalar_rows[i]=&scalars[i];f.direction_rows[i]=&directions[i];f.scalar_names[i]=&names[i];f.direction_names[i]=&names[i];}f.scalar_names[0]=&names[1];f.scalar_names[1]=&names[0];f.scalar_names[2]=&names[2];f.set_names[0]=&names[1];f.set_names[1]=&names[2];f.id_name=&names[2];return f;}
typedef enum Method{SCALAR_NAME,DIRECTION_NAME,SET_REFERENCE,SET_NAME,ID_NAME,DIRECT_SCALAR,DIRECT_DIRECTION,SCALAR_IDX,DIRECTION_IDX}Method;
static unsigned checks;
static unsigned count(const char*s,char c){unsigned n=0;for(;*s;++s)if(*s==c)++n;return n;}
static void check(Fixture f,Method m,const MarvelSourceInputSetName*query,const MarvelSourceScalarAction*wanted,int32_t index,const char*trace,bool ok,const void*expected)
{
    MarvelSourceInputScalarOps s={0};s.ctx=&f;MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps a={0};a.lifecycle=&l;a.read_action_sets=read_sets;a.begin_sets=begin_sets;a.move_next_set=move_set;a.current_set=current_set;a.dispose_sets=dispose_sets;a.get_actions=get_actions;a.begin_actions=begin_actions;a.move_next_action=move_action;a.current_action=current_action;a.dispose_actions=dispose_actions;
    MarvelSourceInputActionLookupOps o={&a,id_name,scalar_name,direction_name,set_name,compare_name,equals,get_directions,begin_directions,move_direction,current_direction,dispose_directions,scalar_count,scalar_item,direction_item};
    const MarvelSourceScalarAction*so=&scalars[4];const MarvelSourceDirectionAction*di=&directions[4];const MarvelSourceInputActionSet*se=&sets[2];bool ret=false;const void*actual=0;const void*sentinel=0;
    switch(m){
    case SCALAR_NAME:ret=marvel_source_input_manager_get_action_by_name(&o,&manager,query,&so);actual=so;sentinel=&scalars[4];break;
    case DIRECTION_NAME:ret=marvel_source_input_manager_get_direction_by_name(&o,&manager,query,&di);actual=di;sentinel=&directions[4];break;
    case SET_REFERENCE:ret=marvel_source_input_manager_get_set_by_action(&o,&manager,wanted,&se);actual=se;sentinel=&sets[2];break;
    case SET_NAME:ret=marvel_source_input_manager_get_set_by_name(&o,&manager,query,&se);actual=se;sentinel=&sets[2];break;
    case ID_NAME:ret=marvel_source_input_manager_get_action_by_id(&o,&manager,&inputid,&so);actual=so;sentinel=&scalars[4];break;
    case DIRECT_SCALAR:ret=marvel_source_input_set_get_action_by_name(&o,&sets[f.active],query,&so);actual=so;sentinel=&scalars[4];break;
    case DIRECT_DIRECTION:ret=marvel_source_input_set_get_direction_by_name(&o,&sets[f.active],query,&di);actual=di;sentinel=&directions[4];break;
    case SCALAR_IDX:ret=marvel_source_input_set_get_action_by_index(&o,&sets[f.active],index,&so);actual=so;sentinel=&scalars[4];break;
    case DIRECTION_IDX:ret=marvel_source_input_set_get_direction_by_index(&o,&sets[f.active],index,&di);actual=di;sentinel=&directions[4];break;
    }
    assert(ret==ok&&actual==(ok?expected:sentinel));assert(!strcmp(f.trace,trace));assert(f.set_disposes==count(trace,'X')&&f.scalar_disposes==count(trace,'x')&&f.direction_disposes==count(trace,'y'));++checks;
}
static void failures(Fixture f,Method m,const MarvelSourceInputSetName*q,const MarvelSourceScalarAction*w,int32_t ix,const char*trace,const void*expected)
{
    check(f,m,q,w,ix,trace,true,expected);
    for(unsigned i=1;trace[i-1];++i){char p[128]={0};bool sets_open=false,scalars_open=false,directions_open=false;for(unsigned j=0;j<i;++j){char c=trace[j];bool failed=j+1==i;p[j]=c;if(c=='B'&&!failed)sets_open=true;if(c=='b'&&!failed)scalars_open=true;if(c=='e'&&!failed)directions_open=true;if(c=='x')scalars_open=false;if(c=='y')directions_open=false;if(c=='X')sets_open=false;}if(scalars_open)strcat(p,"x");if(directions_open)strcat(p,"y");if(sets_open)strcat(p,"X");f.fail_at=i;check(f,m,q,w,ix,p,false,0);}
}
int main(void)
{
    Fixture f=fixture();
    failures(f,SCALAR_NAME,&names[2],0,0,"LBNCabncqsxX",&scalars[0]); /* duplicate source group in later set not visited */
    failures(f,SCALAR_NAME,&names[3],0,0,"LBNCabncqsncqsnxNCabncqsncqsxX",&scalars[3]);
    failures(f,SCALAR_NAME,&names[5],0,0,"LBNCabncqsncqsnxNCabncqsncqsnxNX",0);
    failures(f,ID_NAME,0,0,0,"ILBNCabncqsxX",&scalars[0]);
    f.scalar_names[0]=0;failures(f,SCALAR_NAME,0,0,0,"LBNCabncqsxX",&scalars[0]);
    f=fixture();failures(f,DIRECTION_NAME,&names[2],0,0,"LBNCdemkpsmyNCdemkpsyX",&directions[2]);
    failures(f,DIRECTION_NAME,&names[5],0,0,"LBNCdemkpsmyNCdemkpsmkpsmyNX",0);
    failures(f,SET_REFERENCE,0,&scalars[2],0,"LBNCabncncnxNCabncxX",&sets[1]);
    failures(f,SET_REFERENCE,0,&scalars[4],0,"LBNCabncncnxNCabncncnxNX",0);
    f.scalar_rows[0]=0;failures(f,SET_REFERENCE,0,0,0,"LBNCabncxX",&sets[0]);
    check(f,SCALAR_NAME,&names[2],0,0,"LBNCabncxX",false,0); /* null current callvirt fails in named lookup */
    f=fixture();failures(f,SET_NAME,&names[2],0,0,"LBNCQENCQEX",&sets[1]); /* exact equality, not ignore-case compare group */
    failures(f,SET_NAME,&names[5],0,0,"LBNCQENCQENX",0);
    f.set_names[0]=0;failures(f,SET_NAME,0,0,0,"LBNCQEX",&sets[0]);
    f=fixture();f.set_count=0;failures(f,SCALAR_NAME,&names[2],0,0,"LBNX",0);
    f=fixture();f.scalar_counts[0]=0;failures(f,DIRECT_SCALAR,&names[2],0,0,"abnx",0);
    f=fixture();f.direction_counts[0]=0;failures(f,DIRECT_DIRECTION,&names[2],0,0,"demy",0);
    f=fixture();f.null_list=true;check(f,SCALAR_NAME,&names[2],0,0,"L",false,0);
    f=fixture();f.null_set=true;check(f,SCALAR_NAME,&names[2],0,0,"LBNCX",false,0);
    f=fixture();f.null_scalar_collection=true;check(f,SCALAR_NAME,&names[2],0,0,"LBNCaX",false,0);
    f=fixture();f.null_scalar_enum=true;check(f,SCALAR_NAME,&names[2],0,0,"LBNCabX",false,0);
    f=fixture();f.null_direction_collection=true;check(f,DIRECTION_NAME,&names[2],0,0,"LBNCdX",false,0);
    f=fixture();f.null_direction_enum=true;check(f,DIRECTION_NAME,&names[2],0,0,"LBNCdeX",false,0);
    f=fixture();f.direction_rows[0]=0;check(f,DIRECTION_NAME,&names[2],0,0,"LBNCdemkyX",false,0);
    f=fixture();failures(f,DIRECT_SCALAR,&names[2],0,0,"abncqsx",&scalars[0]);
    f.active=1;failures(f,DIRECT_DIRECTION,&names[2],0,0,"demkpsy",&directions[2]);
    f=fixture();failures(f,SCALAR_IDX,0,0,-1,"",0);failures(f,SCALAR_IDX,0,0,2,"aK",0);
    failures(f,SCALAR_IDX,0,0,1,"aKav",&scalars[1]);
    failures(f,DIRECTION_IDX,0,0,-1,"",0);failures(f,DIRECTION_IDX,0,0,2,"aK",0);
    failures(f,DIRECTION_IDX,0,0,0,"aKdV",&directions[0]);
    check(f,DIRECTION_IDX,0,0,1,"aKdV",false,0); /* original scalar Count allows, actual direction item fails */
    f.scalar_counts[0]=0;f.direction_counts[0]=1;failures(f,DIRECTION_IDX,0,0,0,"aK",0); /* no substitute direction Count */
    printf("PASS %u abstract original input action lookup/order/failure checks\n",checks);return 0;
}
