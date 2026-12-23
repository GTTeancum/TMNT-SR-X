#include "marvel_stage01_grab_menu_native_candidate.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static MarvelCookedBytes key(const char*s){return (MarvelCookedBytes){(const uint8_t*)s,strlen(s)};}
int main(int argc,char **argv) {
 if(argc!=3)return 2;
 FILE*f=fopen(argv[1],"rb");if(!f)return 1;fseek(f,0,SEEK_END);long n=ftell(f);fseek(f,0,SEEK_SET);if(n<=0)return 1;
 uint8_t*b=malloc((size_t)n);assert(b&&fread(b,1,(size_t)n,f)==(size_t)n);fclose(f);
 MarvelStage01GrabReactionMenu src={0};assert(marvel_stage01_grab_menu_read(key("Menu\\Project\\GrabReaction"),(MarvelCookedBytes){b,(size_t)n},&src));
 uint8_t bytes[MARVEL_GRAB_MENU_NATIVE_SIZE];size_t count=0;
 assert(marvel_stage01_grab_menu_native_candidate(&src,bytes,sizeof bytes,&count)&&count==sizeof bytes);
 Menu parsed={0};assert(menuLoadCopy(&parsed,bytes,count));
 assert(parsed.count==2&&parsed.ext);
 int group=menuFind(&parsed,"GroupControl",-1),button=menuFind(&parsed,"ButtonToPress",group);
 assert(group==0&&button==1&&menuIsInside(&parsed,button,group));
 const MenuControlData *p=&parsed.controls[button];
 assert(!strcmp(p->type,"MenuTextControl")&&!p->font[0]&&!p->text[0]);
 assert(p->alignment==1&&src.alignment==2);
 assert(strlen(p->overrideString)==src.override_string.size&&!memcmp(p->overrideString,src.override_string.data,src.override_string.size));
 assert(p->visible==src.button.starts_active&&p->x==src.button.x&&p->y==src.button.y&&p->scale==src.scale);
 assert(parsed.ext[button].textCase==src.text_case);
 assert(!memcmp(p->textColor,src.text_color.when_empty,4)&&!memcmp(p->dropShadowColor,src.drop_shadow.when_empty,4));
 puts("Actual typed source projected to exact scoped TMNU/TMNX, native menuLoadCopy/menuFind accepted parent/control. Original centered=2 mapped native centered=1. No native live content/Init/Reset/text binding claimed.");
 f=fopen(argv[2],"wbx");if(!f)return 1;assert(fwrite(bytes,1,count,f)==count&&!fclose(f));
 menuFree(&parsed);free(b);return 0;
}
