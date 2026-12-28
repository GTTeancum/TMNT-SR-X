#include "marvel_original_scene_group_lookup.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static const int id_obj=1,scene_obj=2,groups_obj=3,enum_obj=4,group_obj=5,sentinel=6;
static const char id_name[]="Group",group_name[]="Group";
static MarvelOriginalRepresentativeRef R(const void*p){return(MarvelOriginalRepresentativeRef){p,p?1u:0u};}
static bool same(MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b){return a.object==b.object&&a.lifetime==b.lifetime;}
typedef struct F{char trace[64];size_t n,fail;bool null_initial,empty,hit,deny_collection;unsigned boxes,writes,disposed,reads,moves;int field,local,initial_value,default_value,boxed[3];MarvelOriginalRepresentativeRef cache;}F;
static bool visit(F*f,char c){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=c;f->trace[f->n]=0;return f->n!=f->fail;}
#define FAIL(ch) if(!visit(f,ch))return false
#define ID assert(same(id,R(&id_obj)))
static bool owns_id(void*v,MarvelOriginalRepresentativeRef id){(void)v;return same(id,R(&id_obj));}
static bool owns_collection(void*v,MarvelOriginalRepresentativeRef id){F*f=v;return !f->deny_collection&&same(id,R(&id_obj));}
static bool owns_scene(void*v,MarvelOriginalRepresentativeRef scene){(void)v;return same(scene,R(&scene_obj));}
static bool read_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('r');out->token=R(&f->initial_value);return true;}
static bool box(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue x,MarvelOriginalRepresentativeRef*out){F*f=v;ID;assert(f->boxes<3);FAIL('b');if(f->boxes==0){assert(x.token.object==&f->initial_value);*out=R(f->null_initial?NULL:&f->boxed[0]);}else if(f->boxes==1){assert(x.token.object==&f->local);*out=R(NULL);}else{assert(x.token.object==&f->default_value);*out=R(&f->boxed[2]);}++f->boxes;return true;}
static bool addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('h');out->token=R(&f->field);return true;}
static bool init_local(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress*out){F*f=v;ID;FAIL('l');out->token=R(&f->local);return true;}
static bool read_addr(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalCollectionValue*out){F*f=v;ID;assert(a.token.object==&f->local);FAIL('v');out->token=R(&f->local);return true;}
static bool copy_local(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalCollectionAddress b){F*f=v;ID;assert(a.token.object==&f->field&&b.token.object==&f->local);FAIL('x');f->local=f->field;return true;}
static bool default_value(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionValue*out){F*f=v;ID;FAIL('d');out->token=R(&f->default_value);return true;}
static bool compare(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalCollectionAddress a,MarvelOriginalRepresentativeRef b,int32_t*out){F*f=v;ID;assert(a.token.object==&f->local&&b.object==&f->boxed[2]);FAIL('q');*out=f->empty?0:1;return true;}
static bool old_empty(void*v,MarvelOriginalRepresentativeRef id,bool*out){(void)v;(void)id;(void)out;assert(0&&"composition must invoke shared #9675");return false;}
static bool cache_read(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;ID;FAIL('k');if(f->reads++==0&&f->hit)f->cache=R(&group_obj);*out=f->cache;return true;}
static bool active(void*v,MarvelOriginalRepresentativeRef*out){F*f=v;FAIL('A');*out=R(&scene_obj);return true;}
static bool get_id(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef*out){F*f=v;ID;FAIL('I');*out=R(id_name);return true;}
static bool cache_write(void*v,MarvelOriginalRepresentativeRef id,MarvelOriginalRepresentativeRef g){F*f=v;ID;assert(same(g,R(&group_obj)));FAIL('w');f->cache=g;++f->writes;return true;}
static bool groups(void*v,MarvelOriginalRepresentativeRef s,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(s,R(&scene_obj)));FAIL('G');*out=R(&groups_obj);return true;}
static bool open(void*v,MarvelOriginalRepresentativeRef l,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(l,R(&groups_obj)));FAIL('O');*out=R(&enum_obj);return true;}
static bool move(void*v,MarvelOriginalRepresentativeRef e,bool*out){F*f=v;assert(same(e,R(&enum_obj)));FAIL('m');*out=f->moves++==0;return true;}
static bool current(void*v,MarvelOriginalRepresentativeRef e,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(e,R(&enum_obj)));FAIL('c');*out=R(&group_obj);return true;}
static bool name(void*v,MarvelOriginalRepresentativeRef g,MarvelOriginalRepresentativeRef*out){F*f=v;assert(same(g,R(&group_obj)));FAIL('n');*out=R(group_name);return true;}
static bool equal(void*v,MarvelOriginalRepresentativeRef a,MarvelOriginalRepresentativeRef b,bool*out){F*f=v;assert(a.object==group_name&&b.object==id_name);FAIL('e');*out=!strcmp(a.object,b.object);return true;}
static bool dispose(void*v,MarvelOriginalRepresentativeRef e){F*f=v;assert(same(e,R(&enum_obj)));++f->disposed;return visit(f,'D');}
static const MarvelOriginalCollectionIdEmptyOps empty_ops={.owns_collection_id=owns_collection,.read_id_value=read_id,.source_box=box,.get_id_address=addr,.init_default_local=init_local,.read_address_value=read_addr,.copy_value_to_local=copy_local,.get_default_value=default_value,.source_compare_to=compare};
static const MarvelOriginalGroupIdLookupOps group_ops={.scene={.shared={.owns_scene=owns_scene,.string_equal=equal,.get_enumerator=open,.move_next=move,.get_current=current,.dispose=dispose},.get_groups=groups,.get_group_name=name},.owns_group_id=owns_id,.source_is_empty=old_empty,.read_cached_group=cache_read,.get_active_scene=active,.get_id=get_id,.write_cached_group=cache_write};
static unsigned checks;
static void expect(F f,const char*trace,MarvelOriginalRepresentativeResult status,MarvelOriginalRepresentativeRef value,unsigned writes,unsigned disposed){MarvelOriginalCollectionIdEmptyOps a=empty_ops;a.ctx=&f;MarvelOriginalGroupIdLookupOps b=group_ops;b.scene.shared.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);assert(marvel_original_group_id_get_group_composed(R(&id_obj),&b,&a,&out)==status);assert(!strcmp(f.trace,trace)&&same(out,value)&&f.writes==writes&&f.disposed==disposed);++checks;}
int main(void){
    const MarvelOriginalRepresentativeResult ret=MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED,fail=MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE,unavailable=MARVEL_ORIGINAL_REPRESENTATIVE_UNAVAILABLE;
    expect((F){.null_initial=true},"rb",ret,R(NULL),0,0);
    const char*prefix="rbhlvbxdbq";
    expect((F){.empty=true},prefix,ret,R(NULL),0,0);
    expect((F){.hit=true},"rbhlvbxdbqkk",ret,R(&group_obj),0,0);
    const char*full="rbhlvbxdbqkAIGOmcneDwk";
    expect((F){0},full,ret,R(&group_obj),1,1);
    expect((F){.deny_collection=true},"",unavailable,R(&sentinel),0,0);
    for(size_t i=1;i<=strlen(full);++i){char p[64]={0};memcpy(p,full,i);unsigned disposed=0,writes=0;bool opened=false;for(size_t j=0;j<i;++j){if(full[j]=='O'&&j+1<i)opened=true;if(full[j]=='D'){opened=false;++disposed;}if(full[j]=='w'&&j+1<i)++writes;}if(opened){strcat(p,"D");++disposed;}expect((F){.fail=i},p,fail,R(&sentinel),writes,disposed);}
    F f={0},other={0};MarvelOriginalCollectionIdEmptyOps a=empty_ops;a.ctx=&other;MarvelOriginalGroupIdLookupOps b=group_ops;b.scene.shared.ctx=&f;MarvelOriginalRepresentativeRef out=R(&sentinel);assert(marvel_original_group_id_get_group_composed(R(&id_obj),&b,&a,&out)==unavailable&&same(out,R(&sentinel))&&f.n==0&&other.n==0);++checks;
    printf("PASS %u shared GroupID+CollectionID composition checks\n",checks);return 0;
}
