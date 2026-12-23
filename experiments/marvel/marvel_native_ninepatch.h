#ifndef MARVEL_NATIVE_NINEPATCH_H
#define MARVEL_NATIVE_NINEPATCH_H
#include "marvel_native_menu_texture_owner.h"
typedef struct MarvelNinePatchSource {
 uint32_t left,right,top,bottom;
 int32_t size[4]; /* exact original source Rectangle X,Y,Width,Height */
 float x,y;      /* actual source GameObject2d position+renderer offset */
 bool stretch_middle;
} MarvelNinePatchSource;
typedef struct MarvelNinePatchCell {
 int64_t source_x,source_y,source_w,source_h;
 float dest_x,dest_y,dest_w,dest_h;
 bool wrapped;
} MarvelNinePatchCell;
typedef bool (*MarvelNinePatchCellFn)(void*,const MarvelNinePatchCell*);
/* Original NinePatchControl.Render #15290 signed source center sizes and
 * exact per-column draw order, original guards. No invented margin clamp. */
bool marvel_native_ninepatch_cells(size_t texture_w,size_t texture_h,const MarvelNinePatchSource*,MarvelNinePatchCellFn,void*);
typedef struct MarvelPointClampSpan {
 float dest0,dest1,source0,source1; /* source pixel-edge UV, possibly constant edge center */
} MarvelPointClampSpan;
/* Original FNA PointClamp sampler over source texture dimensions, not
 * padded native physical allocation. Partition invalid UV outside original
 * image into constant original edge sampling, preserving signed geometry. */
bool marvel_native_point_clamp_spans(size_t source_extent,float source_start,float source_size,float dest_start,float dest_size,MarvelPointClampSpan out[3],size_t *count);
bool marvel_native_ninepatch_draw(const MarvelNativeMenuTextureOwner*,const MarvelControllerOriginalContent*,const MarvelNativeControllerTexture*,const MarvelNinePatchSource*,float depth,uint32_t source_color);
#endif
