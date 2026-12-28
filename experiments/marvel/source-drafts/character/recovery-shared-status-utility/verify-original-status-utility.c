#include "marvel_original_status_utility.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
struct MarvelOriginalStatusOwner{int opaque;};struct MarvelStatusUtilityHeroInfo{int opaque;};struct MarvelStatusEndCharacterInfo{int opaque;};struct MarvelOriginalStatusList{int opaque;};struct MarvelOriginalStatusRow{int opaque;};
static MarvelOriginalStatusOwner actor;static MarvelStatusUtilityHeroInfo hero;static MarvelStatusEndCharacterInfo info;static MarvelOriginalStatusList list;static MarvelOriginalStatusRow row;static unsigned cases;
typedef struct Fixture{MarvelStatusUtilityMethod method;bool null_hero,null_info,null_list,empty_list;int32_t status;char trace[32];unsigned n,fail;}Fixture;
static Fixture fresh(MarvelStatusUtilityMethod m){Fixture f={0};f.method=m;f.status=4;return f;}
static bool step(Fixture*f,char ch){assert(f->n+1<sizeof f->trace);f->trace[f->n++]=ch;f->trace[f->n]=0;return f->n!=f->fail;}
static bool qualify(void*c,MarvelOriginalStatusOwner*a,MarvelStatusUtilityMethod m){Fixture*f=c;assert(a==&actor&&m==f->method);return step(f,'Q');}
static bool enemy_offset(void*c,MarvelOriginalStatusOwner*a,MarvelStatusStartVector3*v){Fixture*f=c;assert(a==&actor);if(!step(f,'E'))return false;*v=(MarvelStatusStartVector3){-1,2,3};return true;}
static bool current_hero(void*c,MarvelOriginalStatusOwner*a,const MarvelStatusUtilityHeroInfo**v){Fixture*f=c;assert(a==&actor);if(!step(f,'H'))return false;*v=f->null_hero?NULL:&hero;return true;}
static bool char_info(void*c,const MarvelStatusUtilityHeroInfo*h,const MarvelStatusEndCharacterInfo**v){Fixture*f=c;assert(h==&hero);if(!step(f,'I'))return false;*v=f->null_info?NULL:&info;return true;}
static bool info_offset(void*c,const MarvelStatusEndCharacterInfo*i,MarvelStatusStartVector3*v){Fixture*f=c;assert(i==&info);if(!step(f,'D'))return false;*v=(MarvelStatusStartVector3){3,-2,1};return true;}
static bool field(void*c,MarvelOriginalStatusOwner*a,MarvelOriginalStatusList**v){Fixture*f=c;assert(a==&actor);if(!step(f,'L'))return false;*v=f->null_list?NULL:&list;return true;}
static bool list_qualify(void*c,MarvelOriginalStatusList*l,MarvelStatusListMethod m){Fixture*f=c;assert(l==&list&&m==MARVEL_STATUS_LIST_HAS);return step(f,'S');}
static bool count(void*c,MarvelOriginalStatusList*l,int32_t*v){Fixture*f=c;assert(l==&list);if(!step(f,'C'))return false;*v=f->empty_list?0:1;return true;}
static bool item(void*c,MarvelOriginalStatusList*l,int32_t i,MarvelOriginalStatusRow**v){Fixture*f=c;assert(l==&list&&i==0&&!f->empty_list);if(!step(f,'I'))return false;*v=&row;return true;}
static bool type(void*c,MarvelOriginalStatusRow*r,int32_t*v){Fixture*f=c;assert(r==&row);if(!step(f,'T'))return false;*v=f->status;return true;}
static const MarvelStatusUtilityOps ops={qualify,enemy_offset,current_hero,char_info,info_offset,field};
static const MarvelStatusListOps list_ops={.qualify=list_qualify,.count=count,.item=item,.virtual_type=type};
#define NS MARVEL_STATUS_LIST_NOT_STARTED
#define INC MARVEL_STATUS_LIST_INCOMPLETE
#define DONE MARVEL_STATUS_LIST_COMPLETE
#define CO MARVEL_STATUS_UTILITY_CHARACTER_OFFSET
#define EO MARVEL_STATUS_UTILITY_ENEMY_OFFSET
#define PO MARVEL_STATUS_UTILITY_PLAYER_OFFSET
#define CC MARVEL_STATUS_UTILITY_CHARACTER_COSMIC
#define BC MARVEL_STATUS_UTILITY_BREAKABLE_COSMIC
#define MC MARVEL_STATUS_UTILITY_MASTERMOLD_HAND_COSMIC
static void offset(Fixture*f,const char*t,MarvelStatusListResult want,float x,float y,float z){MarvelStatusStartVector3 v={9,8,7};MarvelStatusListResult r=marvel_original_status_link_offset(&ops,f,&actor,f->method,&v);assert(r==want&&!strcmp(t,f->trace)&&v.x==x&&v.y==y&&v.z==z);++cases;}
static void cosmic(Fixture*f,const MarvelStatusListOps*l,const char*t,MarvelStatusListResult want,bool initial,bool expected){bool v=initial;MarvelStatusListResult r=marvel_original_status_is_cosmic_hold(&ops,l,f,&actor,f->method,&v);assert(r==want&&!strcmp(t,f->trace)&&v==expected);++cases;}
int main(void){Fixture f=fresh(CO);offset(&f,"Q",DONE,0,0,0);f=fresh(EO);offset(&f,"QE",DONE,-1,2,3);f=fresh(PO);offset(&f,"QHID",DONE,3,-2,1);f=fresh(PO);f.null_hero=true;offset(&f,"QH",INC,9,8,7);f=fresh(PO);f.null_info=true;offset(&f,"QHI",INC,9,8,7);
 f=fresh(CC);cosmic(&f,&list_ops,"QLSCIT",DONE,false,true);f=fresh(CC);f.status=0;cosmic(&f,&list_ops,"QLSCITC",DONE,true,false);f=fresh(CC);f.empty_list=true;cosmic(&f,&list_ops,"QLSC",DONE,true,false);f=fresh(CC);f.null_list=true;cosmic(&f,&list_ops,"QL",INC,true,true);f=fresh(CC);cosmic(&f,NULL,"QL",INC,true,true);f=fresh(BC);cosmic(&f,NULL,"Q",DONE,true,false);f=fresh(MC);cosmic(&f,NULL,"Q",DONE,true,false);
 {const char*t="QHID";char prefix[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(prefix,t,i);prefix[i]=0;f=fresh(PO);f.fail=i;offset(&f,prefix,i==1?NS:INC,9,8,7);}}
 {const char*t="QLSCIT";char prefix[16];unsigned i;for(i=1;i<=strlen(t);++i){memcpy(prefix,t,i);prefix[i]=0;f=fresh(CC);f.fail=i;cosmic(&f,&list_ops,prefix,i==1?NS:INC,true,true);}}
 printf("PASS %u original status utility cases\n",cases);return 0;}
