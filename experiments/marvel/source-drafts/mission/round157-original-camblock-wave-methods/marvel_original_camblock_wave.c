#include "marvel_original_camblock_wave.h"
#include <limits.h>
#include <stddef.h>
static int32_t increment_index(int32_t x){return x==INT32_MAX?INT32_MIN:x+1;}
static bool count_of_waves(const MarvelOriginalCamBlockWaveOps *o,const MarvelOriginalCamBlock *b,int32_t *n){
    const MarvelOriginalWaveList *list=NULL;
    return o->get_waves&&o->get_waves(o->ctx,b,&list)&&list&&o->list_count&&o->list_count(o->ctx,list,n)&&*n>=0;
}
static bool item_of_waves(const MarvelOriginalCamBlockWaveOps *o,const MarvelOriginalCamBlock *b,int32_t i,const MarvelOriginalWaveInfo **w){
    const MarvelOriginalWaveList *list=NULL;
    return o->get_waves&&o->get_waves(o->ctx,b,&list)&&list&&o->list_item&&o->list_item(o->ctx,list,i,w);
}
bool marvel_original_camblock_get_next_wave_index(const MarvelOriginalCamBlockWaveOps *o,const MarvelOriginalCamBlock *b,int32_t *out){
    int32_t i;
    if(!o||!b||!out||!o->read_current_index||!o->read_current_index(o->ctx,b,&i))return false;
    i=increment_index(i);
    for(;;){
        int32_t n,difficulty,available;
        const MarvelOriginalWaveInfo *w=NULL;
        bool eligible=false,disabled=false;
        if(!count_of_waves(o,b,&n))return false;
        if(i>=n){*out=i;return true;}
        if(!o->read_difficulty||!o->read_difficulty(o->ctx,b,&difficulty)||
           !o->source_assert||!o->source_assert(o->ctx,difficulty!=0,"Difficulty not set.")||
           !item_of_waves(o,b,i,&w)||!w||!o->read_available_difficulty||!o->read_available_difficulty(o->ctx,w,&available)||
           !o->read_difficulty(o->ctx,b,&difficulty))return false;
        eligible=((uint32_t)available&(uint32_t)difficulty)!=0;
        if(!eligible){
            if(!item_of_waves(o,b,i,&w)||!w||!o->read_start_active||!o->read_start_active(o->ctx,w,&eligible))return false;
        }
        if(eligible){
            if(!item_of_waves(o,b,i,&w)||!w||!o->read_disabled||!o->read_disabled(o->ctx,w,&disabled))return false;
            if(!disabled){*out=i;return true;}
        }
        i=increment_index(i);
    }
}
bool marvel_original_camblock_get_current_wave(const MarvelOriginalCamBlockWaveOps *o,const MarvelOriginalCamBlock *b,const MarvelOriginalWaveInfo **out){
    const MarvelOriginalWaveInfo *intro=NULL,*w=NULL;
    const MarvelOriginalWaveList *list=NULL;
    bool played=false;int32_t i,n;
    if(!o||!b||!out||!o->get_intro_wave||!o->get_intro_wave(o->ctx,b,&intro))return false;
    if(intro){
        if(!o->read_intro_played||!o->read_intro_played(o->ctx,b,&played))return false;
        if(!played){if(!o->get_intro_wave(o->ctx,b,&w))return false;*out=w;return true;}
    }
    if(!o->read_current_index||!o->read_current_index(o->ctx,b,&i))return false;
    if(i<0){*out=NULL;return true;}
    if(!o->read_current_index(o->ctx,b,&i)||!count_of_waves(o,b,&n))return false;
    if(i>=n){*out=NULL;return true;}
    if(!o->get_waves||!o->get_waves(o->ctx,b,&list)||!list||!o->read_current_index(o->ctx,b,&i)||
       !o->list_item||!o->list_item(o->ctx,list,i,&w))return false;
    *out=w;return true;
}
bool marvel_original_camblock_internal_start_wave(const MarvelOriginalCamBlockWaveOps *o,MarvelOriginalCamBlock *b,bool *started){
    const MarvelOriginalWaveInfo *w=NULL;
    if(!o||!b||!started||!o->cleanup_wave||!o->cleanup_wave(o->ctx,b)||
       !marvel_original_camblock_get_current_wave(o,b,&w))return false;
    if(!w){*started=false;return true;}
    if(!o->start_wave_content_and_delay||!o->start_wave_content_and_delay(o->ctx,b,w))return false;
    *started=true;return true;
}
bool marvel_original_camblock_start_wave(const MarvelOriginalCamBlockWaveOps *o,MarvelOriginalCamBlock *b,bool *started){
    bool authority=false,played=false;
    const MarvelOriginalWaveInfo *intro=NULL;
    int32_t i;
    if(!o||!b||!started||!o->read_authority||!o->read_authority(o->ctx,b,&authority)||
       !o->source_assert||!o->source_assert(o->ctx,authority,"Starting wave requires authority")||
       !o->get_intro_wave||!o->get_intro_wave(o->ctx,b,&intro))return false;
    if(intro&&(!o->read_intro_played||!o->read_intro_played(o->ctx,b,&played)))return false;
    if(!intro||played){
        if(!marvel_original_camblock_get_next_wave_index(o,b,&i)||!o->write_current_index||!o->write_current_index(o->ctx,b,i))return false;
    }
    return marvel_original_camblock_internal_start_wave(o,b,started);
}
bool marvel_original_camblock_complete_wave(const MarvelOriginalCamBlockWaveOps *o,MarvelOriginalCamBlock *b,const MarvelOriginalWaveInfo *completed){
    const MarvelOriginalWaveInfo *intro=NULL;bool started=false;
    if(!o||!b||!o->get_intro_wave||!o->get_intro_wave(o->ctx,b,&intro))return false;
    if(completed==intro&&(!o->write_intro_played||!o->write_intro_played(o->ctx,b,true)))return false;
    if(!marvel_original_camblock_start_wave(o,b,&started))return false;
    if(started)return true;
    return o->change_source_state&&o->change_source_state(o->ctx,b,3);
}

bool marvel_original_camblock_has_next_wave(const MarvelOriginalCamBlockWaveOps *o,const MarvelOriginalCamBlock *b,bool *out)
{
    const MarvelOriginalWaveInfo *intro=NULL;
    bool played;
    int32_t i,n;
    if(!o||!b||!out||!o->get_intro_wave||!o->get_intro_wave(o->ctx,b,&intro))return false;
    if(intro){
        if(!o->read_intro_played||!o->read_intro_played(o->ctx,b,&played))return false;
        if(!played){*out=true;return true;}
    }
    if(!marvel_original_camblock_get_next_wave_index(o,b,&i))return false;
    if(i<0){*out=false;return true;}
    if(!count_of_waves(o,b,&n))return false;
    *out=i<n;
    return true;
}

static bool duplicate_group_name(const MarvelOriginalCamBlockDuplicateOps *o,const MarvelOriginalWaveInfo *w,const MarvelOriginalSourceString **s)
{
    const MarvelOriginalGroupId *id=NULL;
    return w&&o->get_group_id&&o->get_group_id(o->wave.ctx,w,&id)&&id&&o->get_id&&o->get_id(o->wave.ctx,id,s);
}
bool marvel_original_camblock_has_duplicate(const MarvelOriginalCamBlockDuplicateOps *o,const MarvelOriginalCamBlock *b,int32_t selected,bool match_difficulty,bool *out)
{
    const MarvelOriginalWaveInfo *original=NULL;
    if(!o||!b||!out||!item_of_waves(&o->wave,b,selected,&original))return false;
    for(int32_t i=0;;++i){
        const MarvelOriginalWaveInfo *candidate=NULL;
        const MarvelOriginalSourceString *left=NULL,*right=NULL;
        int32_t count,a,c;
        bool equal;
        if(!count_of_waves(&o->wave,b,&count))return false;
        if(i>=count){*out=false;return true;}
        if(i==selected)continue;
        if(!item_of_waves(&o->wave,b,i,&candidate)||!duplicate_group_name(o,candidate,&left)||!duplicate_group_name(o,original,&right)||!o->source_string_equal||!o->source_string_equal(o->wave.ctx,left,right,&equal))return false;
        if(!equal)continue;
        if(match_difficulty){
            if(!o->wave.read_available_difficulty||!o->wave.read_available_difficulty(o->wave.ctx,candidate,&a)||!o->wave.read_available_difficulty(o->wave.ctx,original,&c))return false;
            if(!((uint32_t)a&(uint32_t)c))continue;
        }
        *out=true;return true;
    }
}
