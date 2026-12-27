#include "core2/1EBCFC0.h"

typedef struct {
    Gfx* unk0;
    Mtx* unk4;
} Unkfunc_800E44FC;

typedef struct {
    u8 unk0[68];
} Unkfunc_800E44FC_2;

extern unkStruct800CA334* D_8012D500;
extern unkStruct800CA334* D_8012D504;
extern s32 D_8012D508;
extern MtxF D_8012D510;
extern u16 D_8012D550;
extern Mtx* D_8012D554;
extern Mtx* D_8012D558;


s32 camera_moveForward(f32 *, f32);

s32 camera_getPointDepth(f32 *, s32, s32);

s32 camera_getTransform(f32 *, s32, s32);

s32 camera_getPitchYawRoll(f32 *, s32, s32, s32);

void camera_setPosition(void *, f32, f32, f32);

void camera_setRotation(void *, f32, f32, f32);


s32 func_800CA6D4(f32 *, s32, s32);




s32 coords_getBoxForwardExtent(s32 min[3], s32 max[3], f32 position[3], f32 direction[3]) {
    f32 corner[3];
    f32 dot_product;
    f32 result;
    s32 ix;
    s32 iy;
    s32 iz;

    result = 0.0f;

    for (ix = 0; ix < 2; ix++) {
        for (iy = 0; iy < 2; iy++) {
            for (iz = 0; iz < 2; iz++) {
                corner[0] = (ix ? min[0] : max[0]) - position[0];
                corner[1] = (iy ? min[1] : max[1]) - position[1];
                corner[2] = (iz ? min[2] : max[2]) - position[2];

                dot_product = (direction[0] * corner[0]) + (direction[1] * corner[1]) + (direction[2] * corner[2]);

                if (result < dot_product) {
                    result = dot_product;
                }
            }
        }
    }

    return (s32)result;
}

void coords_scale(s32 min[3], s32 max[3], s32 ratio) {
    int i;

    for (i = 0; i < 3; i++) {
        min[i] = (min[i] >= 0) ? min[i] / ratio : min[i] / ratio - 1;
        max[i] = (max[i] >= 0) ? max[i] / ratio : max[i] / ratio - 1;
    }
}
                        /* extern */

void coords_setCameraDistance(f32 arg0) {
    camera_moveForward(D_8012D500, arg0);
}
                     /* extern */

void coords_getPointDepth(s32 arg0, s32 arg1) {
    camera_getPointDepth(D_8012D500, arg0, arg1);
}

void coords_getCameraRotation(f32 *arg0) {
    camera_getRotation(D_8012D500, arg0);
}

void camera_getCoords(f32 dst[3])
{
    ml_vec3f_copy_reversed(D_8012D500, dst);
}
                     /* extern */

void coords_setView(s32 arg0, s32 arg1) {
    camera_getTransform(D_8012D500, arg0, arg1);
}

void coords_setCameraTransform(s32 *arg0, s32 *arg1) {
    camera_setTransform(D_8012D500, arg0, arg1);
}

void coords_getRoundedIntegerPosition(s32 dst[3])
{
    camera_roundPosition(D_8012D500, dst);
}


void coords_getRoundedPosition(s32 arg0) {
    camera_getRoundedPosition(D_8012D500, arg0);
}

void coords_setTargetRotation(Vec3f *arg0) {
    camera_getTargetRotation(D_8012D500, (s32 *) arg0);
}

f32 coords_getYaw(void) {
    return camera_getYaw(D_8012D500);
}

s32 ml_getViewportYawWithOffset(f32 x) {
    f32 val = (s32)(coords_getYaw() - x);

    while (val < 0)
        val += 360;

    while (val >= 360)
        val -= 360;

    return val;
}
                /* extern */

void coords_getPitchYawRoll(s32 arg0, s32 arg1, s32 arg2) {
    camera_getPitchYawRoll(D_8012D500, arg0, arg1, arg2);
}


void coords_initCamera(void) {
    camera_init(D_8012D500);
}

void coords_setPosition(f32 *arg0) {
    ml_vec3f_copy_dupe(D_8012D500, arg0);
}

void coords_setIntegerPosition(s32 *arg0) {
    ml_vec3i_to_vec3f_dupe(D_8012D500, arg0);
}
void coords_setPositionComponents(f32 arg0, f32 arg1, f32 arg2) {
    camera_setPosition(D_8012D500, arg0, arg1, arg2);
}


void coords_setRotation(s32 arg0) {
    camera_setRotationVector(D_8012D500, arg0);
}
void coords_setPitchYawRoll(f32 arg0, f32 arg1, f32 arg2) {
    camera_setRotation(D_8012D500, arg0, arg1, arg2);
}
                   /* extern */

void coords_setClipPlanes(f32 arg0, f32 arg1) {
    camera_setClipPlanes(D_8012D500, arg0, arg1);
}
                     /* extern */

void coords_getClipPlanes(s32 arg0, s32 arg1) {
    func_800CA6D4(D_8012D500, arg0, arg1);
}


void coords_update(void) {
    camera_updateFrustum(D_8012D500);
}

s32 camera_isBoxVisible(unkStruct800CA334 *, f32 *, f32 *);
s32 mapMirror_isReflectionVisible(void);
void mapMirror_transformPoint(f32 *, s32);

s32 coords_isBoxVisible(f32 *arg0, f32 *arg1) {
    s32 r;
    s32 pad;
    f32 a[3];
    f32 b[3];
    s32 i;
    f32 t;

    r = camera_isBoxVisible(D_8012D500, arg0, arg1);
    if (mapMirror_isReflectionVisible() && !r) {
        mapMirror_transformPoint(a, (s32)arg0);
        mapMirror_transformPoint(b, (s32)arg1);
        for (i = 0; i < 3; i++) {
            if (b[i] < a[i]) {
                t = a[i];
                a[i] = b[i];
                b[i] = t;
            }
        }
        r = camera_isBoxVisible(D_8012D500, a, b);
    }
    return r;
}

s32 func_800CAB70(unkStruct800CA334 *, s16 *, s16 *);

s32 coords_isShortBoxVisibleWithMirror(s16 *arg0, s16 *arg1) {
    s32 r;
    s32 pad;
    f32 a[3];
    f32 b[3];
    s32 i;
    f32 t;

    r = func_800CAB70(D_8012D500, arg0, arg1);
    if (mapMirror_isReflectionVisible() && !r) {
        ml_vec3s_to_vec3f(a, arg0);
        ml_vec3s_to_vec3f(b, arg1);
        mapMirror_transformPoint(a, (s32)a);
        mapMirror_transformPoint(b, (s32)b);
        for (i = 0; i < 3; i++) {
            if (b[i] < a[i]) {
                t = a[i];
                a[i] = b[i];
                b[i] = t;
            }
        }
        r = camera_isBoxVisible(D_8012D500, a, b);
    }
    return r;
}

s32 camera_isSphereVisible(unkStruct800CA334 *, s32, f32);
s32 mapMirror_isReflectionVisible(void);
void mapMirror_transformPoint(f32 *, s32);

s32 coords_isSphereVisible(s32 arg0, f32 arg1) {
    s32 r;
    f32 tmp[3];

    r = camera_isSphereVisible(D_8012D500, arg0, arg1);

    if (mapMirror_isReflectionVisible() && (r == 0)) {
        mapMirror_transformPoint(tmp, arg0);
        r = camera_isSphereVisible(D_8012D500, (s32)tmp, arg1);
    }
    return r;
}

s32 camera_isPointVisible(void *, f32, f32, f32);

s32 func_800E3EFC(f32 x, f32 y, f32 z) {
    s32 v;
    f32 out[3];
    f32 in[3];

    v = camera_isPointVisible(D_8012D500, x, y, z);

    if (mapMirror_isReflectionVisible() && (v == 0)) {
        ml_vec3f_assign_value(in, x, y, z);
        mapMirror_transformPoint(out, (s32)in);
        v = camera_isPointVisible(D_8012D500, out[0], out[1], out[2]);
    }
    return v;
}

s32 camera_isPointInsideNearPlane(void *, f32, f32, f32);

s32 coords_isPointVisibleWithMirror(f32 x, f32 y, f32 z) {
    s32 v;
    f32 out[3];
    f32 in[3];

    v = camera_isPointInsideNearPlane(D_8012D500, x, y, z);

    if (mapMirror_isReflectionVisible() && (v == 0)) {
        ml_vec3f_assign_value(in, x, y, z);
        mapMirror_transformPoint(out, (s32)in);
        v = camera_isPointInsideNearPlane(D_8012D500, out[0], out[1], out[2]);
    }
    return v;
}


void coords_getModelViewMatrix(void) {
    camera_getModelViewMatrix(D_8012D500);
}

void coords_getProjectionMatrix(void) {
    camera_getProjectionMatrix((s32) D_8012D500);
}


void coords_getAspectRatio(void) {
    camera_getAspectRatio(D_8012D500);
}


void coords_getNearClip(void) {
    camera_getNearClip(D_8012D500);
}

void func_800E40AC(s32 arg0, f32 arg1) {
    camera_getYawWithOffset(D_8012D500, arg1);
}

f32 coords_unprojectScreenPoint(f32 arg0, f32 arg1, f32 *arg2, s32 *arg3) {
    f32 sp1C[3];

    camera_getTargetRotation(D_8012D500, arg3);
    ml_vec3f_assign_value(sp1C, arg0, arg1, 200.0f);
    camera_unprojectPoint(map_getActiveViewport(), sp1C, arg2);
    return 1.0f;
}

int coords_isOnScreen(s32 arg0, s32 arg1) {
    int temp_t6;
    s32 sp20;
    int var_v0;

    temp_t6 = camera_projectPoint(map_getActiveViewport(), arg0, arg1, &sp20);
    return temp_t6 && sp20;
}

void coords_getScreenVisibility(s32 arg0, s32 arg1, s32* arg2) {
    camera_projectPoint(map_getActiveViewport(), arg0, arg1, arg2);
}

void coords_startView() {
    D_8012D504 = camera_newView();
    camera_copy(D_8012D504, D_8012D500);
}

void coords_endView() {
    camera_copy(D_8012D500, D_8012D504);
    camera_freeView(D_8012D504);
    D_8012D504 = 0;
}

void coords_moveCameraTowardPoint(f32* arg0, f32 arg1) {
    camera_moveTowardPoint(D_8012D500->unk0, arg0, arg1);
}

void coords_initCameraState() {
    D_8012D500 = D_8012D504 = 0;
}

void coords_resetCameraState() {
    D_8012D500 = D_8012D504 = 0;
}

unkStruct800CA334* coords_getCamera() {
    return D_8012D500;
}

void coords_setCamera(unkStruct800CA334* arg0) {
    D_8012D500 = arg0;
}

f32 coords_getScale() {
    return camera_getProjectionScale(D_8012D500);
}

void coords_setMirrorMode(s32 arg0) {
    D_8012D508 = arg0;
}

/**
 * @brief Builds an orthographic projection matrix and an identity model matrix and loads them.
 * 
 * @param arg0 The graphics context to apply the matrices to.
 * @param use_widescreen Determines whether to adjust the resulting matrix for anamorphic widescreen if widescreen is enabled.
 */
void coords_initOrthoProjection(GraphicsBuffers* arg0, s32 use_widescreen) {
    Gfx* cur_gfx;
    Mtx* cur_mtx;
    cur_gfx = arg0->gfx;
    cur_mtx = arg0->mtx;

    // Build the orthographic matrix.
    // Determine the matrix's left and right coordinates based on whether widescreen should be used and is enabled.
    if (use_widescreen && widescreen_enabled) {
        // Approximately 16:9 aspect ratio (truncated to an integer).
        guOrtho(cur_mtx,
            -(s32)(SCREEN_WIDTH * 2 * WIDESCREEN_ADJUSTMENT), (s32)(SCREEN_WIDTH * 2 * WIDESCREEN_ADJUSTMENT),
            -SCREEN_HEIGHT * 2, SCREEN_HEIGHT * 2,
            -50.0f, 50.0f,
            1.0f);
    } else {
        // 4:3 aspect ratio.
        guOrtho(cur_mtx,
            -SCREEN_WIDTH * 2, SCREEN_WIDTH * 2,
            -SCREEN_HEIGHT * 2, SCREEN_HEIGHT * 2,
            -50.0f, 50.0f,
            1.0f);
    }

    // Load the created ortho matrix.
    gSPMatrix(cur_gfx++, OS_K0_TO_PHYSICAL(cur_mtx++), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);

    // Record the ortho matrix that was created.
    D_8012D554 = cur_mtx - 1;

    // Create an identity matrix and load it into the model stack.
    guMtxIdent(cur_mtx);
    gSPMatrix(cur_gfx++, OS_K0_TO_PHYSICAL(cur_mtx++), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);

    // Update the graphics context with the final displaylist and matrix pointers.
    arg0->gfx = cur_gfx;
    arg0->mtx = cur_mtx;
}

/**
 * @brief Applies an inverse translation and scale to the provided matrix and loads the result into the matrix stack.
 * 
 * @param base_matrix The matrix to apply the inverse translation and scale to.
 * @param translation The translation that will be inverted and applied.
 * @param scale The scale that will be inveterd and applied.
 */
void coords_setProjectionTransform(MtxF* base_matrix, f32* translation, f32 scale) {
    f32 inv_scale;
    MtxF mat;

    // Load the provided matrix into the matrix stack.
    mlMtxSet(base_matrix);

    // TODO figure out what D_8012D500 is and what the matrix returned by camera_getProjectionMatrix is.
    // Multiplies that matrix into the stack.
    mlMtx_multiply(camera_getProjectionMatrix(D_8012D500));
    
    // Build a translate and scale matrix with the inverse of the provided translation and scale values.
    inv_scale = 1.0f / scale;
    
    // Fill in matrix diagonals (scale).
    mat.m[0][0] = mat.m[1][1] = mat.m[2][2] = inv_scale;
    // Fill in zeroes for the rest of the matrix.
    mat.m[0][1] = mat.m[0][2] = mat.m[0][3] = mat.m[1][0] = mat.m[1][2] = mat.m[1][3] = mat.m[2][0] = mat.m[2][1] = mat.m[2][3] = 0.0f;
    // Fill out bottom row (translation) with the inverse scale applied.
    mat.m[3][0] = -translation[0] * inv_scale;
    mat.m[3][1] = -translation[1] * inv_scale;
    mat.m[3][2] = -translation[2] * inv_scale;
    mat.m[3][3] = 1.0f;
    
    // Multiply the scale and translation matrix into the matrix stack.
    mlMtx_multiply(&mat);
}

/**
 * @brief Builds a perspective view-projection (viewproj) matrix and an identity model matrix and loads them.
 * 
 * @param arg0 The graphics context to apply the matrices to.
 */
void coords_setProjection(GraphicsBuffers* buf) {
    u16 persp_norm;
    MtxF proj;
    f32 translation[3];

    // The terms "model" and "viewproj" are used to refer to the G_MTX_MODELVIEW and G_MTX_PROJECTION matrices respectively,
    // since that corresponds to how they're actually used here.
    // While the names don't match the gbi.h names, the original naming used by SGI was a mistake.
    // Placing the view matrix in the G_MTX_MODELVIEW stack results in lighting being dependent on the camera (as seen in Super Mario 64).
    // This game (and most others) place the view matrix as part of the G_MTX_PROJECTION matrix, which results in proper world-space lighting.

    // Get the translation to use for the view matrix.
    ml_vec3f_copy_reversed(D_8012D500, translation);

    // Build the projection matrix and load its perspnorm value.
    persp_norm = camera_makeProjectionMatrix(D_8012D500, &proj);
    gSPPerspNormalize(buf->gfx++, persp_norm);

    // Build the viewproj matrix from the projection matrix, translation, and world scale.
    coords_setProjectionTransform(&proj, translation, camera_getProjectionScale(D_8012D500));

    // Check if the current matrix is out of the range that can fit in a fixed-point matrix.
    if (mlMtx_isTranslationOutOfRange()) {
        // If so, recreate the matrix but with half the scale.
        coords_setProjectionTransform(&proj, translation, 2.0f * camera_getProjectionScale(D_8012D500));
    }

    // Convert the matrix stack into fixed point and load it as the viewproj matrix.
    mlMtxApply(buf->mtx);
    gSPMatrix(buf->gfx++, OS_K0_TO_PHYSICAL(buf->mtx++), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);

    // Record the viewproj matrix that was created.
    D_8012D558 = buf->mtx - 1;

    // Create an identity matrix and load it into the model stack.
    guMtxIdent(buf->mtx);
    gSPMatrix(buf->gfx++, OS_K0_TO_PHYSICAL(buf->mtx++), G_MTX_MODELVIEW | G_MTX_LOAD | G_MTX_NOPUSH);
}

void coords_resetProjection() {
    D_8012D558 = D_8012D554 = NULL;
}

void coords_applyProjection(GraphicsBuffers* buf) {
    if (D_8012D508 != 0) {
        gSPDisplayList((buf->gfx)++, 0x08000000);
        return;
    }
    gSPMatrix((buf->gfx)++, OS_K0_TO_PHYSICAL(D_8012D558), G_MTX_PROJECTION | G_MTX_LOAD | G_MTX_NOPUSH);
}

void coords_transformVector(f32 out[4], f32 in[4]) {
    ml_transformVector4(&D_8012D510, out, in);
}

u16 func_800E46D4() {
    return D_8012D550;
}

void coords_setDisplayListSegment(Gfx** gfx, void* addr) {
    // TODO figure out what segment 8 is.
    gSPSegment((*gfx)++, 0x08, osVirtualToPhysical(addr));
}
