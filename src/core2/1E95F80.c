#include "common.h"

// A map with a reflecting floor.
typedef struct {
    s16 map;
    s16 model;
    s16 opacity;
    s16 unk6;
    f32 position[3];
    f32 normal[3];
} Struct_8011A760;
extern Struct_8011A760 D_8011A760[3];

// The reflection: the map is drawn a second time, mirrored at the floor.
typedef struct {
    Gfx *displayLists[2];
    Gfx *unk8;
    u8 frame;
    u8 active;
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 opacity;
    s16 model;
    f32 mirror[4][4];
    u8 pad54[4];
    Mtx matrix;
    f32 position[3];
    f32 normal[3];
    f32 min[3];
    f32 max[3];
    Gfx unkC8[2][6];
} Struct_801282E0;
extern Struct_801282E0 D_801282E0;

void *asset_load(s32);
void partEmitMgr_setMapMinHeight(s32);
s32 camera_isBoxVisible(void *, f32 *, f32 *);
void modelRender_drawModelToBuffer(Gfx **, f32 *, f32 *, f32, f32 *, void *);
void modelRender_setEnvAlpha(s32);
void modelRender_setVisibilityCheck(s32);
void func_800DF830(s32);
void *coords_getCamera(void);
void coords_setMirrorMode(s32);
void coords_applyProjection(Gfx **);
void coords_setDisplayListSegment(Gfx **, void *);
void gfx_setGeometryMode(Gfx **, u32);
void ml_transformPoint(f32 (*)[4], s32, s32);
void guMtxF2L(f32 (*)[4], Mtx *);
void *heap_alloc(s32);
void heap_free(void *);
s32 map_getCurrent(void);
void ml_getScaledVec3f(f32[3], f32[3], f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_dot_product(f32[3], f32[3]);
void ml_vec3f_getNormalized(f32[3], f32[3]);
void *modelbin_getVtxList(void *);
void vtxList_getBounds_f32(void *, f32 *, f32 *);
void mapMirror_applyProjection(Gfx **);

void mapMirror_initForCurrentMap(void) {
    s32 i;
    s32 map;
    f32 normal[3];

    map = map_getCurrent();
    for (i = 0; i < 3; i++) {
        if (map == D_8011A760[i].map) {
            break;
        }
    }
    if (i != 3) {
        if (D_8011A760[i].unk6) {
            partEmitMgr_setMapMinHeight(D_8011A760[i].position[1]);
        }
        D_801282E0.unk10 = D_801282E0.active = TRUE;
        D_801282E0.unkF = D_801282E0.unkE = FALSE;
        D_801282E0.model = D_8011A760[i].model;
        D_801282E0.opacity = D_8011A760[i].opacity;
        D_801282E0.displayLists[0] = heap_alloc(0x5DC0);
        D_801282E0.displayLists[1] = heap_alloc(0x5DC0);
        ml_vec3f_getNormalized(normal, D_8011A760[i].normal);
        D_801282E0.mirror[0][0] = 1.0f - 2.0f * normal[0] * normal[0];
        D_801282E0.mirror[1][0] = 2.0f * -normal[1] * normal[0];
        D_801282E0.mirror[2][0] = 2.0f * -normal[2] * normal[0];
        D_801282E0.mirror[0][1] = 2.0f * -normal[0] * normal[1];
        D_801282E0.mirror[1][1] = 1.0f - 2.0f * normal[1] * normal[1];
        D_801282E0.mirror[2][1] = 2.0f * -normal[2] * normal[1];
        D_801282E0.mirror[0][2] = 2.0f * -normal[0] * normal[2];
        D_801282E0.mirror[1][2] = 2.0f * -normal[1] * normal[2];
        D_801282E0.mirror[2][2] = 1.0f - 2.0f * normal[2] * normal[2];
        D_801282E0.mirror[0][3] = D_801282E0.mirror[1][3] = D_801282E0.mirror[2][3] = 0.0f;
        ml_getScaledVec3f(D_801282E0.mirror[3], normal, 2.0f * ml_vec3f_dot_product(D_8011A760[i].position, normal));
        D_801282E0.mirror[3][3] = 1.0f;
        guMtxF2L(D_801282E0.mirror, &D_801282E0.matrix);
        ml_vec3f_copy(D_801282E0.normal, normal);
        ml_vec3f_copy(D_801282E0.position, D_8011A760[i].position);
    }
}

void mapMirror_free(void) {
    if (D_801282E0.active) {
        heap_free(D_801282E0.displayLists[0]);
        heap_free(D_801282E0.displayLists[1]);
        D_801282E0.displayLists[1] = NULL;
        D_801282E0.displayLists[0] = NULL;
        D_801282E0.active = FALSE;
    }
}

void mapMirror_startCapture(Gfx **gfx) {
    if (D_801282E0.active) {
        D_801282E0.unk8 = *gfx;
        *gfx = D_801282E0.displayLists[D_801282E0.frame];
        coords_setMirrorMode(1);
    }
}

void mapMirror_draw(Gfx **gfx) {
    Gfx *setup;
    Gfx *normalSetup;

    if (D_801282E0.active) {
        D_801282E0.unk10 = FALSE;
        gSPEndDisplayList((*gfx)++);
        osWritebackDCache(D_801282E0.displayLists[D_801282E0.frame], (*gfx - D_801282E0.displayLists[D_801282E0.frame]) * sizeof(Gfx));
        *gfx = D_801282E0.unk8;
        coords_setMirrorMode(0);
        setup = D_801282E0.unkC8[D_801282E0.frame];
        coords_applyProjection(&setup);
        mapMirror_applyProjection(&setup);
        gSPEndDisplayList(setup++);
        normalSetup = setup;
        coords_applyProjection(&setup);
        gSPEndDisplayList(setup++);
        osWritebackDCache(D_801282E0.unkC8[D_801282E0.frame], (setup - D_801282E0.unkC8[D_801282E0.frame]) * sizeof(Gfx));
        if (!D_801282E0.unkE || camera_isBoxVisible(coords_getCamera(), D_801282E0.min, D_801282E0.max)) {
            coords_setDisplayListSegment(gfx, D_801282E0.unkC8[D_801282E0.frame]);
            mapMirror_applyProjection(gfx);
            gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
            gfx_setGeometryMode(gfx, G_CULL_FRONT);
            gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_801282E0.displayLists[D_801282E0.frame]));
            coords_applyProjection(gfx);
            gSPClearGeometryMode((*gfx)++, G_CULL_BOTH);
            gfx_setGeometryMode(gfx, G_CULL_BACK);
            if (D_801282E0.model) {
                void *model = asset_load(D_801282E0.model);
                if (!D_801282E0.unkF) {
                    void *vtxList = modelbin_getVtxList(model);

                    vtxList_getBounds_f32(vtxList, D_801282E0.min, D_801282E0.max);
                    D_801282E0.unkF = D_801282E0.unkE = TRUE;
                }
                modelRender_setVisibilityCheck(0);
                func_800DF830(1);
                modelRender_setEnvAlpha(D_801282E0.opacity);
                modelRender_drawModelToBuffer(gfx, NULL, NULL, 1.0f, NULL, model);
            }
            D_801282E0.unk10 = TRUE;
        }
        coords_setDisplayListSegment(gfx, normalSetup);
        gSPDisplayList((*gfx)++, OS_K0_TO_PHYSICAL(D_801282E0.displayLists[D_801282E0.frame]));
        D_801282E0.frame ^= 1;
    }
}

void mapMirror_transformPoint(s32 arg0, s32 arg1) {
    ml_transformPoint(D_801282E0.mirror, arg0, arg1);
}

int mapMirror_isReflectionVisible(void) {
    return D_801282E0.active && D_801282E0.unk10;
}

u8 mapMirror_isEnabled(void) {
    return D_801282E0.active;
}

void mapMirror_applyProjection(Gfx **gfx) {
    gSPMatrix((*gfx)++, OS_K0_TO_PHYSICAL(&D_801282E0.matrix), G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
}
