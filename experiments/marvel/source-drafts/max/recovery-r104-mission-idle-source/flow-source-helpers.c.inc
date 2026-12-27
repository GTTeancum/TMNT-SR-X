bool marvel_frontend_flow_actual_mission_move_sound(MarvelFrontendFlow*f,const MarvelFrontendMissionItem*i,uint64_t v,void*u,
 bool(*owns)(void*,const MarvelFrontendFlow*,const MarvelFrontendMissionItem*,uint64_t))
{
 if(!f||!u||!owns||!i||!v||!f->audio_source_occurrence_required||f->request_live||f->visit!=v||
    !current(f,MARVEL_NY_NATIVE_MISSION_SELECT)||!f->contexts||f->contexts->pending||f->selected>=f->item_count||
    i!=f->items+f->selected||!i->live||!i->item||!i->stage||!owns(u,f,i,v))return false;
 return source_audio(f,"MenuMoveCursorSound",false);
}
bool marvel_frontend_flow_actual_mission_accept(MarvelFrontendFlow*f,const MarvelFrontendMissionItem*i,const MarvelSourceMenuButtonSample*s,void*u,
 bool(*owns)(void*,const MarvelFrontendFlow*,const MarvelFrontendMissionItem*,const MarvelSourceMenuButtonSample*))
{
 if(!f||!s||!u||!owns||!i||!f->audio_source_occurrence_required||f->request_live||f->visit!=s->visit||s->controller!=f->controller||
    !s->connected||!s->attachment_generation||!s->scan_epoch||!current(f,MARVEL_NY_NATIVE_MISSION_SELECT)||
    !f->contexts||f->contexts->pending||f->selected>=f->item_count||i!=f->items+f->selected||!i->live||!i->item||!i->stage||
    !f->actual_mission_launch||!f->actual_mission_launch_ctx||!owns(u,f,i,s))return false;
 /* Existing R63 source owner independently claims real late source
    Accept and decides actual Mode/FSM/locked/host and #1891 request. */
 return f->actual_mission_launch(f->actual_mission_launch_ctx,f,i,s,source_audio,request);
}
