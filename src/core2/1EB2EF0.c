#include "core2/1EB2EF0.h"

typedef struct { s32 unk0; s32 unk4; s32 unk8; s32 unkC; } Struct_800D9C34;
#define LENGTH_SQ_VEC4F(v) (v[0]*v[0] + v[1]*v[1] + v[2]*v[2] + v[3]*v[3])

//vec4f_copy
void vec4f_copyComponents(f32 dst[4], f32 src[4]) {
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
}

void vec4f_negate(f32 dst[4], f32 src[4]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        dst[i] = -src[i];
    }
    dst[3] = src[3];
}

void vec4f_toMatrix(f32 q[4], f32 dst[16]) {
    f32 s;
    f32 wx, wy, wz;
    f32 xs, ys, zs;
    f32 xx, xy, xz;
    f32 yy, yz, zz;

    if (q[0] == 0.0f && q[1] == 0.0f && q[2] == 0.0f && q[3] == 0.0f) {
    }
    s = 2.0f / LENGTH_SQ_VEC4F(q);
    xs = q[0] * s;
    ys = q[1] * s;
    zs = q[2] * s;
    wx = q[3] * xs;
    wy = q[3] * ys;
    wz = q[3] * zs;
    xx = q[0] * xs;
    xy = q[0] * ys;
    xz = q[0] * zs;
    yy = q[1] * ys;
    yz = q[1] * zs;
    zz = q[2] * zs;
    dst[0] = 1.0f - (yy + zz);
    dst[1] = xy + wz;
    dst[2] = xz - wy;
    dst[4] = xy - wz;
    dst[5] = 1.0f - (xx + zz);
    dst[6] = yz + wx;
    dst[8] = xz + wy;
    dst[9] = yz - wx;
    dst[10] = 1.0f - (xx + yy);
    dst[3] = 0;
    dst[7] = 0;
    dst[11] = 0;
    dst[12] = 0;
    dst[13] = 0;
    dst[14] = 0;
    dst[15] = 1.0f;
}

s32 vec4f_isEqual(u8 *arg0, u8 *arg1)
{
  int new_var;
  char var_v0;
  s8 *new_var2;
  var_v0 = 0;
  if ((*((f32 *) (((s8 *) arg0) + 0))) == (*((f32 *) (((s8 *) arg1) + 0))))
  {
    var_v0 = 1;
  }
  if (var_v0 != 0)
  {
    new_var2 = (s8 *) arg1;
    var_v0 = 0;
    if ((*((f32 *) (((s8 *) arg0) + 4))) == (*((f32 *) (new_var2 + 4))))
    {
      var_v0 = 1;
    }
    if (var_v0 != (new_var = 0))
    {
      var_v0 = new_var;
      if ((*((f32 *) (((s8 *) arg0) + 8))) == (*((f32 *) (((s8 *) arg1) + 8))))
      {
        var_v0 = 1;
      }
      if (var_v0 != 0)
      {
        var_v0 = new_var;
        if ((*((f32 *) (((s8 *) arg0) + 0xC))) == (*((f32 *) (((s8 *) arg1) + 0xC))))
        {
          var_v0 = 1;
        }
      }
    }
  }
  if (!arg0)
  {
  }
  return var_v0;
}

f32 func_80013A7C(f32);
f32 func_80013970(f32);

// slerp from arg1 to arg2
void vec4f_slerp(f32 arg0[4], f32 arg1[4], f32 arg2[4], f32 arg3) {
    f32 cosom;
    f32 scale1;
    f32 scale2;
    f32 sinom;
    f32 omega;

    cosom = arg1[0] * arg2[0] + arg1[1] * arg2[1] + arg1[2] * arg2[2] + arg1[3] * arg2[3];
    if (1.0f + cosom > 1e-05f) {
        if (1.0f - cosom > 1e-05f) {
            omega = func_80013A7C(cosom);
            sinom = func_80013970(omega);
            if (sinom != 0.0f) {
                scale1 = func_80013970((1.0f - arg3) * omega) / sinom;
                scale2 = func_80013970(arg3 * omega) / sinom;
            } else {
                scale1 = 1.0f - arg3;
                scale2 = arg3;
            }
        } else {
            scale1 = 1.0f - arg3;
            scale2 = arg3;
        }
        arg0[0] = scale1 * arg1[0] + scale2 * arg2[0];
        arg0[1] = scale1 * arg1[1] + scale2 * arg2[1];
        arg0[2] = scale1 * arg1[2] + scale2 * arg2[2];
        arg0[3] = scale1 * arg1[3] + scale2 * arg2[3];
    } else {
        arg0[0] = -arg1[1];
        arg0[1] = arg1[0];
        arg0[2] = -arg1[3];
        arg0[3] = arg1[2];
        scale1 = func_80013970((1.0f - arg3) * 90.0f);
        scale2 = func_80013970(arg3 * 90.0f);
        arg0[0] = scale1 * arg1[0] + scale2 * arg0[0];
        arg0[1] = scale1 * arg1[1] + scale2 * arg0[1];
        arg0[2] = scale1 * arg1[2] + scale2 * arg0[2];
    }
}

void vec4f_slerpShortest(f32 arg0[4], f32 arg1[4], f32 arg2[4], f32 arg3) {
    f32 var_f0;
    f32 var_f2;
    f32 sp20[4];

    sp20[0] = arg1[0] - arg2[0];
    sp20[1] = arg1[1] - arg2[1];
    sp20[2] = arg1[2] - arg2[2];
    sp20[3] = arg1[3] - arg2[3];
    var_f0 = LENGTH_SQ_VEC4F(sp20);

    sp20[0] = arg1[0] + arg2[0];
    sp20[1] = arg1[1] + arg2[1];
    sp20[2] = arg1[2] + arg2[2];
    sp20[3] = arg1[3] + arg2[3];
    var_f2 = LENGTH_SQ_VEC4F(sp20);

    if (var_f0 <= var_f2) {
        vec4f_slerp(arg0, arg1, arg2, arg3);
        return;
    }
    sp20[0] = -arg2[0];
    sp20[1] = -arg2[1];
    sp20[2] = -arg2[2];
    sp20[3] = -arg2[3];
    vec4f_slerp(arg0, arg1, sp20, arg3);
}

void vec4f_setIdentity(Struct_800D9C34 *q) {
    q->unk0 = 0;
    q->unk4 = 0;
    q->unk8 = 0;
    q->unkC = 0x3F800000;
}

int vec4f_isZero(f32 arg0[4]) {
    return ((arg0[0] == 0.0f)
        && (arg0[1] == 0.0f)
        && (arg0[2] == 0.0f)
        && (arg0[3] == 1.0f));
}

void vec4f_toMatrix3(f32 q[4], f32 dst[9]) {
    f32 s;
    f32 wx, wy, wz;
    f32 xs, ys, zs;
    f32 xx, xy, xz;
    f32 yy, yz, zz;

    if (q[0] == 0.0f && q[1] == 0.0f && q[2] == 0.0f && q[3] == 0.0f) {
    }
    s = 2.0f / LENGTH_SQ_VEC4F(q);
    xs = q[0] * s;
    ys = q[1] * s;
    zs = q[2] * s;
    wx = q[3] * xs;
    wy = q[3] * ys;
    wz = q[3] * zs;
    xx = q[0] * xs;
    xy = q[0] * ys;
    xz = q[0] * zs;
    yy = q[1] * ys;
    yz = q[1] * zs;
    zz = q[2] * zs;
    dst[0] = 1.0f - (yy + zz);
    dst[1] = xy + wz;
    dst[2] = xz - wy;
    dst[3] = xy - wz;
    dst[4] = 1.0f - (xx + zz);
    dst[5] = yz + wx;
    dst[6] = xz + wy;
    dst[7] = yz - wx;
    dst[8] = 1.0f - (xx + yy);
}
