#include "marvel_native_memory_snapshot.h"
#ifdef TMNX_XBOX
#include <xboxkrnl/xboxkrnl.h>
extern size_t tmnxTextureAllocated(void);
extern void tmnxTextureBudget(size_t *,uint32_t *,uint32_t *);
extern void tmnxTdBudget(unsigned *,unsigned *,unsigned *,size_t *,size_t *,size_t *);
extern size_t tmnxRenderAllocated(void);
bool marvel_native_memory_snapshot(MarvelNativeMemorySnapshot*out)
{
 if(!out)return false;
 MM_STATISTICS q={0};q.Length=sizeof q;
 if(!NT_SUCCESS(MmQueryStatistics(&q))||!q.TotalPhysicalPages||q.AvailablePages>q.TotalPhysicalPages)return false;
 MarvelNativeMemorySnapshot o={.total_pages=q.TotalPhysicalPages,.available_pages=q.AvailablePages,
   .virtual_committed=q.VirtualMemoryBytesCommitted,.virtual_reserved=q.VirtualMemoryBytesReserved,
   .cache_pages=q.CachePagesCommitted,.pool_pages=q.PoolPagesCommitted,
   .stack_pages=q.StackPagesCommitted,.image_pages=q.ImagePagesCommitted};
 o.texture_allocated=tmnxTextureAllocated();o.render_allocated=tmnxRenderAllocated();
 tmnxTextureBudget(&o.texture_peak,&o.texture_oom,&o.texture_invalid);
 tmnxTdBudget(&o.td_active,&o.td_loads,&o.td_errors,&o.td_logical,&o.td_resident,&o.td_peak_saved);
 if(o.texture_peak<o.texture_allocated||o.render_allocated<o.texture_allocated||o.td_resident>o.texture_allocated)return false;
 *out=o;return true;
}
#else
/* Host cannot assert console physical memory. */
bool marvel_native_memory_snapshot(MarvelNativeMemorySnapshot*out){(void)out;return false;}
#endif
