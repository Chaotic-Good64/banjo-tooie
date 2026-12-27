#include "common.h"
#include "core1/mlmtx.h"

extern s32 D_80137210;

#include "core2/1EC8070.h"

extern f32 D_80137214[3];
extern f32 D_80137220[3];
extern f32 D_8013722C[3];
extern u8 D_80137238;

void modelRender_setBillboardBasis(s32 arg0, s32 arg1, s32 arg2, f32 arg3[3]) {
    D_80137210 = arg0;
    D_80137238 = func_800DF8D4();
    ml_getdiff_vec3f(D_80137214, modelRender_state_getOffset(arg0), arg3);
    ml_vec3f_set_length(D_80137214, -1.0f);
    ml_vec3f_assign_value(D_8013722C, 0.0f, 1.0f, 0.0f);
    ml_vec3f_cross_product(D_80137220, D_8013722C, D_80137214);
    ml_vec3f_normalizeMagnitude(D_80137220);
    ml_vec3f_cross_product(D_8013722C, D_80137214, D_80137220);
    ml_vec3f_normalizeMagnitude(D_8013722C);
    if (D_80137238 == 0) {
        mlMtx_transformDirection(D_8013722C, D_8013722C);
        mlMtx_transformDirection(D_80137220, D_80137220);
    }
}

s32 modelRender_state_getVertexList(s32);
s32 modelRender_state_getNormalList(s32);
void *vtxList_getScratchBuffer(s32, s32);
void ml_transformVector(MtxF *, f32 *, f32 *);
void ml_normals_unpackAndDot(f32 *, s32 *, f32 *, f32 *, s32);
void ml_vec3f_dotArrayInPlace(f32 *, f32 *, s32);

void modelRender_deformVertices(MtxF *arg0, s32 *arg1, s32 arg2) {
    s32 *normals;
    Vtx *vtx;
    Vtx *end;
    f32 *vertical;
    f32 *horizontal;
    f32 tangent[3];
    f32 up[3];

    // D_80137210 (the model), read from the symbol after it: IDO would share the address otherwise
    normals = (s32 *)modelRender_state_getNormalList(((s32 *)D_80137214)[-1]) + *arg1;
    vtx = (Vtx *)(modelRender_state_getVertexList(D_80137210) + 0x18) + *arg1;
    end = vtx + arg2;
    *arg1 += arg2;
    vertical = vtxList_getScratchBuffer(2, arg2);
    horizontal = vtxList_getScratchBuffer(1, arg2);
    if (D_80137238) {
        ml_transformVector(arg0, tangent, D_80137220);
        ml_vec3f_normalizeMagnitude(tangent);
        ml_transformVector(arg0, up, D_8013722C);
        ml_vec3f_normalizeMagnitude(up);
    } else {
        ml_vec3f_copy(tangent, D_80137220);
        ml_vec3f_copy(up, D_8013722C);
    }
    ml_normals_unpackAndDot(tangent, normals, vertical, horizontal, arg2);
    ml_vec3f_dotArrayInPlace(up, vertical, arg2);
    while (vtx < end) {
        vtx->v.tc[0] = *horizontal * 992.0f + 992.0f;
        vtx->v.tc[1] = *vertical * 992.0f + 992.0f;
        vtx++;
        vertical += 3;
        horizontal++;
    }
}

void modelRender_clearDeformState(void) {
    D_80137210 = 0;
}
