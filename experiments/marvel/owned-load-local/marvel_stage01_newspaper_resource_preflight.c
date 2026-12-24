#include "marvel_stage01_newspaper_resource_preflight.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <stdlib.h>
#include <string.h>
#define K(s) ((MarvelCookedBytes){(const uint8_t*)(s),sizeof(s)-1u})
static bool digest(const void*p,size_t n,const char*hex){
 if(!p||!n||strlen(hex)!=64)return false;uint8_t want[32],actual[32];
 for(unsigned i=0;i<32;i++){unsigned v=0;for(unsigned j=0;j<2;j++){char c=hex[i*2+j];if(c>='0'&&c<='9')v=v*16+(unsigned)(c-'0');else if(c>='a'&&c<='f')v=v*16+(unsigned)(c-'a'+10);else return false;}want[i]=(uint8_t)v;}
 marvel_source_sha256(p,n,actual);return !memcmp(want,actual,32);
}
static bool load(MarvelStage01NewspaperResourcePreflight*p,MarvelCookedBytes key,size_t cap,MarvelCookedBytes*out){
 uint8_t*b=malloc(cap);if(!b)return false;MarvelXboxOwnedFiles owner={.compressed_limit=cap};MarvelCookedFileOps op=marvel_xbox_owned_file_ops(&owner);
 if(marvel_cooked_open_typed(key,&op,p->path,sizeof p->path,b,cap,p->window,sizeof p->window,out)!=MARVEL_COOKED_CONTENT_OK||out->data!=b||!out->size){free(b);*out=(MarvelCookedBytes){0};return false;}
 return true;
}
static bool same(MarvelCookedBytes a,MarvelCookedBytes b){return a.data&&a.data==b.data&&a.size&&a.size==b.size;}
bool marvel_stage01_newspaper_resource_owns(void*ctx,MarvelCookedBytes key,MarvelCookedBytes b,uint64_t generation){
 MarvelStage01NewspaperResourcePreflight*p=ctx;if(!p||!p->accepted||p->generation!=generation)return false;
 if(marvel_cooked_string_equals(key,"FX\\Newspapers"))return same(p->actor,b);
 if(marvel_cooked_string_equals(key,"Particles\\Newspapers"))return same(p->project,b);
 /* The actual project references the exact retained original Animator
  * occurrence, whose independent MANB/source read was qualified before
  * issuing this source owner. It is a distinct real source span. */
 if(marvel_cooked_string_equals(key,"Animations\\Particles\\Stage1Newspaper\\Stage1Newspaper"))return same(p->animator,b);
 return false;
}
static bool prepare(MarvelStage01NewspaperResourcePreflight*p,uint64_t generation,unsigned profile){
 if(!p||p->step||!generation)return false;p->generation=generation;p->step=1;
 if(!load(p,K("Actor2d/FX/Newspapers"),65536,&p->actor)||p->actor.size!=259||!digest(p->actor.data,p->actor.size,"efee30bba7f1167b5b0eefca38c0c08e816e0bdeadb706518f1002cd03249c0a"))return false;
 p->step=2;if(!load(p,K("Particles/Newspapers"),65536,&p->project)||p->project.size!=2834||!digest(p->project.data,p->project.size,"821ec3b36f57624b6270b44526e7a26f201c922df7e922d78456c4de5804be4d"))return false;
 p->step=3;size_t n=0;void*m=dataReadFile("manifest/RoomActors.manb",&n);
 if(!m||!digest(m,n,profile==4?"7b58bc0cbccab451ac1bb6d263f3f1cdc3deb4bf96d315867bf917f513ee18a4":profile>=2?"59952728685f14593695bbed5db098b032195a63eea5f5c8df8b9625d2ba807a":profile?"f7c7fee012ebbebfee5b30c8610262d7cebad7b1a9a4a84c084b6f3fb04f85da":"08e7adf1bcfdb71d071568173f8d804786f556b260f783589093ab068742035e")){free(m);return false;}
 bool ok=marvel_retained_anim_manifest_read(&p->animations,(MarvelCookedBytes){m,n});free(m);if(!ok)return false;
 p->step=4;MarvelCookedBytes key=K("Animations/Particles/Stage1Newspaper/Stage1Newspaper");
 if(!load(p,key,512*1024,&p->animator)||!marvel_retained_anim_load(&p->animations,key,p->animator,generation))return false;
 p->step=5;
 if(profile){
   /* Same exact retained manifest and current original source generation.
    * Only load the two reached source Enemy resources. Unreached hero
    * resources belong to a later independently qualified class-owner manifest. */
   const MarvelCookedBytes original[]={K("Animations/Enemies/Bug/BugRank01"),K("Animations/Shadow/Shadow"),K("Animations/Enemies/BugFlying/BugFlyingRank01"),
       K("Animations/Enemies/BugRanged/BugRangedRank01"),K("Animations/Enemies/BugShield/BugShieldRank01"),
       K("Animations/Enemies/SwarmerBiter/SwarmerBiter")};
   unsigned count=profile==1||profile==4?2:profile==2?4:6;
   for(unsigned i=0;i<count;i++){
      if(!load(p,original[i],512*1024,p->eager_animators+i)||
         !marvel_retained_anim_load(&p->animations,original[i],p->eager_animators[i],generation))return false;
   }
   p->step=6;p->joint=true;
 }
 p->accepted=true;return true;
}

bool marvel_stage01_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*p,uint64_t generation){
 return prepare(p,generation,false);
}
bool marvel_stage01_joint_enemy_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*p,uint64_t generation){
 return prepare(p,generation,true);
}

bool marvel_stage01_expanded_enemy_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*p,uint64_t generation,bool all_classes){
 return prepare(p,generation,all_classes?3:2);
}

bool marvel_stage01_wave17_enemy_newspaper_resource_preflight(MarvelStage01NewspaperResourcePreflight*p,uint64_t generation){return prepare(p,generation,4);}

/* Explicit source master mode. The original source resolver reads every
 * canonical Animator2dData occurrence from the actual immutable disc.
 * The independently approved native MANB proves source hashes and native
 * backing. Only one real strict retained master for each canonical key. */
bool marvel_stage01_shared_master_resource_preflight(MarvelStage01NewspaperResourcePreflight*p,
    uint64_t generation,const char*approved,size_t count)
{
 if(!p||p->step||!generation||!approved||!count||count>sizeof p->shared_source/sizeof *p->shared_source)return false;
 p->generation=generation;p->step=1;
 if(!load(p,K("Actor2d/FX/Newspapers"),65536,&p->actor)||p->actor.size!=259||
    !digest(p->actor.data,p->actor.size,"efee30bba7f1167b5b0eefca38c0c08e816e0bdeadb706518f1002cd03249c0a"))return false;
 p->step=2;
 if(!load(p,K("Particles/Newspapers"),65536,&p->project)||p->project.size!=2834||
    !digest(p->project.data,p->project.size,"821ec3b36f57624b6270b44526e7a26f201c922df7e922d78456c4de5804be4d"))return false;
 p->step=3;size_t n=0;void*m=dataReadFile("manifest/RoomActors.manb",&n);
 if(!m||!digest(m,n,approved)){free(m);return false;}
 const bool accepted=marvel_retained_anim_manifest_read(&p->animations,(MarvelCookedBytes){m,n});free(m);
 if(!accepted||p->animations.count!=count)return false;
 p->step=4;
 for(size_t j=0;j<count;++j){
    const char*k=p->animations.assets[j].source_key;
    const MarvelCookedBytes key={(const uint8_t*)k,strlen(k)};
    MarvelCookedBytes source={0};
    if(!load(p,key,65536,&source))return false;
    /* Source buffer has not been admitted or borrowed yet. Shrink prior
     * to publication so the actual retained source pointer is stable. */
    void*exact=realloc((void*)source.data,source.size);
    if(exact)source.data=exact;
    p->shared_source[j]=source;
    if(!marvel_retained_anim_load(&p->animations,key,source,generation))return false;
    if(!strcmp(k,"Animations/Particles/Stage1Newspaper/Stage1Newspaper"))p->animator=source;
 }
 p->step=5;
 if(!p->animator.data)return false;
 const MarvelRetainedAnimAsset*newspaper=marvel_retained_anim_read(&p->animations,K("Animations/Particles/Stage1Newspaper/Stage1Newspaper"));
 if(!newspaper||!same(newspaper->source_data,p->animator)||!marvel_retained_anim_owns(&p->animations,newspaper))return false;
 p->step=6;p->joint=true;p->accepted=true;return true;
}
