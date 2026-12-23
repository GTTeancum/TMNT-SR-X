#ifndef MARVEL_STAGE01_PRODUCT_READ_RECEIPTS_H
#define MARVEL_STAGE01_PRODUCT_READ_RECEIPTS_H
#include "marvel_stage01_product_level_writer.h"
/* Borrowed exact actual decoded product profile and actual accepted source
 * occurrence. Read the previously serialized real writer join relation;
 * never infer ordinal from runtime object name/order or mint a live ID. */
typedef struct MarvelProductReadReceiptInput {
    const void *decoded;size_t extent;
    const MarvelStage01TypedCatalog *catalog;
    MarvelCookedBytes scene,playfield,priorities,native_stage;
    uint64_t actual_conversion_owner;
} MarvelProductReadReceiptInput;
typedef struct MarvelProductReadReceiptStorage {
    LvlObject *rows;MarvelStage01ActorJoin *joins;size_t placed_capacity;
    LvlBasicAnim *basic_records;MarvelStage01BasicReceipt *basic_receipts;size_t basic_capacity;
} MarvelProductReadReceiptStorage;
typedef struct MarvelProductReadReceiptOps {
    void *ctx;
    /* Real same source/material conversion and current native resource
     * owner. Consumer supplies exact canonical native AnimSet retained
     * data and its source lease, not a fake metadata path lookup. */
    bool (*read_basic_material)(void *,const MarvelProductReadReceiptInput *,size_t,
        const LvlBasicAnim *,MarvelStage01BasicMaterial *);
    bool (*owns_basic_material)(void *,const MarvelProductReadReceiptInput *,size_t,
        const MarvelStage01BasicMaterial *);
} MarvelProductReadReceiptOps;
typedef struct MarvelProductReadReceipts {
    MarvelProductLevelView profile;
    MarvelStage01PlacedWriter placed;
    MarvelStage01BasicWriter basics;
} MarvelProductReadReceipts;
bool marvel_stage01_read_product_metadata_receipts(const MarvelProductReadReceiptInput *,
    const MarvelProductReadReceiptStorage *,const MarvelProductReadReceiptOps *,MarvelProductReadReceipts *);
#endif
