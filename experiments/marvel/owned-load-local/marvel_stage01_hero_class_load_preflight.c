#include "marvel_stage01_hero_class_load_preflight.h"
#include "marvel_source_sha256.h"
#include "data.h"
#include <dirent.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
static MarvelCookedBytes key(const char*s){return(MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
static bool equal_key(MarvelCookedBytes a,MarvelCookedBytes b)
{
    if(a.size!=b.size||!a.data||!b.data)return false;
    for(size_t i=0;i<a.size;++i){uint8_t x=a.data[i],y=b.data[i];if(x=='\\')x='/';if(y=='\\')y='/';if(x!=y)return false;}return true;
}
static bool owns_file(void*ctx,const MarvelHeroClassOwnedFile*f)
{
    MarvelStage01HeroClassLoadPreflight*p=ctx;if(!p||!f||f->owner_generation!=p->generation)return false;
    for(size_t i=0;i<p->count;++i){const MarvelHeroClassOwnedFile*a=&p->records[i].owned;
        if(equal_key(f->key,a->key)&&f->decoded.data==a->decoded.data&&f->decoded.size==a->decoded.size){
            const MarvelHeroClassSourceRecord*r=p->records+i;
            return !r->borrowed||(r->borrowed_owner&&
               marvel_retained_anim_read(r->borrowed_owner,f->key)==r->borrowed&&
               r->borrowed->source_generation==p->generation&&
               r->borrowed->source_data.data==f->decoded.data&&r->borrowed->source_data.size==f->decoded.size&&
               marvel_retained_anim_owns(r->borrowed_owner,r->borrowed));
        }}
    return false;
}
static bool open_owned(MarvelStage01HeroClassLoadPreflight*p,const char*logical,const char*physical,size_t cap,MarvelHeroClassOwnedFile*out)
{
    if(!p||p->count>=32||strlen(logical)>=sizeof p->records[0].key||strlen(physical)>=sizeof p->records[0].physical)return false;
    for(size_t i=0;i<p->count;++i)if(equal_key(key(logical),p->records[i].owned.key))return false;
    uint8_t*data=malloc(cap);if(!data)return false;
    MarvelXboxOwnedFiles file={.compressed_limit=cap};MarvelCookedFileOps ops=marvel_xbox_owned_file_ops(&file);
    MarvelCookedBytes bytes={0};
    if(marvel_cooked_open_typed(key(physical),&ops,p->path,sizeof p->path,data,cap,p->window,sizeof p->window,&bytes)!=MARVEL_COOKED_CONTENT_OK||bytes.data!=data){
        free(data);return false;}
    MarvelHeroClassSourceRecord*r=p->records+p->count;
    memcpy(r->key,logical,strlen(logical)+1);memcpy(r->physical,physical,strlen(physical)+1);
    r->owned=(MarvelHeroClassOwnedFile){key(r->key),bytes,p->generation};++p->count;if(out)*out=r->owned;return true;
}
static void progress(MarvelStage01HeroClassLoadPreflight*p,uint32_t step){p->step=step;if(p->guest_progress){p->guest_progress[0]=step;p->guest_progress[1]=(uint32_t)p->folder_count;}}
static bool enumerate(MarvelStage01HeroClassLoadPreflight*p,bool load)
{
    DIR*d=opendir("D:/Marvel/Characters");if(!d)return false;size_t n=0;bool ok=true;
    struct dirent*e;while((e=readdir(d))){
        const char*name=e->d_name;if(!strcmp(name,".")||!strcmp(name,".."))continue;
        size_t len=strlen(name);if(e->d_type!=DT_REG||len<=5||strcmp(name+len-5,".zpbn")||n>=MARVEL_HERO_CLASS_CHARACTER_ROWS){ok=false;break;}
        char logical[128];int chars=snprintf(logical,sizeof logical,"Characters\\%.*s",(int)(len-5),name);
        if(chars<0||(size_t)chars>=sizeof logical){ok=false;break;}
        if(load){if(!open_owned(p,logical,logical,65536,p->folder+n)){ok=false;break;}}
        else if(!equal_key(key(logical),p->folder[n].key)||!owns_file(p,p->folder+n)){ok=false;break;}
        ++n;if(load){p->folder_count=n;if(p->guest_progress)p->guest_progress[1]=(uint32_t)n;}
    }
    closedir(d);if(load)p->folder_count=n;return ok&&n==MARVEL_HERO_CLASS_CHARACTER_ROWS;
}
static bool owns_folder(void*ctx,const MarvelHeroClassOwnedFile*files,size_t count)
{
    MarvelStage01HeroClassLoadPreflight*p=ctx;
    if(!p||!files||count!=p->folder_count||count!=MARVEL_HERO_CLASS_CHARACTER_ROWS||!p->folder_verified||p->verified_folder_generation!=p->generation)return false;
    for(size_t i=0;i<count;++i)if(!equal_key(files[i].key,p->folder[i].key)||
       files[i].decoded.data!=p->folder[i].decoded.data||files[i].decoded.size!=p->folder[i].decoded.size||!owns_file(p,files+i))return false;
    return true;
}
static bool digest(const char*s,uint8_t out[32])
{
    if(!s||strlen(s)!=64)return false;
    for(unsigned i=0;i<32;++i){unsigned n=0;for(unsigned j=0;j<2;++j){char c=s[2*i+j];
        if(c>='0'&&c<='9')n=n*16u+(unsigned)(c-'0');else if(c>='a'&&c<='f')n=n*16u+(unsigned)(c-'a'+10);else return false;}out[i]=(uint8_t)n;}
    return true;
}
static bool prepare_class_inputs(MarvelStage01HeroClassLoadPreflight*p,
    const MarvelStage01SourceAdmission*source,MarvelAttackFXRuntime*fx,MarvelRetainedAnimOwner*external,const char*sha)
{
    const MarvelNativeAttackOwner*attack=marvel_attack_fx_runtime_attack_owner(fx);
    if(!p||p->step||!source||!source->admitted||!attack||!marvel_native_attack_owner_still_live(attack)||
       !attack->source_generation||(!external&&!sha))return false;
    p->generation=attack->source_generation;progress(p,1);
    if(!enumerate(p,true))return false;
    progress(p,2);MarvelHeroClassOwnedFile body={0},menu={0};
    if(!open_owned(p,"Player\\Nova","Actor2d/Player/Nova",65536,&body)||
        !open_owned(p,"Menu\\Project\\GrabReaction","Menu/Project/GrabReaction",65536,&menu))return false;
    MarvelRetainedAnimOwner*animations=external?external:&p->animations;
    if(external&&!external->accepted_manifest)return false;
    if(!external){
    size_t n=0;void*m=dataReadFile("manifest/RoomActors.manb",&n);uint8_t actual[32],wanted[32];
    if(!m||!n||!digest(sha,wanted))return false;marvel_source_sha256(m,n,actual);
    if(memcmp(actual,wanted,32)||!marvel_retained_anim_manifest_read(&p->animations,(MarvelCookedBytes){m,n}))return false;
    free(m);
    }
    progress(p,3);
    /* Exact independently decoded Nova class primary+source fixed base
     * Character.Init resource IDs; no selected user, no unrelated enemy
     * resident sheets duplicating memory within the isolated class scope. */
    const char*keys[]={"Animations/Players/Nova/Nova","Animations/HUD/Special/Special",
        "Animations/HUD/Players/Players","Animations/FX/Swap/Swap","Animations/Shadow/Shadow"};
    for(unsigned i=0;i<sizeof keys/sizeof keys[0];++i){
        const MarvelRetainedAnimAsset *already=marvel_retained_anim_read(animations,key(keys[i]));
        if(already){
            /* Adopt the real accepted retained master's original immutable
             * source occurrence without decoding a duplicate source buffer.
             * BodyOwner must requalify the exact source pointer and live
             * native backing through the same retained owner. */
            if(!external||already->source_generation!=p->generation||!marvel_retained_anim_owns(animations,already)||
               !already->source_data.data||!already->source_data.size||p->count>=32||
               strlen(keys[i])>=sizeof p->records[0].key)return false;
            MarvelHeroClassSourceRecord *r=p->records+p->count;
            memcpy(r->key,keys[i],strlen(keys[i])+1);
            r->owned=(MarvelHeroClassOwnedFile){key(r->key),already->source_data,p->generation};
            r->borrowed=already;r->borrowed_owner=animations;
            ++p->count;continue;
        }
        MarvelHeroClassOwnedFile a={0};if(!open_owned(p,keys[i],keys[i],512*1024,&a)||
            !marvel_retained_anim_load(animations,a.key,a.decoded,p->generation))return false;
    }
    progress(p,4);
    /* Actual read-only D:/Marvel/Characters XISO directory is enumerated a
     * second time before issuing its immutable source-generation receipt.
     * Every subsequent catalog/BodyLease revalidation matches all ordered
     * captured original key/pointer/extents; no repeated physical DVD
     * readdir on the identical read-only mounted source occurrence. */
    if(!enumerate(p,false))return false;
    p->folder_verified=true;p->verified_folder_generation=p->generation;
    p->source_ops=(MarvelHeroClassSourceOps){p,owns_file,owns_folder};
    if(!marvel_hero_class_inputs_prepare(&p->inputs,&p->source_ops,p->folder,p->folder_count,body,menu,
        animations,fx,&p->serial))return false;
    p->prepared=true;progress(p,5);return true;
}
bool marvel_stage01_hero_class_prepare_inputs(MarvelStage01HeroClassLoadPreflight*p,
    const MarvelStage01SourceAdmission*source,MarvelAttackFXRuntime*fx,MarvelRetainedAnimOwner*same_retained_owner)
{
    return same_retained_owner&&prepare_class_inputs(p,source,fx,same_retained_owner,NULL);
}
bool marvel_stage01_hero_class_load_preflight(MarvelStage01HeroClassLoadPreflight*p,
    const MarvelStage01SourceAdmission*source,MarvelAttackFXRuntime*fx,MarvelParticleRuntimeOwner*particle,const char*sha)
{
    if(!particle||!prepare_class_inputs(p,source,fx,NULL,sha))return false;
    p->passed=marvel_stage01_hero_class_proof_run(&p->proof,source,&p->inputs.assets,particle,
        p->inputs.character_id,p->inputs.template_id);
    if(p->passed)progress(p,6);
    return p->passed;
}

static bool catalog_folder(void*ctx,uint64_t manager,uint64_t gen,
    const MarvelStage01CharacterInfo*const*rows,size_t count)
{
    MarvelStage01HeroClassLoadPreflight*p=ctx;
    if(!p||manager!=p->inputs.character_manager||gen!=p->generation||!rows||
       !owns_folder(p,p->folder,count))return false;
    for(size_t i=0;i<count;i++)if(rows[i]!=p->inputs.characters+i||
      rows[i]->source.data!=p->folder[i].decoded.data||rows[i]->source.size!=p->folder[i].decoded.size)return false;
    return true;
}
static bool owns_catalog_only(void*ctx,const MarvelSourceCharacterCatalog*c)
{
    MarvelStage01HeroClassLoadPreflight*p=ctx;
    return p&&p->prepared&&c==&p->inputs.catalog&&c->sealed&&!c->failed&&
       catalog_folder(p,p->inputs.character_manager,p->generation,p->inputs.rows,p->folder_count);
}
bool marvel_stage01_class_character_catalog_only(MarvelStage01HeroClassLoadPreflight*p,uint64_t gen)
{
    if(!p||p->step||!gen)return false;
    p->generation=gen;progress(p,1);
    if(!enumerate(p,true)||!enumerate(p,false))return false;
    p->folder_verified=true;p->verified_folder_generation=gen;progress(p,2);
    p->inputs.character_manager=++p->serial;
    for(size_t j=0;j<p->folder_count;j++){
        p->inputs.character_fields[j]=calloc(1024,sizeof *p->inputs.character_fields[j]);
        if(!p->inputs.character_fields[j]||
          !marvel_stage01_character_info_decode(p->folder[j].decoded,++p->serial,gen,
             p->inputs.character_fields[j],1024,p->inputs.characters+j))return false;
        p->inputs.rows[j]=p->inputs.characters+j;
    }
    if(!marvel_source_character_catalog_load(&p->inputs.catalog,p->inputs.character_manager,gen,
       p->inputs.rows,p->folder_count,catalog_folder,p))return false;
    p->inputs.player_ops=(MarvelSourcePlayerOps){.ctx=p,.owns_catalog=owns_catalog_only};
    p->prepared=true;progress(p,3);
    return owns_catalog_only(p,&p->inputs.catalog);
}
