/* HOST ONLY actual typed Player source and numeric raw FNA fixture.
 * Validates source mapping/threshold/edge, not native input, selected
 * participant, actual stage or user consent. */
#include "marvel_stage01_source_gameplay_controller.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static void test(const MarvelCookedPlayerInputCatalog*c,unsigned index,TmnxOriginalPadSample *r,bool just,bool expected)
{bool b;float v;assert(marvel_source_gameplay_default_action(c,c->actions+index,r,just,&b,&v));assert(b==expected&&(b?v>0:v==0));}
int main(int argc,char**argv)
{
    assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,2);long n=ftell(f);rewind(f);
    uint8_t*bytes=malloc(n);assert(bytes&&fread(bytes,1,n,f)==(size_t)n);fclose(f);
    MarvelCookedPlayerInputAction actions[15];MarvelCookedPlayerInputData inputs[28];MarvelCookedPlayerInputDirection directions[2];
    MarvelCookedPlayerInputCatalog c={.actions=actions,.inputs=inputs,.directions=directions,.action_capacity=15,.input_capacity=28,.direction_capacity=2};
    assert(marvel_cooked_player_input_catalog_read((MarvelCookedBytes){bytes,n},&c,NULL));
    TmnxOriginalPadSample r={.scan_epoch=1,.attachment_generation=1,.attached=true,.previous_attached=true};
    for(unsigned i=0;i<15;++i)test(&c,i,&r,false,false);
    const unsigned physical[]={0,2,3,7};
    for(unsigned i=0;i<4;++i){
        r.current.buttons=1u<<physical[i];r.previous.buttons=0;
        for(unsigned j=0;j<4;++j)test(&c,j,&r,true,j==i);
        r.previous.buttons=r.current.buttons;test(&c,i,&r,true,false);test(&c,i,&r,false,true);
    }
    r.current.buttons=1u<<1;r.previous.buttons=0;test(&c,12,&r,true,true);
    r.current.buttons=1u<<6;test(&c,14,&r,true,true);test(&c,13,&r,true,false);
    r.current.buttons=0;r.current.axis[4]=32767;test(&c,13,&r,true,true);test(&c,14,&r,true,true);
    r.previous.axis[4]=32767;test(&c,14,&r,true,false);test(&c,14,&r,false,true);
    r.current.axis[4]=r.previous.axis[4]=0;
    r.current.buttons=1u<<14;test(&c,11,&r,true,true);test(&c,10,&r,true,false);
    r.current.buttons=0;r.current.axis[0]=32767;test(&c,7,&r,true,true);test(&c,6,&r,true,false);
    r.previous.axis[0]=32767;test(&c,7,&r,true,false);test(&c,7,&r,false,true);
    r.current.axis[0]=2000;test(&c,7,&r,false,false);
    r.current.axis[0]=0;r.previous.axis[0]=0;r.current.axis[1]=-32767;test(&c,4,&r,true,true);test(&c,5,&r,true,false);
    r.attached=false;for(unsigned i=0;i<15;++i)test(&c,i,&r,true,false);
    const int32_t original=inputs[0].input_id;inputs[0].input_id=2;bool hit;float value;
    assert(!marvel_source_gameplay_default_action(&c,actions,&r,false,&hit,&value));inputs[0].input_id=original;
    printf("HOST actual Player typed %zu bytes, 15/28/2 source rows; exact jump, attack, power, special, defense, swap+ShowID, movement axis/Dpad current+edge, disconnect; altered mapping refused. No live native input or consent.\n",(size_t)n);
    free(bytes);return 0;
}
