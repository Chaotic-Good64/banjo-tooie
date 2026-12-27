#include <ultra64.h>
#include "core1/mlmtx.h"
#include "core2/1ECBCC0.h"

void ml_setIdentity(MtxF *mf);
void ml_vec3f_copy(f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 *, f32);
void ml_vec3f_cross_product(f32 *, f32 *, f32 *);
f32 ml_vec3f_dot_product(f32 *, f32 *);

void ml_transformPoint(MtxF *arg0, f32 *arg1, f32 *arg2) {
    s32 i;
    f32 copy[3];
    ml_vec3f_copy(copy, arg2);
    for (i = 0; i < 3; i++) {
        arg1[i] = ((copy[0] * arg0->m[0][i] + copy[1] * arg0->m[1][i]) + copy[2] * arg0->m[2][i]) + arg0->m[3][i];
    }
}

void ml_transformDirection(MtxF *arg0, f32 *arg1, f32 *arg2) {
    s32 i;
    f32 copy[3];
    ml_vec3f_copy(copy, arg2);
    for (i = 0; i < 3; i++) {
        arg1[i] = copy[0] * arg0->m[0][i] + copy[1] * arg0->m[1][i] + copy[2] * arg0->m[2][i];
    }
}

void ml_transformVector(MtxF *arg0, f32 *arg1, f32 *arg2) {
    s32 i;
    f32 copy[3];
    ml_vec3f_copy(copy, arg2);
    for (i = 0; i < 3; i++) {
        arg1[i] = copy[0] * arg0->m[i][0] + copy[1] * arg0->m[i][1] + copy[2] * arg0->m[i][2];
    }
}

f32 ml_sin2f(f32);
f32 ml_cos2f();
void ml_vec3f_normalizeMagnitude(f32 *);

// Builds a rotation matrix from an axis and an angle.
void ml_setAxisAngleRotation(MtxF *mf, f32 axis[3], f32 angle) {
    f32 s;
    f32 c;
    f32 xy;
    f32 yz;
    f32 xz;
    f32 sq;

    ml_vec3f_normalizeMagnitude(axis);
    s = ml_sin2f(angle);
    c = ml_cos2f();
    xy = axis[0] * axis[1] * (1.0f - c);
    yz = axis[1] * axis[2] * (1.0f - c);
    xz = axis[2] * axis[0] * (1.0f - c);
    ml_setIdentity(mf);
    sq = axis[0] * axis[0];
    mf->m[0][0] = (1.0f - sq) * c + sq;
    mf->m[2][1] = yz - axis[0] * s;
    mf->m[1][2] = axis[0] * s + yz;
    sq = axis[1] * axis[1];
    mf->m[1][1] = (1.0f - sq) * c + sq;
    mf->m[2][0] = axis[1] * s + xz;
    mf->m[0][2] = xz - axis[1] * s;
    sq = axis[2] * axis[2];
    mf->m[2][2] = (1.0f - sq) * c + sq;
    mf->m[1][0] = xy - axis[2] * s;
    mf->m[0][1] = axis[2] * s + xy;
}

void ml_setScale(MtxF* arg0, f32 arg1, f32 arg2, f32 arg3) {
    ml_setIdentity(arg0);
    arg0->m[0][0] = arg1;
    arg0->m[1][1] = arg2;
    arg0->m[2][2] = arg3;
    arg0->m[3][3] = 1.0f;
}

void ml_setTranslation(MtxF *mf, f32 arg1, f32 arg2, f32 arg3) {
    ml_setIdentity(mf);
    mf->m[3][0] = arg1;
    mf->m[3][1] = arg2;
    mf->m[3][2] = arg3;
}

void ml_setIdentity(MtxF *mf) {
    int i, j;
    for (i = 0; i < 4; i++)
    for (j = 0; j < 4; j++)
        if (i == j) mf->m[i][j] = 1.0;
        else mf->m[i][j] = 0.0;
}

//guMtxCatF
void ml_multiplyMatrices(f32 lmf[4][4], f32 rmf[4][4], f32 dst[4][4]) {
    s32 i, j, k;
    f32 sp1C[4][4];

    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            sp1C[i][j] = 0.0f;
            for (k = 0; k < 4; k++) {
                sp1C[i][j] += lmf[i][k] * rmf[k][j];
            }
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            dst[i][j] = sp1C[i][j];
        }
    }
}

void ml_copyMatrix(MtxF *arg0, MtxF *arg1) {
    s32 i, j;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            arg0->m[i][j] = arg1->m[i][j];
        }
    }
}

#define FTOFRAC8(x) ((s32) MIN((x) * 128.0f, 127.0f) & 0xFF)

// Like guLookAtReflectF: builds the view matrix and the two lights for reflection mapping.
void ml_setLookAt(MtxF *mf, LookAt *lookAt, f32 eye[3], f32 at[3], f32 up[3]) {
    s32 i;
    f32 forward[3];
    f32 right[3];

    ml_getdiff_vec3f(forward, at, eye);
    ml_vec3f_set_length(forward, -1.0f);
    ml_vec3f_cross_product(right, up, forward);
    ml_vec3f_normalizeMagnitude(right);
    ml_vec3f_cross_product(up, forward, right);
    ml_vec3f_normalizeMagnitude(up);
    ml_setIdentity(mf);
    for (i = 0; i < 3; i++) {
        mf->m[i][0] = right[i];
        mf->m[i][1] = up[i];
        mf->m[i][2] = forward[i];
    }
    mf->m[3][0] = -ml_vec3f_dot_product(eye, right);
    mf->m[3][1] = -ml_vec3f_dot_product(eye, up);
    mf->m[3][2] = -ml_vec3f_dot_product(eye, forward);
    lookAt->l[0].l.dir[0] = FTOFRAC8(right[0]);
    lookAt->l[0].l.dir[1] = FTOFRAC8(right[1]);
    lookAt->l[0].l.dir[2] = FTOFRAC8(right[2]);
    lookAt->l[1].l.dir[0] = FTOFRAC8(up[0]);
    lookAt->l[1].l.dir[1] = FTOFRAC8(up[1]);
    lookAt->l[1].l.dir[2] = FTOFRAC8(up[2]);
    lookAt->l[0].l.col[0] = 0;
    lookAt->l[0].l.col[1] = 0;
    lookAt->l[0].l.col[2] = 0;
    lookAt->l[0].l.pad1 = 0;
    lookAt->l[0].l.colc[0] = 0;
    lookAt->l[0].l.colc[1] = 0;
    lookAt->l[0].l.colc[2] = 0;
    lookAt->l[0].l.pad2 = 0;
    lookAt->l[1].l.col[0] = 0;
    lookAt->l[1].l.col[1] = 0x80;
    lookAt->l[1].l.col[2] = 0;
    lookAt->l[1].l.pad1 = 0;
    lookAt->l[1].l.colc[0] = 0;
    lookAt->l[1].l.colc[1] = 0x80;
    lookAt->l[1].l.colc[2] = 0;
    lookAt->l[1].l.pad2 = 0;
}

f32 mlAbsF(f32);
f32 func_80013A7C(f32);
f32 func_80013AAC(f32);
f32 func_800138D0(f32);

void ml_getRotation(f32 *mtx, f32 rot[3]) {
    f32 cosine;

    if ((1.0f - mlAbsF(mtx[9])) > 0.00001f) {
        rot[0] = func_80013AAC(-mtx[9]);
        cosine = func_800138D0(rot[0]);
    } else {
        cosine = 0.0f;
        if (mtx[9] < 0.0f) {
            rot[0] = 90.0f;
        } else {
            rot[0] = -90.0f;
        }
    }
    if (cosine != 0.0f) {
        cosine = 1.0f / cosine;
        rot[1] = func_80013AAC(mtx[8] * cosine);
        rot[2] = func_80013AAC(mtx[1] * cosine);
    } else {
        rot[1] = func_80013A7C(mtx[0]);
        rot[2] = 0.0f;
    }
}

// Transforms a Vec4f by a MtxF.
void ml_transformVector4(MtxF* mat, f32 out[4], f32 in[4]) {
    s32 pad;
    f32 in_copy[4];

    in_copy[0] = in[0];
    in_copy[1] = in[1];
    in_copy[2] = in[2];
    in_copy[3] = in[3];
    out[0] = in_copy[0] * mat->m[0][0] + in_copy[1] * mat->m[1][0] + in_copy[2] * mat->m[2][0] + in_copy[3] * mat->m[3][0];
    out[1] = in_copy[0] * mat->m[0][1] + in_copy[1] * mat->m[1][1] + in_copy[2] * mat->m[2][1] + in_copy[3] * mat->m[3][1];
    out[2] = in_copy[0] * mat->m[0][2] + in_copy[1] * mat->m[1][2] + in_copy[2] * mat->m[2][2] + in_copy[3] * mat->m[3][2];
    out[3] = in_copy[0] * mat->m[0][3] + in_copy[1] * mat->m[1][3] + in_copy[2] * mat->m[2][3] + in_copy[3] * mat->m[3][3];
}

void ml_vec3i_copy_dupe(s32 dst[3], s32 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

void ml_vec4i_copy(s32 dst[4], s32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

// Copies a 3-byte vector (e.g. an RGB colour).
void ml_vec3u8_copy(u8 dst[3], u8 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

// Copies a 4-byte vector (e.g. an RGBA colour).
void ml_vec4u8_copy(u8 dst[4], u8 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

// Widens 3 bytes into 3 ints.
void ml_vec3u8_toVec3i(s32 *dst, u8 *src) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

// Widens 4 bytes into 4 ints.
void ml_vec4u8_toVec4i(s32 dst[4], u8 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

// Narrows 3 ints into 3 bytes.
void ml_vec3i_toVec3u8(u8 dst[3], s32 src[3]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
}

// Narrows 4 ints into 4 bytes.
void ml_vec4i_toVec4u8(u8 dst[4], s32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_1ECBCC0_arg0;

void ml_scaleColor(Struct_1ECBCC0_arg0 *arg0, Struct_1ECBCC0_arg0 *arg1, f32 arg2) {
    arg0->unk0 = (s32) ((f32) arg1->unk0 * arg2);
    arg0->unk4 = (s32) ((f32) arg1->unk4 * arg2);
    arg0->unk8 = (s32) ((f32) arg1->unk8 * arg2);
}

void ml_scaleColorBytes(u8 *arg0, u8 *arg1, f32 arg2) {
    arg0[0] = (u32)((f32)(u32)arg1[0] * arg2);
    arg0[1] = (u32)((f32)(u32)arg1[1] * arg2);
    arg0[2] = (u32)((f32)(u32)arg1[2] * arg2);
}

// Sets a 3-int vector.
void ml_vec3i_set(s32 *v, s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

// Sets a 3-byte vector.
void ml_vec3u8_set(u8 v[3], s32 x, s32 y, s32 z) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
}

// Sets a 4-byte vector.
void ml_vec4u8_set(u8 *v, s32 x, s32 y, s32 z, s32 w) {
    v[0] = x;
    v[1] = y;
    v[2] = z;
    v[3] = w;
}

s32 ml_lerpColor(u32 *arg0, s32 *arg1, s32 *arg2, f32 arg3) {
    s32 temp_a3;
    s32 temp_t0;
    s32 temp_v1;

    temp_v1 = arg1[0];
    arg0[0] = (u32) (s32) (((f32) (arg2[0] - temp_v1) * arg3) + (f32) temp_v1);
    temp_a3 = arg1[1]; arg0[1] = (s32) (((f32) (arg2[1] - temp_a3) * arg3) + (f32) temp_a3);
    temp_t0 = arg1[2]; arg0[2] = (s32) (((f32) (arg2[2] - temp_t0) * arg3) + (f32) temp_t0);
    return arg3 == 1.0f;
}

void ml_lerpColorOverTime(u32 *arg0, s32 *arg1, s32 *arg2, f32 arg3, f32 arg4) {
    f32 var_f2;

    var_f2 = arg3 / arg4;
    if (var_f2 > 1.0f) {
        var_f2 = 1.0f;
    }
    ml_lerpColor(arg0, arg1, arg2, var_f2);
}

s32 ml_lerpColorBytes(u8 *arg0, u8 *arg1, u8 *arg2, f32 arg3) {
    if (arg3 > 1.0f) {
        arg3 = 1.0f;
    }
    arg0[0] = (u32)((f32)(u32)arg1[0] + (f32)(arg2[0] - arg1[0]) * arg3);
    arg0[1] = (u32)((f32)(u32)arg1[1] + (f32)(arg2[1] - arg1[1]) * arg3);
    arg0[2] = (u32)((f32)(u32)arg1[2] + (f32)(arg2[2] - arg1[2]) * arg3);
    return arg3 == 1.0f;
}

void ml_clampColor(u8 *arg0, s32 *arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;

    temp_v0 = arg1[0];
    if (temp_v0 < 0) {
        arg0[0] = 0;
    } else {
        var_v1 = temp_v0 >= 256 ? 255 : temp_v0;
        arg0[0] = (s8) var_v1;
    }
    temp_v0_2 = arg1[1];
    if (temp_v0_2 < 0) {
        arg0[1] = 0;
    } else {
        var_v1_2 = temp_v0_2 >= 256 ? 255 : temp_v0_2;
        arg0[1] = (s8) var_v1_2;
    }
    temp_v0_3 = arg1[2];
    if (temp_v0_3 < 0) {
        arg0[2] = 0;
        return;
    }
    var_v1_3 = temp_v0_3 >= 256 ? 255 : temp_v0_3;
    arg0[2] = (s8) var_v1_3;
}

void ml_clampColorAlpha(u8 *arg0, s32 *arg1) {
    s32 temp_v0;
    s32 temp_v0_2;
    s32 temp_v0_3;
    s32 temp_v0_4;
    s32 var_v1;
    s32 var_v1_2;
    s32 var_v1_3;
    s32 var_v1_4;

    temp_v0 = arg1[0];
    if (temp_v0 < 0) {
        arg0[0] = 0;
    } else {
        var_v1 = temp_v0 >= 256 ? 255 : temp_v0;
        arg0[0] = (s8) var_v1;
    }
    temp_v0_2 = arg1[1];
    if (temp_v0_2 < 0) {
        arg0[1] = 0;
    } else {
        var_v1_2 = temp_v0_2 >= 256 ? 255 : temp_v0_2;
        arg0[1] = (s8) var_v1_2;
    }
    temp_v0_3 = arg1[2];
    if (temp_v0_3 < 0) {
        arg0[2] = 0;
    } else {
        var_v1_3 = temp_v0_3 >= 256 ? 255 : temp_v0_3;
        arg0[2] = (s8) var_v1_3;
    }
    temp_v0_4 = arg1[3];
    if (temp_v0_4 < 0) {
        arg0[3] = 0;
        return;
    }
    var_v1_4 = temp_v0_4 >= 256 ? 255 : temp_v0_4;
    arg0[3] = (s8) var_v1_4;
}

int ml_isColorEqual(s32 *arg0, s32 *arg1) {
    return arg0[0] == arg1[0] && arg0[1] == arg1[1] && arg0[2] == arg1[2];
}

int ml_vec4i_isEqual(s32 arg0[4], s32 arg1[4]) {
    return arg0[0] == arg1[0] && arg0[1] == arg1[1] && arg0[2] == arg1[2] && arg0[3] == arg1[3];
}
