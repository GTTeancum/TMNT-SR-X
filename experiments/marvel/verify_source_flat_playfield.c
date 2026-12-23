#include "marvel_source_flat_playfield.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv)
{
 assert(argc==8);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);
 uint8_t*p=malloc(n);assert(p&&fread(p,1,n,f)==(size_t)n);fclose(f);
 CollisionMap map;assert(physicsReadMap(&map,atoi(argv[2]),atoi(argv[3]),atoi(argv[4]),p)==p+n);
 Vec3 authored={strtof(argv[5],NULL),strtof(argv[6],NULL),strtof(argv[7],NULL)},end;
 /* Source actual Nova/Spider collision box [-8,-8,16,16]. Numeric
  * displacement here tests the source physical solver only, not user
  * controller, selected player or actual guest movement. */
 BodyBox box={-8,-8,16,16};CollisionResult col={0};
 Vec3 target={authored.x+140.f/60.f,authored.y,authored.z-800.f/3600.f};
 assert(marvel_source_flat_playfield_step(&map,box,authored,target,false,&end,&col));
 assert(end.x==target.x&&end.y==target.y&&end.z==0&&col.landed&&col.correction.z==target.z&&col.type==0);
 assert(marvel_source_flat_playfield_step(&map,box,end,end,false,&end,&col)&&col.correction.z==target.z);
 assert(!marvel_source_flat_playfield_step(&map,box,authored,(Vec3){authored.x+100,authored.y,authored.z},false,&end,&col));
 assert(!marvel_source_flat_playfield_step(&map,box,authored,target,true,&end,&col));
 printf("actual source normal-zero map around authored marker (%g,%g,%g): exact one-substep flat source solver pass; long/pit unsupported refused\n",authored.x,authored.y,authored.z);
 free(p);
}
