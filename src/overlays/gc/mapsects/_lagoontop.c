#include "common.h"

typedef struct {
    f32 position[3];
    f32 min[3];
    f32 max[3];
    s16 range;
    s16 model;
    s16 model2;
} Struct_gcmapsects_lagoontop_Sect;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_gcmapsects_lagoontop_Link;

typedef struct {
    u8 pad0[0x4C];
    u32 visible : 1;
    u32 unk4C_30 : 1;
    u32 pad4C_0 : 30;
    u8 pad50[8];
} Struct_gcmapsects_lagoontop_State;
typedef struct {
    u8 pad0[0x68];
    Struct_gcmapsects_lagoontop_State *sects;
    u8 pad6C[0x12];
    u8 unk7E;
} Struct_gcmapsects_lagoontop_1;

void coords_setView(f32 *, f32 *);
s32 coords_isSphereVisible(f32 *, f32);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);
void _gcmapsects_addSection(s32, s32, f32 *, f32 *, f32 *, f32);
void _gcmapsects_entrypoint_1(s16, s32);
void _gcmapsects_entrypoint_2(s16, s32);
void _gcmapsects_linkSections(s16, s16);
void _gcmapsects_allocateSections(s32);
void _gcmapsects_setVisibilityCallback(void (*)());
void _gcmapsects_lagoontop_updateVisibility();

Struct_gcmapsects_lagoontop_Sect D_80800630_gcmapsects_lagoontop[5] = {
    { { -9000.0f, 9000.0f, -8000.0f }, { -17203.0f, 5200.0f, -14300.0f }, { 2632.0f, 11950.0f, 361.0f }, -1, 0x727, 0 },
    { { -9000.0f, 9000.0f, -9200.0f }, { -12523.0f, 8600.0f, -12500.0f }, { -5400.0f, 10500.0f, -5900.0f }, -1, 0x734, 0 },
    { { -9000.0f, 2000.0f, -3200.0f }, { -12654.0f, -540.0f, -5457.0f }, { -6872.0f, 5200.0f, -134.0f }, 0x1D4C, 0x728, 0 },
    { { -5500.0f, 1200.0f, -7100.0f }, { -7229.0f, 895.0f, -8981.0f }, { -3359.0f, 1694.0f, -5101.0f }, 0x1D4C, 0x72B, 0 },
    { { -5400.0f, -1200.0f, 1200.0f }, { -7253.0f, -1840.0f, -517.0f }, { -4243.0f, -115.0f, 3700.0f }, 0x1D4C, 0x72C, 0 },
};

Struct_gcmapsects_lagoontop_Link D_8080070C_gcmapsects_lagoontop[4] = {
    { 1, 0 },
    { 0, 2 },
    { 2, 4 },
    { 2, 3 },
};

s16 D_8080071C_gcmapsects_lagoontop[2] = { 3, 4 };
f32 D_80800720_gcmapsects_lagoontop[3] = { -9044.0f, 5050.0f, -3273.0f };
f32 D_8080072C_gcmapsects_lagoontop[3] = { -9044.0f, 5150.0f, -3273.0f };
f32 D_80800738_gcmapsects_lagoontop[3] = { -6767.0f, -520.0f, -103.0f };
f32 D_80800744_gcmapsects_lagoontop[3] = { -9044.0f, 5982.0f, -3273.0f };

void gcmapsects_lagoontop_init(void) {
    u32 i;
    Struct_gcmapsects_lagoontop_Link *link;

    _gcmapsects_allocateSections(5);
    for (i = 0; i < 5; i++) {
        _gcmapsects_addSection(D_80800630_gcmapsects_lagoontop[i].model, D_80800630_gcmapsects_lagoontop[i].model2, D_80800630_gcmapsects_lagoontop[i].position, D_80800630_gcmapsects_lagoontop[i].min, D_80800630_gcmapsects_lagoontop[i].max, D_80800630_gcmapsects_lagoontop[i].range);
    }
    link = D_8080070C_gcmapsects_lagoontop;
    for (i = 0; i < 4; i++) {
        _gcmapsects_linkSections(link->unk0, link->unk2);
        link++;
    }
    for (i = 0; i < 2; i++) {
        _gcmapsects_entrypoint_1(D_8080071C_gcmapsects_lagoontop[i], 0);
        _gcmapsects_entrypoint_2(D_8080071C_gcmapsects_lagoontop[i], 0);
    }
    _gcmapsects_setVisibilityCallback(_gcmapsects_lagoontop_updateVisibility);
}

void gcmapsects_lagoontop_updateVisibility(Struct_gcmapsects_lagoontop_1 *arg0) {
    f32 pos[3];
    f32 rot[3];
    u8 active;

    coords_setView(pos, rot);
    rot[0] = ml_balancedNormalizeAngle_f(rot[0]);
    rot[1] = ml_normalizeAngle_f(rot[1]);
    if (arg0->sects[1].visible) {
        if (pos[1] < 5100.0f) {
            arg0->sects[1].visible = FALSE;
            arg0->sects[1].unk4C_30 = FALSE;
        }
        if (pos[2] > -5800.0f && rot[1] > 95.0f && rot[1] < 240.0f) {
            arg0->sects[1].visible = FALSE;
            arg0->sects[1].unk4C_30 = FALSE;
        }
    }
    if (arg0->sects[0].visible) {
        if (pos[1] < 4200.0f && rot[0] < 0.0f) {
            arg0->sects[0].visible = FALSE;
        } else if (pos[1] < 5050.0f && !coords_isSphereVisible(D_80800720_gcmapsects_lagoontop, 1250.0f)) {
            arg0->sects[0].visible = FALSE;
            arg0->sects[0].unk4C_30 = FALSE;
        }
    }
    if (arg0->sects[4].visible && pos[1] > 4300.0f) {
        arg0->sects[4].visible = FALSE;
        arg0->sects[4].unk4C_30 = FALSE;
    }
    if (arg0->sects[2].visible) {
        if (pos[2] > 0.0f && rot[1] > 160.0f && rot[1] < 320.0f) {
            arg0->sects[2].visible = FALSE;
            arg0->sects[2].unk4C_30 = FALSE;
        } else if (pos[1] > 5150.0f && !coords_isSphereVisible(D_8080072C_gcmapsects_lagoontop, 1000.0f)) {
            arg0->sects[2].visible = FALSE;
            arg0->sects[2].unk4C_30 = FALSE;
        } else if (pos[0] > -4700.0f && pos[1] < 10000.0f) {
            arg0->sects[2].visible = FALSE;
            arg0->sects[2].unk4C_30 = FALSE;
        }
    }
    if (arg0->sects[4].visible) {
        if (pos[2] > 4000.0f) {
            if (rot[1] > 90.0f && rot[1] < 270.0f) {
                arg0->sects[4].visible = FALSE;
                arg0->sects[4].unk4C_30 = FALSE;
            }
        } else if (!arg0->sects[4].unk4C_30 && !coords_isSphereVisible(D_80800738_gcmapsects_lagoontop, 450.0f)) {
            arg0->sects[4].visible = FALSE;
            arg0->sects[4].unk4C_30 = FALSE;
        }
    }
    active = arg0->unk7E;
    if (active && (((pos[1] < 8000.0f) && (rot[0] < -20.0f)) || ((pos[1] < 6000.0f) && (rot[0] < 0.0f)))) {
        active = arg0->unk7E = 0;
    }
    if (active && (pos[1] < 4000.0f) && (0.0f <= rot[0])) {
        arg0->unk7E = coords_isSphereVisible(D_80800744_gcmapsects_lagoontop, 982.0f);
    }
    if (arg0->sects[0].unk4C_30) {
        arg0->sects[1].unk4C_30 = TRUE;
    }
}
