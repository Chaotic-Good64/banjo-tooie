#include "common.h"

typedef struct {
    f32 position[3];
    f32 min[3];
    f32 max[3];
    s16 range;
    s16 model;
    s16 model2;
} Struct_gcmapsects_lagoonmid_Sect;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_gcmapsects_lagoonmid_Link;

extern Struct_gcmapsects_lagoonmid_Sect D_80800230_gcmapsects_lagoonmid[4];
extern Struct_gcmapsects_lagoonmid_Link D_808002E0_gcmapsects_lagoonmid[3];
extern s16 D_808002EC_gcmapsects_lagoonmid[4];

void _gcmapsects_addSection(s32, s32, f32 *, f32 *, f32 *, f32);
void _gcmapsects_entrypoint_1(s16, s32);
void _gcmapsects_entrypoint_2(s16, s32);
void _gcmapsects_linkSections(s16, s16);
void _gcmapsects_allocateSections(s32);
void _gcmapsects_setVisibilityCallback(void (*)());
void _gcmapsects_entrypoint_14(s32);
void _gcmapsects_lagoonmid_updateVisibility();

void gcmapsects_lagoonmid_init(void) {
    u32 i;
    Struct_gcmapsects_lagoonmid_Link *link;

    _gcmapsects_allocateSections(4);
    for (i = 0; i < 4; i++) {
        _gcmapsects_addSection(D_80800230_gcmapsects_lagoonmid[i].model, D_80800230_gcmapsects_lagoonmid[i].model2, D_80800230_gcmapsects_lagoonmid[i].position, D_80800230_gcmapsects_lagoonmid[i].min, D_80800230_gcmapsects_lagoonmid[i].max, D_80800230_gcmapsects_lagoonmid[i].range);
    }
    link = D_808002E0_gcmapsects_lagoonmid;
    for (i = 0; i < 3; i++) {
        _gcmapsects_linkSections(link->unk0, link->unk2);
        link++;
    }
    for (i = 0; i < 4; i++) {
        _gcmapsects_entrypoint_1(D_808002EC_gcmapsects_lagoonmid[i], 0);
        _gcmapsects_entrypoint_2(D_808002EC_gcmapsects_lagoonmid[i], 0);
    }
    _gcmapsects_setVisibilityCallback(_gcmapsects_lagoonmid_updateVisibility);
    _gcmapsects_entrypoint_14(2);
}

extern f32 D_808002F4_gcmapsects_lagoonmid[3];
void coords_setView(f32 *, f32 *);
s32 coords_isSphereVisible(f32 *, f32);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);

typedef struct {
    u8 pad0[0x7E];
    u8 unk7E;
} Struct_gcmapsects_lagoonmid_1;

void gcmapsects_lagoonmid_updateVisibility(Struct_gcmapsects_lagoonmid_1 *arg0) {
    f32 pos[3];
    f32 rot[3];
    u8 active;

    coords_setView(pos, rot);
    rot[0] = ml_balancedNormalizeAngle_f(rot[0]);
    rot[1] = ml_normalizeAngle_f(rot[1]);
    active = arg0->unk7E;
    if (active && (((pos[1] < 8000.0f) && (rot[0] < -20.0f)) || ((pos[1] < 6000.0f) && (rot[0] < 0.0f)))) {
        active = arg0->unk7E = 0;
    }
    if (active && (pos[1] < 4000.0f) && (0.0f <= rot[0])) {
        arg0->unk7E = coords_isSphereVisible(D_808002F4_gcmapsects_lagoonmid, 982.0f);
    }
}
