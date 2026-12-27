#ifndef MARVEL_PRODUCT_PORT_SAVE_ACCEPTED_READ_H
#define MARVEL_PRODUCT_PORT_SAVE_ACCEPTED_READ_H
#include "marvel_product_port_save_owner.h"
/* Read-only proof of a genuine accepted source Save and same owned
 * persisted native record, no existing-load application or legal write.
 * The current pre-consent-only codec cannot admit an accepted record.
 * This gate therefore remains closed until a genuine accepted writer
 * and corresponding validated codec exist. */
bool marvel_product_port_save_owns_persisted_accepted_read(const MarvelProductPortSaveOwner*,const MarvelSourceSaveGame*,uint64_t receipt);
#endif
