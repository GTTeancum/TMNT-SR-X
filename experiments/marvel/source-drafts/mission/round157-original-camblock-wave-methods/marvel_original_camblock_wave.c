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

static bool closure_item(const MarvelOriginalWaveDuplicateGroupOps *o,void *ctx,const MarvelOriginalDuplicateClosure *c,MarvelOriginalCamBlock *self,const MarvelOriginalWaveInfo **out)
{
    int32_t i;const MarvelOriginalWaveList *list=NULL;
    return self&&o->duplicate.wave.get_waves&&o->duplicate.wave.get_waves(ctx,self,&list)&&o->closure_read_i&&o->closure_read_i(ctx,c,&i)&&list&&o->duplicate.wave.list_item&&o->duplicate.wave.list_item(ctx,list,i,out);
}
static bool need_predicate(const MarvelOriginalWaveDuplicateGroupOps *o,void *ctx,const MarvelOriginalDuplicateClosure *c,const MarvelOriginalWaveToDuplicate *record,bool *out)
{
    const MarvelOriginalGroupId *lhs=NULL,*rhs=NULL;MarvelOriginalCamBlock *self=NULL;const MarvelOriginalWaveInfo *w=NULL;
    if(!record||!o->need_read_group||!o->need_read_group(ctx,record,&lhs)||!o->closure_read_self||!o->closure_read_self(ctx,c,&self)||!closure_item(o,ctx,c,self,&w)||!w||!o->duplicate.get_group_id||!o->duplicate.get_group_id(ctx,w,&rhs))return false;
    *out=lhs==rhs;return true;
}
static bool add_need(const MarvelOriginalWaveDuplicateGroupOps *o,void *ctx,MarvelOriginalDuplicateClosure *c,MarvelOriginalCamBlock *self,MarvelOriginalWaveDuplicateList *needs,int32_t j)
{
    const MarvelOriginalDuplicatePredicate *pred=NULL;MarvelOriginalWaveToDuplicate *need=NULL;MarvelOriginalDuplicateIndexList *idx=NULL;
    if(!o->closure_read_predicate||!o->closure_read_predicate(ctx,c,&pred))return false;
    if(!pred){if(!o->new_predicate||!o->new_predicate(ctx,o,c,need_predicate,&pred)||!pred||!o->closure_write_predicate||!o->closure_write_predicate(ctx,c,pred))return false;}
    if(!o->needs_find||!o->needs_find(ctx,needs,pred,&need))return false;
    if(!need){
        const MarvelOriginalWaveInfo *w=NULL;const MarvelOriginalGroupId *group=NULL;
        if(!o->new_need||!o->new_need(ctx,&need)||!need||!closure_item(o,ctx,c,self,&w)||!w||!o->duplicate.get_group_id||!o->duplicate.get_group_id(ctx,w,&group)||!o->need_write_group||!o->need_write_group(ctx,need,group)||!o->need_write_size||!o->need_write_size(ctx,need,1)||!o->needs_add||!o->needs_add(ctx,needs,need))return false;
    }else{
        int32_t size;
        if(!o->need_read_size||!o->need_read_size(ctx,need,&size)||!o->need_write_size||!o->need_write_size(ctx,need,increment_index(size)))return false;
    }
    return o->get_duplicate_indexes&&o->get_duplicate_indexes(ctx,self,&idx)&&idx&&o->indexes_add&&o->indexes_add(ctx,idx,j);
}
static bool scan_duplicate_needs(const MarvelOriginalWaveDuplicateGroupOps *o,void *ctx,MarvelOriginalDuplicateClosure *c,MarvelOriginalCamBlock *self,MarvelOriginalWaveDuplicateList *needs)
{
    const MarvelOriginalCamBlockWaveOps *w=&o->duplicate.wave;
    for(;;){
        int32_t i,n,j;MarvelOriginalDuplicateIndexList *idx=NULL;bool contains;
        if(!o->closure_read_i(ctx,c,&i)||!count_of_waves(w,self,&n))return false;
        if(i>=n)break;
        if(!o->get_duplicate_indexes||!o->get_duplicate_indexes(ctx,self,&idx)||!o->closure_read_i(ctx,c,&i)||!idx||!o->indexes_contains||!o->indexes_contains(ctx,idx,i,&contains))return false;
        if(!contains){
            if(!o->closure_read_i(ctx,c,&i))return false;
            j=increment_index(i);
            for(;;){
                const MarvelOriginalWaveInfo *a=NULL,*b=NULL;const MarvelOriginalSourceString *left=NULL,*right=NULL;bool equal;int32_t am,bm;
                if(!count_of_waves(w,self,&n))return false;
                if(j>=n)break;
                if(!closure_item(o,ctx,c,self,&a)||!duplicate_group_name(&o->duplicate,a,&left)||!item_of_waves(w,self,j,&b)||!duplicate_group_name(&o->duplicate,b,&right)||!o->duplicate.source_string_equal||!o->duplicate.source_string_equal(ctx,left,right,&equal))return false;
                if(equal){
                    if(!closure_item(o,ctx,c,self,&a)||!a||!w->read_available_difficulty||!w->read_available_difficulty(ctx,a,&am)||!item_of_waves(w,self,j,&b)||!b||!w->read_available_difficulty(ctx,b,&bm))return false;
                    if(((uint32_t)am&(uint32_t)bm)&&!add_need(o,ctx,c,self,needs,j))return false;
                }
                j=increment_index(j);
            }
        }
        if(!o->closure_read_i(ctx,c,&i)||!o->closure_write_i(ctx,c,increment_index(i)))return false;
    }
    return true;
}
static bool publish_needs(const MarvelOriginalWaveDuplicateGroupOps *o,void *ctx,MarvelOriginalWaveDuplicateList *needs)
{
    MarvelOriginalWaveDuplicateEnumerator *e=NULL;bool ok=true,more;
    if(!o->open_needs||!o->dispose_needs||!o->open_needs(ctx,needs,&e)||!e)return false;
    for(;;){
        const MarvelOriginalWaveToDuplicate *need=NULL;const MarvelOriginalGameObjectPoolManager *pool=NULL;const MarvelOriginalGroupId *group=NULL;int32_t size;
        if(!o->move_need||!o->move_need(ctx,e,&more)){ok=false;break;}
        if(!more)break;
        if(!o->current_need||!o->current_need(ctx,e,&need)||!o->get_pool_manager||!o->get_pool_manager(ctx,&pool)||!need||!o->need_read_group||!o->need_read_group(ctx,need,&group)||!o->need_read_size||!o->need_read_size(ctx,need,&size)||!pool||!o->add_instanced_group_pool||!o->add_instanced_group_pool(ctx,pool,group,size,false,0)){ok=false;break;}
    }
    if(!o->dispose_needs(ctx,e))ok=false;
    return ok;
}
bool marvel_original_camblock_handle_multiple_instance_groups(const MarvelOriginalWaveDuplicateGroupOps *o,MarvelOriginalCamBlock *self)
{
    if(!o||!self)return false;
    void *ctx=o->duplicate.wave.ctx;MarvelOriginalDuplicateClosure *c=NULL;const MarvelOriginalContextManager *cm=NULL;MarvelOriginalWaveDuplicateList *needs=NULL;bool editor;
    if(!o->new_closure||!o->new_closure(ctx,&c)||!c||!o->closure_write_self||!o->closure_write_self(ctx,c,self)||!o->get_context_manager||!o->get_context_manager(ctx,&cm)||!cm||!o->get_editor_mode||!o->get_editor_mode(ctx,cm,&editor))return false;
    if(editor)return true;
    if(!o->new_needs_list||!o->new_needs_list(ctx,&needs)||!needs||!o->closure_write_i||!o->closure_write_i(ctx,c,0)||!o->closure_read_i||!scan_duplicate_needs(o,ctx,c,self,needs))return false;
    return publish_needs(o,ctx,needs);
}

bool marvel_original_camblock_should_ignore_wave_threshold(const MarvelOriginalCamBlockWaveOps *o,const MarvelOriginalCamBlock *self,bool *out)
{
    bool has_next;
    if(!out||!marvel_original_camblock_has_next_wave(o,self,&has_next))return false;
    *out=!has_next;return true;
}
