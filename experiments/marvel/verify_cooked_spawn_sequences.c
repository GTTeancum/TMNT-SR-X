#include "marvel_cooked_spawn_sequences.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
int main(int argc,char**argv){assert(argc==2);FILE*f=fopen(argv[1],"rb");assert(f);fseek(f,0,2);long n=ftell(f);rewind(f);uint8_t*b=malloc(n);assert(n>0&&b&&fread(b,1,n,f)==(size_t)n);fclose(f);MarvelCookedSpawnSequences o={.rows=calloc(400,sizeof*o.rows),.actions=calloc(3000,sizeof*o.actions),.fields=calloc(16000,sizeof*o.fields),.row_capacity=400,.action_capacity=3000,.field_capacity=16000};assert(o.rows&&o.actions&&o.fields);assert(marvel_cooked_spawn_sequence_catalog_read((MarvelCookedBytes){b,n},&o));assert(o.row_count==309);for(size_t i=0;i<o.row_count;i++)assert(marvel_cooked_spawn_sequence_catalog_find(&o,&o.rows[i].id)==o.rows+i);printf("Actual SpawnSequenceList %zu rows, %zu typed actions, %zu typed fields exact EOF %ld bytes, unique GUIDs. No native actor execution.\n",o.row_count,o.action_count,o.field_count,n);free(o.rows);free(o.actions);free(o.fields);free(b);return 0;}
