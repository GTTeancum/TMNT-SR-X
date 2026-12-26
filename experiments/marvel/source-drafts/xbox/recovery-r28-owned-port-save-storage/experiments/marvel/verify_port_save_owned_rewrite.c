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
 /* Actual persisted test-only slot, read by independent new owner
  * instance after simulated process recreation, no original SaveGame. */
 MarvelPortSaveStorage reopened={.test_directory=dir};uint8_t owned[MARVEL_PORT_SAVE_CAP],next[MARVEL_PORT_SAVE_CAP];size_t nr=0,nn=0;
 assert(marvel_port_save_open_owned(&reopened,owned,sizeof owned,&nr)&&nr==n&&!memcmp(owned,rec,n));
 MarvelPortSaveLogical q={0};assert(marvel_port_save_decode(owned,nr,&q)&&q.timestamp==s.timestamp&&!q.accepted_eula);
 assert(reopened.opened&&!reopened.created&&reopened.persisted&&!reopened.failed);
 assert(!marvel_port_save_open_owned(&reopened,bad,sizeof bad,&nn));
 assert(!marvel_port_save_replace_owned(&wrong,owned,nr,owned,nr));
 s.player_name=txt("HOST_FIXTURE_REJOIN");s.timestamp++;
 assert(marvel_port_save_encode(&s,next,sizeof next,&nn)&&marvel_port_save_same_unaccepted_title(owned,nr,next,nn));
 s.timestamp-=2;size_t badn=0;assert(marvel_port_save_encode(&s,bad,sizeof bad,&badn)&&!marvel_port_save_same_unaccepted_title(owned,nr,bad,badn));s.timestamp+=2;
 s.stats[0].value=1;assert(marvel_port_save_encode(&s,bad,sizeof bad,&badn)&&!marvel_port_save_same_unaccepted_title(owned,nr,bad,badn));
 assert(!marvel_port_save_replace_owned(&reopened,owned,nr,bad,badn));s.stats[0].value=0;
 s.vibration=false;assert(marvel_port_save_encode(&s,bad,sizeof bad,&badn)&&!marvel_port_save_same_unaccepted_title(owned,nr,bad,badn));s.vibration=true;
 s.accepted_eula=true;assert(!marvel_port_save_encode(&s,bad,sizeof bad,&badn));s.accepted_eula=false;
 char protected_path[512],temp_path[512];path(protected_path,sizeof protected_path,dir,"gamesave.sav");path(temp_path,sizeof temp_path,dir,"mci-port-v1.tmp");
 f=fopen(protected_path,"wb");assert(f&&!fclose(f));MarvelPortSaveStorage blocked={.test_directory=dir};
 assert(!marvel_port_save_open_owned(&blocked,bad,sizeof bad,&badn)&&!marvel_port_save_replace_owned(&reopened,owned,nr,next,nn));assert(!unlink(protected_path));
 f=fopen(temp_path,"wb");assert(f&&!fclose(f));assert(!marvel_port_save_open_owned(&blocked,bad,sizeof bad,&badn)&&!marvel_port_save_replace_owned(&reopened,owned,nr,next,nn));assert(!unlink(temp_path));
 assert(marvel_port_save_replace_owned(&reopened,owned,nr,next,nn)&&marvel_port_save_readback(&reopened,next,nn));
 assert(!marvel_port_save_readback(&reopened,owned,nr)&&!marvel_port_save_replace_owned(&reopened,owned,nr,next,nn));
 MarvelPortSaveStorage second={.test_directory=dir};
 assert(marvel_port_save_open_owned(&second,bad,sizeof bad,&badn)&&badn==nn&&!memcmp(bad,next,nn));
 assert(marvel_port_save_decode(bad,badn,&q)&&q.timestamp==s.timestamp&&q.player_name.size==s.player_name.size&&
        !memcmp(q.player_name.data,s.player_name.data,s.player_name.size)&&!q.accepted_eula);
 /* Tampered external file cannot be silently accepted or replaced. */
 f=fopen(pathbuf,"r+b");assert(f&&fseek(f,64,SEEK_SET)==0&&fputc(next[64]^1,f)!=EOF&&!fclose(f));
 MarvelPortSaveStorage malformed={.test_directory=dir};
 assert(!marvel_port_save_open_owned(&malformed,bad,sizeof bad,&badn)&&badn==0&&
        !marvel_port_save_replace_owned(&second,next,nn,next,nn));
 printf("test-only native-owned port reopen and atomic replacement: %zu -> %zu bytes POSIX physical file verified, old receipt/stale bytes/protected basename/orphan/corrupt/progression/consent negative PASS\n",nr,nn);
 return 0;
}
