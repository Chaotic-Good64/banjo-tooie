#include "common.h"

s32 mapModel_getSectionModel(s32);
void *modelbin_getCollisionList(void *);
s32 collision_countFlaggedTriangles(void *);
void flag_setValue(s32, s32);

void gcwater_updateFlag(void) {
    s32 found = 0;
    s32 enabled;
    s32 model = mapModel_getSectionModel(1);
    if (model != 0) {
        void *collision = modelbin_getCollisionList((void *)model);
        if (collision != NULL) {
            found = collision_countFlaggedTriangles(collision);
        }
    }
    if (found == 0) {
        model = mapModel_getSectionModel(0);
        if (model != 0) {
            void *collision = modelbin_getCollisionList((void *)model);
            if (collision != NULL) {
                found = collision_countFlaggedTriangles(collision);
            }
        }
    }
    if (found != 0) {
        enabled = 1;
    } else {
        enabled = 0;
    }
    flag_setValue(0x6B5, enabled);
}
