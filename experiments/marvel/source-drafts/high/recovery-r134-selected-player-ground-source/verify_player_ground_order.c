#include "marvel_source_player_ground_order.h"
#include <assert.h>
#include <stdio.h>
typedef struct F{bool base_ok,base,flight_ok,flight;unsigned b,f;}F;
static bool base(void*u,bool*out){F*x=u;assert(!x->b&&!x->f);++x->b;if(!x->base_ok)return false;*out=x->base;return true;}
static bool flight(void*u,bool*out){F*x=u;assert(x->b==1&&!x->f);++x->f;if(!x->flight_ok)return false;*out=x->flight;return true;}
int main(void){
 F x={true,true,false,false};bool out=false;
 assert(marvel_source_player_ground_order(&x,base,flight,&out)&&out&&x.b==1&&x.f==0);
 x=(F){true,false,true,true};out=false;
 assert(marvel_source_player_ground_order(&x,base,flight,&out)&&out&&x.b==1&&x.f==1);
 x=(F){true,false,true,false};out=true;
 assert(marvel_source_player_ground_order(&x,base,flight,&out)&&!out&&x.b==1&&x.f==1);
 x=(F){true,false,false,false};out=true;
 assert(!marvel_source_player_ground_order(&x,base,flight,&out)&&out&&x.b==1&&x.f==1);
 x=(F){false,false,true,true};out=true;
 assert(!marvel_source_player_ground_order(&x,base,flight,&out)&&out&&x.b==1&&x.f==0);
 x=(F){true,false,true,true};out=true;
 assert(!marvel_source_player_ground_order(&x,base,NULL,&out)&&out&&x.b==1&&!x.f);
 puts("PASS original ground getter order, short circuit, honest failure; host callback fixture only");
}
