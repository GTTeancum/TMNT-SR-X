#include "marvel_port_save_codec.h"
#include "marvel_source_sha256.h"
#include <string.h>
#ifdef TMNX_XBOX
#include <windows.h>
#include <xboxkrnl/xboxkrnl.h>
#include "tmnx-original-process.h"
#define FINAL "U:\\mci-port-v1.sav"
#define TEMP  "U:\\mci-port-v1.tmp"
static bool absent(const char*p){SetLastError(ERROR_SUCCESS);return GetFileAttributesA(p)==INVALID_FILE_ATTRIBUTES&&GetLastError()==ERROR_FILE_NOT_FOUND;}
bool marvel_port_save_slot_absent(const MarvelPortSaveStorage*s){(void)s;return tmnxOriginalStorageOwns()&&absent("U:\\gamesave.sav")&&absent(FINAL)&&absent(TEMP);}
static bool read_file(const uint8_t*expected,size_t n){
 if(!tmnxOriginalStorageOwns())return false;
 HANDLE h=CreateFileA(FINAL,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
 if(h==INVALID_HANDLE_VALUE)return false;
 uint8_t buf[512];size_t off=0;bool ok=true;DWORD got=0;
 while(off<n&&ok){DWORD want=(DWORD)((n-off)>sizeof buf?sizeof buf:n-off);ok=ReadFile(h,buf,want,&got,NULL)&&got==want&&!memcmp(buf,expected+off,want);off+=want;}
 if(ok)ok=ReadFile(h,buf,1,&got,NULL)&&got==0;
 return CloseHandle(h)&&ok;
}
static bool write_new(const uint8_t*p,size_t n){
 HANDLE h=CreateFileA(TEMP,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,NULL);
 if(h==INVALID_HANDLE_VALUE)return false;
 DWORD wrote=0;IO_STATUS_BLOCK io={0};
 bool ok=WriteFile(h,p,(DWORD)n,&wrote,NULL)&&wrote==n&&NT_SUCCESS(NtFlushBuffersFile(h,&io));
 if(!CloseHandle(h))ok=false;
 /* NXDK MoveFileA sets ReplaceIfExists=FALSE. Orphan temp on any failure
  * is preserved and later slot admission fails closed, never overwrite. */
 return ok&&MoveFileA(TEMP,FINAL);
}
#else
#include <stdio.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
static bool paths(const MarvelPortSaveStorage*s,char*f,char*t,char*old){
 if(!s||!s->test_directory||!s->test_directory[0])return false;
 int a=snprintf(f,512,"%s/mci-port-v1.sav",s->test_directory),b=snprintf(t,512,"%s/mci-port-v1.tmp",s->test_directory),c=snprintf(old,512,"%s/gamesave.sav",s->test_directory);
 return a>0&&a<512&&b>0&&b<512&&c>0&&c<512;
}
static bool absent(const char*p){struct stat st;return lstat(p,&st)<0&&errno==ENOENT;}
bool marvel_port_save_slot_absent(const MarvelPortSaveStorage*s){char f[512],t[512],old[512];return paths(s,f,t,old)&&absent(f)&&absent(t)&&absent(old);}
static bool read_file_host(const MarvelPortSaveStorage*s,const uint8_t*expected,size_t n){
 char f[512],t[512],old[512];if(!paths(s,f,t,old))return false;
 int fd=open(f,O_RDONLY|O_NOFOLLOW);if(fd<0)return false;
 struct stat st;bool ok=fstat(fd,&st)==0&&S_ISREG(st.st_mode)&&st.st_size==(off_t)n;uint8_t buf[512];size_t off=0;
 while(off<n&&ok){size_t want=n-off>sizeof buf?sizeof buf:n-off;ssize_t got=read(fd,buf,want);if(got<0&&errno==EINTR)continue;ok=got>0&&!memcmp(buf,expected+off,(size_t)got);if(ok)off+=(size_t)got;}
 if(ok){ssize_t got;do{got=read(fd,buf,1);}while(got<0&&errno==EINTR);ok=got==0;}
 return close(fd)==0&&ok;
}
static bool write_new_host(const MarvelPortSaveStorage*s,const uint8_t*p,size_t n){
 char f[512],t[512],old[512];if(!paths(s,f,t,old))return false;
 int fd=open(t,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW,0600);if(fd<0)return false;
 size_t off=0;bool ok=true;
 while(off<n&&ok){ssize_t wrote=write(fd,p+off,n-off);if(wrote<0&&errno==EINTR)continue;ok=wrote>0;if(ok)off+=(size_t)wrote;}
 if(ok)ok=fsync(fd)==0;if(close(fd))ok=false;
 /* POSIX hard link is atomic no-replace on the same private directory. */
 if(ok)ok=link(t,f)==0;if(ok)ok=unlink(t)==0;
 if(ok){int dir=open(s->test_directory,O_RDONLY|O_DIRECTORY);if(dir<0)return false;ok=fsync(dir)==0;if(close(dir))ok=false;}
 return ok;
}
#endif
bool marvel_port_save_readback(const MarvelPortSaveStorage*s,const uint8_t*p,size_t n){
 if(!s||!s->created||s->size!=n||!marvel_port_save_record_valid(p,n))return false;
 uint8_t digest[32];marvel_source_sha256(p,n,digest);if(memcmp(s->digest,digest,32))return false;
#ifdef TMNX_XBOX
 return read_file(p,n);
#else
 return read_file_host(s,p,n);
#endif
}
bool marvel_port_save_store_new(MarvelPortSaveStorage*s,const uint8_t*p,size_t n){
 if(!s||s->created||s->persisted||!marvel_port_save_record_valid(p,n)||!marvel_port_save_slot_absent(s))return false;
#ifdef TMNX_XBOX
 if(!write_new(p,n))return false;
#else
 if(!write_new_host(s,p,n))return false;
#endif
 s->created=true;s->size=n;marvel_source_sha256(p,n,s->digest);
 return s->persisted=marvel_port_save_readback(s,p,n);
}
