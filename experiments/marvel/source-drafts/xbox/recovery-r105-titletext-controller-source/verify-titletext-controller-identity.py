#!/usr/bin/env python3
"""Source-level host fixture using the exact selected NativeApp identity loop.
No guest/physical input, no actual registry or source ownership claim."""
from pathlib import Path
import sys,subprocess
s=Path(sys.argv[1]).read_text();out=Path(sys.argv[2]);out.mkdir(exist_ok=True)
begin=s.index(' for(unsigned i=0;i<15;i++){\n  uint64_t tid=i<2?in->direction_identity[i]')
end=s.index(' volatile uint32_t*w=marvel_smoke_record+896;',begin)
loop=s[begin:end]
src=r'''#include <stdint.h>
#include <stdbool.h>
#include <assert.h>
#include <stdio.h>
typedef struct {uint64_t identity;} Record;
typedef struct {uint64_t direction_identity[2];Record record[13];} Input;
typedef struct {uint64_t wrappers[15],target[15];} Controller;
static bool qualify(const Controller*d,const Input*in,uint64_t ctl){
'''+loop+r'''
 return true;
}
int main(void){
 Controller d={0},x;Input in={0},y;
 for(unsigned i=0;i<15;i++){
  d.wrappers[i]=100+i;d.target[i]=200+i;
  if(i<2)in.direction_identity[i]=d.target[i];else in.record[i-2].identity=d.target[i];
 }
 assert(qualify(&d,&in,42));unsigned n=0;
 for(unsigned i=0;i<15;i++){
  x=d;x.wrappers[i]=0;assert(!qualify(&x,&in,42));n++;
  x=d;x.target[i]=0;assert(!qualify(&x,&in,42));n++;
  x=d;x.target[i]=999;assert(!qualify(&x,&in,42));n++;
  y=in;if(i<2)y.direction_identity[i]=0;else y.record[i-2].identity=0;assert(!qualify(&d,&y,42));n++;
  x=d;x.wrappers[i]=42;assert(!qualify(&x,&in,42));n++;
  x=d;y=in;x.target[i]=42;if(i<2)y.direction_identity[i]=42;else y.record[i-2].identity=42;assert(!qualify(&x,&y,42));n++;
  for(unsigned j=0;j<15;j++){
   x=d;x.wrappers[i]=d.target[j];assert(!qualify(&x,&in,42));n++;
   if(i==j)continue;
   x=d;x.wrappers[i]=d.wrappers[j];assert(!qualify(&x,&in,42));n++;
   x=d;y=in;x.target[i]=d.target[j];if(i<2)y.direction_identity[i]=x.target[i];else y.record[i-2].identity=x.target[i];assert(!qualify(&x,&y,42));n++;
  }
 }
 printf("Exact selected source identity loop host fixture PASS %u negative cases\n",n);
 return 0;
}
'''
c=out/'identity-fixture.c';exe=out/'identity-fixture';c.write_text(src)
subprocess.run(['gcc','-std=c11','-O1','-fsanitize=undefined','-fno-sanitize-recover=undefined',str(c),'-o',str(exe)],check=True)
subprocess.run([str(exe)],check=True)
