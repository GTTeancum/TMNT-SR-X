#include "marvel_original_playfield_init.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef MarvelOriginalRepresentativeRef Ref;typedef MarvelOriginalScreenVec2 V2;
typedef struct F{
 int id[24];bool own,editor,is3d,existing_shadow,no_tiles,distinct_tiles,null_tileset,stale_collision,bad_dims;
 Ref shadow,tiles[3];unsigned count,tiles_count,iter,opened,closed,ctors,shadow_stores,render_stores,insertions,inits,hidden,resets,adds,ticks,heights,shadows,used,fail;
 char trace[240];
}F;
static Ref ref(F*f,int i){return(Ref){&f->id[i],(uint64_t)i+1};}
static bool eq(Ref a,Ref b){return a.object==b.object&&a.lifetime==b.lifetime;}
static bool owns(void*v,Ref p){F*f=v;return f->own&&eq(p,ref(f,0));}
static bool visit(F*f,char c){assert(f->used+1<sizeof f->trace);f->trace[f->used++]=c;f->trace[f->used]=0;return f->used!=f->fail;}
static bool shadow(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=f->shadow;return visit(f,'s');}
static bool settings(void*v,Ref*out){F*f=v;*out=ref(f,5);return visit(f,'S');}
static bool resolution(void*v,Ref e,V2*out){F*f=v;assert(eq(e,ref(f,5)));*out=(V2){f->bad_dims?1.0e20f:640.9f,480.9f};return visit(f,'r');}
static bool renderer(void*v,Ref*out){F*f=v;*out=ref(f,6);return visit(f,'R');}
static bool device(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,6)));*out=ref(f,7);return visit(f,'D');}
static bool target(void*v,Ref d,MarvelOriginalSceneViewTargetArgs a,Ref*out){F*f=v;assert(eq(d,ref(f,7))&&a.width==640&&a.height==480&&!a.mip_map&&!a.surface_format&&a.depth_format==2&&!a.multi_sample_count&&a.usage==1);if(!visit(f,'T'))return false;f->ctors++;*out=ref(f,8);return true;}
static bool shadow_store(void*v,Ref p,Ref r){F*f=v;assert(owns(v,p)&&eq(r,ref(f,8)));if(!visit(f,'W'))return false;f->shadow_stores++;f->shadow=r;return true;}
static bool render_list(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=ref(f,9);return visit(f,'r');}
static bool render_shadow(void*v,Ref r,Ref t){F*f=v;assert(eq(r,ref(f,9))&&eq(t,f->shadow));if(!visit(f,'Q'))return false;f->render_stores++;return true;}
static bool context(void*v,Ref*out){F*f=v;*out=ref(f,10);return visit(f,'K');}
static bool editor(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,10)));*out=f->editor;return visit(f,'e');}
static bool go(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=ref(f,1);return visit(f,'G');}
static bool background(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=ref(f,11);return visit(f,'b');}
static bool foreground(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=ref(f,12);return visit(f,'f');}
static bool insert(void*v,Ref g,int32_t i,Ref a,bool save){F*f=v;assert(eq(g,ref(f,1))&&!i&&save&&eq(a,ref(f,11+(int)f->insertions)));if(!visit(f,'I'))return false;f->insertions++;return true;}
static bool list(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=ref(f,13);return visit(f,'l');}
static bool count(void*v,Ref l,int32_t*out){F*f=v;assert(eq(l,ref(f,13)));*out=(int32_t)f->count;return visit(f,'n');}
static bool item(void*v,Ref l,int32_t i,Ref*out){F*f=v;assert(eq(l,ref(f,13))&&i>=0&&(unsigned)i<f->count);*out=ref(f,1+i);return visit(f,'i');}
static bool layer_init(void*v,Ref r){F*f=v;assert(eq(r,ref(f,1+(int)f->inits)));if(!visit(f,'J'))return false;f->inits++;return true;}
static bool tile(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,1))||eq(r,ref(f,2))||eq(r,ref(f,3)));*out=!f->no_tiles&&!eq(r,ref(f,1));return visit(f,'?');}
static bool cast(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,2))||eq(r,ref(f,3)));*out=r;return visit(f,'c');}
static bool collision(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=ref(f,2);if(f->stale_collision)out->lifetime++;return visit(f,'C');}
static bool hidden(void*v,Ref r,bool b){F*f=v;assert(eq(r,ref(f,2))&&b);if(!visit(f,'H'))return false;f->hidden++;return true;}
static bool tilesets(void*v,Ref p,Ref*out){F*f=v;assert(owns(v,p));*out=ref(f,14);return visit(f,'t');}
static bool tiles_clear(void*v,Ref l){F*f=v;assert(eq(l,ref(f,14)));if(!visit(f,'x'))return false;f->tiles_count=0;return true;}
static bool tileset(void*v,Ref r,Ref*out){F*f=v;assert(eq(r,ref(f,2))||eq(r,ref(f,3)));*out=f->null_tileset&&eq(r,ref(f,2))?(Ref){0}:ref(f,f->distinct_tiles&&eq(r,ref(f,3))?15:4);return visit(f,'y');}
static bool contains(void*v,Ref l,Ref r,bool*out){F*f=v;assert(eq(l,ref(f,14)));*out=false;for(unsigned i=0;i<f->tiles_count;i++)if(eq(f->tiles[i],r))*out=true;return visit(f,'k');}
static bool tile_reset(void*v,Ref r){F*f=v;assert(eq(r,ref(f,4))||eq(r,ref(f,15)));if(!visit(f,'A'))return false;f->resets++;return true;}
static bool tile_add(void*v,Ref l,Ref r){F*f=v;assert(eq(l,ref(f,14))&&f->tiles_count<3);if(!visit(f,'+'))return false;f->tiles[f->tiles_count++]=r;f->adds++;return true;}
static bool freeze(void*v,Ref p,bool b){assert(owns(v,p)&&!b);return visit(v,'F');}
static bool en(void*v,Ref l,Ref*out){F*f=v;assert(eq(l,ref(f,14)));if(!visit(f,'E'))return false;f->opened++;f->iter=0;*out=ref(f,16);return true;}
static bool next(void*v,Ref e,bool*out){F*f=v;assert(eq(e,ref(f,16)));*out=f->iter++<f->tiles_count;return visit(f,'m');}
static bool cur(void*v,Ref e,Ref*out){F*f=v;assert(eq(e,ref(f,16))&&f->iter>=1&&f->iter<=f->tiles_count);*out=f->tiles[f->iter-1];return visit(f,'u');}
static bool dispose(void*v,Ref e){F*f=v;assert(eq(e,ref(f,16)));f->closed++;return visit(f,'X');}
static bool tick(void*v,Ref r,float d){F*f=v;assert(eq(r,ref(f,4))||eq(r,ref(f,15)));assert(d==0.0f);if(!visit(f,'j'))return false;f->ticks++;return true;}
static bool is3d(void*v,Ref r,bool*out){F*f=v;assert(eq(r,ref(f,9)));*out=f->is3d;return visit(f,'3');}
static bool height(void*v,Ref p){F*f=v;assert(owns(v,p));if(!visit(f,'h'))return false;f->heights++;return true;}
static bool shadows(void*v,Ref r,bool b){F*f=v;assert(eq(r,ref(f,9))&&b);if(!visit(f,'z'))return false;f->shadows++;return true;}
static MarvelOriginalPlayfieldTilesetOps tops(F*f){return (MarvelOriginalPlayfieldTilesetOps){f,owns,tilesets,tiles_clear,list,count,item,tile,cast,tileset,contains,tile_reset,tile_add,en,next,cur,dispose,tick};}
static MarvelOriginalPlayfieldInitOps ops(F*f){f->shadow=f->existing_shadow?ref(f,8):(Ref){0};return (MarvelOriginalPlayfieldInitOps){f,owns,shadow,settings,resolution,renderer,device,target,shadow_store,render_list,render_shadow,context,editor,go,background,foreground,insert,list,count,item,layer_init,tile,cast,collision,hidden,freeze,is3d,height,shadows};}
static MarvelOriginalRepresentativeResult run(F*f){MarvelOriginalPlayfieldInitOps o=ops(f);MarvelOriginalPlayfieldTilesetOps t=tops(f);return marvel_original_playfield_init(ref(f,0),&o,&t);}
static unsigned check(F seed,const char*trace,unsigned tiles_count){
 F f=seed;assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED);
 if(strcmp(f.trace,trace)){fprintf(stderr,"got=%s\n",f.trace);assert(false);}
 assert(f.ctors==(unsigned)!f.existing_shadow&&f.shadow_stores==f.ctors&&f.render_stores==f.ctors&&f.insertions==(f.editor?0u:2u)&&f.inits==f.count&&f.hidden==(f.no_tiles||f.count<2?0u:1u)&&f.resets==tiles_count&&f.adds==tiles_count&&f.ticks==tiles_count&&f.heights==(unsigned)f.is3d&&f.shadows==f.heights&&f.opened==1&&f.closed==1);
 unsigned n=1;
 for(unsigned i=1;i<=f.used;i++){F x=seed;x.fail=i;assert(run(&x)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&x.opened==x.closed);n++;}
 return n;
}
int main(void){
 unsigned n=check((F){.own=true,.count=3,.is3d=true},"sSrRDTWrsQKeGbIGfIlnliJli?lnliJli?licCHlnliJli?licClntxlnli?lnli?cytkAt+lnli?cytklnFtEmujmXr3hrz",1);
 n+=check((F){.own=true,.count=3,.editor=true,.existing_shadow=true,.distinct_tiles=true},"sKelnliJli?lnliJli?licCHlnliJli?licClntxlnli?lnli?cytkAt+lnli?cytkAt+lnFtEmujmujmXr3",2);
 n+=check((F){.own=true,.existing_shadow=true,.editor=true,.count=1,.no_tiles=true},"sKelnliJli?lntxlnli?lnFtEmXr3",0);
 F f={.own=true,.count=3,.null_tileset=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_RETURNED&&f.hidden==1&&f.adds==1&&f.ticks==1);n++;
 f=(F){.own=true,.count=2,.bad_dims=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.ctors&&!f.inits);n++;
 f=(F){.own=true,.count=2,.stale_collision=true,.existing_shadow=true};assert(run(&f)==MARVEL_ORIGINAL_REPRESENTATIVE_INCOMPLETE&&!f.hidden&&!f.adds);n++;
 printf("PASS %u original shared Playfield.Init/Tileset lifecycle source cases\n",n);
}
