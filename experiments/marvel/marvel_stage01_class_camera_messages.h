#ifndef MARVEL_STAGE01_CLASS_CAMERA_MESSAGES_H
#define MARVEL_STAGE01_CLASS_CAMERA_MESSAGES_H
#include "marvel_stage01_class_camera.h"
#include "marvel_stage01_class_camera_base.h"
/* Original camera MessageSystem.Link and ProcessMessage in same real
 * CLASS_PROOF actual source registry. Production remains dedicated
 * cinematic bus. Source receiver links are not stock native messages. */
typedef struct MarvelStage01ClassCameraMessages {
    MarvelStage01ClassCamera *camera;
    MarvelProductExternalReceiver receiver;
    uint64_t *durable_allocation,native_incarnation;
    size_t links,visits;
    Vec3 pos_on_path,previous_pos_on_path;
    bool prepared,registered,failed;
} MarvelStage01ClassCameraMessages;
bool marvel_stage01_class_camera_messages_prepare(MarvelStage01ClassCameraMessages*,MarvelStage01ClassCamera*,uint64_t*);
bool marvel_stage01_class_camera_message_link(void*,CameraObject*,MarvelSceneIdentity,int32_t);
bool marvel_stage01_class_camera_messages_ready(const MarvelStage01ClassCameraMessages*);
bool marvel_stage01_class_camera_messages_unlink(MarvelStage01ClassCameraMessages*);
#endif
