#ifndef MARVEL_LEVEL01_ADMITTED_CAMERA_H
#define MARVEL_LEVEL01_ADMITTED_CAMERA_H

#include <stdbool.h>
#include "scene.h"

/*
 * Post-constructor admission of the actual canonical Level01 camera.
 * The native owner has separately linked the sole authored camera row to
 * this actual physical room object and retained their exact generations.
 * This never looks up by name, supplies a pose, calls the constructor,
 * binds another actor, or treats initialized alone as scene membership.
 */
static inline bool marvel_level01_admitted_camera(
    const Scene *actual_room, const SceneObject *actual_authored_camera)
{
    if (!actual_room || !actual_authored_camera || actual_room->objectCount < 0 ||
        actual_room->objectCount > SCENE_MAX_OBJECTS)
        return false;

    const SceneObject *camera = NULL;
    for (int i = 0; i < actual_room->objectCount; ++i) {
        const SceneObject *row = actual_room->objects[i];
        if (!row || row->kind != OBJ_CAMERA)
            continue;
        if (camera)
            return false;
        camera = row;
    }

    return camera && camera == actual_authored_camera && camera->initialized &&
           camera->index >= 0 && camera->index < actual_room->objectCount &&
           actual_room->objects[camera->index] == camera;
}

#endif
