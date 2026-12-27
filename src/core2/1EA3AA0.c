#define MERGE_OWN_func_800CB124
#define MERGE_OWN_func_800139F8
#define MERGE_OWN_func_800CA6C0
#define MERGE_OWN_func_800CA558
#include "core2/1EA3AA0.h"
f32 func_800139F8(f32);


// 0x168-byte object (camera/viewport-like: position, rotation, matrices, projection values).
typedef struct {
    f32 position[3];
    f32 rotation[3];
    f32 unk18[3];
    u8 pad24[0xC0];
    f32 unkE4;
    f32 unkE8;
    f32 unkEC;
    f32 unkF0;
    f32 unkF4;
    u8 padF8[0x6C];
    f32 unk164;
} Struct_1EA3AA0;

typedef struct {
    f32 position[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 planes[4][4];
    MtxF unk64;
    MtxF unkA4;
    u8 padE4[0x14];
    f32 unkF8[3];
    f32 unk104[3];
    f32 unk110[3];
    f32 unk11C[3];
    f32 unk128[3];
    f32 unk134[3];
    f32 unk140[3];
    f32 unk14C[3];
    f32 unk158[3];
} Struct_1EA3AA0_CAF34;

void camera_init(Struct_1EA3AA0 *);
void camera_setYawBasis(Struct_1EA3AA0 *);
void camera_updateRotationBasis(Struct_1EA3AA0 *, f32);

void camera_setPitchYawBasis(Struct_1EA3AA0 *, f32);


void camera_setYawBasis(Struct_1EA3AA0 *arg0) {
    ml_vec3f_assign_value((f32 *) arg0->padF8, -1.0f, 0.0f, 0.0f);
    ml_vec3f_rotate_yaw((f32 *) arg0->padF8, (f32 *) arg0->padF8, arg0->unkE4 * 0.5f * arg0->unkE8);
}

void camera_setPitchYawBasis(Struct_1EA3AA0 *arg0, f32 arg1) {
    ml_vec3f_assign_value((f32 *)&arg0->padF8[0xC], 0.0f, 1.0f, 0.0f);
    ml_vec3f_rotate_pitch((f32 *)&arg0->padF8[0xC], (f32 *)&arg0->padF8[0xC], arg1);
    ml_vec3f_assign_value((f32 *)arg0->padF8, -1.0f, 0.0f, 0.0f);
    ml_vec3f_rotate_yaw((f32 *)arg0->padF8, (f32 *)arg0->padF8, arg0->unkE8 * arg1);
}

void camera_updateRotationBasis(Struct_1EA3AA0 *arg0, f32 arg1) {
    f32 temp_f0;
    f32 temp_f2;

    (*(f32 *)((s8 *)(arg0) + 0x110)) = 0.0f;
    temp_f0 = ml_sin2f(arg1);
    (*(f32 *)((s8 *)(arg0) + 0x120)) = temp_f0;
    (*(f32 *)((s8 *)(arg0) + 0x114)) = (f32) -temp_f0;
    temp_f2 = -ml_cos2f();
    (*(f32 *)((s8 *)(arg0) + 0x124)) = temp_f2;
    (*(f32 *)((s8 *)(arg0) + 0x118)) = temp_f2;
    (*(f32 *)((s8 *)(arg0) + 0x11C)) = (f32) ((*(f32 *)((s8 *)(arg0) + 0x120)) * arg0->unkE8);
    ml_vec3f_normalizeMagnitude((f32 *) &arg0->padF8[0x24]);
}

void camera_copy(void* arg0, void* arg1)
{
    aligned4_memcpy(arg0, arg1, 0x168);
}

s32 camera_newView(void) {
    Struct_1EA3AA0 *obj = heap_alloc(sizeof(Struct_1EA3AA0));

    camera_init(obj);
    return (s32)obj;
}

void camera_freeView(void* arg0) 
{
    heap_free(arg0);
}

void* camera_defragView(void* arg0) 
{
    return defrag(arg0);
}

void camera_moveForward(Struct_1EA3AA0 *this, f32 dist) {
    f32 delta[3];

    ml_rotateOffsetPitchYaw(delta, this->unk18[0], this->unk18[1], 0.0f, 0.0f, dist);
    ml_vec3f_add(this->position, delta);
}

void camera_moveTowardPoint(f32 *from, f32 *to, f32 length) {
    f32 diff[3];

    ml_getdiff_vec3f(diff, from, to);
    ml_vec3f_set_length(diff, length);
    ml_vec3f_add(to, diff);
}

void camera_setPosition(f32 *, f32, f32, f32);
void camera_setRotation(Struct_1EA3AA0 *, f32, f32, f32);
void camera_setClipPlanes(Struct_1EA3AA0 *, f32, f32);
void camera_setProjectionScale(Struct_1EA3AA0 *, f32);
void camera_updateFrustum(Struct_1EA3AA0_CAF34 *);

// Default camera: at the origin, 40 degrees high, 4:3.
void camera_init(Struct_1EA3AA0 *arg0) {
    f32 half;

    camera_setPosition(arg0->position, 0.0f, 0.0f, 0.0f);
    camera_setRotation(arg0, 0.0f, 0.0f, 0.0f);
    camera_setClipPlanes(arg0, 1.0f, 10000.0f);
    camera_setProjectionScale(arg0, 1.0f);
    arg0->unkE4 = 40.0f;
    half = arg0->unkE4 * 0.5f;
    arg0->unkF4 = 1.0f / func_800139F8(half);
    arg0->unkE8 = 1.3333334f;
    camera_setPitchYawBasis(arg0, half);
    camera_updateRotationBasis(arg0, half);
    camera_updateFrustum((Struct_1EA3AA0_CAF34 *) arg0);
}

void camera_setAspectRatio(Struct_1EA3AA0 *arg0, f32 arg1) {
    arg0->unkE8 = arg1;
    camera_setYawBasis(arg0);
    camera_updateRotationBasis(arg0, arg0->unkE4 * 0.5f);
}

void camera_setFieldOfView(Struct_1EA3AA0 *arg0, f32 arg1) {
    f32 half;

    half = arg1 * 0.5f;
    arg0->unkE4 = arg1;
    arg0->unkF4 = 1.0f / func_800139F8(half);
    camera_setPitchYawBasis(arg0, half);
    camera_updateRotationBasis(arg0, half);
}

//dupe
void ml_vec3f_copy_dupe(f32* dst, f32* src)
{
    ml_vec3f_copy(dst,src);
}

//dupe
void ml_vec3i_to_vec3f_dupe(f32* dst, s32* src)
{
    ml_vec3i_to_vec3f(dst,src);
}

void camera_setPosition(f32 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    ml_vec3f_assign_value(arg0, arg1, arg2, arg3);
}

void camera_setTransform(f32 *this, s32 *position, s32 *angles) {
    s32 i;

    for (i = 0; i < 3; i++) {
        this[i] = ((f32 *)position)[i];
        this[i + 6] = ((f32 *)angles)[i];
    }
}

void camera_setRotationVector(s32 arg0, f32 *arg1) {
    ml_vec3f_copy(arg0 + 0x18, arg1);
}

void camera_setRotation(Struct_1EA3AA0 *obj, f32 x, f32 y, f32 z) {
    ml_vec3f_assign_value(obj->unk18, x, y, z);
}

void camera_setClipPlanes(Struct_1EA3AA0 *obj, f32 arg1, f32 arg2) {
    obj->unkEC = arg1;
    obj->unkF0 = arg2;
}

void func_800CA6D4(Struct_1EA3AA0 *obj, f32 *arg1, f32 *arg2) {
    *arg1 = obj->unkEC;
    *arg2 = obj->unkF0;
}

f32 camera_getProjectionScale(f32 *arg0) {
    return ((Struct_1EA3AA0 *)arg0)->unk164;
}

void camera_setProjectionScale(Struct_1EA3AA0 *obj, f32 arg1) {
    obj->unk164 = arg1;
}

f32 camera_getAspectRatio(Struct_1EA3AA0 *obj) {
    return obj->unkE8;
}

f32 camera_getPointDepth(Struct_1EA3AA0 *this, f32 *point, f32 *diff) {
    ml_getdiff_vec3f(diff, point, this->position);
    return ml_vec3f_dot_product(this->rotation, diff);
}

void camera_getRotation(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, ((Struct_1EA3AA0 *)arg0)->rotation);
}

void func_800CA768(f32 *arg0, f32 *arg1) {
    ml_vec3f_distance(arg1, arg0);
}

f32 camera_getFieldOfView(Struct_1EA3AA0 *obj) {
    return obj->unkE4;
}

f32 camera_getFieldOfViewScale(Struct_1EA3AA0 *obj) {
    return obj->unkF4;
}

s32 camera_getModelViewMatrix(s32 arg0) {
    return arg0 + 0x64;
}

MtxF *camera_getProjectionMatrix(s32 arg0) {
    return arg0 + 0xA4;
}

f32 camera_getNearClip(Struct_1EA3AA0 *obj) {
    return obj->unkEC;
}

void camera_getProjectionSettings(Struct_1EA3AA0 *obj, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    *arg1 = obj->unkE4;
    *arg2 = obj->unkE8;
    *arg3 = obj->unkEC;
    *arg4 = obj->unkF0;
}

//just a reversed vec3f_copy for some reason
void ml_vec3f_copy_reversed(f32 src[3], f32 dst[3])
{
    ml_vec3f_copy(dst, src);
}

void camera_roundPosition(f32 src[3], s32 dst[3]) {
    dst[0] = (s32)(f32)(src[0] * 500.0f) / 500.0f;
    dst[1] = (s32)(f32)(src[1] * 500.0f) / 500.0f;
    dst[2] = (s32)(f32)(src[2] * 500.0f) / 500.0f;
}

void camera_getTransform(Struct_1EA3AA0 *this, f32 *position, f32 *angles) {
    s32 i;

    for (i = 0; i < 3; i++) {
        position[i] = this->position[i];
        angles[i] = this->unk18[i];
    }
}

void camera_getPositionAndRotation(Struct_1EA3AA0 *this, f32 *position, f32 *rotation) {
    s32 i;

    for (i = 0; i < 3; i++) {
        position[i] = this->position[i];
        rotation[i] = this->rotation[i];
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct_1EA3AA0_arg1;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} Struct_1EA3AA0_arg0;

void camera_getRoundedPosition(Struct_1EA3AA0_arg0 *arg0, Struct_1EA3AA0_arg1 *arg1) {
    arg1->unk0 = (s16) (s32) ((f32) (s32) (arg0->unk0 * 500.0f) / 500.0f);
    arg1->unk2 = (s16) (s32) ((f32) (s32) (arg0->unk4 * 500.0f) / 500.0f);
    arg1->unk4 = (s16) (s32) ((f32) (s32) (arg0->unk8 * 500.0f) / 500.0f);
}

void camera_getTargetRotation(f32 *arg0, s32 *arg1) {
    ml_vec3f_copy((f32 *)arg1, ((Struct_1EA3AA0 *)arg0)->unk18);
}

void camera_getPitchYawRoll(Struct_1EA3AA0 *obj, f32 *x, f32 *y, f32 *z) {
    *x = obj->unk18[0];
    *y = obj->unk18[1];
    *z = obj->unk18[2];
}

f32 camera_getYaw(s32 arg0) {
    return ((Struct_1EA3AA0 *)arg0)->unk18[1];
}

typedef struct {
    u8 pad0[0x24];
    f32 planes[4][4];
} Struct_1EA3AA0_frustum;

s32 camera_isBoxVisible(Struct_1EA3AA0_frustum *arg0, f32 arg1[3], f32 arg2[3]) {
    s32 i;
    f32 *plane;
    f32 x;
    f32 y;
    f32 z;

    for (i = 0; i < 4; i++) {
        plane = arg0->planes[i];
        x = arg0->planes[i][0];
        y = arg0->planes[i][1];
        z = arg0->planes[i][2];
        x *= (x >= 0.0f) ? arg1[0] : arg2[0];
        y *= (y >= 0.0f) ? arg1[1] : arg2[1];
        z *= (z >= 0.0f) ? arg1[2] : arg2[2];
        if (plane[3] + (x + y + z) >= 0.0f) {
            return FALSE;
        }
    }
    return TRUE;
}

typedef struct {
    u8 pad0[0x24];
    f32 unk24[4][4];
} Struct_800CAB70;

s32 func_800CAB70(Struct_800CAB70 *arg0, s16 *arg1, s16 *arg2) {
    s32 i;
    f32 *plane;
    f32 x;
    f32 y;
    f32 z;

    for (i = 0; i < 4; i++) {
        plane = arg0->unk24[i];
        x = arg0->unk24[i][0];
        y = arg0->unk24[i][1];
        z = arg0->unk24[i][2];
        x *= (x >= 0.0f) ? arg1[0] : arg2[0];
        y *= (y >= 0.0f) ? arg1[1] : arg2[1];
        z *= (z >= 0.0f) ? arg1[2] : arg2[2];
        if (plane[3] + (x + y + z) >= 0.0f) {
            return 0;
        }
    }
    return 1;
}

typedef struct {
    f32 position[3];
    u8 padC[0x18];
    f32 planes[4][4];
} Struct_1EA3AA0_view;

// Is the sphere at least partly inside the view?
s32 camera_isSphereVisible(Struct_1EA3AA0_view *arg0, f32 arg1[3], f32 radius) {
    f32 diff[3];
    s32 i;

    diff[0] = arg1[0] - arg0->position[0];
    diff[1] = arg1[1] - arg0->position[1];
    diff[2] = arg1[2] - arg0->position[2];
    for (i = 0; i < 4; i++) {
        if (ml_vec3f_dot_product(diff, arg0->planes[i]) >= radius) {
            return 0;
        }
    }
    return 1;
}

typedef struct {
    u8 pad0[0x24];
    f32 planes[4][4];
} Struct_1EA3AA0_CAD9C;

s32 camera_isPointVisible(Struct_1EA3AA0_CAD9C *arg0, f32 x, f32 y, f32 z) {
    if ((arg0->planes[0][0] * x + arg0->planes[0][1] * y + arg0->planes[0][2] * z + arg0->planes[0][3] <= 0.0f)
        && (arg0->planes[1][0] * x + arg0->planes[1][1] * y + arg0->planes[1][2] * z + arg0->planes[1][3] <= 0.0f)
        && (arg0->planes[2][0] * x + arg0->planes[2][1] * y + arg0->planes[2][2] * z + arg0->planes[2][3] <= 0.0f)
        && (arg0->planes[3][0] * x + arg0->planes[3][1] * y + arg0->planes[3][2] * z + arg0->planes[3][3] <= 0.0f)) {
        return 1;
    }
    return 0;
}

// Is the point on the inner side of the third plane?
s32 camera_isPointInsideNearPlane(Struct_1EA3AA0_CAD9C *arg0, f32 x, f32 y, f32 z) {
    return arg0->planes[2][0] * x + arg0->planes[2][1] * y + arg0->planes[2][2] * z + arg0->planes[2][3] <= 0.0f;
}

f32 camera_getYawWithOffset(f32 arg0[3], f32 arg1) {
    return ml_normalizeAngle_f(((Struct_1EA3AA0 *)arg0)->unk18[1] + arg1 + 90.0f);
}


void mlMtx_apply_xyz(f32 *, f32, f32, f32);

void camera_updateFrustum(Struct_1EA3AA0_CAF34 *arg0) {
    f32 sp40[4];
    f32 sp30[4];

    ml_quat_fromEulerYXZ(sp40, arg0->unk18);
    vec4f_toMatrix(sp40, &arg0->unk64);
    vec4f_negate(sp30, sp40);
    vec4f_toMatrix(sp30, &arg0->unkA4);
    mlMtxSet(&arg0->unk64);
    ml_vec3f_assign_value(arg0->unkC, 0.0f, 0.0f, -1.0f);
    mlMtx_apply_vec3f(arg0->unkC, arg0->unkC);
    mlMtx_apply_vec3f(arg0->planes[0], arg0->unkF8);
    mlMtx_apply_xyz(arg0->planes[1], -arg0->unkF8[0], arg0->unkF8[1], arg0->unkF8[2]);
    mlMtx_apply_vec3f(arg0->planes[2], arg0->unk104);
    mlMtx_apply_xyz(arg0->planes[3], arg0->unk104[0], -arg0->unk104[1], arg0->unk104[2]);
    arg0->planes[0][3] = -ml_vec3f_dot_product(arg0->position, arg0->planes[0]);
    arg0->planes[1][3] = -ml_vec3f_dot_product(arg0->position, arg0->planes[1]);
    arg0->planes[2][3] = -ml_vec3f_dot_product(arg0->position, arg0->planes[2]);
    arg0->planes[3][3] = -ml_vec3f_dot_product(arg0->position, arg0->planes[3]);
    mlMtx_apply_xyz(arg0->unk128, -arg0->unk11C[0], -arg0->unk11C[1], arg0->unk11C[2]);
    mlMtx_apply_vec3f(arg0->unk134, arg0->unk11C);
    mlMtx_apply_vec3f(arg0->unk140, arg0->unk110);
    mlMtx_apply_xyz(arg0->unk14C, -arg0->unk11C[0], arg0->unk11C[1], arg0->unk11C[2]);
    mlMtx_apply_xyz(arg0->unk158, arg0->unk11C[0], -arg0->unk11C[1], arg0->unk11C[2]);
}

void camera_getFrustumPlane(Struct_1EA3AA0 *this, f32 *dst, s32 i) {
    ml_vec3f_copy(dst, ((f32 (*)[3])((u8 *)this + 0x128))[i]);
}

void ml_setIdentity(MtxF *);

// Builds the perspective matrix, like guPerspectiveF. Returns the value for gSPPerspNormalize.
u16 camera_makeProjectionMatrix(Struct_1EA3AA0 *arg0, MtxF *mtx) {
    s32 i;
    s32 j;
    f32 near;
    f32 far;
    u16 perspNorm;

    near = arg0->unkEC;
    far = arg0->unkF0;
    if (near < 1.0f) {
        near = 1.0f;
    }
    if (far < near + 100.0f) {
        far = near + 100.0f;
    }
    if ((2 * near * far / (near - far) * 0.5f) > 32767.0f || (2 * near * far / (near - far) * 0.5f) < -32767.0f) {
        near = (((2 * near * far / (near - far) * 0.5f) > 32767.0f) ? 32767.00f : -32767.0f) / 0.5f;
        near = -near * far / (2 * far - near);
    }
    ml_setIdentity(mtx);
    mtx->m[0][0] = arg0->unkF4 / arg0->unkE8;
    mtx->m[1][1] = arg0->unkF4;
    mtx->m[2][2] = (near + far) / (near - far);
    mtx->m[2][3] = -1.0f;
    mtx->m[3][2] = 2.0f * near * far / (near - far);
    mtx->m[3][3] = 0.0f;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            mtx->m[i][j] *= 0.5f;
        }
    }
    if (near + far <= 2.0f) {
        perspNorm = 0xFFFF;
    } else {
        perspNorm = 131072.0f / (near + far);
        if (perspNorm <= 0) {
            perspNorm = 1;
        }
    }
    return perspNorm;
}
