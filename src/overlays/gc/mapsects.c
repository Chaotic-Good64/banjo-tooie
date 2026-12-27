#include "common.h"

typedef struct {
    f32 position[3];
    f32 min[3];
    f32 max[3];
    f32 center[3];
    f32 range;
    f32 unk34;
    u8 unk38[4]; // sections shown together with this one, 0xFF = none
    u8 unk3C[4]; // sections hidden while this one is active, 0xFF = none
    u16 modelId[2];
    void *unk44[2];
    u32 unk4C_31 : 1;
    u32 unk4C_30 : 1;
    u32 unk4C_29 : 1;
    u32 unk4C_28 : 1;
    u32 unk4C_27 : 1;
    u32 unk4C_26 : 1;
    u32 pad4C_25 : 1;
    u32 unk4C_24 : 1;
    u32 pad4C_0 : 24;
    s32 unk50[2];
} Struct_gcmapsects_Sect;

typedef struct Struct_gcmapsects_Map_s {
    u8 pad0[0x68];
    Struct_gcmapsects_Sect *sects;
    void (*unk6C)(struct Struct_gcmapsects_Map_s *);
    f32 unk70;
    s16 currentSect;
    u8 maxSects;
    u8 sectCount;
    u8 unk78;
    u8 unk79;
    u8 unk7A;
    u8 unk7B;
    u8 unk7C;
    u8 unk7D;
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    u8 unk83;
} Struct_gcmapsects_Map;

void *_dbtex_copyTextureList(void *);
void _dbtex_freeTextureList(void *);
void _glid_setVertexList(s32, s32);
void _glidmake_freeRecord(s32);
s32 _glidmake_createModelMeshData(s32, f32 *);
void _idworldmake_initIds(s32, s32);
void _idworldmake_removeEntries(s32);
void _gcmapsects_lagoonbot_init(void);
void _gcmapsects_lagoonmid_init(void);
void _gcmapsects_lagoontop_init(void);
void activePlayer_getCoords(f32 *);
void *asset_load(s32);
void camera_getCoords(f32 *);
u32 character_getActiveIndex(void);
s32 func_80090128(void);
s32 collision_findTransformedLineHit(s32, s32, f32 *, f32 *, f32, s32, s32, s32, s32);
s32 collision_findTransformedSweep(s32, s32, f32 *, f32 *, f32, s32, s32, f32, s32, s32, s32);
s32 collision_findTransformedSphereHit(s32, s32, f32 *, f32 *, f32, s32, f32, s32, s32);
s32 collision_getTrianglesInBounds(s32, s32, f32 *, f32 *, f32 *, s16 **, s32, f32);
s32 collision_checkSegmentTriangles(s32, s32, f32 *, f32 *, f32 *, f32 *, f32);
void *modelbin_getTextureAnimationList(void *);
void func_800BEB58(void *);
void mapModel_setSectionVisible(s32, s32);
Struct_gcmapsects_Map *mapModel_getState(void);
void mapModel_updateAppendageVisibility(void);
void sky_free(void);
void sky_init(void);
void asset_forceLoad(void);
void func_800D62E4(s32);
s32 asset_getLoaded(s32);
s32 asset_free(s32);
s32 asset_setLocked(s32, s32);
u8 asset_getModelVariant(s32);
s32 asset_isCached(s32);
int func_800DB9B0(void);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, void *);
f32 modelRender_swapMaxDrawDistance(f32);
void modelRender_setVisibilityCheck(s32);
void modelRender_setGeoCmdTable(s32);
void modelRender_setTextureList(void *);
void modelRender_setModelVariant(u8);
void modelRender_setVertexList(s32);
void func_800DF830(s32);
s32 coords_isBoxVisible(f32 *, f32 *);
s32 coords_isSphereVisible(f32 *, f32);
s32 inflate_update(s32);
s32 inflate_isActive(s32);
void inflate_free(s32);
void character_popControlFlags(s32);
void character_pushControlFlags(s32, u32);
void *heap_alloc(s32, s32);
void heap_free(void *);
s32 map_getCurrent(void);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32[3], f32);
void ml_vec3f_copy(f32[3], f32[3]);
f32 ml_vec3f_distance(f32[3], f32[3]);
void ml_vec3f_subtract(f32[3], f32[3]);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
int ml_vec3f_within_bounds(f32 *, f32 *, f32 *);
s32 modelbin_getCollisionList(void *);
void *modelbin_getTextureList(void *);
s32 modelbin_getVtxList(void *);
int position_isWithinRangeOf(f32 *, f32, f32[3]);
void gcmapsects_loadSectionTextures(Struct_gcmapsects_Map *arg0, s32 arg1);
void gcmapsects_freeTextures(Struct_gcmapsects_Map *map, s32 arg1);
void gcmapsects_unloadSection(Struct_gcmapsects_Map *arg0, s32 arg1);
void gcmapsects_updateModelIds(Struct_gcmapsects_Map *map, s32 arg1, void *model);
void gcmapsects_loadSectionModels(Struct_gcmapsects_Map *arg0, s32 arg1);
void gcmapsects_loadNearbyModels(Struct_gcmapsects_Map *arg0);
void gcmapsects_freeSections(Struct_gcmapsects_Map *arg0);
s32 gcmapsects_updateNearbySection(Struct_gcmapsects_Map *arg0, s32 arg1, f32 *arg2);
s32 gcmapsects_isVisible(Struct_gcmapsects_Map *arg0, s32 arg1);
s32 gcmapsects_isNearby(Struct_gcmapsects_Map *map, s32 arg1, f32 *position);
void gcmapsects_clearLinked(Struct_gcmapsects_Map *map, s32 arg1);
void gcmapsects_updatePlayerSections(Struct_gcmapsects_Map *arg0);
void gcmapsects_updateCameraSections(Struct_gcmapsects_Map *arg0);
void gcmapsects_setControlState(Struct_gcmapsects_Map *map, s32 arg1);

f32 D_808029B0_gcmapsects[3] = { 50.0f, 50.0f, 50.0f };

void gcmapsects_addSection(s16 modelId0, s16 modelId1, f32 *position, f32 *min, f32 *max, f32 arg5) {
    Struct_gcmapsects_Map *map = mapModel_getState();
    s32 i = map->sectCount;

    ml_vec3f_copy(map->sects[i].position, position);
    ml_vec3f_copy(map->sects[i].min, min);
    ml_vec3f_copy(map->sects[i].max, max);
    ml_vec3f_subtract(map->sects[i].min, D_808029B0_gcmapsects);
    ml_vec3f_add(map->sects[i].max, D_808029B0_gcmapsects);
    ml_vec3f_sum(map->sects[i].center, map->sects[i].min, map->sects[i].max);
    ml_vec3f_apply_scale(map->sects[i].center, 0.5f);
    map->sects[i].range = ml_vec3f_distance(map->sects[i].center, map->sects[i].min);
    map->sects[i].modelId[0] = modelId0;
    map->sects[i].modelId[1] = modelId1;
    map->sects[i].unk38[0] = 0xFF;
    map->sects[i].unk38[1] = 0xFF;
    map->sects[i].unk38[2] = 0xFF;
    map->sects[i].unk38[3] = 0xFF;
    map->sects[i].unk3C[0] = 0xFF;
    map->sects[i].unk3C[1] = 0xFF;
    map->sects[i].unk3C[2] = 0xFF;
    map->sects[i].unk3C[3] = 0xFF;
    map->sects[i].unk4C_31 = FALSE;
    map->sects[i].unk4C_30 = FALSE;
    map->sects[i].unk4C_29 = FALSE;
    map->sects[i].unk4C_28 = FALSE;
    map->sects[i].unk4C_27 = TRUE;
    map->sects[i].unk4C_24 = TRUE;
    map->sects[i].unk44[0] = NULL;
    map->sects[i].unk44[1] = NULL;
    map->sects[i].unk34 = arg5;
    map->sects[i].unk50[0] = 0;
    map->sects[i].unk50[1] = 0;
    map->sectCount++;
}

void gcmapsects_loadSectionTextures(Struct_gcmapsects_Map *arg0, s32 arg1) {
    void *model;
    Struct_gcmapsects_Sect *elem = &arg0->sects[arg1];
    u16 id;

    if (elem->unk44[0] == NULL && (id = elem->modelId[0]) != 0) {
        model = asset_load(id);
        if (modelbin_getTextureList(model) != NULL) {
            arg0->sects[arg1].unk44[0] = _dbtex_copyTextureList(modelbin_getTextureList(model));
        }
        asset_free(arg0->sects[arg1].modelId[0]);
        elem = &arg0->sects[arg1];
    }
    if (elem->unk44[1] == NULL && (id = elem->modelId[1]) != 0) {
        model = asset_load(id ^ 0);
        if (modelbin_getTextureList(model) != NULL) {
            arg0->sects[arg1].unk44[1] = _dbtex_copyTextureList(modelbin_getTextureList(model));
        }
        asset_free(arg0->sects[arg1].modelId[1]);
    }
}

void gcmapsects_freeTextures(Struct_gcmapsects_Map *map, s32 arg1) {
    if (map->sects[arg1].unk44[0] != NULL) {
        _dbtex_freeTextureList(map->sects[arg1].unk44[0]);
        map->sects[arg1].unk44[0] = NULL;
    }
    if (map->sects[arg1].unk44[1] != NULL) {
        _dbtex_freeTextureList(map->sects[arg1].unk44[1]);
        map->sects[arg1].unk44[1] = NULL;
    }
}

void gcmapsects_unloadSection(Struct_gcmapsects_Map *arg0, s32 arg1) {
    s32 i;

    arg0->sects[arg1].unk4C_29 = FALSE;
    arg0->sects[arg1].unk4C_31 = FALSE;
    if (arg0->sects[arg1].unk4C_28) {
        asset_setLocked(arg0->sects[arg1].modelId[0], 0);
        arg0->sects[arg1].unk4C_28 = FALSE;
    }
    if (asset_isCached(arg0->sects[arg1].modelId[0])) {
        asset_free(arg0->sects[arg1].modelId[0]);
    }
    if (arg0->sects[arg1].modelId[1] && asset_isCached((s32) arg0->sects[arg1].modelId[1])) {
        asset_setLocked(arg0->sects[arg1].modelId[1], 0);
        asset_free(arg0->sects[arg1].modelId[1]);
    }
    if (inflate_isActive(arg0->sects[arg1].modelId[0])) {
        inflate_free(arg0->sects[arg1].modelId[0]);
    }
    for (i = 0; i < 2; i++) {
        if (arg0->sects[arg1].unk50[i] != 0) {
            _idworldmake_removeEntries(arg0->sects[arg1].unk50[i]);
            _glidmake_freeRecord(arg0->sects[arg1].unk50[i]);
            arg0->sects[arg1].unk50[i] = 0;
        }
    }
}

void gcmapsects_updateModelIds(Struct_gcmapsects_Map *map, s32 arg1, void *model) {
    s32 i;

    if (model == NULL) {
        for (i = 0; i < 2; i++) {
            if (map->sects[arg1].unk50[i] != 0) {
                _idworldmake_removeEntries(map->sects[arg1].unk50[i]);
                _glidmake_freeRecord(map->sects[arg1].unk50[i]);
                map->sects[arg1].unk50[i] = 0;
            }
        }
    } else {
        for (i = 0; i < 2; i++) {
            if (map->sects[arg1].modelId[i] && (map->unk81 & (1 << i)) && map->sects[arg1].unk50[i] == 0) {
                if (modelbin_getTextureAnimationList((i != 0) ? asset_load(map->sects[arg1].modelId[i]) : model) != NULL) {
                    map->sects[arg1].unk50[i] = _glidmake_createModelMeshData(map->sects[arg1].modelId[i], map->sects[arg1].position);
                } else {
                    map->sects[arg1].unk50[i] = 0;
                }
                if (map->sects[arg1].unk50[i] != 0) {
                    _idworldmake_initIds(map->sects[arg1].unk50[i], 2);
                }
            }
        }
        for (i = 0; i < 2; i++) {
            if (map->sects[arg1].unk50[i] != 0) {
                _glid_setVertexList(map->sects[arg1].unk50[i], modelbin_getVtxList((i != 0) ? asset_load(map->sects[arg1].modelId[1]) : model));
            }
        }
    }
}

void gcmapsects_entrypoint_1(s16 arg0, s32 arg1) {
    mapModel_getState()->sects[arg0].unk4C_27 = arg1;
}

void gcmapsects_entrypoint_2(s16 arg0, s32 arg1) {
    mapModel_getState()->sects[arg0].unk4C_24 = arg1;
}

void gcmapsects_linkSections(s16 arg0, s16 arg1) {
    Struct_gcmapsects_Map *p = mapModel_getState();
    s32 i;

    for (i = 0; i < 4; i++) {
        if (p->sects[arg0].unk38[i] == 0xFF) {
            p->sects[arg0].unk38[i] = arg1;
            break;
        }
    }
    for (i = 0; i < 4; i++) {
        if (p->sects[arg1].unk38[i] == 0xFF) {
            p->sects[arg1].unk38[i] = arg0;
            break;
        }
    }
}

void gcmapsects_loadSectionModels(Struct_gcmapsects_Map *arg0, s32 arg1) {
    s32 i;

    for (i = 0; i < arg0->sectCount; i++) {
        if (arg0->sects[i].unk4C_29 || arg1) {
            if (arg0->sects[i].modelId[0] && !asset_isCached((s32) arg0->sects[i].modelId[0])) {
                asset_forceLoad();
                asset_load(arg0->sects[i].modelId[0]);
                asset_setLocked(arg0->sects[i].modelId[0], 1);
                arg0->sects[i].unk4C_28 = TRUE;
            }
            if (arg0->sects[i].modelId[1] && !asset_isCached((s32) arg0->sects[i].modelId[1])) {
                asset_forceLoad();
                asset_load(arg0->sects[i].modelId[1]);
                asset_setLocked(arg0->sects[i].modelId[1], 1);
            }
        }
        gcmapsects_loadSectionTextures(arg0, i);
    }
    if (!func_800DB9B0()) {
        arg0->unk78 = 1;
    }
}

void gcmapsects_loadNearbyModels(Struct_gcmapsects_Map *arg0) {
    s32 i;

    for (i = 0; i < arg0->sectCount; i++) {
        if (arg0->sects[i].unk4C_29 && !asset_isCached(arg0->sects[i].modelId[0])) {
            if (inflate_update(arg0->sects[i].modelId[0])) {
                asset_load(arg0->sects[i].modelId[0]);
                asset_setLocked(arg0->sects[i].modelId[0], 1);
                arg0->sects[i].unk4C_28 = TRUE;
            } else {
                arg0->sects[i].unk4C_31 = FALSE;
                arg0->sects[i].unk4C_30 = FALSE;
            }
        }
    }
}

void gcmapsects_freeSections(Struct_gcmapsects_Map *arg0) {
    s32 var_s0;

    var_s0 = 0;
    if ((s32) arg0->sectCount > 0) {
        do {
            gcmapsects_unloadSection(arg0, var_s0);
            gcmapsects_freeTextures(arg0, var_s0);
            var_s0 += 1;
        } while (var_s0 < (s32) arg0->sectCount);
    }
}

s32 gcmapsects_findByBounds(f32 *position) {
    Struct_gcmapsects_Map *map = mapModel_getState();
    s32 i;

    if (map->sectCount == 0) {
        return -1;
    }
    for (i = 0; i < map->sectCount; i++) {
        if (ml_vec3f_within_bounds(map->sects[i].min, map->sects[i].max, position)) {
            return i;
        }
    }
    return -1;
}

u32 gcmapsects_isLoaded(s32 arg0) {
    Struct_gcmapsects_Map *temp_v0;

    if (arg0 == -1) {
        return 1U;
    }
    temp_v0 = mapModel_getState();
    if (temp_v0->sectCount == 0) {
        return 1U;
    }
    return temp_v0->sects[arg0].unk4C_30;
}

s32 gcmapsects_updateNearbySection(Struct_gcmapsects_Map *arg0, s32 arg1, f32 *arg2) {
    s32 i;

    if (position_isWithinRangeOf(arg0->sects[arg1].center, arg0->sects[arg1].range, arg2) && ml_vec3f_within_bounds(arg0->sects[arg1].min, arg0->sects[arg1].max, arg2)) {
        arg0->sects[arg1].unk4C_31 = TRUE;
        arg0->sects[arg1].unk4C_29 = TRUE;
        arg0->sects[arg1].unk4C_30 = TRUE;
        if (arg0->sects[arg1].unk4C_27) {
            arg0->unk7B = 1;
        }
        if (arg0->sects[arg1].unk4C_24) {
            arg0->unk7E = 1;
        }
        for (i = 0; i < 4; i++) {
            if (arg0->sects[arg1].unk38[i] == 0xFF) {
                break;
            }
            arg0->sects[arg0->sects[arg1].unk38[i]].unk4C_31 = TRUE;
            arg0->sects[arg0->sects[arg1].unk38[i]].unk4C_29 = TRUE;
        }
        return arg1;
    }
    return -1;
}

s32 gcmapsects_findCollisionHeight(Struct_gcmapsects_Map *map, f32 *position, f32 *heightOut) {
    f32 height = -1.0f;
    s32 i;
    s32 search = TRUE;
    s32 sect;

    sect = map->currentSect;
    if (sect != -1 && ml_vec3f_within_bounds(map->sects[sect].min, map->sects[sect].max, position)) {
        if (map->sects[sect].unk34 != -1.0f) {
            if (height < map->sects[sect].unk34 || height == -1.0f) {
                height = map->sects[sect].unk34;
            }
        }
        search = FALSE;
    }
    if (i) {
    }
    if (search) {
        for (i = 0; i < map->sectCount; i++) {
            if (position_isWithinRangeOf(map->sects[i].center, map->sects[i].range, position) && ml_vec3f_within_bounds(map->sects[i].min, map->sects[i].max, position)) {
                if (map->sects[i].unk34 != -1.0f) {
                    if (height < map->sects[i].unk34 || height == -1.0f) {
                        height = map->sects[i].unk34;
                    }
                }
            }
        }
    }
    if (height != -1.0f) {
        if (height - 2000.0f < position[1] && position[1] < height + 2000.0f) {
            return FALSE;
        }
        *heightOut = height;
        return TRUE;
    }
    return FALSE;
}

s32 gcmapsects_isVisible(Struct_gcmapsects_Map *arg0, s32 arg1) {
    s32 i;

    if (arg0->sects[arg1].unk4C_31) {
        return TRUE;
    }
    if (coords_isSphereVisible(arg0->sects[arg1].center, arg0->sects[arg1].range) && coords_isBoxVisible(arg0->sects[arg1].min, arg0->sects[arg1].max)) {
        arg0->sects[arg1].unk4C_31 = TRUE;
        arg0->sects[arg1].unk4C_29 = TRUE;
        if (arg0->sects[arg1].unk4C_27) {
            arg0->unk7B = 1;
        }
        if (arg0->sects[arg1].unk4C_24) {
            arg0->unk7E = 1;
        }
        for (i = 0; i < 4; i++) {
            if (arg0->sects[arg1].unk38[i] == 0xFF) {
                break;
            }
            arg0->sects[arg0->sects[arg1].unk38[i]].unk4C_31 = TRUE;
            arg0->sects[arg0->sects[arg1].unk38[i]].unk4C_29 = TRUE;
        }
        return TRUE;
    }
    return FALSE;
}

s32 gcmapsects_isNearby(Struct_gcmapsects_Map *map, s32 arg1, f32 *position) {
    if (map->sects[arg1].unk4C_30) {
        return TRUE;
    }
    if (position_isWithinRangeOf(map->sects[arg1].center, map->sects[arg1].range, position)) {
        map->sects[arg1].unk4C_29 = TRUE;
        map->sects[arg1].unk4C_30 = TRUE;
        return TRUE;
    }
    return FALSE;
}

void gcmapsects_clearLinked(Struct_gcmapsects_Map *map, s32 arg1) {
    s32 i;

    if (map->sects[arg1].unk4C_30) {
        for (i = 0; i < 4; i++) {
            if (map->sects[arg1].unk3C[i] == 0xFF) {
                break;
            }
            map->sects[map->sects[arg1].unk3C[i]].unk4C_31 = FALSE;
        }
    }
}

s32 gcmapsects_findSection(f32 *pos) {
    Struct_gcmapsects_Map *p = mapModel_getState();
    s32 i = p->currentSect;

    if ((i != -1) && ml_vec3f_within_bounds(p->sects[i].min, p->sects[i].max, pos)) {
        return i;
    }
    for (i = 0; i < p->sectCount; i++) {
        if (position_isWithinRangeOf(p->sects[i].center, p->sects[i].range, pos) && ml_vec3f_within_bounds(p->sects[i].min, p->sects[i].max, pos)) {
            return i;
        }
    }
    return -1;
}

void gcmapsects_resetCollisionFlag(Struct_gcmapsects_Map *arg0) {
    arg0->unk78 = 0;
}

void gcmapsects_updatePlayerSections(Struct_gcmapsects_Map *arg0) {
    s32 temp_v0;
    f32 sp38[3];
    s32 i;
    s32 sect;

    activePlayer_getCoords(sp38);
    if (func_80090128() == 0) {
        return;
    }
    if (arg0->unk80 == 0) {
        sect = -1;
        for (i = 0; i < arg0->sectCount; i++) {
            temp_v0 = gcmapsects_updateNearbySection(arg0, i, sp38);
            if (temp_v0 != -1) {
                sect = temp_v0;
            }
        }
        arg0->currentSect = sect;
        arg0->unk82 = 1;
    } else {
        for (i = 0; i < arg0->sectCount; i++) {
            gcmapsects_isNearby(arg0, i, sp38);
        }
    }
}

void gcmapsects_updateCameraSections(Struct_gcmapsects_Map *arg0) {
    s32 pad;
    f32 sp30[3];
    s32 i;

    camera_getCoords(sp30);
    if (arg0->unk80 == 0) {
        for (i = 0; i < arg0->sectCount; i++) {
            gcmapsects_updateNearbySection(arg0, i, sp30);
        }
    } else {
        for (i = 0; i < arg0->sectCount; i++) {
            gcmapsects_isVisible(arg0, i);
            gcmapsects_isNearby(arg0, i, sp30);
        }
        for (i = 0; i < arg0->sectCount; i++) {
            gcmapsects_clearLinked(arg0, i);
        }
    }
}

void gcmapsects_setControlState(Struct_gcmapsects_Map *map, s32 arg1) {
    switch (map->unk7F) {
        case 1:
            break;
        case 2:
            character_popControlFlags(character_getActiveIndex());
            break;
    }
    map->unk7F = arg1;
    switch (map->unk7F) {
        case 1:
            break;
        case 2:
            character_pushControlFlags(character_getActiveIndex(), 0x77);
            break;
    }
}

void gcmapsects_update(Struct_gcmapsects_Map *map) {
    s32 i;

    map->unk7B = map->unk79;
    map->unk7E = map->unk7D;
    for (i = 0; i < map->sectCount; i++) {
        map->sects[i].unk4C_31 = FALSE;
        map->sects[i].unk4C_30 = FALSE;
        map->sects[i].unk4C_26 = map->sects[i].unk4C_29;
        map->sects[i].unk4C_29 = map->unk83;
    }
    switch (map->unk7F) {
        case 1:
            if (func_800DB9B0()) {
                gcmapsects_setControlState(map, 2);
            }
            break;
        case 2:
            if (!func_800DB9B0()) {
                gcmapsects_setControlState(map, 1);
            }
            break;
    }
    switch (map->unk7F) {
        case 1:
            gcmapsects_updatePlayerSections(map);
            gcmapsects_updateCameraSections(map);
            break;
        case 2:
            map->unk78 = 0;
            break;
    }
    if (map->unk6C != NULL) {
        map->unk6C(map);
    }
    for (i = 0; i < map->sectCount; i++) {
        if (!map->sects[i].unk4C_29) {
            gcmapsects_unloadSection(map, i);
        }
    }
    if (map->unk78 == 0) {
        gcmapsects_loadSectionModels(map, map->unk83);
    } else {
        gcmapsects_loadNearbyModels(map);
    }
    for (i = 0; i < map->sectCount; i++) {
        if (map->sects[i].unk4C_29) {
            gcmapsects_updateModelIds(map, i, asset_getLoaded(map->sects[i].modelId[0]));
        }
    }
}

void gcmapsects_allocateSections(s32 arg0) {
    Struct_gcmapsects_Map *temp_v0;

    temp_v0 = mapModel_getState();
    if (arg0 != 0) {
        temp_v0->maxSects = (s8) arg0;
        temp_v0->sects = heap_alloc((arg0 & 0xFF) * sizeof(Struct_gcmapsects_Sect), arg0);
    }
}

void gcmapsects_entrypoint_11(s32 arg0, s32 arg1) {
    Struct_gcmapsects_Map *temp_v0;

    temp_v0 = mapModel_getState();
    temp_v0->unk79 = (s8) arg0;
    temp_v0->unk7D = (s8) arg1;
}

void gcmapsects_setVisibilityCallback(s32 arg0) {
    mapModel_getState()->unk6C = arg0;
}

void gcmapsects_entrypoint_13(s32 arg0) {
    mapModel_getState()->unk80 = (s8) arg0;
}

void gcmapsects_entrypoint_14(s32 arg0) {
    mapModel_getState()->unk81 = (s8) arg0;
}

void gcmapsects_init(Struct_gcmapsects_Map *map) {
    s32 i;

    map->sects = NULL;
    map->sectCount = 0;
    map->maxSects = 0;
    map->unk78 = 0;
    map->unk7C = 0;
    map->unk7B = 1;
    map->unk7E = 1;
    map->unk7A = 1;
    map->unk7F = 3;
    map->unk70 = 0.0f;
    map->currentSect = -1;
    map->unk82 = FALSE;
    map->unk6C = NULL;
    map->unk79 = 0;
    map->unk7D = 0;
    map->unk80 = 0;
    map->unk81 = 0;
    switch (map_getCurrent()) {
        case 0x1A7:
            _gcmapsects_lagoontop_init();
            map->unk83 = 1;
            break;
        case 0x1A8:
            _gcmapsects_lagoonmid_init();
            map->unk83 = 1;
            break;
        case 0x1A9:
            _gcmapsects_lagoonbot_init();
            map->unk83 = 1;
            break;
    }
    if (map->sectCount != 0) {
        gcmapsects_setControlState(map, 1);
    }
    for (i = 0; i < map->sectCount; i++) {
        map->sects[i].unk4C_31 = FALSE;
        map->sects[i].unk4C_30 = TRUE;
        map->sects[i].unk4C_26 = map->sects[i].unk4C_29;
        map->sects[i].unk4C_29 = map->unk83;
    }
    gcmapsects_loadSectionModels(map, map->unk83);
}

void gcmapsects_free(Struct_gcmapsects_Map *arg0) {
    if ((arg0->sectCount != 0) || (arg0->maxSects != 0)) {
        gcmapsects_freeSections(arg0);
        heap_free(arg0->sects);
        arg0->sects = NULL;
        arg0->sectCount = 0U;
        arg0->maxSects = 0U;
        arg0->unk78 = 0;
        arg0->unk7B = 1;
        arg0->unk7E = 1;
        arg0->unk7C = 0;
        arg0->unk7F = 3;
        arg0->unk70 = 0.0f;
    }
}

void gcmapsects_updateCamera(Struct_gcmapsects_Map *arg0) {
    gcmapsects_updateCameraSections(arg0);
    if (arg0->unk7B != arg0->unk7A) {
        if (arg0->unk7B) {
            sky_init();
        } else {
            sky_free();
        }
        arg0->unk7A = arg0->unk7B;
    }
    mapModel_setSectionVisible(1, arg0->unk7E);
}

void gcmapsects_drawPrimaryModels(Struct_gcmapsects_Map *arg0, s32 arg1) {
    s32 i;
    s32 id;
    void *model;
    s32 vtxList;
    u8 texture;

    for (i = 0; i < arg0->sectCount; i++) {
        if (!arg0->sects[i].unk4C_31) {
            continue;
        }
        id = arg0->sects[i].modelId[0];
        if (id == 0) {
            continue;
        }
        model = asset_load(id);
        if (model == NULL) {
            continue;
        }
        vtxList = modelbin_getVtxList(model);
        mapModel_updateAppendageVisibility();
        func_800DF830(1);
        texture = asset_getModelVariant(id);
        if (texture) {
            modelRender_setModelVariant(texture);
        }
        modelRender_setTextureList(arg0->sects[i].unk44[0]);
        modelRender_setVertexList(vtxList);
        modelRender_setVisibilityCheck(0);
        modelRender_swapMaxDrawDistance(29999.0f);
        modelRender_setGeoCmdTable(2);
        if (!modelRender_drawModel(&arg0->sects[i].position, NULL, 1.0f, NULL, model)) {
            func_800D62E4(arg0->sects[i].modelId[0]);
        }
    }
}

void gcmapsects_drawSecondaryModels(Struct_gcmapsects_Map *arg0, s32 arg1) {
    s32 i;
    void *model;
    s32 vtxList;

    for (i = 0; i < arg0->sectCount; i++) {
        if (!arg0->sects[i].unk4C_31) {
            continue;
        }
        if (!arg0->sects[i].modelId[1]) {
            continue;
        }
        model = asset_load((s32) arg0->sects[i].modelId[1]);
        if (model == NULL) {
            continue;
        }
        vtxList = modelbin_getVtxList(model);
        mapModel_updateAppendageVisibility();
        func_800DF830(2);
        modelRender_setVisibilityCheck(0);
        modelRender_swapMaxDrawDistance(29999.0f);
        modelRender_setTextureList(arg0->sects[i].unk44[1]);
        modelRender_setVertexList(vtxList);
        modelRender_setGeoCmdTable(2);
        if (!modelRender_drawModel(&arg0->sects[i].position, NULL, 1.0f, NULL, model)) {
            func_800D62E4(arg0->sects[i].modelId[1]);
        }
    }
}

s32 gcmapsects_testCollision(Struct_gcmapsects_Map *map, f32 *arg1, f32 *arg2, s16 **arg3, s32 arg4, f32 arg5) {
    void *model;
    s32 collision;
    s32 i;

    for (i = 0; i < map->sectCount; i++) {
        if (map->sects[i].unk4C_30) {
            model = asset_load(map->sects[i].modelId[0]);
            collision = modelbin_getCollisionList(model);
            return collision_getTrianglesInBounds(collision, modelbin_getVtxList(model), arg1, arg2, map->sects[i].position, arg3, arg4, arg5);
        }
    }
    return 0;
}

s32 gcmapsects_checkSphereCollision(Struct_gcmapsects_Map *map, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4) {
    void *model;
    s32 collision;
    s32 i;

    for (i = 0; i < map->sectCount; i++) {
        if (map->sects[i].unk4C_30) {
            model = asset_load(map->sects[i].modelId[0]);
            collision = modelbin_getCollisionList(model);
            return collision_checkSegmentTriangles(collision, modelbin_getVtxList(model), arg1, arg2, arg3, map->sects[i].position, arg4);
        }
    }
    return 0;
}

s32 gcmapsects_checkFloorCollision(Struct_gcmapsects_Map *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 result = 0;
    s32 i;
    void *model;
    s32 collision;

    if (arg0->sectCount == 0) {
        return 0;
    }
    func_800BEB58(NULL);
    for (i = 0; i < arg0->sectCount; i++) {
        if (arg0->sects[i].unk4C_30) {
            model = asset_load(arg0->sects[i].modelId[0]);
            if (model != NULL) {
                func_800D62E4(arg0->sects[i].modelId[0]);
                if ((arg4 & 0x1F00) == 0x1F00) {
                    result = 0;
                } else {
                    result = collision_findTransformedLineHit(modelbin_getCollisionList(model), modelbin_getVtxList(model), &arg0->sects[i].position, NULL, 1.0f, arg1, arg2, arg3, arg4);
                }
                if (result != 0) {
                    func_800BEB58(model);
                    return result;
                }
                if (arg0->sects[i].modelId[1]) {
                    model = asset_load((s32) arg0->sects[i].modelId[1]);
                    func_800D62E4(arg0->sects[i].modelId[1]);
                    collision = modelbin_getCollisionList(model);
                    if (collision != 0) {
                        result = collision_findTransformedLineHit(collision, modelbin_getVtxList(model), &arg0->sects[i].position, NULL, 1.0f, arg1, arg2, arg3, arg4);
                    }
                }
            }
        }
    }
    return result;
}

s32 gcmapsects_checkWallCollision(Struct_gcmapsects_Map *arg0, s32 arg1, s32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 result = 0;
    s32 i;
    void *model;
    s32 collision;

    if (arg0->sectCount == 0) {
        return 0;
    }
    func_800BEB58(NULL);
    for (i = 0; i < arg0->sectCount; i++) {
        if (arg0->sects[i].unk4C_30) {
            model = asset_load(arg0->sects[i].modelId[0]);
            if (model != NULL) {
                func_800D62E4(arg0->sects[i].modelId[0]);
                collision = modelbin_getCollisionList(model);
                result = collision_findTransformedSweep(collision, modelbin_getVtxList(model), arg0->sects[i].position, NULL, 1.0f, arg1, arg2, arg3, arg4, arg5, arg6);
                if (result != 0) {
                    func_800BEB58(model);
                    return result;
                }
            }
        }
    }
    return result;
}

int gcmapsects_isCurrentSectionMissing(Struct_gcmapsects_Map *map) {
    return map->unk82 && map->currentSect == -1;
}

s32 gcmapsects_testSectionCollision(Struct_gcmapsects_Map *map, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 result = 0;
    s32 i;
    void *model;
    s32 pad;
    s32 collision;

    if (map->sectCount == 0) {
        return 0;
    }
    func_800BEB58(NULL);
    model = asset_load(map->sects[arg1].modelId[0]);
    if (model != NULL) {
        func_800D62E4(map->sects[arg1].modelId[0]);
        if ((arg5 & 0x1F00) == 0x1F00) {
            result = 0;
        } else {
            collision = modelbin_getCollisionList(model);
            result = collision_findTransformedLineHit(collision, modelbin_getVtxList(model), map->sects[arg1].position, NULL, 1.0f, arg2, arg3, arg4, arg5);
        }
        if (result != 0) {
            func_800BEB58(model);
            return result;
        }
        if (map->sects[arg1].modelId[1]) {
            model = asset_load(map->sects[arg1].modelId[1]);
            func_800D62E4(map->sects[arg1].modelId[1]);
            if (modelbin_getCollisionList(model) != 0) {
                collision = modelbin_getCollisionList(model);
            result = collision_findTransformedLineHit(collision, modelbin_getVtxList(model), map->sects[arg1].position, NULL, 1.0f, arg2, arg3, arg4, arg5);
            }
        }
    }
    return result;
}

s32 gcmapsects_checkTriangleCollision(Struct_gcmapsects_Map *arg0, s32 arg1, f32 arg2, s32 arg3, s32 arg4) {
    void *model;
    s32 result;
    s32 collision;
    s32 i;

    result = 0;
    if (arg0->sectCount == 0) {
        return 0;
    }
    func_800BEB58(NULL);
    for (i = 0; i < arg0->sectCount; i++) {
        if (arg0->sects[i].unk4C_30) {
            model = asset_load(arg0->sects[i].modelId[0]);
            if (model != NULL) {
                func_800D62E4(arg0->sects[i].modelId[0]);
                collision = modelbin_getCollisionList(model);
                result = collision_findTransformedSphereHit(collision, modelbin_getVtxList(model), arg0->sects[i].position, NULL, 1.0f, arg1, arg2, arg3, arg4);
                if (result != 0) {
                    func_800BEB58(model);
                    return result;
                }
            }
        }
    }
    return result;
}

s32 gcmapsects_isSectionModelLoaded(s32 idx) {
    Struct_gcmapsects_Map *p = mapModel_getState();
    s32 pad;

    if (!p->sectCount) {
        return 0;
    } else if (p->sects[idx].unk4C_31 && asset_getLoaded(p->sects[idx].modelId[0])) {
        func_800D62E4(p->sects[idx].modelId[0]);
        return 1;
    }
    return 0;
}
