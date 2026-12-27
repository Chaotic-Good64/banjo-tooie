#define MERGE_OWN_func_800BEA24
#define MERGE_OWN_func_800BE9E4
#include "core2/1E97EF0.h"
#include "core2/1EC8070.h"

// One map section entry, 0x2C bytes.
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[6];
    u8 unk28;
    u8 unk29; // index into unk10
    u8 unk2A;
    u8 unk2B;
} MapSect;

// Map/level geometry state (shared with the gcmap/gcmapsects code).
typedef struct {
    MapSect sects[2];
    u8 pad58[2];
    u16 unk5A;
    u16 unk5C;
    s8 translateMin[3];
    s8 translateMax[3];
    u8 pad64[0x13];
    u8 unk77;
    u8 pad78[0xC];
    s8 unk84;
    u8 color[3];
    s32 unk88[62]; // [0] = highest index set so far
    s32 minBounds[3];
    s32 maxBounds[3];
    u8 pad198[0x18];
    s32 unk1B0;
} MapState;

extern MapState D_801285B0;
extern s32 D_80128730[3];
extern s32 D_8012873C[3];
extern s32 D_80128748[3];
extern s32 D_80128754[3];
extern s32 D_80128728;
extern s32 D_8012872C;
extern s32 D_80128760;
extern u8 D_80128627;
void mapModel_drawSection(s32, s32);
void _gcmapsects_drawPrimaryModels(MapState *, s32);
void _gcmapsects_drawSecondaryModels(MapState *, s32);
s32 _gcmapsects_findCollisionHeight(MapState *, f32 *, f32 *);
s32 _gcmapsects_isCurrentSectionMissing(MapState *);
s32 modelbin_getVtxNormalList(s32);
void _gcmapDll_init(MapState *);
void collision_addProvider(void *, void *, void *, void *);
s32 mapModel_checkWallCollision(f32 *, f32 *, f32, f32 *, s32, s32);
s32 mapModel_checkTriangleCollision();
void _idworldmake_setSectionVisibility(s32, s32);
void _idworldmake_setSectionState(s32, s32, s32);
s32 _gcmapsects_checkFloorCollision(MapState *, f32 *, f32 *, f32 *, s32);
s32 func_800AB0BC(s32, s32, f32 *, f32 *, f32 *, s32);
s32 _dbvpl_findEntry(s32, s32);
void _vpmodule_draw(s32, s32, s32);
void _glid_setVertexList(s32, s32);
void _glid_setSecondaryVertexList(s32, s32);
s16 map_isUpdateEnabled(void);
void mapModel_updateAppendageVisibility(void);
void modelRender_setRefPoints(s32);
void modelRender_setZoneFlags(s32);
void func_800DF830(s32);
void modelRender_setModelVariant(u8);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
void modelRender_setTextureList(s32);
void modelRender_setVertexList(s32);
void modelRender_swapMaxDrawDistance(f32);
void modelRender_setVisibilityCheck(s32);
void modelRender_setGeoCmdTable(s32);
void *modelRender_drawModel(f32 *, f32 *, f32, f32 *, s32);


f32 mapModel_getFloorYWithFilter(f32 arg0[3], u32 arg1) {
    s32 phi_s2;
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    s32 temp_s1;
    s32 phi_s1;

    sp64[0] = arg0[0];
    sp64[1] = arg0[1];
    sp64[2] = arg0[2];
    sp64[1] += 200.0f;

    sp58[0] = arg0[0];
    sp58[1] = arg0[1];
    sp58[2] = arg0[2];
    sp58[1] -= 2000.0f;
    if (mapModel_checkFloorCollision(sp64, sp58, sp70, arg1)) {
        return sp58[1];
    }
    phi_s2 = 150;
    phi_s1 = 1000;
    do {
        sp64[0] = arg0[0];
        sp64[1] = arg0[1];
        sp64[2] = arg0[2];
        sp64[0] += rand_fBounded(-1.0f, 1.0f);
        sp64[1] += (f32)phi_s2;
        sp64[2] += rand_fBounded(-1.0f, 1.0f);
        sp58[0] = arg0[0];
        sp58[1] = arg0[1];
        sp58[2] = arg0[2];
        sp58[0] += rand_fBounded(-1.0f, 1.0f);
        sp58[1] -= (f32)phi_s1;
        sp58[2] += rand_fBounded(-1.0f, 1.0f);
        if (mapModel_checkFloorCollision(&sp64, &sp58, &sp70, arg1)) {
            return sp58[1];
        }
        phi_s1 += 2000;
        phi_s2 += 300;
    } while (phi_s1 != 51000);
    return 0.0f;
}

void mapModel_drawSection(s32 arg0, s32 arg1) {
    MapState *state = (MapState *)(s32)&D_801285B0;
    MapSect *sect = &D_801285B0.sects[arg1];

    if (sect->unkC != 0 && sect->unk2B) {
        mapModel_updateAppendageVisibility();
        modelRender_setRefPoints(D_80128728);
        if (sect == &D_801285B0.sects[0]) {
            modelRender_setZoneFlags(D_8012872C);
        }
        func_800DF830((sect != &D_801285B0.sects[0]) ? 2 : 1);
        if (sect->unk28) {
            modelRender_setModelVariant(sect->unk28);
        }
        modelRender_setEnvColorAndAlpha(state->color[0], state->color[1], state->color[2], 0xFF);
        modelRender_setTextureList(sect->unk10[5]);
        modelRender_setVertexList(sect->unk10[sect->unk29]);
        modelRender_swapMaxDrawDistance(29999.0f);
        modelRender_setVisibilityCheck(0);
        modelRender_setGeoCmdTable(1);
        modelRender_drawModel(NULL, NULL, 1.0f, NULL, sect->unkC);
        if (sect->unk10[3] != 0) {
            _vpmodule_draw(sect->unk10[3], sect->unk10[2], sect->unk10[sect->unk29]);
        }
        if (sect->unk10[1] != 0 && map_isUpdateEnabled()) {
            if (sect->unk4 != 0) {
                _glid_setSecondaryVertexList(sect->unk4, sect->unk10[sect->unk29]);
            }
            sect->unk29 ^= 1;
            if (sect->unk4 != 0) {
                _glid_setVertexList(sect->unk4, sect->unk10[sect->unk29]);
            }
        }
    }
}

void mapModel_updateSections(void) {
    if (D_801285B0.unk77) {
        _gcmapsects_updateCamera(&D_801285B0);
    }
}

void mapModel_drawPrimarySection(s32 arg0) {
    mapModel_drawSection(arg0, 0);
    if (D_801285B0.unk77) {
        _gcmapsects_drawPrimaryModels(&D_801285B0, arg0);
    }
}

void mapModel_drawSecondarySection(s32 arg0) {
    mapModel_drawSection(arg0, 1);
    if (D_801285B0.unk77) {
        _gcmapsects_drawSecondaryModels(&D_801285B0, arg0);
    }
}

void mapModel_getFloorYWithDefaultFilter(f32 *arg0) {
    mapModel_getFloorYWithFilter(arg0, 0x20020U);
}

s32 mapModel_getSectionId(s32 i) {
    return D_801285B0.sects[i].unk4;
}

s32 mapModel_checkCollision(f32 *arg0, f32 *arg1) {
    if (D_80128627 != 0) {
        return _gcmapsects_findCollisionHeight(&D_801285B0, arg0, arg1);
    }
    return 0;
}

void mapModel_resetCollision(void) {
    if (D_801285B0.unk77) {
        _gcmapsects_resetCollisionFlag(&D_801285B0);
    }
}

s32 mapModel_getSectionModel(s32 i) {
    return D_801285B0.sects[i].unkC;
}

s32 func_800BEB4C()
{
    return D_80128760;
}

void func_800BEB58(s32 arg0) {
    D_80128760 = arg0;
}

s32 mapModel_getSectionVertices(s32 i) {
    MapSect *sect = &D_801285B0.sects[i];

    return sect->unk10[sect->unk29];
}

s32 mapModel_getVertexListCount(s32 arg0) {
    return D_801285B0.sects[arg0].unk10[1] != 0 ? 2 : 1;
}

typedef struct { s32 unk0; u8 pad4[0x28]; } Struct_801285BC;
extern Struct_801285BC D_801285BC[];

s32 mapModel_getVertexNormals(s32 arg0) {
    return modelbin_getVtxNormalList(D_801285BC[arg0].unk0);
}

s32 mapModel_getRefPoints()
{
    return D_80128728;
}

s32 mapModel_getZoneData()
{
    return D_8012872C;
}

s32 mapModel_getSectionCollisionData(s32 i) {
    return D_801285B0.sects[i].unk10[4];
}

void mapModel_getBounds(s32 *, s32 *);
void coords_scale(s32 *, s32 *, s32);
void mapModel_scaleBounds(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    mapModel_getBounds(arg0, arg1);
    coords_scale(arg0, arg1, arg2);
    for (i = 0; i < 3; i++) {
        arg0[i] += D_801285B0.translateMin[i];
        arg1[i] += D_801285B0.translateMax[i];
    }
}

extern s32 D_80128734;

f32 mapModel_getBottomY(void) {
    return (f32) D_80128734;
}

void mapModel_getBounds(s32 *arg0, s32 *arg1) {
    ml_vec3i_copy(arg0, D_80128730);
    ml_vec3i_copy(arg1, D_8012873C);
}

void mapModel_getCollisionBounds(s32 *arg0, s32 *arg1) {
    ml_vec3i_copy(arg0, D_80128748);
    ml_vec3i_copy(arg1, D_80128754);
}

void mapModel_getFloorY(f32 arg0[3])
{
    mapModel_getFloorYWithFilter(arg0,0x1F00);
}

s32 collision_getTrianglesInBounds(s32, s32, f32 *, f32 *, f32 *, s16 **, s32, f32);
s32 _gcmapsects_testCollision(MapState *, f32 *, f32 *, s16 **, s32, f32);

s32 mapModel_getTrianglesInBounds(f32 *arg0, f32 *arg1, s16 **arg2, s32 arg3, f32 arg4) {
    f32 sp34[3];
    s32 ret;

    if (D_801285B0.sects[0].unk2A) {
        ml_vec3f_clear(sp34);
        ret = collision_getTrianglesInBounds(D_801285B0.sects[0].unk0, D_801285B0.sects[0].unk10[D_801285B0.sects[0].unk29], arg0, arg1, sp34, arg2, arg3, arg4);
        if (ret) {
            return ret;
        }
    }
    if (D_801285B0.unk77) {
        return _gcmapsects_testCollision(&D_801285B0, arg0, arg1, arg2, arg3, arg4);
    }
    return 0;
}

s32 collision_checkSegmentTriangles(s32, s32, f32 *, f32 *, f32 *, f32 *, f32);
s32 _gcmapsects_checkSphereCollision(MapState *, f32 *, f32 *, f32 *, f32);
s32 mapModel_checkSphereCollision(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    s32 pad;
    f32 sp30[3];
    if (D_801285B0.sects[0].unk2A != 0) {
        ml_vec3f_clear(sp30);
        if (collision_checkSegmentTriangles(D_801285B0.sects[0].unk0, D_801285B0.sects[0].unk10[D_801285B0.sects[0].unk29], arg0, arg1, arg2, sp30, arg3) != 0) {
            return 1;
        }
    }
    if (D_801285B0.unk77 != 0) {
        return _gcmapsects_checkSphereCollision(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    return 0;
}

s32 mapModel_checkFloorCollision(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    s32 ret;
    s32 ret2;

    ret = 0;
    D_801285B0.unk1B0 = 0;
    if (D_801285B0.sects[1].unk2A) {
        if ((arg3 & 0x1F00) != 0x1F00) {
            if (D_801285B0.unk77) {
                ret = _gcmapsects_checkFloorCollision(&D_801285B0, arg0, arg1, arg2, arg3);
            }
            if (ret == 0 && D_801285B0.sects[0].unk2A) {
                ret = func_800AB0BC(D_801285B0.sects[0].unk0, D_801285B0.sects[0].unk10[D_801285B0.sects[0].unk29], arg0, arg1, arg2, arg3);
            }
        }
        ret2 = func_800AB0BC(D_801285B0.sects[1].unk0, D_801285B0.sects[1].unk10[D_801285B0.sects[1].unk29], arg0, arg1, arg2, arg3);
        if (ret2 != 0) {
            D_801285B0.unk1B0 = D_801285B0.sects[1].unkC;
            return ret2;
        }
        if (D_801285B0.unk77) {
            ret2 = _gcmapsects_checkFloorCollision(&D_801285B0, arg0, arg1, arg2, arg3);
            if (ret2 != 0) {
                return ret2;
            }
        }
        if (ret != 0) {
            D_801285B0.unk1B0 = D_801285B0.sects[0].unkC;
        }
        return ret;
    }
    if (D_801285B0.unk77) {
        ret = _gcmapsects_checkFloorCollision(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    if (ret == 0 && D_801285B0.sects[0].unk2A) {
        ret = func_800AB0BC(D_801285B0.sects[0].unk0, D_801285B0.sects[0].unk10[D_801285B0.sects[0].unk29], arg0, arg1, arg2, arg3);
    }
    if (ret != 0) {
        D_801285B0.unk1B0 = D_801285B0.sects[0].unkC;
        return ret;
    }
    return 0;
}

s32 _gcmapsects_checkWallCollision(MapState *, f32 *, f32 *, f32, f32 *, s32, s32);
s32 collision_findSweptSphere(s32, s32, f32 *, f32 *, f32, f32 *, s32, s32);
s32 mapModel_checkWallCollision(f32 *arg0, f32 *arg1, f32 arg2, f32 *arg3, s32 arg4, s32 arg5) {
    s32 var_v1;
    s32 temp_v0;

    var_v1 = 0;
    D_801285B0.unk1B0 = 0;
    if (D_801285B0.unk77 != 0) {
        var_v1 = _gcmapsects_checkWallCollision(&D_801285B0, arg0, arg1, arg2, arg3, arg4, arg5);
    }
    if ((var_v1 == 0) && (D_801285B0.sects[0].unk2A != 0)) {
        var_v1 = collision_findSweptSphere(D_801285B0.sects[0].unk0, D_801285B0.sects[0].unk10[D_801285B0.sects[0].unk29], arg0, arg1, arg2, arg3, arg4, arg5);
    }
    if (var_v1 != 0) {
        D_801285B0.unk1B0 = (s32) D_801285B0.sects[0].unkC;
    }
    if (D_801285B0.sects[1].unk2A == 0) {
        return var_v1;
    }
    temp_v0 = collision_findSweptSphere(D_801285B0.sects[1].unk0, D_801285B0.sects[1].unk10[D_801285B0.sects[1].unk29], arg0, arg1, arg2, arg3, arg4, arg5);
    if (temp_v0 != 0) {
        D_801285B0.unk1B0 = (s32) D_801285B0.sects[1].unkC;
        return temp_v0;
    }
    return var_v1;
}

typedef struct {
    u8 pad0[0x1B0];
    s32 unk1B0;
} MapState_1B0;

s32 _gcmapsects_checkTriangleCollision(MapState *, s32, s32, s32, s32);
s32 func_800AC978(s32, s32, s32, s32, s32, s32);

s32 mapModel_checkTriangleCollision(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ret;
    s32 ret2;

    ret = 0;
    ((MapState_1B0 *)&D_801285B0)->unk1B0 = 0;
    if (D_801285B0.unk77) {
        ret = _gcmapsects_checkTriangleCollision(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    if (!ret && D_801285B0.sects[0].unk2A) {
        ret = func_800AC978(D_801285B0.sects[0].unk0, D_801285B0.sects[0].unk10[D_801285B0.sects[0].unk29], arg0, arg1, arg2, arg3);
    }
    if (ret) {
        ((MapState_1B0 *)&D_801285B0)->unk1B0 = D_801285B0.sects[0].unkC;
    }
    if (!D_801285B0.sects[1].unk2A) {
        return ret;
    }
    ret2 = func_800AC978(D_801285B0.sects[1].unk0, D_801285B0.sects[1].unk10[D_801285B0.sects[1].unk29], arg0, arg1, arg2, arg3);
    if (ret2) {
        ((MapState_1B0 *)&D_801285B0)->unk1B0 = D_801285B0.sects[1].unkC;
        return ret2;
    }
    return ret;
}

s32 mapModel_moveToCollision(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, f32 arg4) {
    f32 step[3];
    f32 end[3];
    s32 hit;
    ml_vec3f_copy(end, arg1);
    ml_getdiff_vec3f(step, end, arg0);
    ml_vec3f_set_length(step, arg4);
    ml_vec3f_add(end, step);
    hit = mapModel_checkFloorCollision(arg0, end, arg2, arg3);
    if (hit == 0) {
        return 0;
    }
    ml_vec3f_subtract(end, step);
    ml_vec3f_copy(arg1, end);
    return hit;
}

int mapModel_isDrawn(void) {
    return (D_801285B0.unk5A || D_801285B0.unk77) && D_801285B0.unk5C;
}

void mapModel_free()
{
    _gcmapDll_free(&D_801285B0);
}

void mapModel_initCollision(void) {
    _gcmapDll_init(&D_801285B0);
    collision_addProvider(mapModel_checkFloorCollision, mapModel_checkWallCollision, mapModel_checkTriangleCollision, func_800BEB4C);
}

void mapModel_setColor(s32 arg0, s32 arg1, s32 arg2) {
    D_801285B0.color[0] = arg0;
    D_801285B0.color[1] = arg1;
    D_801285B0.color[2] = arg2;
}

void mapModel_setSectionCollision(s32 i, s32 arg1) {
    MapSect *sect = &D_801285B0.sects[i];

    if (sect->unk0 != 0) {
        sect->unk2A = arg1;
    }
}

void mapModel_setSectionVisible(s32 arg0, s32 arg1) {
    if (arg1 != D_801285B0.sects[arg0].unk2B && D_801285B0.sects[arg0].unk4 != 0) {
        _idworldmake_setSectionVisibility(D_801285B0.sects[arg0].unk4, arg1);
    }
    D_801285B0.sects[arg0].unk2B = arg1;
}

void mapModel_setSectionState(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp_a3;
    temp_a3 = D_801285B0.sects[arg0].unk4;
    if (temp_a3 != 0) {
        _idworldmake_setSectionState(temp_a3, arg1, arg2);
    }
}


void mapModel_defrag(void) {
    if ((*(s32 *)((s8 *)(&D_801285B0) + 0x178)) != 0) {
        (*(s32 *)((s8 *)(&D_801285B0) + 0x178)) = refPoints_defrag((*(s32 *)((s8 *)(&D_801285B0) + 0x178)));
    }
    if ((*(s32 *)((s8 *)(&D_801285B0) + 0x17C)) != 0) {
        (*(s32 *)((s8 *)(&D_801285B0) + 0x17C)) = defrag((*(s32 *)((s8 *)(&D_801285B0) + 0x17C)));
    }
    if (D_801285B0.sects[0].unk4 != 0) {
        D_801285B0.sects[0].unk4 = dialog_defragPointer(D_801285B0.sects[0].unk4);
    }
    if (D_801285B0.sects[1].unk4 != 0) {
        D_801285B0.sects[1].unk4 = dialog_defragPointer(D_801285B0.sects[1].unk4);
    }
    if (D_801285B0.sects[0].unk10[3] != 0) {
        D_801285B0.sects[0].unk10[3] = mapModel_defragPointers(D_801285B0.sects[0].unk10[3], D_801285B0.sects[0].unk10[2]);
    }
    if (D_801285B0.sects[1].unk10[3] != 0) {
        D_801285B0.sects[1].unk10[3] = mapModel_defragPointers(D_801285B0.sects[1].unk10[3], D_801285B0.sects[1].unk10[2]);
    }
    if (D_801285B0.sects[0].unk8 != 0) {
        D_801285B0.sects[0].unk8 = defrag(D_801285B0.sects[0].unk8);
    }
    if (D_801285B0.sects[1].unk8 != 0) {
        D_801285B0.sects[1].unk8 = defrag(D_801285B0.sects[1].unk8);
    }
    if (D_801285B0.unk77 != 0) {
        (*(s32 *)((s8 *)(&D_801285B0) + 0x68)) = defrag((*(s32 *)((s8 *)(&D_801285B0) + 0x68)));
    }
}

extern s8 D_80128634;

void mapModel_reset(void) {
    _gcmapDll_updateLighting(&D_801285B0);
    D_80128634 = -1;
}

s32 mapModel_getSectionStatus(void) {
    if (D_801285B0.unk77) {
        if (_gcmapsects_isCurrentSectionMissing(&D_801285B0)) {
            return 2;
        }
        return 1;
    }
    return 0;
}

s32 *mapModel_getState(void) {
    return (s32 *)&D_801285B0;
}

void mapModel_updateActiveSections(void) {
    if (D_801285B0.unk77) {
        _gcmapsects_update(&D_801285B0);
    }
}

void mapModel_setAppendageVisibility(s32 i, s32 arg1) {
    D_801285B0.unk88[i] = arg1;
    if (D_801285B0.unk88[0] < i) {
        D_801285B0.unk88[0] = i;
    }
}

void modelRender_setAppendageVisibility(s32, s32);
void mapModel_updateAppendageVisibility(void) {
    s32 i;
    for (i = 1; i <= D_801285B0.unk88[0]; i++) {
        modelRender_setAppendageVisibility(i, D_801285B0.unk88[i]);
    }
}


void mapModel_updateLighting(void) {
    s32 pad_top;
    s32 sp28;
    s32 sp24;

    if (D_801285B0.sects[0].unk8 != 0) {
        sp24 = mapModel_getSectionVertices(0);
        sp28 = mapModel_getVertexNormals(0);
        _rtlight_update(D_801285B0.sects[0].unk8, sp24, sp28, mapModel_getVertexListCount(0));
    }
    if (D_801285B0.sects[1].unk8 != 0) {
        sp24 = mapModel_getSectionVertices(1);
        sp28 = mapModel_getVertexNormals(1);
        _rtlight_update(D_801285B0.sects[1].unk8, sp24, sp28, mapModel_getVertexListCount(1));
    }
    if (D_801285B0.sects[0].unk10[3] != 0) {
        _vpmodule_update(D_801285B0.sects[0].unk10[3], D_801285B0.sects[0].unk10[2]);
    }
    if (D_801285B0.sects[1].unk10[3] != 0) {
        _vpmodule_update(D_801285B0.sects[1].unk10[3], D_801285B0.sects[1].unk10[2]);
    }
}

extern u8 D_80128627;

u8 func_800BF8B0(void) {
    return D_80128627;
}


void mapModel_load(s32 arg0) {
    _gcmapDll_loadTextures(&D_801285B0, arg0);
}

s32 mapModel_getLightingType(void) {
    s32 i;

    if (D_801285B0.unk84 == -1) {
        D_801285B0.unk84 = 0;
        for (i = 0; i < 2; i++) {
            if (D_801285B0.sects[i].unk8 != 0) {
                D_801285B0.unk84 = 1;
            }
            if (D_801285B0.sects[i].unk10[3] != 0 && _dbvpl_findEntry(D_801285B0.sects[i].unk10[2], 0)) {
                D_801285B0.unk84 = 2;
            }
        }
    }
    return D_801285B0.unk84;
}

void _idworldmake_setSectionVariantState(s32, s32, s32);
void _vpmodule_setEnabled(s32, s32, s32, s32);

void func_800BF99C(s32 arg0, s32 arg1, s32 arg2) {
    if (D_801285B0.sects[arg0].unk10[3] != 0) {
        _vpmodule_setEnabled(D_801285B0.sects[arg0].unk10[3], D_801285B0.sects[arg0].unk10[2], arg1, arg2);
    }
    if (D_801285B0.sects[arg0].unk4 != 0) {
        _idworldmake_setSectionVariantState(D_801285B0.sects[arg0].unk4, arg1, arg2);
    }
}

s32 mapModel_isInsideBounds(f32 *arg0) {
    s32 i;
    for (i = 0; i < 3; i++) {
        if (arg0[i] < (f32)(D_801285B0.minBounds[i] - 100)) {
            return 0;
        }
        if ((f32)(D_801285B0.maxBounds[i] + 100) < arg0[i]) {
            return 0;
        }
    }
    return 1;
}

s32 mapModel_hasSections(void) {
    return ((MapState *)mapModel_getState())->unk77;
}
