#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 unkC;
} Struct_1E9E480_A9A0;

typedef struct {
    Struct_1E9E480_A9A0 unk0[5];
    f32 unk50[5];
    f32 unk64[5];
    f32 unk78;
    f32 unk7C;
} Struct_8012A9A0;

Struct_8012A9A0 D_8012A9A0;

void * map_getViewportView(s32);
s32 map_getViewport();
f32 map_getViewZoom(s32);
void map_getViewportRect(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
f32 viewport_getAspectRatio(s32);
void ml_transformPoint(void *, f32*, f32*);
void ml_vec3f_copy_reversed(f32[3], f32[3]);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
f32 camera_getAspectRatio(void *);
f32 camera_getFieldOfViewScale(void *);
void *camera_getProjectionMatrix(void *);
void camera_setAspectRatio(void *, f32);
void camera_setFieldOfView(void *, f32);
void camera_setProjectionScale(void *, f32);
void camera_updateFrustum(void *);

void camera_addViewOffset(s32 arg0, f32 arg1, f32 arg2) {
    f32 aspect;
    f32 zoom;
    s32 camera;
    s32 viewport;

    camera = (s32)map_getViewportView(arg0);
    viewport = map_getViewport(arg0);
    if (viewport != 0 && camera != 0) {
        zoom = map_getViewZoom(arg0);
        aspect = viewport_getAspectRatio(viewport);
        D_8012A9A0.unk7C += arg1 * zoom / 40.0f;
        D_8012A9A0.unk78 += arg2 * aspect / (4.0f / 3.0f);
    }
}

s32 camera_projectPoint(s32 arg0, f32 *arg1, f32 *arg2, s32 *arg3) {
    f32 diff[3];
    f32 pos[3];
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    s32 left;
    s32 top;
    s32 width;
    s32 height;
    void *camera;

    camera = map_getViewportView(arg0);
    ml_vec3f_copy_reversed(camera, pos);
    ml_getdiff_vec3f(diff, arg1, pos);
    ml_transformPoint(camera_getProjectionMatrix(camera), diff, diff);
    *arg3 = diff[2] < -1e-05f;
    if (!*arg3) {
        arg2[0] = arg2[1] = 0;
        return FALSE;
    }
    map_getViewportRect(arg0, &left, &top, &width, &height);
    sp54 = camera_getFieldOfViewScale(camera) * height * 0.5f;
    sp50 = 1.0f / diff[2];
    sp4C = ((f32) width / (f32) height) / camera_getAspectRatio(camera);
    arg2[0] = width * 0.5f - diff[0] * sp54 * sp50 * sp4C;
    arg2[1] = diff[1] * sp54 * sp50 + height * 0.5f;
    if (arg2[0] < 0 || arg2[0] > width || arg2[1] < 0.0f || arg2[1] > height) {
        return FALSE;
    }
    arg2[0] += left;
    arg2[1] += top;
    return TRUE;
}

void * map_getViewportView(s32);
void map_getViewportRect(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
f32 func_800F214C(f32, f32);
void ml_vec3f_clear(f32 vec[3]);
void ml_transformPoint(void *, f32*, f32*);
void ml_vec3f_copy_reversed(f32[3], f32[3]);
void ml_vec3f_add(f32[3], f32[3]);

f32 camera_getAspectRatio(void *);
f32 camera_getFieldOfViewScale(void *);
void *camera_getModelViewMatrix(void *);
f32 camera_getNearClip(void *);

void camera_unprojectPoint(s32 arg0, f32 *arg1, f32 *arg2) {
    f32 sp54[3];
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    s32 sp44;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    void *temp_s0;

    temp_s0 = map_getViewportView(arg0);
    map_getViewportRect(arg0, &sp44, &sp40, &sp3C, &sp38);
    sp4C = camera_getFieldOfViewScale(temp_s0) * sp38 * 0.5f;
    if (func_800F214C(sp4C, 1e-05f) == 0.0f) {
        ml_vec3f_clear(arg2);
        return;
    }
    sp50 = 1.0f / sp4C;
    sp48 = ((f32) sp3C / (f32) sp38) / camera_getAspectRatio(temp_s0);
    arg2[2] = -camera_getNearClip(temp_s0) - arg1[2];
    arg2[1] = (arg1[1] - sp38 * 0.5f) * arg2[2] * sp50;
    arg2[0] = -(arg1[0] - sp3C * 0.5f) * arg2[2] * sp50 / sp48;
    ml_transformPoint(camera_getModelViewMatrix(temp_s0), arg2, arg2);
    ml_vec3f_copy_reversed(temp_s0, sp54);
    ml_vec3f_add(arg2, sp54);
}


typedef struct {
    f32 unk0;
    f32 unk4;
} Struct_1E9E480_arg2;

void camera_scaleViewportPoint(s32 arg0, Struct_1E9E480_arg2 *arg1, Struct_1E9E480_arg2 *arg2) {
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    s32 sp20;

    map_getViewportRect(arg0, &sp2C, &sp28, &sp24, &sp20);
    arg2->unk0 = (f32) (arg1->unk0 * ((f32) sp24 / 304.0f));
    arg2->unk4 = (f32) (arg1->unk4 * ((f32) sp20 / 228.0f));
}

f32 func_800139F8(f32);
f32 func_80013B7C(f32, f32);
void map_getPlayerViewportBounds(s32, s32 *, s32 *, s32 *, s32 *);
void map_setViewZoom(s32, f32);

void camera_setAspectZoom(s32 arg0, f32 arg1) {
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 sp28;
    s32 sp24;
    map_getPlayerViewportBounds(arg0, &sp34, &sp30, &sp2C, &sp28);
    map_getViewportRect(arg0, &sp34, &sp30, &sp2C, &sp24);
    if (sp28 != sp24) {
        arg1 = 2.0f * func_80013B7C((f32)sp24, ((f32)sp28) / func_800139F8(arg1 * 0.5f));
    }
    map_setViewZoom(arg0, arg1);
}

void camera_setAspectZoom(s32, f32);
void camera_setZoom(s32 arg0, f32 arg1) {
    D_8012A9A0.unk50[arg0] = arg1;
    camera_setAspectZoom(arg0, arg1);
}

f32 camera_getZoom(s32 i) {
    return D_8012A9A0.unk50[i];
}

f32 camera_getZoomScale(s32 i) {
    return D_8012A9A0.unk64[i];
}

f32 func_800139F8(f32);                             /* extern */
f32 func_80013B7C(f32, f32);                        /* extern */

void camera_setZoomScale(s32 arg0, f32 arg1) {
    D_8012A9A0.unk64[arg0] = arg1;
    if (arg1 != 1.0f) {
        camera_setAspectZoom(arg0, 2.0f * func_80013B7C(func_800139F8(camera_getZoom(arg0) * 0.5f), arg1));
        return;
    }
    camera_setAspectZoom(arg0, camera_getZoom(arg0));
}

s32 map_getViewport();
s32 viewport_applyAspectRatio(s32, void *);
s32 viewport_setRect(s32, s32, s32, s32, s32);

void camera_setViewportOffset(s32 arg0, s32 arg1)
{
  s32 sp44;
  s32 sp40;
  s32 sp3C;
  s32 sp38;
  int new_var;
  s32 new_var2;
  s32 sp2C;
  void *sp28;
  sp2C = map_getViewport();
  sp28 = map_getViewportView(arg0);
  new_var = arg1 * 2;
  map_getPlayerViewportBounds(arg0, &sp44, &sp40, &sp3C, &sp38);
  new_var2 = sp2C;
  viewport_setRect(new_var2, sp44, sp40 + arg1, sp3C, sp38 - new_var);
  viewport_applyAspectRatio(new_var2, sp28);
  if (!arg0)
  {
  }
  camera_setZoom(arg0, D_8012A9A0.unk50[arg0]);
}

void map_getPlayerViewportBounds(s32, s32 *, s32 *, s32 *, s32 *);
void map_setViewZoom(s32, f32);
void camera_setViewportOffset(s32, s32);

s32 camera_startLetterbox(s32 arg0, s32 arg1) {
    s32 height;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    Struct_1E9E480_A9A0 *p;

    p = &D_8012A9A0.unk0[arg0];
    if ((p->unkC == 1) || (p->unkC == 2)) {
        return 0;
    }
    p->unkC = 1;
    p->unk0 = 0;
    p->unk4 = arg1;
    map_getPlayerViewportBounds(arg0, &sp38, &sp34, &sp30, &sp2C);
    height = sp30 * 0.5625f;
    if (height & 1) {
        height++;
    }
    p->unk8 = (sp2C - height) / 2;
    if (arg1 == 0) {
        p->unk0 = p->unk8;
        p->unkC = 2;
        camera_setViewportOffset(arg0, p->unk8);
    }
    return 1;
}

s32 camera_stopLetterbox(s32 arg0, s32 arg1) {
    Struct_1E9E480_A9A0 *p = &D_8012A9A0.unk0[arg0];

    if ((p->unkC == 0) || (p->unkC == 3)) {
        return 0;
    }
    p->unkC = 3;
    p->unk4 = arg1;
    camera_setViewportOffset(arg0, 0);
    if (arg1 == 0) {
        p->unk0 = 0;
    }
    return 1;
}

void camera_setZoomDefaults(s32, f32, f32);
void camera_resetZoom(void) {
    s32 var_s0 = 0;
    do {
        camera_setZoomDefaults(var_s0, 40.0f, 1.0f);
        var_s0 += 1;
    } while (var_s0 != 5);
}

void camera_setZoomDefaults(s32 i, f32 arg1, f32 arg2) {
    D_8012A9A0.unk50[i] = arg1;
    D_8012A9A0.unk64[i] = arg2;
}

void camera_setViewportOffset(s32, s32);

void camera_updateViewport(s32 arg0) {
    Struct_1E9E480_A9A0 *p;
    s32 viewport;
    void *camera;
    f32 scale;
    f32 zoom;
    f32 sp28;
    f32 sp24;

    viewport = map_getViewport(arg0);
    camera = map_getViewportView(arg0);
    p = &D_8012A9A0.unk0[arg0];
    switch (p->unkC) {
        case 1:
            p->unk0 += p->unk4;
            if (p->unk0 >= p->unk8) {
                p->unk0 = p->unk8;
                p->unkC = 2;
                camera_setViewportOffset(arg0, p->unk8);
            }
            break;
        case 3:
            p->unk0 -= p->unk4;
            if (p->unk0 < 0) {
                p->unk0 = 0;
                p->unkC = 0;
            }
            break;
    }
    if ((viewport != 0) && (camera != NULL)) {
        viewport_applyAspectRatio(viewport, camera);
        camera_setProjectionScale(camera, *(f32 *)((s32)&D_8012A9A0.unk64 + arg0 * sizeof(f32)));
        zoom = map_getViewZoom(arg0);
        scale = camera_getAspectRatio(camera);
        sp24 = zoom + D_8012A9A0.unk7C;
        sp28 = scale * zoom;
        sp28 += D_8012A9A0.unk78;
        camera_setFieldOfView(camera, sp24);
        camera_setAspectRatio(camera, sp28 / sp24);
        camera_updateFrustum(camera);
    }
    D_8012A9A0.unk7C = 0.0f;
    D_8012A9A0.unk78 = D_8012A9A0.unk7C;
}

extern s32 D_8011A880;
void graphics_drawColorOverlayRect(s32, s32, s32 *, s32, s32, s32, s32);

volatile int camera_drawLetterbox(s32 arg0, s32 arg1)
{
  Struct_1E9E480_A9A0 *p;
  s32 alpha;
  s32 sp44;
  s32 sp40;
  s32 sp3C;
  s32 sp38;
  s32 sp34;
  f32 ratio;
  p = &D_8012A9A0.unk0[arg0];
  if ((p->unkC == 3) || (p->unkC == 1))
  {
    map_getViewportRect(arg0, &sp44, &sp40, &sp3C, &sp38);
    {
    }
    alpha = p->unk0;
    sp34 = alpha;
    ratio = ((f32) sp34) / ((f32) p->unk8);
    alpha = ratio * 255.0f;
    graphics_drawColorOverlayRect(arg1, alpha, &D_8011A880, sp44, sp40, sp3C, sp34);
    if (alpha)
    {
    }
    graphics_drawColorOverlayRect(arg1, alpha, &D_8011A880, sp44, (sp40 + sp38) - sp34, sp3C, sp34);
  }
}
