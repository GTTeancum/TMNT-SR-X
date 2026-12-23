/* Host regression, never an Xbox boot test. Feed decompressed original
 * InputActions/Player.zpbn bytes through stdin in the private workspace.
 * The nonempty alternate-name case modifies only a separate test buffer. */
#include "cooked_player_input_catalog.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint8_t original[128*1024],changed[128*1024+32];
static MarvelCookedPlayerInputAction actions[128];
static MarvelCookedPlayerInputData inputs[256];
static MarvelCookedPlayerInputDirection directions[32];
static MarvelCookedPlayerInputCatalog catalog={
    .actions=actions,.inputs=inputs,.directions=directions,
    .action_capacity=128,.input_capacity=256,.direction_capacity=32
};
static bool read_tag(MarvelCookedReader *r,const char *value)
{
    MarvelCookedBytes t;
    return marvel_cooked_string(r,&t)&&marvel_cooked_string_equals(t,value);
}
static bool rejected(MarvelCookedBytes payload)
{
    size_t bad=0;
    return !marvel_cooked_player_input_catalog_read(payload,&catalog,&bad)&&
        !catalog.accepted_payload.data&&!catalog.action_count&&!catalog.input_count&&!catalog.direction_count;
}
int main(void)
{
    const size_t n=fread(original,1,sizeof original,stdin);
    size_t bad=0;
    if (!feof(stdin)||!n||!marvel_cooked_player_input_catalog_read(
            (MarvelCookedBytes){original,n},&catalog,&bad)||
        catalog.action_count!=15||catalog.input_count!=28||catalog.direction_count!=2) {
        fprintf(stderr,"Original Player catalog parse failed at %zu\n",bad);return 1;
    }
    printf("Original typed EOF: %zu actions, %zu InputData, %zu direction sets\n",
        catalog.action_count,catalog.input_count,catalog.direction_count);

    /* Locate AlternateActionName using the actual reader order, not a
     * hardcoded byte index. In this retained asset it is empty. */
    MarvelCookedReader r={.bytes={original,n}};
    int32_t count,type;
    if (!read_tag(&r,"ParisSerializer.InputActionSetReadWriter")||
        !marvel_cooked_i32(&r,&count)||count!=15||
        !read_tag(&r,"ParisSerializer.InputActionReadWriter")||
        !marvel_cooked_i32(&r,&type)) return 2;
    const size_t offset=r.at;
    MarvelCookedBytes alt,name;
    if (!marvel_cooked_string(&r,&alt)||alt.size||r.at!=offset+1||
        !marvel_cooked_string(&r,&name)||!marvel_cooked_string_equals(name,"PlayerJump"))
        return 3;

    static const char replacement[]="AlternateJump";
    const size_t len=sizeof replacement-1;
    if (n+len>sizeof changed) return 4;
    memcpy(changed,original,offset);
    changed[offset]=(uint8_t)len; /* short .NET string length prefix */
    memcpy(changed+offset+1,replacement,len);
    memcpy(changed+offset+1+len,original+offset+1,n-offset-1);
    if (!marvel_cooked_player_input_catalog_read((MarvelCookedBytes){changed,n+len},&catalog,&bad)||
        !marvel_cooked_string_equals(catalog.actions[0].alternate_action_name,replacement)||
        !marvel_cooked_string_equals(catalog.actions[0].name,"PlayerJump")||
        catalog.input_count!=28||catalog.direction_count!=2) {
        fprintf(stderr,"Nonempty alternate-name parse failed at %zu\n",bad);return 5;
    }
    puts("Nonempty AlternateActionName retained; following Name, inputs and direction rows intact");

    /* Truncated string, first InputData body and final source name all
     * refuse and leave no published accepted catalog. */
    if (!rejected((MarvelCookedBytes){changed,offset+1+len-1})) return 6;
    size_t first_body;
    /* rejected invalidates catalog counts, so reparse before addressing a
     * successful borrowed InputData row. */
    if (!marvel_cooked_player_input_catalog_read((MarvelCookedBytes){changed,n+len},&catalog,&bad))
        return 7;
    first_body=(size_t)(catalog.inputs[0].body.data-changed);
    if (first_body>=n+len||!rejected((MarvelCookedBytes){changed,first_body+33})) return 8;
    if (!rejected((MarvelCookedBytes){original,n-1})) return 9;
    puts("Truncation regressions: rejected alternate string, InputData body and final set name");
    return 0;
}
