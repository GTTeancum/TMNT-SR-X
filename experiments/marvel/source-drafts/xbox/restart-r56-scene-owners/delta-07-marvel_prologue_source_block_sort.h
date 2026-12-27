#ifndef MARVEL_PROLOGUE_SOURCE_BLOCK_SORT_H
#define MARVEL_PROLOGUE_SOURCE_BLOCK_SORT_H
#include <stdbool.h>
#include <stddef.h>
#include <math.h>
/* Actual original Game.exe config .NET Framework 4.7, #11147 comparison.
 * Small List.Sort source route: <=16, special sizes 2/3 then insertion.
 * Real original comparator obtains live left and right PathPosRatio each
 * occurrence (#714 updates <=0), NOT snapshot keys. NaN CompareTo order
 * and equal positions retained. Larger source list deliberately refused.
 * Reference: Microsoft referencesource List<T>.Sort(Comparison<T>),
 * ArraySortHelper<T>.IntroSort/InsertionSort. */
typedef bool (*MarvelPrologueBlockCompare)(void*,void*,void*,int*);
static inline int marvel_prologue_source_float_compare(float a,float b){
 return a<b?-1:a>b?1:a==b?0:isnan(a)?(isnan(b)?0:-1):1;
}
static inline bool marvel_prologue_source_block_swap(void**v,size_t a,size_t b,MarvelPrologueBlockCompare fn,void*x){
 int r;if(!fn(x,v[a],v[b],&r))return false;if(r>0){void*p=v[a];v[a]=v[b];v[b]=p;}return true;
}
static inline bool marvel_prologue_source_block_sort(void**v,size_t n,MarvelPrologueBlockCompare fn,void*x){
 if(n>16||(!v&&n)||!fn)return false;
 if(n<2)return true;
 if(n==2)return marvel_prologue_source_block_swap(v,0,1,fn,x);
 if(n==3)return marvel_prologue_source_block_swap(v,0,1,fn,x)&&marvel_prologue_source_block_swap(v,0,2,fn,x)&&marvel_prologue_source_block_swap(v,1,2,fn,x);
 for(size_t i=1;i<n;++i){
  void*next=v[i];size_t slot=i;
  while(slot){int r;if(!fn(x,next,v[slot-1],&r))return false;if(r>=0)break;v[slot]=v[slot-1];--slot;}
  v[slot]=next;
 }
 return true;
}
#endif
