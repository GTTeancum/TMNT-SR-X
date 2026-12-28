#include "marvel_original_camblock_force_delay.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalCamBlock,self);O(MarvelOriginalWaveInfo,wave);O(MarvelOriginalGroupId,gid);O(MarvelOriginalGameObjectGroup,group);O(MarvelOriginalGroupMembers,members);O(MarvelOriginalMemberPair,pair);O(MarvelOriginalScene2d,scene);O(MarvelOriginalGameObjectData,data);O(MarvelOriginalGameObject2d,object);O(MarvelOriginalCameraBlockWaveObject,typed);O(MarvelOriginalSourceString,name);
static const MarvelOriginalSourceString txt1={2},txt2={3},txt3={4};
struct MarvelOriginalMemberEnumerator{int token;};
typedef struct F{char trace[128];size_t n,fail_at;unsigned empties,asserts,mi,nm,disposed;bool has_wave,first_empty,second_empty,group_null,blocking,scene_null;MarvelOriginalMemberEnumerator e;} F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail_at;}
static bool get_name(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalSourceString**out){F*f=v;assert(s==&self);if(!visit(f,'n'))return false;*out=&name;return true;}
static bool concat(void*v,const char*s,const MarvelOriginalSourceString*n,const MarvelOriginalSourceString**out){F*f=v;assert(!strcmp(s,"Bad wave data (no wave) in ")&&n==&name);if(!visit(f,'x'))return false;*out=&txt1;return true;}
static bool format2(void*v,const char*s,const MarvelOriginalWaveInfo*w,const MarvelOriginalSourceString*n,const MarvelOriginalSourceString**out){F*f=v;assert(!strcmp(s,"Bad wave data (no group): wave={0} in {1}")&&w==&wave&&n==&name);if(!visit(f,'y'))return false;*out=&txt2;return true;}
static bool format3(void*v,const char*s,const MarvelOriginalWaveInfo*w,const MarvelOriginalGroupId*g,const MarvelOriginalSourceString*n,const MarvelOriginalSourceString**out){F*f=v;assert(!strcmp(s,"Bad wave group data: wave={0} group={1} in {2}")&&w==&wave&&g==&gid&&n==&name);if(!visit(f,'z'))return false;*out=&txt3;return true;}
static bool check_assert(void*v,bool condition,const MarvelOriginalSourceString*s){F*f=v;if(!visit(f,'!'))return false;switch(f->asserts++){case 0:assert(s==&txt1 && condition==f->has_wave);break;case 1:assert(s==&txt2&&condition==!f->first_empty);break;case 2:assert(s==&txt3&&condition==!f->group_null);break;default:assert(0);}return true;}
static bool get_gid(void*v,const MarvelOriginalWaveInfo*w,const MarvelOriginalGroupId**out){F*f=v;assert(w==&wave);if(!visit(f,'g'))return false;*out=&gid;return true;}
static bool is_empty(void*v,const MarvelOriginalGroupId*g,bool*out){F*f=v;assert(g==&gid);if(!visit(f,'e'))return false;*out=f->empties++?f->second_empty:f->first_empty;return true;}
static bool get_group(void*v,const MarvelOriginalGroupId*g,const MarvelOriginalGameObjectGroup**out){F*f=v;assert(g==&gid);if(!visit(f,'r'))return false;*out=f->group_null?NULL:&group;return true;}
static bool get_members(void*v,const MarvelOriginalGameObjectGroup*g,const MarvelOriginalGroupMembers**out){F*f=v;assert(g==&group);if(!visit(f,'L'))return false;*out=&members;return true;}
static bool open(void*v,const MarvelOriginalGroupMembers*m,MarvelOriginalMemberEnumerator**out){F*f=v;assert(m==&members);if(!visit(f,'O'))return false;*out=&f->e;return true;}
static bool move(void*v,MarvelOriginalMemberEnumerator*e,bool*out){F*f=v;assert(e==&f->e);if(!visit(f,'m'))return false;*out=f->mi++<f->nm;return true;}
static bool current(void*v,MarvelOriginalMemberEnumerator*e,const MarvelOriginalMemberPair**out){F*f=v;assert(e==&f->e);if(!visit(f,'c'))return false;*out=&pair;return true;}
static bool dispose(void*v,MarvelOriginalMemberEnumerator*e){F*f=v;assert(e==&f->e);++f->disposed;return visit(f,'D');}
static bool active_scene(void*v,const MarvelOriginalScene2d**out){F*f=v;if(!visit(f,'a'))return false;*out=f->scene_null?NULL:&scene;return true;}
static bool key(void*v,const MarvelOriginalMemberPair*p,MarvelOriginalWaveMemberGuid*out){F*f=v;assert(p==&pair);if(!visit(f,'k'))return false;memset(out,0,sizeof *out);out->bytes[0]=(uint8_t)f->mi;return true;}
static bool lookup(void*v,const MarvelOriginalScene2d*s,MarvelOriginalWaveMemberGuid k,const MarvelOriginalGameObjectData**out){F*f=v;assert(s==&scene&&k.bytes[0]==f->mi);if(!visit(f,'d'))return false;*out=f->mi==1?NULL:&data;return true;}
static bool obj(void*v,const MarvelOriginalGameObjectData*d,const MarvelOriginalGameObject2d**out){F*f=v;assert(d==&data);if(!visit(f,'o'))return false;*out=f->mi==2?NULL:&object;return true;}
static bool cast(void*v,const MarvelOriginalGameObject2d*p,const MarvelOriginalCameraBlockWaveObject**out){F*f=v;assert(p==&object);if(!visit(f,'t'))return false;*out=&typed;return true;}
static bool active(void*v,const MarvelOriginalGameObject2d*p,bool*out){F*f=v;assert(p==&object);if(!visit(f,'v'))return false;*out=true;return true;}
static bool block(void*v,const MarvelOriginalCameraBlockWaveObject*p,bool*out){F*f=v;assert(p==&typed);if(!visit(f,'B'))return false;*out=f->blocking;return true;}
static const MarvelOriginalCamBlockForceDelayOps ops={.members={.get_group_id=get_gid,.get_group=get_group,.get_members=get_members,.open_members=open,.move_member=move,.current_member=current,.dispose_members=dispose,.get_active_scene=active_scene,.get_key=key,.get_game_object_data_by_id=lookup,.get_game_object=obj},.wave_object={.as_wave_object=cast,.get_active=active,.get_is_blocking_wave_completion=block},.get_name=get_name,.group_id_is_empty=is_empty,.concat_name=concat,.format_wave_name=format2,.format_wave_group_name=format3,.source_assert=check_assert};
static unsigned checks;
static void expect(F f,const char*trace,bool success,bool initial,bool value,unsigned disposal){bool result=initial;assert(marvel_original_camblock_should_force_delay_next(&ops,&f,&self,f.has_wave?&wave:NULL,&result)==success);assert(!strcmp(f.trace,trace)&&result==value&&f.disposed==disposal);++checks;}
int main(void){
    const char*full="nx!geny!gegrgnz!LOmcakdmcakdomcakdotvBD";
    F f={.has_wave=true,.nm=5,.blocking=true};expect(f,full,true,true,false,1);
    expect((F){0},"nx!",true,true,false,0);
    expect((F){.has_wave=true,.first_empty=true,.second_empty=true},"nx!geny!ge",true,true,false,0);
    expect((F){.has_wave=true,.first_empty=true,.group_null=true},"nx!geny!gegrgnz!",true,true,false,0);
    expect((F){.has_wave=true},"nx!geny!gegrgnz!LOmD",true,false,true,1);
    expect((F){.has_wave=true,.nm=3},"nx!geny!gegrgnz!LOmcakdmcakdomcakdotvBmD",true,false,true,1);
    expect((F){.has_wave=true,.nm=1,.scene_null=true},"nx!geny!gegrgnz!LOmcakD",false,true,true,1);
    for(size_t i=1;i<=strlen(full);++i){char prefix[128]={0};memcpy(prefix,full,i);bool opened=false;unsigned d=0;for(size_t j=0;j<i;++j){if(full[j]=='O'&&j+1<i)opened=true;if(full[j]=='D'){opened=false;++d;}}if(opened){strcat(prefix,"D");++d;}f.fail_at=i;expect(f,prefix,false,true,true,d);expect(f,prefix,false,false,false,d);}
    printf("PASS %u shared force-delay checks\n",checks);return 0;
}
