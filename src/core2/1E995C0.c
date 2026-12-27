#include "common.h"

typedef struct {
    s32 models[2];
    s32 unk8[2];
    s32 unk10[2];
    s32 unk18[2];
    s32 unk20[2][2]; // two vertex buffers per model
    s32 lastAppendage;
    s32 appendages[59];
    f32 spin[2];
    f32 scale[2];
    f32 unk130;
    f32 time;
    s32 buffer[2];
} Struct_80128770;

extern Struct_80128770 D_80128770;

void coords_getClipPlanes(f32 *, f32 *);
void coords_setClipPlanes(f32, f32);
void camera_getCoords(f32 *);
void coords_setProjection(GraphicsBuffers *);
void modelRender_setRefPoints(s32);
void modelRender_setTextureList(s32);
void modelRender_setVertexList(s32);
void modelRender_setGeoCmdTable(s32);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, s32);
s16 map_isUpdateEnabled(void);
void _glid_setVertexList(s32, s32);
void _glid_setSecondaryVertexList(s32, s32);
f32 time_getDelta(void);
s32 dialog_defragPointer(s32);
s32 refPoints_defrag(s32);

void sky_setAppendageVisibility(s32 i, s32 visible) {
    (&D_80128770.lastAppendage)[i] = visible;
    if (D_80128770.lastAppendage < i) {
        D_80128770.lastAppendage = i;
    }
}

void sky_applyAppendageVisibility(void) {
    s32 i;

    for (i = 1; i <= D_80128770.lastAppendage; i++) {
        modelRender_setAppendageVisibility(i, (&D_80128770.lastAppendage)[i]);
    }
}

void sky_draw(GraphicsBuffers *arg0, s32 arg1) {
    s32 i;
    f32 position[3];
    f32 rotation[3];
    f32 near;
    f32 far;

    if (D_80128770.unk10[0] != 0) {
        coords_getClipPlanes(&near, &far);
        coords_setClipPlanes(5.0f, D_80128770.unk130);
        camera_getCoords(position);
        coords_setProjection(arg0);
        for (i = 0; i < 2; i++) {
            if (D_80128770.unk10[i] != 0) {
                rotation[0] = 0.0f;
                rotation[1] = D_80128770.spin[i] * D_80128770.time;
                rotation[2] = 0.0f;
                sky_applyAppendageVisibility();
                modelRender_setRefPoints(D_80128770.models[i]);
                modelRender_setTextureList(D_80128770.unk18[i]);
                modelRender_setVertexList(D_80128770.unk20[i][D_80128770.buffer[i]]);
                modelRender_setGeoCmdTable(2);
                modelRender_drawModel(position, rotation, D_80128770.scale[i], NULL, D_80128770.unk10[i]);
                if (D_80128770.unk20[i][1] != 0 && map_isUpdateEnabled()) {
                    if (D_80128770.unk8[i] != 0) {
                        _glid_setSecondaryVertexList(D_80128770.unk8[i], D_80128770.unk20[i][D_80128770.buffer[i]]);
                    }
                    D_80128770.buffer[i] ^= 1;
                    if (D_80128770.unk8[i] != 0) {
                        _glid_setVertexList(D_80128770.unk8[i], D_80128770.unk20[i][D_80128770.buffer[i]]);
                    }
                }
            }
        }
        coords_setClipPlanes(near, far);
    }
}

void sky_free()
{
    _gcskyDll_free(&D_80128770);
}

void sky_init()
{
    _gcskyDll_init(&D_80128770);
}

void sky_update(void) {
    D_80128770.time += time_getDelta();
}

s32 func_800BFFA0(s32 i) {
    return D_80128770.unk8[i];
}

s32 sky_getReferencePoint(s32 i, s32 arg1, s32 arg2) {
    s32 model = D_80128770.models[i];

    if (model != 0) {
        refPoints_getPosition(model, arg1, arg2);
        return TRUE;
    }
    return FALSE;
}

void gcdialog_defrag(void) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_80128770.unk8[i] != 0) {
            D_80128770.unk8[i] = dialog_defragPointer(D_80128770.unk8[i]);
        }
        if (D_80128770.models[i] != 0) {
            D_80128770.models[i] = refPoints_defrag(D_80128770.models[i]);
        }
    }
}


void sky_load(s32 arg0) {
    _gcskyDll_loadTextures(&D_80128770, arg0);
}
