#include "marvel_original_logo_animator_state.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
typedef struct Fixture {unsigned visits[16],n,debug,active,editor;uint64_t ids;bool enabled,scene,edit,refuse;int logo,texture;} Fixture;
static bool id(void*u,uint64_t*out){*out=++((Fixture*)u)->ids;return true;}
static bool owns(void*u,const MarvelOriginalLogoAnimatorState*a,MarvelLogoAnimatorPhase p){Fixture*f=u;if(f->refuse||a->source_logo!=&f->logo)return false;f->visits[f->n++]=p;return true;}
static bool debug(void*u,const MarvelOriginalLogoAnimatorState*a,bool*out){Fixture*f=u;assert(a->paused==false&&a->visible);++f->debug;*out=f->enabled;return true;}
static bool active(void*u,const MarvelOriginalLogoAnimatorState*a,const void**out){Fixture*f=u;assert(a->changed&&a->delay>0&&!a->audio_messages);++f->active;*out=f->scene?&f->logo:NULL;return true;}
static bool editor(void*u,const MarvelOriginalLogoAnimatorState*a,bool*out){Fixture*f=u;assert(a->active_reads==1);++f->editor;*out=f->edit;return true;}
static MarvelCookedBytes path(void){static const char k[]="Animations\\Global\\Tribute\\Tribute";return (MarvelCookedBytes){(const uint8_t*)k,sizeof k-1};}
static MarvelLogoAnimatorOps ops(Fixture*f){return (MarvelLogoAnimatorOps){f,owns,debug,active,editor};}
static void begin(Fixture*f,MarvelOriginalLogoAnimatorState*a,MarvelLogoAnimatorOps*o){*o=ops(f);assert(marvel_original_logo_animator_ctor(a,o,&f->logo,1));assert(a->animation_messages&&!a->audio_messages&&!a->data);assert(marvel_original_logo_animator_begin_path(a,path()));assert(!a->audio_messages);}
int main(int argc,char**argv){
 assert(argc==2);FILE*in=fopen(argv[1],"rb");assert(in);uint8_t raw[1061];assert(fread(raw,1,sizeof raw,in)==sizeof raw&&fgetc(in)==EOF);fclose(in);
 Fixture f={0};MarvelTributeSourceAnimator d={0};assert(marvel_tribute_source_animator_read_fields(&d,(MarvelCookedBytes){raw,sizeof raw},&f,id));
 /* Explicit host-only fake physical pointer used to exercise logical
    setter; real native wrapper requires complete R115 physical proof. */
 d.texture_count=1;d.textures[0]=&f.texture;
 MarvelOriginalLogoAnimatorState a={0};MarvelLogoAnimatorOps o;begin(&f,&a,&o);
 assert(marvel_original_logo_animator_finish_path(&a,&d));
 const unsigned expected[]={MLA_CTOR,MLA_PATH,MLA_DATA,MLA_DEBUG_FIRST,MLA_FRAME_ACTIVE,MLA_FRAME_EDITOR,MLA_DEBUG_SECOND,MLA_DELEGATE,MLA_AUDIO_RESTORE,MLA_EXPLICIT_ID,MLA_DEBUG_FIRST,MLA_COMPLETE};
 assert(f.n==sizeof expected/sizeof expected[0]&&!memcmp(f.visits,expected,sizeof expected));assert(f.debug==3&&f.active==1&&f.editor==1);
 assert(a.done&&a.data==&d&&!d.initialized&&a.changed&&!a.audio_messages&&a.visible&&a.delay==0&&a.time==0&&a.frame==0&&a.animation_id==0&&a.loop_frame==0&&a.cycle_last&&!a.freeze_allowed&&!a.finished&&a.texture_id==0&&a.message_lists==1);
 assert(!marvel_original_logo_animator_finish_path(&a,&d));
 for(int i=0;i<7;i++){
   Fixture g={0};MarvelLogoAnimatorOps q;MarvelOriginalLogoAnimatorState b={0};MarvelTributeSourceAnimator copy=d;begin(&g,&b,&q);
   switch(i){case 0:copy.initialized=true;break;case 1:copy.texture_count=0;break;case 2:g.enabled=true;break;case 3:g.scene=true;break;case 4:g.edit=true;break;case 5:b.animation_data_changed=&g;break;case 6:g.refuse=true;break;}
   assert(!marvel_original_logo_animator_finish_path(&b,&copy)&&b.failed&&!b.done);
 }
 Fixture g={0};MarvelLogoAnimatorOps q=ops(&g);MarvelOriginalLogoAnimatorState b={0};assert(marvel_original_logo_animator_ctor(&b,&q,&g.logo,2));
 const uint8_t wrong[]="Wrong";assert(!marvel_original_logo_animator_begin_path(&b,(MarvelCookedBytes){wrong,5}));
 puts("PASS exact real Tribute typed frames / #16901 #16854 repeated source order; one frame-message gate, Debug reads3, initialized false, audio restored; 9 refused cases. Host logical only.");
 return 0;
}
