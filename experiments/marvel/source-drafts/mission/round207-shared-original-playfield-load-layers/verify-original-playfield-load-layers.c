#include "marvel_original_playfield_load_layers.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;
typedef struct F{
 int id[20];bool own,loading,old_playfield,empty_path,global,null_load,retained_go,no_go_matches,multiple_go,is3d;
 Ref current,go_field,layer[3];int32_t count;unsigned new_pf,loaded,writes,init_binds,go_writes,new_go,retained_replacements,path_reads,used,fail;
 MarvelOriginalPlayfieldLayerInitOps p;char trace[200];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns_scene(void*v,Ref s){F*f=v;return f->own&&eq(s,ref(f,0));}
static bool owns_pf(void*v,Ref p){F*f=v;return f->own&&eq(p,ref(f,2));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool loading(void*v,bool*out){F*f=v;*out=f->loading;return visit(f,'B');}
static bool get_pf(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=f->current;return visit(f,'P');}
static bool old_go(void*v,Ref pf,Ref*out){F*f=v;assert(eq(pf,ref(f,1)));*out=ref(f,3);return visit(f,'G');}
static bool path(void*v,Ref s,Ref*out){F*f=v;assert(owns_scene(v,s));*out=ref(f,8+(int)f->path_reads++);return visit(f,'p');}
static bool empty(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,8)));*out=f->empty_path;return visit(f,'e');}
static bool new_pf(void*v,bool special,Ref*out){F*f=v;assert(special&&f->empty_path);if(!visit(f,'N'))return false;*out=ref(f,2);f->new_pf++;return true;}
static bool write_pf(void*v,Ref s,Ref p){F*f=v;assert(owns_scene(v,s)&&eq(p,f->null_load?(Ref){0}:ref(f,2)));if(!visit(f,'W'))return false;f->current=p;f->writes++;return true;}
static bool settings(void*v,Ref*out){F*f=v;*out=ref(f,10);return visit(f,'S');}
static bool default3d(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,10)));*out=true;return visit(f,'d');}
static bool render_list(void*v,Ref p,Ref*out){F*f=v;assert(owns_pf(v,p));*out=ref(f,11);return visit(f,'R');}
static bool render_set3d(void*v,Ref r,bool b){F*f=v;assert(eq(r,ref(f,11))&&b);if(!visit(f,'D'))return false;f->is3d=b;return true;}
static bool context(void*v,Ref*out){F*f=v;*out=ref(f,12);return visit(f,'C');}
static bool global(void*v,Ref c,bool*out){F*f=v;assert(eq(c,ref(f,12)));*out=f->global;return visit(f,'g');}
static bool load(void*v,Ref c,Ref p,bool global_value,bool force,Ref*out){F*f=v;assert(eq(c,ref(f,12))&&eq(p,ref(f,9))&&global_value==f->global&&!force);if(!visit(f,'L'))return false;*out=f->null_load?(Ref){0}:ref(f,2);f->loaded++;return true;}
static bool layer_list(void*v,Ref p,Ref*out){F*f=v;assert(owns_pf(v,p));*out=ref(f,4);return visit(f,'l');}
static bool count(void*v,Ref l,int32_t*out){F*f=v;assert(eq(l,ref(f,4)));*out=f->count;return visit(f,'n');}
static bool item(void*v,Ref l,int32_t i,Ref*out){F*f=v;assert(eq(l,ref(f,4))&&i>=0&&i<f->count);*out=f->layer[i];return visit(f,'i');}
static bool is_go(void*v,Ref x,bool*out){F*f=v;*out=eq(x,ref(f,3))||eq(x,ref(f,6))||eq(x,ref(f,7))||eq(x,ref(f,13));return visit(f,'?');}
static bool cast_go(void*v,Ref x,Ref*out){F*f=v;assert(eq(x,ref(f,3))||eq(x,ref(f,6))||eq(x,ref(f,7))||eq(x,ref(f,13)));*out=x;return visit(f,'x');}
static bool field(void*v,Ref p,Ref*out){F*f=v;assert(owns_pf(v,p));*out=f->go_field;return visit(f,'f');}
static bool field_set(void*v,Ref p,Ref x){F*f=v;assert(owns_pf(v,p));if(!visit(f,'F'))return false;f->go_field=x;f->go_writes++;return true;}
static bool go_new(void*v,Ref*out){F*f=v;if(!visit(f,'J'))return false;*out=ref(f,13);f->new_go++;return true;}
static bool description(void*v,Ref r,const char*x){F*f=v;assert(eq(r,ref(f,13))&&!strcmp(x,"Game Object Layer"));return visit(f,'q');}
static bool add(void*v,Ref l,Ref r){F*f=v;assert(eq(l,ref(f,4))&&eq(r,ref(f,13))&&f->count<3);if(!visit(f,'A'))return false;f->layer[f->count++]=r;return true;}
static bool replace(void*v,Ref l,int32_t i,Ref r){F*f=v;assert(eq(l,ref(f,4))&&i>=0&&i<f->count&&eq(r,ref(f,3)));if(!visit(f,'X'))return false;f->layer[i]=r;f->retained_replacements++;return true;}
static bool bind(void*v,Ref p,const MarvelOriginalPlayfieldLayerInitOps**out){F*f=v;assert(owns_pf(v,p));if(!visit(f,'b'))return false;f->init_binds++;*out=&f->p;return true;}
static MarvelOriginalPlayfieldLayerInitOps pops(F*f){return(MarvelOriginalPlayfieldLayerInitOps){f,owns_pf,layer_list,count,item,is_go,cast_go,field,field_set,go_new,description,add,render_list,render_set3d};}
static MarvelOriginalSceneLoadPlayfieldOps ops(F*f){
 f->current=f->old_playfield?ref(f,1):(Ref){0};f->go_field=f->retained_go?ref(f,7):(Ref){0};
 f->count=f->multiple_go?3:2;f->layer[0]=ref(f,5);f->layer[1]=f->no_go_matches?ref(f,5):ref(f,6);if(f->multiple_go)f->layer[2]=ref(f,7);
 f->p=pops(f);
 return (MarvelOriginalSceneLoadPlayfieldOps){f,owns_scene,loading,get_pf,old_go,path,empty,new_pf,write_pf,settings,default3d,bind,context,global,load,layer_list,count,item,is_go,replace};
}
static MarvelOriginalRepresentativeResult run(F*f){MarvelOriginalSceneLoadPlayfieldOps o=ops(f);return marvel_original_scene_load_playfield(ref(f,0),&o);}
static unsigned check(F seed,const char*trace,unsigned binds,unsigned replace_count){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s\n",f.trace);assert(false);}
 assert(f.init_binds==binds&&f.retained_replacements==replace_count);
 if(replace_count)assert(eq(f.layer[1],ref(&f,3)));
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.used==i&&!strncmp(x.trace,trace,i));n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.old_playfield=true,.empty_path=true},"BPPGpeNWPSdbRDPblnli?lnli?lixFlnfPlnPli?PlnPli?PlXPlnPPblnli?lnli?lixFlnf",3,1);
 n+=check((F){.own=true,.old_playfield=true,.global=true},"BPPGpeCpgLWPlnPli?PlnPli?PlXPlnPPblnli?lnli?lixFlnf",1,1);
 n+=check((F){.own=true,.loading=true},"B",0,0);
 n+=check((F){.own=true,.null_load=true},"BPpeCpgLWP",0,0);
 F f={.own=true,.no_go_matches=true};ops(&f);MarvelOriginalPlayfieldLayerInitOps p=pops(&f);
 assert(marvel_original_playfield_init_layers(ref(&f,2),&p)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.new_go==1&&f.go_writes==1&&f.count==3&&eq(f.go_field,ref(&f,13)));n++;
 unsigned used=f.used;
 for(unsigned i=1;i<=used;i++){F x={.own=true,.no_go_matches=true};ops(&x);x.fail=i;p=pops(&x);assert(marvel_original_playfield_init_layers(ref(&x,2),&p)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.used==i);n++;}
 f=(F){.own=true,.retained_go=true,.no_go_matches=true};ops(&f);p=pops(&f);
 assert(marvel_original_playfield_init_layers(ref(&f,2),&p)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&!f.new_go&&!f.go_writes&&eq(f.go_field,ref(&f,7)));n++;
 f=(F){.own=true,.multiple_go=true};ops(&f);p=pops(&f);
 assert(marvel_original_playfield_init_layers(ref(&f,2),&p)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.go_writes==2&&eq(f.go_field,ref(&f,7)));n++;
 f=(F){.own=true,.old_playfield=true,.null_load=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&f.loaded==1&&f.writes==1&&!f.init_binds);n++;
 printf("PASS %u original Playfield Load/InitLayers source cases\n",n);
}
