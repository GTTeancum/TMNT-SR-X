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
static bool owned_gate(void){return tmnxOriginalStorageOwns()&&absent("U:\\gamesave.sav")&&absent(TEMP);}
bool marvel_port_save_slot_absent(const MarvelPortSaveStorage*s){(void)s;return owned_gate()&&absent(FINAL);}
static bool read_owned_bytes(uint8_t*p,size_t cap,size_t*n){
 if(!owned_gate())return false;
 HANDLE h=CreateFileA(FINAL,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
 if(h==INVALID_HANDLE_VALUE)return false;
 size_t off=0;DWORD got=0;bool ok=true;
 while(off<cap&&ok){DWORD want=(DWORD)(cap-off);if(want>512)want=512;
    ok=ReadFile(h,p+off,want,&got,NULL);if(!ok||!got)break;off+=got;}
 if(ok&&off==cap){uint8_t tail=0;ok=ReadFile(h,&tail,1,&got,NULL)&&got==0;}
 if(!CloseHandle(h))ok=false;if(ok)*n=off;
 return ok&&owned_gate();
}
static bool read_file_at(const char*path,const uint8_t*expected,size_t n){
 if(!tmnxOriginalStorageOwns())return false;
 HANDLE h=CreateFileA(path,GENERIC_READ,FILE_SHARE_READ,NULL,OPEN_EXISTING,FILE_ATTRIBUTE_NORMAL,NULL);
 if(h==INVALID_HANDLE_VALUE)return false;
 uint8_t buf[512];size_t off=0;bool ok=true;DWORD got=0;
 while(off<n&&ok){DWORD want=(DWORD)((n-off)>sizeof buf?sizeof buf:n-off);ok=ReadFile(h,buf,want,&got,NULL)&&got==want&&!memcmp(buf,expected+off,want);off+=want;}
 if(ok)ok=ReadFile(h,buf,1,&got,NULL)&&got==0;
 return CloseHandle(h)&&ok;
}
static bool read_file(const uint8_t*expected,size_t n){return read_file_at(FINAL,expected,n);}
static bool write_temp(const uint8_t*p,size_t n){
 HANDLE h=CreateFileA(TEMP,GENERIC_WRITE,0,NULL,CREATE_NEW,FILE_ATTRIBUTE_NORMAL|FILE_FLAG_WRITE_THROUGH,NULL);
 if(h==INVALID_HANDLE_VALUE)return false;
 DWORD wrote=0;IO_STATUS_BLOCK io={0};
 bool ok=WriteFile(h,p,(DWORD)n,&wrote,NULL)&&wrote==n&&NT_SUCCESS(NtFlushBuffersFile(h,&io));
 if(!CloseHandle(h))ok=false;
 /* NXDK MoveFileA sets ReplaceIfExists=FALSE. Orphan temp on any failure
  * is preserved and later slot admission fails closed, never overwrite. */
 return ok;
}
static bool write_new(const uint8_t*p,size_t n){return write_temp(p,n)&&read_file_at(TEMP,p,n)&&MoveFileA(TEMP,FINAL);}
static bool replace_temp(void){
 /* Same native FATX directory, fixed port-owned target and source only.
  * Existing SDK MoveFileA uses this real kernel rename information with
  * ReplaceIfExists=FALSE. Here only the independently qualified rewrite
  * operation uses the explicit kernel replacement flag. No original path
  * rename/read/write. Native runtime support remains to be verified. */
 HANDLE h;ANSI_STRING path;OBJECT_ATTRIBUTES attr;IO_STATUS_BLOCK io={0};
 RtlInitAnsiString(&path,TEMP);
 InitializeObjectAttributes(&attr,&path,OBJ_CASE_INSENSITIVE,ObDosDevicesDirectory(),NULL);
 NTSTATUS st=NtOpenFile(&h,DELETE|SYNCHRONIZE,&attr,&io,FILE_SHARE_READ|FILE_SHARE_WRITE|FILE_SHARE_DELETE,
                         FILE_SYNCHRONOUS_IO_NONALERT|FILE_OPEN_FOR_BACKUP_INTENT);
 if(!NT_SUCCESS(st))return false;
 FILE_RENAME_INFORMATION info={0};
 info.ReplaceIfExists=TRUE;info.RootDirectory=ObDosDevicesDirectory();
 RtlInitAnsiString(&info.FileName,FINAL);
 st=NtSetInformationFile(h,&io,&info,sizeof info,FileRenameInformation);
 NTSTATUS close_status=NtClose(h);
 return NT_SUCCESS(st)&&NT_SUCCESS(close_status);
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
static bool owned_gate_host(const MarvelPortSaveStorage*s){char f[512],t[512],old[512];return paths(s,f,t,old)&&absent(t)&&absent(old);}
bool marvel_port_save_slot_absent(const MarvelPortSaveStorage*s){char f[512],t[512],old[512];return paths(s,f,t,old)&&absent(f)&&absent(t)&&absent(old);}
static bool read_owned_bytes_host(const MarvelPortSaveStorage*s,uint8_t*p,size_t cap,size_t*n){
 char f[512],t[512],old[512];if(!owned_gate_host(s)||!paths(s,f,t,old))return false;
 int fd=open(f,O_RDONLY|O_NOFOLLOW);if(fd<0)return false;
 struct stat st;bool ok=fstat(fd,&st)==0&&S_ISREG(st.st_mode)&&st.st_size>0&&st.st_size<=(off_t)cap;
 size_t off=0;
 while(ok&&off<(size_t)st.st_size){
    ssize_t got=read(fd,p+off,(size_t)st.st_size-off);if(got<0&&errno==EINTR)continue;
    if(got<=0){ok=false;break;}off+=(size_t)got;
 }
 if(ok){uint8_t tail=0;ssize_t got;do{got=read(fd,&tail,1);}while(got<0&&errno==EINTR);ok=got==0;}
 if(close(fd))ok=false;if(ok)*n=off;
 return ok&&owned_gate_host(s);
}
static bool read_file_host_at(const char*path,const uint8_t*expected,size_t n){
 int fd=open(path,O_RDONLY|O_NOFOLLOW);if(fd<0)return false;
 struct stat st;bool ok=fstat(fd,&st)==0&&S_ISREG(st.st_mode)&&st.st_size==(off_t)n;uint8_t buf[512];size_t off=0;
 while(off<n&&ok){size_t want=n-off>sizeof buf?sizeof buf:n-off;ssize_t got=read(fd,buf,want);if(got<0&&errno==EINTR)continue;ok=got>0&&!memcmp(buf,expected+off,(size_t)got);if(ok)off+=(size_t)got;}
 if(ok){ssize_t got;do{got=read(fd,buf,1);}while(got<0&&errno==EINTR);ok=got==0;}
 return close(fd)==0&&ok;
}
static bool read_file_host(const MarvelPortSaveStorage*s,const uint8_t*expected,size_t n){
 char f[512],t[512],old[512];return paths(s,f,t,old)&&read_file_host_at(f,expected,n);
}
static bool write_temp_host(const MarvelPortSaveStorage*s,const uint8_t*p,size_t n){
 char f[512],t[512],old[512];if(!paths(s,f,t,old))return false;
 int fd=open(t,O_WRONLY|O_CREAT|O_EXCL|O_NOFOLLOW,0600);if(fd<0)return false;
 size_t off=0;bool ok=true;
 while(off<n&&ok){ssize_t wrote=write(fd,p+off,n-off);if(wrote<0&&errno==EINTR)continue;ok=wrote>0;if(ok)off+=(size_t)wrote;}
 if(ok)ok=fsync(fd)==0;if(close(fd))ok=false;
 return ok;
}
static bool sync_directory_host(const MarvelPortSaveStorage*s){
 int dir=open(s->test_directory,O_RDONLY|O_DIRECTORY);if(dir<0)return false;
 bool ok=fsync(dir)==0;if(close(dir))ok=false;return ok;
}
static bool write_new_host(const MarvelPortSaveStorage*s,const uint8_t*p,size_t n){
 char f[512],t[512],old[512];if(!paths(s,f,t,old))return false;
 bool ok=write_temp_host(s,p,n)&&read_file_host_at(t,p,n);
 /* POSIX hard link is atomic no-replace on the same private directory. */
 if(ok)ok=link(t,f)==0;if(ok)ok=unlink(t)==0;
 return ok&&sync_directory_host(s);
}
#endif
bool marvel_port_save_readback(const MarvelPortSaveStorage*s,const uint8_t*p,size_t n){
 if(!s||s->failed||!(s->created||s->opened)||s->size!=n||!marvel_port_save_record_valid(p,n))return false;
 uint8_t digest[32];marvel_source_sha256(p,n,digest);if(memcmp(s->digest,digest,32))return false;
#ifdef TMNX_XBOX
 return owned_gate()&&read_file(p,n);
#else
 return owned_gate_host(s)&&read_file_host(s,p,n);
#endif
}
bool marvel_port_save_store_new(MarvelPortSaveStorage*s,const uint8_t*p,size_t n){
 if(!s||s->failed||s->opened||s->created||s->persisted||!marvel_port_save_record_valid(p,n)||!marvel_port_save_slot_absent(s))return false;
#ifdef TMNX_XBOX
 if(!write_new(p,n))return false;
#else
 if(!write_new_host(s,p,n))return false;
#endif
 s->created=true;s->size=n;marvel_source_sha256(p,n,s->digest);
 return s->persisted=marvel_port_save_readback(s,p,n);
}

bool marvel_port_save_open_owned(MarvelPortSaveStorage*s,uint8_t*p,size_t cap,size_t*n){
 if(!s||s->failed||s->opened||s->created||s->persisted||!p||!n||cap>MARVEL_PORT_SAVE_CAP||cap<=44)return false;
 *n=0;size_t actual=0;
#ifdef TMNX_XBOX
 bool ok=read_owned_bytes(p,cap,&actual);
#else
 bool ok=read_owned_bytes_host(s,p,cap,&actual);
#endif
 if(!ok||!marvel_port_save_record_valid(p,actual)){memset(p,0,cap);return false;}
 s->opened=true;s->size=actual;marvel_source_sha256(p,actual,s->digest);
 if(!marvel_port_save_readback(s,p,actual)){s->failed=true;memset(p,0,cap);return false;}
 s->persisted=true;*n=actual;return true;
}
bool marvel_port_save_replace_owned(MarvelPortSaveStorage*s,const uint8_t*previous,size_t old_size,const uint8_t*next,size_t new_size){
 if(!s||s->failed||!s->persisted||!(s->created||s->opened)||!previous||!next||
    !marvel_port_save_same_unaccepted_title(previous,old_size,next,new_size)||
    !marvel_port_save_readback(s,previous,old_size))return false;
 /* Preserve old slot until flushed temp and immediate exact old-byte
  * proof, then same-directory atomic replacement of ONLY owned slot.
  * Source owner retains real SaveSystem lock for the entire operation. */
#ifdef TMNX_XBOX
 bool ok=write_temp(next,new_size)&&read_file_at(TEMP,next,new_size)&&tmnxOriginalStorageOwns()&&absent("U:\\gamesave.sav")&&
    read_file(previous,old_size)&&replace_temp();
#else
 char f[512],t[512],old[512];bool ok=paths(s,f,t,old)&&write_temp_host(s,next,new_size)&&read_file_host_at(t,next,new_size)&&
    absent(old)&&read_file_host(s,previous,old_size)&&rename(t,f)==0&&sync_directory_host(s);
#endif
 if(!ok){s->failed=true;s->persisted=false;return false;}
 s->size=new_size;marvel_source_sha256(next,new_size,s->digest);
 if(!marvel_port_save_readback(s,next,new_size)){s->failed=true;s->persisted=false;return false;}
 return true;
}
