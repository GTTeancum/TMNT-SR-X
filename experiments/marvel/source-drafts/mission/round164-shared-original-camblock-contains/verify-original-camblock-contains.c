#include "marvel_original_camblock_contains.h"
#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#define O(T,n) struct T{int token;};static const T n={1}
O(MarvelOriginalCamBlock,self);O(MarvelOriginalWaveList,list);O(MarvelOriginalWaveInfo,wave);O(MarvelOriginalGroupId,gid);O(MarvelOriginalGameObjectGroup,group);O(MarvelOriginalGroupMembers,members);O(MarvelOriginalGameObject2d,obj);
struct MarvelOriginalWaveEnumerator{int token;};
typedef struct F{char trace[128];size_t n,fail;unsigned i,nw,disposed,keys;bool found,null_members;MarvelOriginalWaveEnumerator e;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
static bool get_waves(void*v,const MarvelOriginalCamBlock*s,const MarvelOriginalWaveList**out){F*f=v;assert(s==&self);if(!visit(f,'W'))return false;*out=&list;return true;}
static bool open_waves(void*v,const MarvelOriginalWaveList*p,MarvelOriginalWaveEnumerator**out){F*f=v;assert(p==&list);if(!visit(f,'O'))return false;*out=&f->e;return true;}
static bool move(void*v,MarvelOriginalWaveEnumerator*e,bool*out){F*f=v;assert(e==&f->e);if(!visit(f,'m'))return false;*out=f->i++<f->nw;return true;}
static bool current(void*v,MarvelOriginalWaveEnumerator*e,const MarvelOriginalWaveInfo**out){F*f=v;assert(e==&f->e);if(!visit(f,'c'))return false;*out=f->i==1?NULL:&wave;return true;}
static bool dispose(void*v,MarvelOriginalWaveEnumerator*e){F*f=v;assert(e==&f->e);++f->disposed;return visit(f,'D');}
static bool get_gid(void*v,const MarvelOriginalWaveInfo*w,const MarvelOriginalGroupId**out){F*f=v;assert(w==&wave);if(!visit(f,'i'))return false;*out=f->i==2?NULL:&gid;return true;}
static bool get_group(void*v,const MarvelOriginalGroupId*g,const MarvelOriginalGameObjectGroup**out){F*f=v;assert(g==&gid);if(!visit(f,'g'))return false;*out=f->i==3?NULL:&group;return true;}
static bool get_members(void*v,const MarvelOriginalGameObjectGroup*g,const MarvelOriginalGroupMembers**out){F*f=v;assert(g==&group);if(!visit(f,'L'))return false;*out=f->null_members?NULL:&members;return true;}
static bool get_id(void*v,const MarvelOriginalGameObject2d*p,MarvelOriginalWaveMemberGuid*out){F*f=v;assert(p==&obj);if(!visit(f,'k'))return false;memset(out,0,sizeof *out);out->bytes[0]=(uint8_t)++f->keys;return true;}
static bool contains(void*v,const MarvelOriginalGroupMembers*m,MarvelOriginalWaveMemberGuid key,bool*out){F*f=v;assert(m==&members&&key.bytes[0]==f->keys);if(!visit(f,'K'))return false;*out=f->found&&f->i==5;return true;}
static const MarvelOriginalCamBlockContainsOps ops={.waves={.get_waves=get_waves,.open_waves=open_waves,.move_wave=move,.current_wave=current,.dispose_waves=dispose,.get_group_id=get_gid,.get_group=get_group,.get_members=get_members},.get_object_id=get_id,.contains_key=contains};
static unsigned checks;
static void expect(F f,const MarvelOriginalGameObject2d*p,const char*trace,bool ok,bool initial,bool result,unsigned disposal){bool out=initial;assert(marvel_original_camblock_contains_object(&ops,&f,&self,p,&out)==ok);assert(!strcmp(f.trace,trace)&&out==result&&f.disposed==disposal);++checks;}
int main(void){
    const char *full="WOmcmcimcigmcigLkKmcigLkKD";
    F f={.nw=7,.found=true};expect(f,&obj,full,true,false,true,1);
    expect(f,NULL,"",true,true,false,0);
    expect((F){0},&obj,"WOmD",true,true,false,1);
    expect((F){.nw=5},&obj,"WOmcmcimcigmcigLkKmcigLkKmD",true,true,false,1);
    expect((F){.nw=4,.null_members=true},&obj,"WOmcmcimcigmcigLkD",false,true,true,1);
    for(size_t i=1;i<=strlen(full);++i){char prefix[128]={0};memcpy(prefix,full,i);unsigned d=0;if(i>2){if(full[i-1]!='D')strcat(prefix,"D");d=1;}f.fail=i;expect(f,&obj,prefix,false,true,true,d);expect(f,&obj,prefix,false,false,false,d);}
    bool out=true;assert(marvel_original_camblock_contains_object(NULL,NULL,&self,NULL,&out)&&!out);++checks;
    printf("PASS %u shared contains-wave-object checks\n",checks);return 0;
}
