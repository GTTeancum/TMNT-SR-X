#ifndef MARVEL_STAGE01_PRODUCT_CAMERA_MESSAGES_H
#define MARVEL_STAGE01_PRODUCT_CAMERA_MESSAGES_H
#include "marvel_stage01_product_camera_owner.h"
#include "marvel_stage01_product_common_owner.h"
/* Actual original product camera source MessageSystem links, in exact
 * 15,16,30,67,68 order. Cinematic three belong to real Max dedicated bus;
 * 67/68 actual common source external receiver. Never class promotion. */
typedef struct MarvelStage01ProductCameraMessages {
    MarvelStage01ProductCameraOwner *owner;
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01CinematicBus *bus;
    MarvelProductExternalReceiver external;
    uint64_t *serial,native_incarnation;
    bool (*link_cinematic_one)(MarvelStage01CinematicBus*,CameraObject*,int32_t);
    size_t links,visits;
    bool prepared,registered,failed;
} MarvelStage01ProductCameraMessages;
bool marvel_stage01_product_camera_messages_prepare(MarvelStage01ProductCameraMessages*,MarvelStage01ProductCameraOwner*,
    MarvelStage01ProductCommonOwner*,MarvelStage01CinematicBus*,uint64_t*,bool(*)(MarvelStage01CinematicBus*,CameraObject*,int32_t));
bool marvel_stage01_product_camera_message_link(void*,CameraObject*,MarvelSceneIdentity,int32_t);
bool marvel_stage01_product_camera_messages_ready(const MarvelStage01ProductCameraMessages*);
bool marvel_stage01_product_camera_messages_unlink(MarvelStage01ProductCameraMessages*);
#endif
