#include "marvel_stage01_authored_scene_refresh.h"
bool marvel_stage01_class_local_scope_refresh_before_reset(void*u,const MarvelStage01ClassAdmissionProof*p,SceneObject*b)
{
    MarvelStage01ClassLocalScope*s=u;size_t ordinal;
    if(!s||s->proof!=p||s->failed||!s->reset_active||!s->entered_loading||!gContextLoading||
       s->authored_scene_refreshes>=s->expected_class_count||
       !marvel_stage01_source_registry_refresh_authored(&s->registry,b,&ordinal)||
       (s->authored_scene_refreshes&&ordinal>=s->last_scene_refresh_ordinal)){if(s)s->failed=true;return false;}
    ++s->authored_scene_refreshes;s->last_scene_refresh_ordinal=ordinal;return true;
}

bool marvel_stage01_class_local_scope_refresh_texture(MarvelStage01ClassLocalScope*s,size_t ordinal)
{
    if(!s||s->failed||!s->reset_active||!s->entered_loading||!gContextLoading||s->texture_scene_refreshes>=5||
       !marvel_stage01_source_registry_refresh_texture(&s->registry,ordinal)||
       (s->texture_scene_refreshes&&ordinal>=s->last_texture_refresh_ordinal)){if(s)s->failed=true;return false;}
    ++s->texture_scene_refreshes;s->last_texture_refresh_ordinal=ordinal;return true;
}
