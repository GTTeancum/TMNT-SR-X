/* Host-only test data, no authentic user save, no desktop format access. */
#include "marvel_port_save_codec.h"
#include "marvel_source_sha256.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
static MarvelPortSaveText txt(const char*p){return (MarvelPortSaveText){(const uint8_t*)p,strlen(p)};}
static void path(char*out,size_t cap,const char*d,const char*f){assert(snprintf(out,cap,"%s/%s",d,f)>0);}
int main(int argc,char**argv){
 assert(argc==2);const char*dir=argv[1];char ach[35][20],st[19][20],hero[15][20];
 MarvelPortSaveLogical s={.source_version=7,.stats_version=1,.profile_version=1,.achievement_count=35,.stat_count=19,.hero_count=15,
 .stage_index=255,.username_present=true,.username=txt(""),.player_name=txt("HOST_FIXTURE"),.vibration=true,
 .last_story=txt(""),.timestamp=638000000000000000LL};
 s.profile[0]=1;
 for(unsigned i=0;i<35;i++){snprintf(ach[i],20,"fixture-ach-%02u",i);s.achievements[i]=(MarvelPortSaveAchievement){txt(ach[i]),0};}
 for(unsigned i=0;i<19;i++){snprintf(st[i],20,"fixture-stat-%02u",i);s.stats[i]=(MarvelPortSaveStat){txt(st[i]),i==0,0,0};}
 for(unsigned i=0;i<15;i++){snprintf(hero[i],20,"fixture-hero-%02u",i);s.heroes[i]=(MarvelPortSaveHero){txt(hero[i]),false,0,i%2};}
 uint8_t rec[MARVEL_PORT_SAVE_CAP],bad[MARVEL_PORT_SAVE_CAP];size_t n=0;
 assert(marvel_port_save_encode(&s,rec,sizeof rec,&n)&&marvel_port_save_record_valid(rec,n));
 assert(!marvel_port_save_record_valid(rec,n-1));memcpy(bad,rec,n);bad[n-1]^=1;assert(!marvel_port_save_record_valid(bad,n));
 memcpy(bad,rec,n);bad[44]=99;marvel_source_sha256(bad+44,n-44,bad+12);assert(!marvel_port_save_record_valid(bad,n));
 s.accepted_eula=true;assert(!marvel_port_save_encode(&s,bad,sizeof bad,&n));s.accepted_eula=false;
 s.story_count=1;assert(!marvel_port_save_encode(&s,bad,sizeof bad,&n));s.story_count=0;
 MarvelPortSaveText old=s.heroes[14].name;s.heroes[14].name=s.heroes[0].name;assert(!marvel_port_save_encode(&s,bad,sizeof bad,&n));s.heroes[14].name=old;
 assert(marvel_port_save_encode(&s,rec,sizeof rec,&n));
 MarvelPortSaveStorage store={.test_directory=dir},wrong={.test_directory=dir};
 assert(marvel_port_save_slot_absent(&store));
 char pathbuf[512];path(pathbuf,sizeof pathbuf,dir,"gamesave.sav");FILE*f=fopen(pathbuf,"wb");assert(f);assert(fwrite("NOT A SAVE",1,10,f)==10);assert(!fclose(f));
 assert(!marvel_port_save_slot_absent(&store)&&!marvel_port_save_store_new(&store,rec,n));assert(!unlink(pathbuf));
 path(pathbuf,sizeof pathbuf,dir,"mci-port-v1.tmp");f=fopen(pathbuf,"wb");assert(f);assert(!fclose(f));assert(!marvel_port_save_store_new(&store,rec,n));assert(!unlink(pathbuf));
 assert(marvel_port_save_store_new(&store,rec,n)&&store.created&&store.persisted&&marvel_port_save_readback(&store,rec,n));
 assert(!marvel_port_save_slot_absent(&wrong)&&!marvel_port_save_store_new(&wrong,rec,n)&&!marvel_port_save_readback(&wrong,rec,n));
 assert(!marvel_port_save_store_new(&store,rec,n));
 path(pathbuf,sizeof pathbuf,dir,"mci-port-v1.sav");struct stat sb;assert(!stat(pathbuf,&sb)&&sb.st_size==(off_t)n);
 f=fopen(pathbuf,"r+b");assert(f);assert(fseek(f,64,SEEK_SET)==0);assert(fputc(rec[64]^1,f)!=EOF);assert(!fclose(f));assert(!marvel_port_save_readback(&store,rec,n));
 f=fopen(pathbuf,"r+b");assert(f);assert(fseek(f,64,SEEK_SET)==0);assert(fputc(rec[64],f)!=EOF);assert(!fclose(f));assert(marvel_port_save_readback(&store,rec,n));
 printf("actual test-only port file persistence/readback %zu bytes PASS; 35 achievements/19 stats/15 heroes/11 profile; duplicate, unaccepted gate, nonempty, malformed rehash, protected basename absent gate, orphan, no replace, false receipt, tamper refused\n",n);
 return 0;
}
