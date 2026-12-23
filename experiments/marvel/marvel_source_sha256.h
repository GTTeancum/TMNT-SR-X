#ifndef MARVEL_SOURCE_SHA256_H
#define MARVEL_SOURCE_SHA256_H
#include <stddef.h>
#include <stdint.h>
void marvel_source_sha256(const void *data,size_t n,uint8_t out[32]);
#endif
