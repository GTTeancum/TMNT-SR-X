#ifndef MARVEL_PROLOGUE_RAW_TEXTURE_FILE_H
#define MARVEL_PROLOGUE_RAW_TEXTURE_FILE_H
/* Private exact physical read primitive; production caller independently
   proves actual source nested Texture2D/manager/cache item before using.
   This is not a source route, typed object publication or native lease. */
#include "cooked_scene_read.h"
#include "marvel_source_sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
extern FILE *tmnx_fopen(const char*,const char*);
typedef struct MarvelPrologueRawTextureSpec {
 const char *key,*path,*sha;
 size_t extent;
} MarvelPrologueRawTextureSpec;
static const MarvelPrologueRawTextureSpec marvel_prologue_raw_specs[2]={
 {"BG\\Prologue\\Main01","D:/Marvel/BG/Prologue/Main01.zxnb","9c63d77b84f1c52b68d23159c571c865c88c86515e24bd2fffe393045edcc715",35625},
 {"BG\\Prologue\\Main00","D:/Marvel/BG/Prologue/Main00.zxnb","50e5f0785596aba9c71108e38681ad44b068f924b466bbee198006ea3408c386",5805}
};
static bool marvel_prologue_raw_file_read(unsigned row,MarvelCookedBytes k,MarvelCookedBytes*out){
 if(row>=2||!out||out->data||out->size)return false;
 const MarvelPrologueRawTextureSpec*s=marvel_prologue_raw_specs+row;
 if(!k.data||k.size!=strlen(s->key)||memcmp(k.data,s->key,k.size))return false;
 FILE*f=tmnx_fopen(s->path,"rb");if(!f)return false;
 uint8_t*b=malloc(s->extent);if(!b){(void)fclose(f);return false;}
 bool ok=fread(b,1,s->extent,f)==s->extent&&!ferror(f);
 /* Pinned PDCLib flags a second read on already-clean EOF as error.
    An exact preceding clean EOF is authoritative; otherwise probe one
    byte to reject trailing data, requiring real EOF and no read error. */
 if(ok&&!feof(f))ok=fgetc(f)==EOF&&feof(f)&&!ferror(f);
 bool closed=fclose(f)==0;
 uint8_t h[32];static const char hex[]="0123456789abcdef";
 if(ok&&closed){
  marvel_source_sha256(b,s->extent,h);
  for(unsigned i=0;i<32;i++)if(s->sha[2*i]!=hex[h[i]>>4]||s->sha[2*i+1]!=hex[h[i]&15])ok=false;
 }
 if(!ok||!closed){free(b);return false;}
 *out=(MarvelCookedBytes){b,s->extent};return true;
}
#endif
