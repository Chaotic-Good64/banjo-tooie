#include "common.h"

typedef struct {
    s16 modelId;
    f32 unk4;
    f32 unk8;
    s32 unkC;
} MapSkyLayer_gcskyDll;

typedef struct {
    s16 map;
    u8 pad2[2];
    MapSkyLayer_gcskyDll layers[2];
} MapSkyInfo_gcskyDll;

typedef struct {
    void *list;
    void *unk4;
} Struct_gcskyDll_vertices;
typedef struct {
    void *unk0[2];
    s32 unk8[2];
    void *models[2];
    void *textures[2];
    Struct_gcskyDll_vertices vertices[2];
    s32 unk30[60];
    f32 unk120[2];
    f32 unk128[2];
    f32 unk130;
    f32 unk134;
    s32 unk138[2];
} Struct_gcskyDll_sky;

s32 map_getCurrent(void);
void refPoints_free(void *);
void *refPoints_new(void);
void *modelbin_getVtxList(void *);
void *modelbin_getTextureList(void *);
void *modelbin_getTextureAnimationList(void *);
void vtxList_getBounds_s32(void *, s32[3], s32[3]);
void *vtxList_copy(void *, s32);
void vtxList_freeBufferMemory(void *);
void *_dbtex_copyTextureList(void *);
void _dbtex_freeTextureList(void *);
void _glidmake_freeRecord(s32);
s32 asset_setLocked(s32, s32);
void asset_setPinned(s32, s32);
s32 asset_free(s32);
void ml_vec3f_clear(f32 vec[3]);
void *asset_load(s32);
void asset_setLastLoadedLocked(s32);
void asset_setLastLoadedPinned(s32);
s32 _glidmake_createModelMeshData(s32, s32);
void _idworldmake_initIds(s32, s32);
f32 mlAbsF(f32);
void asset_forceLoad(void);
void sky_setAppendageVisibility(s32, s32);
f32 ml_vec3f_magnitude(f32 *);

MapSkyInfo_gcskyDll *sky_getMapSkyInfo(s32 map_id);

MapSkyInfo_gcskyDll D_80800510_gcskyDll[43] = {
    { 400, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 408, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 403, { 0, 0 }, { { 0x8C1, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 395, { 0, 0 }, { { 0x8C1, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 167, { 0, 0 }, { { 0x8C1, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 166, { 0, 0 }, { { 0x8B6, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 165, { 0, 0 }, { { 0x8B6, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 164, { 0, 0 }, { { 0x8B6, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 163, { 0, 0 }, { { 0x8B6, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 161, { 0, 0 }, { { 0x8B6, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 162, { 0, 0 }, { { 0x8B6, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 184, { 0, 0 }, { { 0xB34, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 196, { 0, 0 }, { { 0xB34, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 185, { 0, 0 }, { { 0xB34, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 187, { 0, 0 }, { { 0xB34, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 214, { 0, 0 }, { { 0xB35, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 292, { 0, 0 }, { { 0xB35, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 221, { 0, 0 }, { { 0xB37, 1.0f, 1.5f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 222, { 0, 0 }, { { 0xB37, 1.0f, 1.5f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 223, { 0, 0 }, { { 0xB37, 1.0f, 1.5f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 224, { 0, 0 }, { { 0xB37, 1.0f, 1.5f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 390, { 0, 0 }, { { 0xB37, 1.0f, 1.5f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 230, { 0, 0 }, { { 0xB38, 1.0f, 1.0f, 0 }, { 0xB40, 1.0f, 0.0f, 0 } } },
    { 316, { 0, 0 }, { { 0xB38, 1.0f, 1.0f, 0 }, { 0xB40, 1.0f, 0.0f, 0 } } },
    { 225, { 0, 0 }, { { 0xB39, 1.0f, 1.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 315, { 0, 0 }, { { 0xB39, 1.0f, 1.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 423, { 0, 0 }, { { 0xB36, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 256, { 0, 0 }, { { 0xB3A, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 295, { 0, 0 }, { { 0xB3B, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 296, { 0, 0 }, { { 0xB3C, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 310, { 0, 0 }, { { 0xB3D, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 353, { 0, 0 }, { { 0xB3D, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 175, { 0, 0 }, { { 0xB3E, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 322, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 335, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 338, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 340, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 341, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 346, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 348, { 0, 0 }, { { 0xB3F, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 231, { 0, 0 }, { { 0xB41, 1.0f, 0.0f, 1 }, { 0, 0.0f, 0.0f, 0 } } },
    { 410, { 0, 0 }, { { 0x95E, 1.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
    { 0, { 0, 0 }, { { 0, 0.0f, 0.0f, 0 }, { 0, 0.0f, 0.0f, 0 } } },
};

MapSkyInfo_gcskyDll *sky_getMapSkyInfo(s32 map_id) {
    MapSkyInfo_gcskyDll *v1 = D_80800510_gcskyDll;
    while (v1->map) {
        if (map_id == v1->map) {
            return v1;
        }
        v1++;
    }
    return v1;
}

void gcskyDll_free(Struct_gcskyDll_sky *sky) {
    MapSkyInfo_gcskyDll *info = sky_getMapSkyInfo(map_getCurrent());
    s32 i;

    for (i = 0; i < 2; i++) {
        if (sky->unk0[i]) {
            refPoints_free(sky->unk0[i]);
            sky->unk0[i] = NULL;
        }
        if (sky->unk8[i]) {
            _glidmake_freeRecord(sky->unk8[i]);
            sky->unk8[i] = 0;
        }
        if (sky->textures[i]) {
            _dbtex_freeTextureList(sky->textures[i]);
            sky->textures[i] = NULL;
        }
        if (sky->vertices[i].unk4) {
            vtxList_freeBufferMemory(sky->vertices[i].unk4);
            sky->vertices[i].unk4 = NULL;
        }
        sky->vertices[i].list = NULL;
        if (sky->models[i]) {
            asset_setLocked(info->layers[i].modelId, 0);
            asset_setPinned(info->layers[i].modelId, 0);
            asset_free(info->layers[i].modelId);
            sky->models[i] = NULL;
        }
    }
}

void gcskyDll_init(Struct_gcskyDll_sky *sky) {
    MapSkyInfo_gcskyDll *info;
    f32 extent[3];
    s32 i;
    s32 j;
    s32 min[3];
    s32 max[3];

    info = sky_getMapSkyInfo(map_getCurrent());
    ml_vec3f_clear(extent);
    for (i = 0; i < 2; i++) {
        sky->unk8[i] = 0;
        sky->models[i] = NULL;
        sky->unk0[i] = NULL;
        sky->vertices[i].list = NULL;
        sky->vertices[i].unk4 = NULL;
        sky->unk138[i] = 0;
        if (info->layers[i].modelId != 0) {
            sky->models[i] = asset_load(info->layers[i].modelId);
            if (!sky->textures[i]) {
                sky->textures[i] = _dbtex_copyTextureList(modelbin_getTextureList(sky->models[i]));
            }
            asset_setLastLoadedLocked(1);
            asset_setLastLoadedPinned(1);
            if (modelbin_getTextureAnimationList(sky->models[i])) {
                sky->unk8[i] = _glidmake_createModelMeshData(info->layers[i].modelId, 0);
                _idworldmake_initIds(sky->unk8[i], 3);
            }
            sky->unk0[i] = refPoints_new();
            sky->vertices[i].list = modelbin_getVtxList(sky->models[i]);
            vtxList_getBounds_s32(sky->vertices[i].list, min, max);
            min[0] = mlAbsF(min[0]);
            min[1] = mlAbsF(min[1]);
            min[2] = mlAbsF(min[2]);
            max[0] = mlAbsF(max[0]);
            max[1] = mlAbsF(max[1]);
            max[2] = mlAbsF(max[2]);
            for (j = 0; j < 3; j++) {
                if (extent[j] < min[j]) {
                    extent[j] = min[j];
                }
                if (extent[j] < max[j]) {
                    extent[j] = max[j];
                }
            }
            sky->unk128[i] = info->layers[i].unk4;
            sky->unk120[i] = info->layers[i].unk8;
            if (info->layers[i].unkC) {
                asset_forceLoad();
                sky->vertices[i].unk4 = vtxList_copy(sky->vertices[i].list, 1);
            }
        }
    }
    for (i = 0; i < 60; i++) {
        sky->unk30[i] = 1;
    }
    sky_setAppendageVisibility(1, 1);
    sky->unk130 = (s32)ml_vec3f_magnitude(extent) + 100;
    sky->unk134 = 0.0f;
}

void gcskyDll_loadTextures(Struct_gcskyDll_sky *arg0, s32 map_id) {
    MapSkyInfo_gcskyDll *info;
    s32 i;

    info = sky_getMapSkyInfo(map_id);
    for (i = 0; i != 2; i++) {
        if (info->layers[i].modelId != 0) {
            asset_forceLoad();
            arg0->textures[i] = _dbtex_copyTextureList(modelbin_getTextureList(asset_load(info->layers[i].modelId)));
        }
    }
}

s32 gcskyDll_hasMapSky(void) {
    return sky_getMapSkyInfo(map_getCurrent()) != NULL;
}
