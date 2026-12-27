#include "common.h"

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[0xE];
    u8 unk70;
    u8 pad71[0xA];
    u8 unk7B;
} Struct_baddie_palette_arg0;


void *asset_load(s32);
void subaddiepalette_setTimer();
s32 asset_free(s32);
s32 actor_setModelKeepAnimCtrl(Actor *, u16, u16);
void vtxList_updatePalette(s32, void *);
s32 vtxList_getColorList(s32);
void modelRender_setVertexColors(s32);
s32 actor_getCurrentVtxList(Actor *);
void *modelbin_getVtxList(s32);
void vtxList_applyPalette(s32, void *, void *);

void subaddiepalette_setModelPalette(Actor *actor, void *palette, u16 assetId) {
    void *asset;

    asset = asset_load(assetId);
    rare_memcpy((u8 *)palette + 0x10, asset, 0x800);
    asset_free(assetId);
    ((u16 *)palette)[0] = assetId;
    ((u16 *)palette)[2] = 0;
    subaddiepalette_setTimer(actor, palette);
    actor_setModelKeepAnimCtrl(actor, actor->marker->unk14, assetId);
}

void _dbpalette_getColor(void *, s32, s32 *);
void _dbpalette_setColor(void *, s32, s32 *);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void ml_lerpColor(s32 *, s32 *, s32 *, f32);
s32 timer_reachedZero(f32 *);

typedef struct {
    u16 unk0;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    f32 unk8;
    f32 unkC;
    u8 unk10[1];
} Struct_subaddiepalette_1;

void subaddiepalette_updateBlend(Actor *actor, Struct_subaddiepalette_1 *arg1) {
    s32 sp90[4];
    s32 sp80[4];
    s32 sp70[4];
    s32 i;
    s32 sp68;
    f32 temp_f20;
    void *temp_s5;
    void *temp_s6;

    switch (arg1->unk4) {
        case 0:
            break;
        case 1:
            sp68 = timer_reachedZero(&arg1->unk8);
            temp_f20 = ml_mapEaseInOut_f(arg1->unk8, 0.0f, arg1->unkC, 1.0f, 0.0f);
            temp_s5 = asset_load(arg1->unk2);
            temp_s6 = asset_load(arg1->unk0);
            for (i = 0; i < 0x200; i++) {
                _dbpalette_getColor(temp_s5, i, sp90);
                _dbpalette_getColor(temp_s6, i, sp80);
                ml_lerpColor(sp70, sp90, sp80, temp_f20);
                _dbpalette_setColor(arg1->unk10, i, sp70);
            }
            subaddiepalette_setTimer(actor, arg1);
            if (sp68) {
                arg1->unk4 = 0;
            }
            break;
    }
}

s32 subaddiepalette_startBlend(Actor *actor, Struct_subaddiepalette_1 *palette, u16 assetId, f32 duration) {
    if (palette->unk0 == assetId) {
        return 0;
    }
    palette->unk4 = 1;
    palette->unkC = duration;
    palette->unk8 = duration;
    palette->unk2 = palette->unk0;
    palette->unk0 = assetId;
    actor->marker->unk16 = assetId;
    return 1;
}

void subaddiepalette_apply(Actor *actor, Struct_subaddiepalette_1 *palette, s32 model) {
    s32 timer;
    s32 result[2];
    void *vertices;

    timer = palette->unk6;
    if (timer != 0) {
        if (actor->unk60 != 0 && ((u32)((Struct_baddie_palette_arg0 *)actor)->unk7B >> 6) != 0) {
            vtxList_updatePalette(actor->unk60, palette->unk10);
            modelRender_setVertexColors(vtxList_getColorList(actor->unk60));
        } else {
            result[0] = actor_getCurrentVtxList(actor);
            vertices = modelbin_getVtxList(model);
            vtxList_applyPalette(result[0], vertices, palette->unk10);
        }
        timer = palette->unk6;
    }
    if (timer != 0) {
        palette->unk6 = timer - 1;
    }
}

void subaddiepalette_setTimer(Struct_baddie_palette_arg0 *arg0, Struct_subaddiepalette_1 *arg1) {
    arg1->unk6 = 1;
    if (((arg0->unk60 == 0) || (((u32) arg0->unk7B >> 6) == 0)) && (arg0->unk70 & 1)) {
        arg1->unk6 = (s16) (arg1->unk6 + 1);
    }
}
