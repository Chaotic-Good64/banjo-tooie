#ifndef __CORE2_1EBA250_H__
#define __CORE2_1EBA250_H__

#include <ultra64.h>

typedef struct {
    f32 unk0;
    f32 unk4[3];
    u8 unk10;
    u8 unk11;
    u8 pad12[2];
} Unkfunc_800E0960_2;

typedef struct {
    Unkfunc_800E0960_2* unk0;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 padB;
    f32 unkC;
    s32 unk10[4];
} Unkfunc_800E0960_1;
s16 boneList_newHandle(s32);
Unkfunc_800E0960_1 *boneList_getFromHandle(s16);
void boneList_relinkEntries(Unkfunc_800E0960_1*);
void boneList_reset(Unkfunc_800E0960_1 *);
void boneList_setBlend(Unkfunc_800E0960_1 *, f32);
void boneList_addRotation(Unkfunc_800E0960_1 *, u8, f32, f32, f32, f32);
void boneList_addScale(Unkfunc_800E0960_1 *, u8, f32, f32, f32, f32);
void boneList_addTranslation(Unkfunc_800E0960_1*, u8, f32, f32, f32, f32);

#endif // __CORE2_1EBA250_H__
