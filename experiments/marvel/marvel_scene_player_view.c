#include "marvel_scene_player_view.h"
#include <string.h>

static bool usable(const MarvelScenePlayerView *v)
{
    return v&&v->selected_marvel_profile&&v->identity&&v->identity->scene&&
           v->seats&&v->seats->count<=MARVEL_SCENE_SEATS;
}

typedef struct {
    const MarvelScenePlayerView *live;
    MarvelScenePlayerView source;
    const Scene *scene;
    MarvelSceneParticipants roster;
} MarvelSeatPublication;

static bool publication_still_matches(const MarvelSeatPublication *p)
{
    const MarvelScenePlayerView *v=p->live;
    const MarvelScenePlayerView *captured=&p->source;
    if(!v->selected_marvel_profile||v->identity!=captured->identity||
       v->seats!=captured->seats||v->read_player_flag!=captured->read_player_flag||
       v->ctx!=captured->ctx||captured->identity->scene!=p->scene||
       captured->seats->count!=p->roster.count) return false;
    for(unsigned n=0;n<p->roster.count;++n){
        const MarvelSceneSeat *a=&p->roster.seats[n],*b=&captured->seats->seats[n];
        if(a->participant!=b->participant||a->player_id!=b->player_id||a->count!=b->count)
            return false;
        for(unsigned k=0;k<a->count;++k)
            if(a->actor[k]!=b->actor[k]) return false;
    }
    return true;
}

static bool publication_read_flag(void *ctx,MarvelSceneIdentity actor,
                                  MarvelScenePlayerProperty flag,bool *out)
{
    const MarvelSeatPublication *p=ctx;
    return publication_still_matches(p)&&
           p->source.read_player_flag(p->source.ctx,actor,flag,out)&&publication_still_matches(p);
}

bool marvel_scene_publish_seat_view(Scene *s,const MarvelScenePlayerView *v)
{
    if(!usable(v)||!s||v->identity->scene!=s||!v->read_player_flag||
       v->seats->count>SCENE_MAX_PLAYERS) return false;
    MarvelSeatPublication captured={v,*v,s,*v->seats};
    for(unsigned n=0;n<captured.roster.count;++n)
        if(captured.roster.seats[n].count>MARVEL_SCENE_HEROES_PER_SEAT) return false;

    struct Player *players[SCENE_MAX_PLAYERS]={0};
    for(unsigned n=0;n<captured.roster.count;++n){
        const MarvelSceneIdentity seat=captured.roster.seats[n].participant;
        MarvelSceneIdentity actor;
        SceneObject *body;
        if(!seat||!marvel_scene_representative(&captured.roster,seat,publication_read_flag,
                                               &captured,&actor)||
           !actor||!marvel_scene_identity_resolve(captured.source.identity,actor,&body)||
           !publication_still_matches(&captured)||!body||body->kind!=OBJ_PLAYER||body->disposed)
            return false;
        for(unsigned j=0;j<n;++j) if(players[j]==(struct Player *)body) return false;
        players[n]=(struct Player *)body; /* existing Scene.c OBJ_PLAYER layout */
    }
    /* A later seat's provider may have detached or disposed an earlier
     * body without a roster mutation. Recheck the retained native bodies
     * without invoking any new provider or publishing a partial view. */
    if(captured.roster.count){
        const int count=s->objectCount;
        if(count<0||count>SCENE_MAX_OBJECTS) return false;
        for(unsigned n=0;n<captured.roster.count;++n){
            const SceneObject *body=(const SceneObject *)players[n];
            const int index=body->index;
            if(index<0||index>=count||s->objects[index]!=body||
               body->kind!=OBJ_PLAYER||body->disposed) return false;
        }
    }
    memcpy(s->players,players,sizeof players);
    s->playerCount=(int)captured.roster.count;
    return true;
}

bool marvel_scene_read_participant_count(const Scene *active_scene,
                                         const MarvelScenePlayerView *v, uint32_t *out)
{
    if(!out||!active_scene||!usable(v)||v->identity->scene!=active_scene) return false;
    /* Source Players.Count is the number of participant keys. A second
     * body appends to the current key's list, without changing this count. */
    *out=(uint32_t)v->seats->count;
    return true;
}

bool marvel_scene_borrow_body(const MarvelScenePlayerView *v,unsigned ordinal,SceneObject **out,
                              MarvelSceneBinding *ownership)
{
    if(!usable(v)||!out||!ownership) return false;
    MarvelSceneBinding binding;
    SceneObject *body;
    if(!marvel_scene_body_at(v->seats,ordinal,&binding)||
       !marvel_scene_identity_resolve(v->identity,binding.actor,&body)||
       !body||body->kind!=OBJ_PLAYER||body->disposed) return false;
    *out=body;
    *ownership=binding;
    return true;
}
