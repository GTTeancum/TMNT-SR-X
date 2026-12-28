#include "marvel_source_menu_controller_id_reset.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelSourceScalarController{int n;};
struct MarvelSourceInputSetName{int n;};
struct MarvelSourceDirectionId{int n;};
struct MarvelSourceScalarId{int n;};
static const MarvelSourceScalarController c={1};
static const MarvelSourceInputSetName names[]={{0},{1},{2},{3},{4},{5},{6},{7},{8},{9},{10},{11},{12},{13},{14}};
static const MarvelSourceDirectionId dirs[]={{0},{1}};
static const MarvelSourceScalarId actions[]={{2},{3},{4},{5},{6},{7},{8},{9},{10},{11},{12},{13},{14}};
typedef struct F{unsigned n,fail,li,ctors,published;int null_ctor_at;char trace[64];}F;
static bool v(F*f,char c0){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c0;return f->n!=f->fail;}
static bool literal(void*x,MarvelSourceMenuResetIdLiteral l,const MarvelSourceInputSetName**out){F*f=x;assert((unsigned)l==f->li&&f->li<15&&f->published==f->li);if(!v(f,'L'))return false;*out=&names[f->li++];return true;}
static bool ctor_dir(void*x,const MarvelSourceInputSetName*p,const MarvelSourceDirectionId**out){F*f=x;assert(f->li==f->ctors+1&&f->ctors<2&&p==&names[f->ctors]);if(!v(f,'D'))return false;*out=f->null_ctor_at==(int)f->li?0:&dirs[f->ctors];++f->ctors;return true;}
static bool ctor_scalar(void*x,const MarvelSourceInputSetName*p,const MarvelSourceScalarId**out){F*f=x;assert(f->li==f->ctors+1&&f->ctors>=2&&f->ctors<15&&p==&names[f->ctors]);if(!v(f,'A'))return false;*out=f->null_ctor_at==(int)f->li?0:&actions[f->ctors-2];++f->ctors;return true;}
static bool write_dir(void*x,const MarvelSourceScalarController*p,MarvelSourceMenuDirectionIdField field,const MarvelSourceDirectionId*i){F*f=x;assert(p==&c&&f->published<2&&f->ctors==f->published+1&&(unsigned)field==f->published&&i==&dirs[f->published]);if(!v(f,'d'))return false;++f->published;return true;}
static bool write_scalar(void*x,const MarvelSourceScalarController*p,MarvelSourceMenuScalarIdField field,const MarvelSourceScalarId*i){F*f=x;assert(p==&c&&f->published>=2&&f->published<15&&f->ctors==f->published+1&&(unsigned)field==f->published-2&&i==&actions[f->published-2]);if(!v(f,'a'))return false;++f->published;return true;}
static unsigned checks;
static void run(F f,bool valid,bool has_scalar,const char*trace,bool expected,unsigned pubs){
    MarvelSourceInputScalarOps s={0};s.ctx=&f;
    MarvelSourceInputRepeatLifecycleOps l={0};l.scalar=&s;
    MarvelSourceControllerActionSetOps owner={0};owner.lifecycle=&l;
    MarvelSourceControllerBaseMetadataOps b={0};b.owner=&owner;
    MarvelSourceMenuControllerIdMetadataOps m={0};m.base=&b;m.write_direction_id=write_dir;m.write_scalar_id=write_scalar;
    MarvelSourceMenuControllerIdResetOps o={&m,literal,ctor_dir,has_scalar?ctor_scalar:0};
    bool ok=marvel_source_menu_controller_reset_ids(&o,valid?&c:0);
    assert(ok==expected&&!strcmp(f.trace,trace)&&f.published==pubs);++checks;
}
int main(void){
    F f={0};const char*all="LDdLDdLAaLAaLAaLAaLAaLAaLAaLAaLAaLAaLAaLAaLAa";
    assert(strlen(all)==45);
    run(f,true,true,all,true,15);
    run(f,false,true,"",false,0);
    run(f,true,false,"LDdLDdL",false,2);
    f.fail=2;run(f,true,true,"LD",false,0);
    f.fail=6;run(f,true,true,"LDdLDd",false,1);
    f.fail=8;run(f,true,true,"LDdLDdLA",false,2);
    f.fail=45;run(f,true,true,all,false,14);
    f.fail=0;f.null_ctor_at=3;run(f,true,true,"LDdLDdLA",false,2);
    printf("PASS %u original MenuController logical reset checks\n",checks);
}
