/* R104 exact new Mission source bridge, not legacy MissionTick. */
bool marvel_frontend_flow_actual_mission_move_sound(MarvelFrontendFlow*,const MarvelFrontendMissionItem*,uint64_t,void*,bool(*)(void*,const MarvelFrontendFlow*,const MarvelFrontendMissionItem*,uint64_t));
bool marvel_frontend_flow_actual_mission_accept(MarvelFrontendFlow*,const MarvelFrontendMissionItem*,const MarvelSourceMenuButtonSample*,void*,bool(*)(void*,const MarvelFrontendFlow*,const MarvelFrontendMissionItem*,const MarvelSourceMenuButtonSample*));
