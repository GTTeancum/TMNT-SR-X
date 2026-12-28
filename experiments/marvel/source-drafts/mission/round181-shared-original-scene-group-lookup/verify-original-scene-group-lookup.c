#include "marvel_original_scene_group_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int scene_obj=1,id_obj=2,list_obj=3,enum_obj=4,g0=5,g1=6,g2=7;
static const char name0[]="Other",name1[]="Group",name2[]="Group",target[]="Group",absent[]="group";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1:0};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[128];size_t n,fail;unsigned i,count,dispose,writes,reads;bool empty,null_scene,null_group,null_name,fresh_override;MarvelOriginalRepresentativeRef cached,wrote,query;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
static bool owns_scene(void*v,MarvelOriginalRepresentativeRef s){(void)v;return same(s,R(&scene_obj));}
static bool owns_id(void*v,MarvelOriginalRepresentativeRef id){(void)v;return same(id,R(&id_obj));}
static bool groups(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(s,R(&scene_obj)));FAIL('G');*out=R(&list_obj);return true;}
static bool open(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(l,R(&list_obj)));FAIL('O');f->i=0;*out=R(&enum_obj);return true;}
static bool move(void*v,MarvelOriginalRepresentativeRef e,bool*out){F*f=v;assert(same(e,R(&enum_obj)));FAIL('m');*out=f->i++<f->count;return true;}
static bool current(void*v,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(e,R(&enum_obj)));FAIL('c');const void*rows[]={&g0,&g1,&g2};assert(f->i>=1&&f->i<=3);*out=R(f->null_group?NULL:rows[f->i-1]);return true;}
static bool name(void*v,MarvelOriginalRepresentativeRef g,MarvelOriginalRepresentativeRef*out){F*f=v;assert(g.object==&g0||g.object==&g1||g.object==&g2);FAIL('n');*out=R(f->null_name?NULL:g.object==&g0?name0:g.object==&g1?name1:name2);return true;}
static bool equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;FAIL('e');*out=same(a,b)||(a.object&&b.object&&!strcmp(a.object,b.object));return true;}
static bool dispose(void*v,MarvelOriginalRepresentativeRef e){F*f=v;assert(same(e,R(&enum_obj)));++f->dispose;return visit(f,'D');}
static bool empty(void*v,MarvelOriginalRepresentativeRef id,bool*out){F*f=v;assert(same(id,R(&id_obj)));FAIL('E');*out=f->empty;return true;}
static bool read_cache(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(id,R(&id_obj)));FAIL('r');*out=(f->reads++&&f->fresh_override)?R(&g2):f->cached;return true;}
static bool active(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('a');*out=R(f->null_scene?NULL:&scene_obj);return true;}
static bool get_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(id,R(&id_obj)));FAIL('i');*out=f->query;return true;}
static bool write_cache(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef g){F*f=v;assert(same(id,R(&id_obj)));FAIL('w');f->cached=g;f->wrote=g;++f->writes;return true;}
static const MarvelOriginalGroupIdLookupOps ops={.scene={.shared={.owns_scene=owns_scene,.string_equal=equal,.get_enumerator=open,.move_next=move,.get_current=current,.dispose=dispose},.get_groups=groups,.get_group_name=name},.owns_group_id=owns_id,.source_is_empty=empty,.read_cached_group=read_cache,.get_active_scene=active,.get_id=get_id,.write_cached_group=write_cache};
static unsigned checks;
static void expect(F f,bool cached,const char*trace,MarvelOriginalRepresentativeResult status,MarvelOriginalRepresentativeRef expected,unsigned disposed,unsigned writes){MarvelOriginalGroupIdLookupOps o=ops;o.scene.shared.ctx=&f;MarvelOriginalRepresentativeRef out=R(&g2);MarvelOriginalRepresentativeResult got=cached?marvel_original_group_id_get_group(R(&id_obj),&o,&out):marvel_original_scene_get_group_by_name(R(&scene_obj),&o.scene,f.query,&out);assert(got==status&&!strcmp(f.trace,trace)&&same(out,expected)&&f.dispose==disposed&&f.writes==writes);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult yes=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,no=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE;
    F f={.count=3,.query=R(target)};
    expect(f,false,"GOmcnemcneD",yes,R(&g1),1,0);
    f.query=R(absent);expect(f,false,"GOmcnemcnemcnemD",yes,R(NULL),1,0);
    f.query=R(NULL);f.null_name=true;expect(f,false,"GOmcneD",yes,R(&g0),1,0);
    f.null_group=true;expect(f,false,"GOmcD",no,R(&g2),1,0);
    expect((F){.empty=true,.cached=R(&g0)},true,"E",yes,R(NULL),0,0);
    expect((F){.cached=R(&g0),.fresh_override=true},true,"Err",yes,R(&g2),0,0);
    f=(F){.count=3,.query=R(target)};const char*full="EraiGOmcnemcneDwr";
    expect(f,true,full,yes,R(&g1),1,1);
    f.fresh_override=true;expect(f,true,full,yes,R(&g2),1,1);
    expect((F){.query=R(absent)},true,"EraiGOmDwr",yes,R(NULL),1,1);
    expect((F){.null_scene=true,.query=R(target)},true,"Erai",no,R(&g2),0,0);
    f=(F){.count=3,.query=R(target)};
    for(size_t i=1;i<=strlen(full);++i){char p[128]={0};memcpy(p,full,i);unsigned disposed=0,writes=0;bool opened=false;for(size_t j=0;j<i;++j){if(full[j]=='O'&&j+1<i)opened=true;if(full[j]=='D'){opened=false;++disposed;}if(full[j]=='w'&&j+1<i)++writes;}if(opened){strcat(p,"D");++disposed;}f.fail=i;expect(f,true,p,no,R(&g2),disposed,writes);}
    printf("PASS %u shared scene-group lookup checks\n",checks);return 0;
}
