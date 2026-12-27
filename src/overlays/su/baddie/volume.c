#include "common.h"
#include "core1/mlmtx.h"

typedef struct {
    s16 min[3];
    s16 max[3];
    s16 position[3];
    u8 rotation[3];
    u8 pad15;
    s8 bone;
} Struct_subaddievolume_box;
typedef struct {
    s16 radius;
    s16 height;
    s16 position[3];
    u8 rotation[3];
    u8 padD;
    s8 bone;
} Struct_subaddievolume_cylinder;
typedef struct {
    s16 radius;
    s16 position[3];
    u8 pad8;
    s8 bone;
    s16 padA;
} Struct_subaddievolume_sphere;
typedef struct {
    s16 boxCount;
    s16 cylinderCount;
    s16 sphereCount;
    s16 pad6;
    Struct_subaddievolume_box boxes[1];
} Struct_subaddievolume;


void *func_80103D98(ActorMarker *);
void mlMtxGet(MtxF *);
void func_80019AA0(MtxF *, void *);
void mlMtx_applyTransform(f32 *, f32 *, f32, f32 *);
f32 *actor_getRenderRotation(Actor *);
s32 actor_getAnimMtxList(Actor *);
s32 ml_min_i(s32, s32);
f32 actor_getBoundingSphere(Actor *, f32 *);
f32 rand_fBounded(f32, f32);
void ml_getOffsetFromPitchYaw(f32[3], f32, f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_80019CD4();
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void *animMtxList_getBoneMtx(s32, s32);
void mlMtx_rotateRPYAroundPoint(f32 position[3], f32 rotation[3]);
s32 rand_iBounded(s32, s32);
int rand_percentChance(f32);
void mlMtx_apply_vec3f(f32 arg0[3], f32 arg1[3]);
void mlMtxPop(void);
void mlMtx_setTransform(f32 position[3], f32 rotation[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void mlMtxTranslate(f32 x, f32 y, f32 z);


s32 subaddievolume_getRandomPositions(Actor *actor, f32 (*positions)[3], s32 perVolume, s32 count, s32 *state) {
    MtxF mtx;
    s32 n;
    s32 i;
    s32 skeleton;
    Struct_subaddievolume *volume;
    s32 placed;
    Struct_subaddievolume_cylinder *cylinders;
    Struct_subaddievolume_sphere *spheres;
    s32 index;
    s32 total;
    f32 center[3];
    f32 radius;

    if (actor == NULL) {
        return 0;
    }
    if (!actor->unk7C_12) {
        return -1;
    }
    volume = func_80103D98(actor->marker);
    skeleton = actor_getAnimMtxList(actor);
    if (skeleton == 0 || volume == NULL) {
        placed = ml_min_i(perVolume * 3, count);
        radius = actor_getBoundingSphere(actor, center);
        for (n = 0; n < placed; n++) {
            ml_getOffsetFromPitchYaw(positions[n], rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 359.0f), radius);
            ml_vec3f_add(positions[n], center);
        }
        return placed;
    }
    cylinders = (Struct_subaddievolume_cylinder *)(volume->boxCount + volume->boxes);
    spheres = (Struct_subaddievolume_sphere *)&cylinders[volume->cylinderCount];
    total = volume->boxCount + volume->cylinderCount + volume->sphereCount;
    index = state != NULL ? *state : 0;
    if (index >= total) {
        index = 0;
    }
    func_80019CD4();
    mlMtx_applyTransform(actor->position, actor_getRenderRotation(actor), actor->scale, NULL);
    mlMtxGet(&mtx);
    n = 0;
    while (n < count) {
        if (state != NULL) {
            *state = index + 1;
        }
        if (index < volume->boxCount) {
            Struct_subaddievolume_box *box = (volume->boxCount - index) + volume->boxes - 1;
            f32 position[3];
            f32 rotation[3];
            s32 axis;
            s32 k;

            for (i = 0; i < perVolume; i++) {
                ml_vec3s_to_vec3f(position, box->position);
                rotation[0] = box->rotation[0] * 2.0f;
                rotation[1] = box->rotation[1] * 2.0f;
                rotation[2] = box->rotation[2] * 2.0f;
                func_80019AA0(&mtx, animMtxList_getBoneMtx(skeleton, box->bone));
                mlMtx_rotateRPYAroundPoint(position, rotation);
                for (k = 0; k < 3; k++) {
                    positions[n][k] = rand_fBounded(box->min[k], box->max[k]);
                }
                axis = rand_iBounded(0, 3);
                if (rand_percentChance(0.5f)) {
                    positions[n][axis] = box->min[axis];
                } else {
                    positions[n][axis] = box->max[axis];
                }
                mlMtx_apply_vec3f(positions[n], positions[n]);
                n++;
                if (n >= count) {
                    return n;
                }
                mlMtxPop();
            }
        } else if (index < volume->boxCount + volume->cylinderCount) {
            Struct_subaddievolume_cylinder *cylinder = &cylinders[volume->boxCount + volume->cylinderCount - index - 1];
            f32 position[3];
            f32 rotation[3];

            for (i = 0; i < perVolume; i++) {
                ml_vec3s_to_vec3f(position, cylinder->position);
                rotation[0] = cylinder->rotation[0] * 2.0f;
                rotation[1] = cylinder->rotation[1] * 2.0f;
                rotation[2] = cylinder->rotation[2] * 2.0f;
                rotation[0] += 90.0f;
                func_80019AA0(&mtx, animMtxList_getBoneMtx(skeleton, cylinder->bone));
                mlMtx_setTransform(position, rotation);
                ml_vec3f_getVecFromYaw(positions[n], rand_fBounded(0.0f, 359.0f), cylinder->radius);
                positions[n][1] = rand_fBounded(cylinder->height * -0.5f, cylinder->height * 0.5f);
                mlMtx_apply_vec3f(positions[n], positions[n]);
                n++;
                if (n >= count) {
                    return n;
                }
                mlMtxPop();
            }
        } else {
            Struct_subaddievolume_sphere *sphere = &spheres[total - index - 1];
            f32 position[3];
            s32 pad;

            for (i = 0; i < perVolume; i++) {
                ml_vec3s_to_vec3f(position, sphere->position);
                func_80019AA0(&mtx, animMtxList_getBoneMtx(skeleton, sphere->bone));
                mlMtxTranslate(position[0], position[1], position[2]);
                ml_getOffsetFromPitchYaw(positions[n], rand_fBounded(0.0f, 359.0f), rand_fBounded(0.0f, 359.0f), sphere->radius);
                mlMtx_apply_vec3f(positions[n], positions[n]);
                n++;
                if (n >= count) {
                    return n;
                }
                mlMtxPop();
            }
        }
        index++;
        if (index >= total) {
            index = 0;
        }
    }
    return n;
}
