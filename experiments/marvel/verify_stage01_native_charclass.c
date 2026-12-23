/* Host-only exact authored common CharClass projection check. The
 * additional nonserialized fields are explicit test fixtures; no actual
 * resource lease, body materialization or game runtime is claimed. */
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "marvel_stage01_native_charclass.h"

static MarvelCookedBytes bytes(const char *s){return (MarvelCookedBytes){(const uint8_t *)s,strlen(s)};}
static MarvelCookedBytes file(const char *path)
{
    FILE *f=fopen(path,"rb"); assert(f);
    assert(!fseek(f,0,SEEK_END)); long n=ftell(f); assert(n>0); rewind(f);
    uint8_t *b=malloc((size_t)n); assert(b && fread(b,1,(size_t)n,f)==(size_t)n); fclose(f);
    return (MarvelCookedBytes){b,(size_t)n};
}
static void line(FILE *f,char *s,size_t cap)
{ assert(fgets(s,(int)cap,f)); s[strcspn(s,"\r\n")]=0; }
static void check(const char *body,const char *keys,const MarvelCookedStage01Globals *globals)
{
    MarvelCookedBytes raw=file(body); char t[128],anim[128];
    FILE *f=fopen(keys,"rb"); assert(f); line(f,t,sizeof t); line(f,anim,sizeof anim); fclose(f);
    MarvelCookedRoleField fields[256]={0};
    MarvelStage01BodySource src={.actor_template_key=bytes(t),.character_animator_key=bytes(anim),.payload=raw};
    MarvelStage01BodyInput input;
    assert(marvel_stage01_body_input_decode(&src,fields,256,&input));
    /* Unserialized values in this projection-only test are NOT claimed
     * original observations; live source proof intentionally absent. */
    MarvelStage01NativeCharClassInputs in={.globals=globals,.game_settings_owner=1,
        .extras={.original_class_owner=2,.can_grab=true,.height=20}};
    CharClass c={0};
    assert(marvel_stage01_native_charclass_project(&input,&in,&c));
    assert(c.walkSpeed==input.walk_speed && c.walkAcceleration==input.walk_acceleration &&
        c.runSpeed==input.run_speed && c.runAcceleration==input.run_acceleration &&
        c.collisionBox.x==input.collision_box[0] && c.collisionBox.y==input.collision_box[1] &&
        c.collisionBox.w==input.collision_box[2] && c.collisionBox.h==input.collision_box[3] &&
        c.cameraMarginX==input.camera_offset_horizontal && c.cameraMarginY==input.camera_offset_vertical &&
        c.gravityAcceleration==globals->gravity_acceleration &&
        c.gravityMaxSpeed==globals->gravity_max_speed &&
        c.jumpGravityAcceleration==globals->jump_gravity_acceleration);
    assert(strlen(c.idleAnim)==input.character_clips[0].size &&
        !memcmp(c.idleAnim,input.character_clips[0].data,input.character_clips[0].size));
    assert(!marvel_stage01_native_charclass_from_live_source(NULL,&in,NULL,&c));
    printf("%s native CharClass typed projection: %dx%d walk %.3f run %.3f gravity %.3f/%0.3f authored MaxHP %d; live owner gate rejects fixture\n",
        t,c.collisionBox.w,c.collisionBox.h,c.walkSpeed,c.runSpeed,c.gravityAcceleration,c.gravityMaxSpeed,c.maxHP);
    free((void *)raw.data);
}
int main(int argc,char **argv)
{
    if (argc!=6) { fprintf(stderr,"usage: %s GameSettings.decoded bodyA keysA bodyB keysB\n",argv[0]); return 2; }
    MarvelCookedBytes raw=file(argv[1]); MarvelCookedStage01Globals globals;
    assert(marvel_cooked_game_settings_read(raw,NULL,&globals,NULL)==MARVEL_GAME_SETTINGS_OK);
    check(argv[2],argv[3],&globals); check(argv[4],argv[5],&globals);
    free((void *)raw.data);
}
