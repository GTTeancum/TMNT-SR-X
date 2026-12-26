#ifndef MARVEL_PRODUCT_PORT_SAVE_REOPEN_OWNER_H
#define MARVEL_PRODUCT_PORT_SAVE_REOPEN_OWNER_H
#include "marvel_product_port_save_owner.h"
#include "marvel_port_save_reopen_projection.h"
/* Only actual native same-four-row source SaveSystem.Load #13465 visit;
 * source read storage scope, no EULA, no Load completion or write. */
typedef struct MarvelProductPortSaveReopenRow {
 MarvelPortSaveStorage storage;
 uint8_t record[MARVEL_PORT_SAVE_CAP];
 size_t size;
 MarvelPortSaveLogical logical;
 const MarvelSourceSaveOwner *source;
 uint64_t source_save;
 bool read;
} MarvelProductPortSaveReopenRow;
typedef struct MarvelProductPortSaveReopenOwner {
 MarvelProductLateSaveWorker *worker;
 MarvelProductNativeCoreServices *core;
 const MarvelProductPortSaveOps *source;
 MarvelProductPortSaveReopenRow rows[4];
 size_t reads;
 bool prepared,failed;
} MarvelProductPortSaveReopenOwner;
bool marvel_product_port_save_reopen_prepare(MarvelProductPortSaveReopenOwner*,MarvelProductLateSaveWorker*,MarvelProductNativeCoreServices*,const MarvelProductPortSaveOps*);
bool marvel_product_port_save_reopen_read_current(MarvelProductPortSaveReopenOwner*,const MarvelSourceSaveOwner*,const MarvelPortSaveLogical**);
bool marvel_product_port_save_reopen_owns_current(const MarvelProductPortSaveReopenOwner*,const MarvelSourceSaveOwner*,const MarvelPortSaveLogical*);
#endif
