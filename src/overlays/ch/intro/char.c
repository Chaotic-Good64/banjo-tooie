#include "ch/intro/char.h"
#include "ch/bad/shad.h"

typedef struct {
    char unk0[0x40]; // text lines
    char unk40[0x40];
    char unk80[0x40];
    s16 unkC0; // animation sequence id
    s16 unkC2; // blink ids
    s16 unkC4;
    s16 unkC6; // second expression, memory id
    s32 unkC8; // last animation index
    s32 unkCC;
    f32 unkD0[2];
    f32 unkD8[2];
    s16 unkE0[2]; // texture scroll
    f32 unkE4[3];
    f32 unkF0;
    f32 unkF4[3];
    f32 unk100;
    ActorMarker *unk104[2];
} Struct_chintrochar_mem;

typedef struct {
    u16 modelId;
    u16 unk2;
    s16 unk4;
    s16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    u8 unk14[3];
    f32 unk18;
    f32 unk1C;
} Struct_chintrochar_entry;

void func_80105BE0(Actor *, s32);
void actor_newGlid(Actor *);
void actor_advancePathWithoutCollision(Actor *);
void animMtxList_freeById(s16);
void _anSeq_PushStep_2Arg(s16 *, f32, void *, ActorMarker *, s32);
void _anseq_clear(s16 *);
void _anseq_pushStep3Args(s16 *, f32, void *, ActorMarker *, s32, s32);
void _anseq_free(s16);
s16 _anseq_create(void);
void _anseq_setCurrentSequenceFlag(s16 *, s32);
void _anseq_update(s16 *, AnimCtrl *);
s16 *_anseq_getSequencePointer(s16);
void _chanim_setFlag(ActorMarker *, s32, s32);
void _chanim_stopSequence(Actor *);
void _chanim_initSequence(Actor *, s32);
void _chanim_updateAppendageVisibility(Actor *);
void _chanim_updateSequence(Actor *);
s16 _chblink_spawn(s32);
void _chblink_update(s16);
void _chblink_free(s16);
void _chblink_updateVisibility(s16);
void _inantab_entrypoint_2(void);
void _indrv_audio_playEvent(ActorMarker *, s32, s32);
void _subaddieDll_updateMarkerTransform(Actor *);
Actor *func_80108528(s32, f32 *, s32, Actor **);
void actor_setScale(Actor *, f32);
void func_80103110(Actor *, u32);
void chintrochar_initExpression(Actor *actor);
void chintrochar_initFlags(Actor *actor);
void chintrochar_newModelResources(Actor *actor);
void chintrochar_loadText(Actor *actor);
void chintrochar_initModel(Actor *actor);
void chintrochar_setAnimationSequence(Actor *actor, s32 animIndex);
void chintrochar_updateFloorType(Actor* arg0, Struct_chintrochar_mem* arg1);
void chintrochar_playFootstep(Actor* arg0, s32 arg1);
void chintrochar_updateBoneRotations(Actor *actor, s32 arg1);
void chintrochar_draw(Actor *actor);
void chintrochar_initTextureScroll(Actor* arg0);
void chintrochar_updateLinkedPosition(Actor* arg0, Actor* arg1, s32 arg2);
void chintrochar_updateScarf(Actor *actor);
void chintrochar_updateTextureScroll(Actor *actor, s32 arg1, f32 arg2, f32 *arg3);
void chintrochar_registerTextureCallbacks(Actor* arg0);

void chintrochar_update(Actor *actor);
void chintrochar_drawModel(Actor* arg0, GraphicsBuffers* arg1);
void chintrochar_free(Actor *actor);
void chintrochar_init(Actor *actor);
s32 chintrochar_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chintrochar_entry D_80804790_chintrochar[87] = {
    { 0x631, 0, 1, 0, 72, 0, 6, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8A4, 0, 2, 0, 0x1048, 0, 6, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x632, 0, 4, 0, 72, 0, 6, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8A8, 0, 0, 0, 0x400400, 0, 0x9006, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8A8, 0, 0, 0, 0x400400, 0, 0x800E, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8A7, 0, 0, 0, 0x1000, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x9AE, 0, 0, 0, 0x1000, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8A6, 0, 4, 0, 0x1048, 0, 14, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8A5, 0, 3, 0, 0x1000, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x707, 0, 0, 127, 0x20000528, 0, 0xA40, { 0, 0, 0 }, 2.0f, 0.0f },
    { 0x8A9, 0, 18, 0, 0x20000448, 0, 512, { 0, 0, 0 }, 2.0f, 0.0f },
    { 0x8AB, 0, 0, 0, 0x21400, 0, 14, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8AC, 0, 0, 124, 0x400400, 0, 0x9006, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8AC, 0, 5, 0, 0x400, 0, 6, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8AD, 0, 6, 0, 0x400, 0, 512, { 0, 0, 0 }, 2.0f, 0.0f },
    { 0x8AE, 0, 7, 121, 0x20000128, 0, 0x80040, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B0, 0, 12, 122, 0x20000128, 0, 0x2C41, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B5, 0, 13, 124, 0x20000168, 0, 0xA40, { 0, 0, 0 }, 8.0f, 0.0f },
    { 0x8AF, 0, 7, 0, 0, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8AD, 0, 8, 0, 0x400, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B1, 0, 9, 0, 0x20000400, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B2, 0, 15, 0, 0x20000400, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B3, 0, 14, 0, 0x30000448, -0x7ffefff0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B4, 0, 11, 0, 0x400, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8AD, 0, 10, 0, 0x400, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B7, 0, 0, 0, 0x20000000, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8B8, 0, 0, 0, 0, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8BA, 0, 16, 0, 0x1868, 0, 0x30000, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8BB, 0, 17, 125, 360, 0, 0x9C0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8BD, 0, 0, 126, 296, 0, 0x4840, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8A9, 0, 19, 0, 0x440, -0x7f800000, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8BE, 0, 23, 128, 0x568, 0, 0x840, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8AD, 0, 20, 0, 0x400, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x65E, 0, 0, 0, 0x408, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x671, 0, 0, 0, 0x408, 0, 0x800, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8BF, 0, 21, 0, 0x440, 0, 512, { 0, 0, 0 }, 7.5f, 0.0f },
    { 0x8BF, 0, 22, 0, 0x440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8C2, 0, 24, 0, 0x440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8C3, 0, 13, 124, 360, 0, 0x840, { 0, 0, 0 }, 0.0f, 1.6f },
    { 0x8BF, 0, 25, 0, 0x440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x707, 0, 0, 127, 296, -0x7ffffff0, 64, { 170, 170, 170 }, 0.0f, 0.0f },
    { 0x8C5, 0, 12, 122, 0x20000128, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8BA, 0, 16, 0, 0x30000C48, -0x7fff0000, 0x30000, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8C6, 0, 21, 0, 0x1440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8C7, 0, 21, 0, 0x1440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x897, 0, 0, 0, 0x540, 0, 0, { 0, 0, 0 }, 0.0f, 4.0f },
    { 0x898, 0, 21, 0, 0x540, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8C8, 0, 26, 0, 0x20001400, 0, 0, { 0, 0, 0 }, 0.0f, 3.0f },
    { 0x8B0, 0, 12, 122, 0x20000128, 0, 0x82D41, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x8C9, 0, 21, 0, 0x1440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8CA, 0, 21, 0, 0x21440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x896, 0, 28, 174, 0x568, 0, 64, { 0, 0, 0 }, 0.0f, 4.0f },
    { 0x90E, 0, 13, 0, 360, 0, 0x800, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x90B, 0, 13, 175, 0x20000168, 0, 0x840, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x90D, 0, 0, 127, 0x20000528, 0, 0xA40, { 0, 0, 0 }, 2.0f, 2.0f },
    { 0x8BB, 0, 17, 125, 0x20000168, 0, 0x9C0, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x8BD, 0, 0, 126, 0x20000128, 0, 0x4840, { 0, 0, 0 }, 0.0f, 3.0f },
    { 0x8BE, 0, 23, 128, 0x20000568, 0, 0x840, { 0, 0, 0 }, 0.0f, 2.5f },
    { 0x939, 0, 27, 0, 0x440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x8BF, 0, 27, 0, 0x440, 0, 512, { 0, 0, 0 }, 7.5f, 0.0f },
    { 0x93A, 0, 27, 0, 0x440, 0, 0, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x93B, 0, 0, 0, 320, 0, 0, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x7D6, 0, 13, 111, 0x20000168, 0, 0x80840, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x675, 0, 29, 64, 0x20000168, 0, 0x80940, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x9B5, 0, 0, 128, 0x20000568, -0x7f800000, 0, { 0, 0, 0 }, 50.0f, 0.0f },
    { 0x6DB, 0, 0, 124, 0x568, 0, 0xA00, { 0, 0, 0 }, 50.0f, 0.0f },
    { 0x642, 0, 0, 0, 0x20400, 0, 0x800E, { 0, 0, 0 }, 0.0f, 0.0f },
    { 0x9B4, 0, 30, 127, 0x20000568, 0, 0xA00, { 0, 0, 0 }, 8.0f, 2.0f },
    { 0x5FD, 0, 0, 0, 0x20000428, 0, 512, { 0, 0, 0 }, 2.0f, 0.0f },
    { 0x8AE, 0, 7, 121, 0x20000128, 0, 0x80040, { 0, 0, 0 }, 0.0f, 1.3f },
    { 0x8B0, 0, 12, 122, 0x20000128, 0, 0x82C41, { 0, 0, 0 }, 0.0f, 1.0f },
    { 0x690, 0, 0, 124, 0x468, 0, 512, { 0, 0, 0 }, 50.0f, 0.0f },
    { 0x9AF, 0, 31, 0, 0x428, 0, 512, { 0, 0, 0 }, 50.0f, 0.0f },
    { 0x9AD, 0, 32, 0, 0x460, 0, 518, { 0, 0, 0 }, 50.0f, 0.0f },
    { 0x643, 0xC33, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC35, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC37, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC38, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC39, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC32, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC31, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC36, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x643, 0xC34, 0, 17, 0x468, 0, 0x40240, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x919, 0, 0, 0, 0x468, 0, 0xA00, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x9B3, 0, 33, 0, 0x20400, 0, 512, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x61C, 0, 12, 0, 0x500, 0, 512, { 0, 0, 0 }, 50.0f, 0.8f },
    { 0x8B0, 0, 34, 122, 0x20000128, 0, 0x2C41, { 0, 0, 0 }, 0.0f, 0.0f },
};

f32 D_80805270_chintrochar[3] = { 0.166f, 0.5f, 0.833f };
f32 D_8080527C_chintrochar[3] = { 0.333f, 0.666f, 1.0f };
f32 D_80805288_chintrochar[7] = { 0.2064f, 0.276f, 0.5012f, 0.6554f, 0.9045f, 0.9581f, 0.9987f };
f32 D_808052A4_chintrochar[2] = { 0.02f, 0.5316f };
f32 D_808052AC_chintrochar[2] = { 0.252f, 0.75f };
f32 D_808052B4_chintrochar[3] = { 0.1147f, 0.1985f, 0.28f };
f32 D_808052C0_chintrochar[6] = { 0.0522f, 0.0963f, 0.1513f, 0.5267f, 0.5678f, 0.6142f };
f32 D_808052D8_chintrochar[4] = { 0.0f, 0.253f, 0.5065f, 0.7577f };
f32 D_808052E8_chintrochar[4] = { 0.1247f, 0.385f, 0.6286f, 0.8795f };
s16 D_808052F8_chintrochar[8] = { 0x0021, 0x001D, 0x001E, 0x0001, 0x05DC, 0x0DAC, 0x0000, 0x0000 };
s16 D_80805308_chintrochar[4] = { 68, 69, 70, 0 };
s16 D_80805310_chintrochar[4] = { 71, 72, 73, 0 };
f32 D_80805318_chintrochar[2] = { 152.0f, 114.0f };
f32 D_80805320_chintrochar[3] = { 0.0f, 0.0f, 0.0f };

void *D_8080532C_chintrochar[18] = {
    (void *)0x00040317,
    (void *)0xFFFF0002,
    NULL,
    NULL,
    chintrochar_update,
    chintrochar_drawModel,
    NULL,
    NULL,
    NULL,
    (void *)0x00000004,
    chintrochar_free,
    NULL,
    NULL,
    chintrochar_init,
    func_80107C2C,
    (void *)0x80000002,
    chintrochar_eventHandler,
    NULL,
};

s32 D_80805374_chintrochar[2] = { 9, 12 };
f32 D_8080537C_chintrochar[3] = { -300.0f, 0.0f, -100.0f };
f32 D_80805388_chintrochar[6] = { 300.0f, 0.0f, -100.0f, 0.0f, 0.0f, 0.0f };

void chintrochar_initExpression(Actor *actor) {
    Struct_chintrochar_mem *mem;
    s32 pad48;
    s32 flags;
    s32 sp40;
    s32 sp3C;
    s32 sp38;
    s32 pad34;
    SUEXPRESSION_STRUCT_2 *expr;
    s32 pad2C;

    mem = actor_getAdditionalMem(actor, 2);
    flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk10;
    _suexpression_initActorData(actor, 1, D_80804790_chintrochar[actor->unk74_7 + -0x32].unk6);
    if (flags & 0x40000) {
        _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 160.0f, 120.0f);
    }
    if (flags & 0x2000) {
        _suexpression_getBufferSizes(0x7B, &sp40, &sp3C, &sp38);
        mem->unkC6 = heap_allocHandle(0, sp40 + sp3C + sp38);
        expr = heap_getHandlePointer(mem->unkC6);
        _suexpression_init(expr, 0x7B, sp38, sp40, sp3C);
        _suexpression_resetMorph(expr, 2);
    }
}

void chintrochar_initFlags(Actor *actor) {
    s32 flags;
    s32 flags2;
    s32 sp2C[3];

    flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk8 & 0x3FFFFFFF;
    flags2 = D_80804790_chintrochar[actor->unk74_7 + -0x32].unkC & 0x3FFFFFFF;
    if (flags & 0x400) {
        _subaddieDll_updateMarkerTransform(actor);
    }
    if (flags2 & 0x80800000) {
        actor->unk94_30 = TRUE;
    }
    if (flags & 0x800000) {
        actor->unk70_21 = TRUE;
    }
    if (flags & 8) {
        actor->unk70_24 = TRUE;
    }
    if (flags2 & 0x80000010) {
        actor->unk7A_1 = TRUE;
        sp2C[0] = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk14[0];
        sp2C[1] = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk14[1];
        sp2C[2] = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk14[2];
        _subaddiefade_setColor(actor, sp2C);
    }
    if (flags & 0x20000) {
        actor_setDrawListBit(actor, 2);
    }
    if (flags & 0x400000) {
        actor_setDrawListBit(actor, 3);
    }
    if (flags & 0x100) {
        actor->unk74_0 = 1;
    }
    func_80108658(actor, flags, flags2, NULL);
    if (flags & 0x20000) {
        actor_setDrawListBit(actor, 2);
    } else if (flags & 0x400000) {
        actor_setDrawListBit(actor, 3);
    } else {
        actor_setDrawListBit(actor, 0);
    }
    if (flags & 0x800) {
        actor_enableMarkerCollision(actor);
    }
}

void chintrochar_newModelResources(Actor *actor) {
    s32 flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk8 & 0x3FFFFFFF;

    if (flags & 0x40) {
        actor->marker->unk4 = refPoints_new();
    }
    if (flags & 0x1000) {
        actor_newGlid(actor);
    }
    if (flags & 0x20) {
        actor->marker->unk10 = animMtxList_newId();
    }
}

void chintrochar_loadText(Actor *actor) {
    Struct_chintrochar_mem *mem;
    char *db;

    mem = actor_getAdditionalMem(actor, 2);
    db = _gldbstring_load(NULL, 0x186C);
    switch (actor->unk74_7 - 0x32) {
        case 0xC:
            string_copy(mem->unk0, _gldbstring_getLine(db, 0));
            string_copy(mem->unk40, _gldbstring_getLine(db, 1));
            break;
        case 3:
            string_copy(mem->unk0, _gldbstring_getLine(db, 2));
            string_copy(mem->unk40, _gldbstring_getLine(db, 4));
            string_copy(mem->unk80, _gldbstring_getLine(db, 5));
            break;
    }
    _gldbstring_free(0x186C);
}

void chintrochar_initModel(Actor *actor) {
    s32 flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk10;

    chintrochar_initFlags(actor);
    func_80103140(actor, D_80804790_chintrochar[actor->unk74_7 + -0x32].modelId, D_80804790_chintrochar[actor->unk74_7 + -0x32].unk2);
    if (flags & 0x40) {
        chintrochar_initExpression(actor);
    }
    if (flags & 0x1000) {
        chintrochar_loadText(actor);
    }
    if (flags & 0x10000) {
        chintrochar_initTextureScroll(actor);
    }
    if (flags & 0x80000) {
        flag_setValueTrue(FLAG0_00D_UNK);
    }
}

void chintrochar_init(Actor *actor) {
    Struct_chintrochar_mem *mem;
    s32 flags;

    actor->unk64_19 = TRUE;
    if (actor->unk74_7) {}
    flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk10;
    _chanim_initSequence(actor, D_80804790_chintrochar[actor->unk74_7 + -0x32].unk4);
    actor_resizeAdditionalMem(actor, 2, sizeof(Struct_chintrochar_mem));
    mem = actor_getAdditionalMem(actor, 2);
    mem->unkC0 = _anseq_create();
    mem->unkC8 = 0;
    chintrochar_initModel(actor);
    func_80105BE0(actor, 1);
    if (flags & 1) {
        mem->unkC2 = _chblink_spawn(0);
    } else {
        mem->unkC2 = 0;
    }
    if (flags & 0x400) {
        mem->unkC4 = _chblink_spawn(1);
    } else if (flags & 0x4000) {
        mem->unkC4 = _chblink_spawn(2);
    } else {
        mem->unkC4 = 0;
    }
    func_80108B04(actor, 0);
}

void chintrochar_free(Actor *actor) {
    s32 flags;
    Struct_chintrochar_mem *mem = actor_getAdditionalMem(actor, 2);

    flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk8 & 0x3FFFFFFF;
    if (flags & 0x20) {
        if ((s16)actor->marker->unk10 != 0) {
            animMtxList_freeById(actor->marker->unk10);
            actor->marker->unk10 = 0;
        }
    }
    _chanim_stopSequence(actor);
    if (mem->unkC0 != 0) {
        _anseq_free(mem->unkC0);
    }
    if (mem->unkC2 != 0) {
        _chblink_free(mem->unkC2);
    }
    if (mem->unkC4 != 0) {
        _chblink_free(mem->unkC4);
    }
    if (mem->unkC6 != 0) {
        heap_freeHandle(mem->unkC6);
    }
}

void chintrochar_setAnimationSequence(Actor *actor, s32 animIndex) {
    Struct_chintrochar_mem *mem;
    s16 *seq;
    ActorMarker *marker;

    mem = actor_getAdditionalMem(actor, 2);
    seq = _anseq_getSequencePointer(mem->unkC0);
    marker = actor->marker;
    if (&marker) {}
    _anseq_clear(seq);
    switch (animIndex) {
        case 0x39B:
            {
                s32 i;
            
                for (i = 0; i < 3; i++) {
                    _anSeq_PushStep_2Arg(seq, D_80805270_chintrochar[i], _inantab_entrypoint_2, marker, 0);
                }
            }
            {
                s32 i;
            
                for (i = 0; i < 3; i++) {
                    _anSeq_PushStep_2Arg(seq, D_8080527C_chintrochar[i], _inantab_entrypoint_2, marker, 1);
                }
            }
            break;
        case 0x39C:
            _anseq_pushStep3Args(seq, 0.2942f, _indrv_audio_playEvent, marker, 0x6, -1);
            _anseq_pushStep3Args(seq, 0.9053f, _indrv_audio_playEvent, marker, 0x7, -1);
            break;
        case 0x264:
            _anSeq_PushStep_2Arg(seq, 0.0295f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.5199f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x44C:
            _anseq_pushStep3Args(seq, 0.5425f, _indrv_audio_playEvent, marker, 0xA, -1);
            _anseq_pushStep3Args(seq, 0.6254f, _indrv_audio_playEvent, marker, 0xA, -1);
            break;
        case 0x455:
            _anseq_pushStep3Args(seq, 0.1078f, _indrv_audio_playEvent, marker, 0xB, -1);
            _anseq_pushStep3Args(seq, 0.2643f, _indrv_audio_playEvent, marker, 0xC, -1);
            _anseq_pushStep3Args(seq, 0.294f, _indrv_audio_playEvent, marker, 0xD, -1);
            break;
        case 0x4F2:
            _anseq_pushStep3Args(seq, 0.0957f, _indrv_audio_playEvent, marker, 0x88, -1);
            _anseq_pushStep3Args(seq, 0.1513f, _indrv_audio_playEvent, marker, 0x88, -1);
            _anseq_pushStep3Args(seq, 0.2234f, _indrv_audio_playEvent, marker, 0x88, -1);
            _anseq_pushStep3Args(seq, 0.3048f, _indrv_audio_playEvent, marker, 0x89, -1);
            _anseq_pushStep3Args(seq, 0.3715f, _indrv_audio_playEvent, marker, 0x89, -1);
            break;
        case 0x4F4:
            _anseq_pushStep3Args(seq, 0.1268f, _indrv_audio_playEvent, marker, 0x8A, -1);
            _anseq_pushStep3Args(seq, 0.855f, _indrv_audio_playEvent, marker, 0x8B, -1);
            _anseq_pushStep3Args(seq, 0.9178f, _indrv_audio_playEvent, marker, 0x8C, -1);
            break;
        case 0x422:
            _anseq_pushStep3Args(seq, 0.8051f, _indrv_audio_playEvent, marker, 0x77, -1);
            break;
        case 0x474:
            {
                s32 i;
            
                for (i = 0; i < 7; i++) {
                    _anseq_pushStep3Args(seq, D_80805288_chintrochar[i], _indrv_audio_playEvent, marker, 0x64, -1);
                }
            }
            break;
        case 0x40C:
            _anseq_pushStep3Args(seq, 0.5316f, _indrv_audio_playEvent, marker, 0xE, -1);
            _anseq_pushStep3Args(seq, 0.02f, _indrv_audio_playEvent, marker, 0xF, -1);
            break;
        case 0x40D:
            {
                s32 i;
            
                for (i = 0; i < 2; i++) {
                    _anseq_pushStep3Args(seq, D_808052A4_chintrochar[i], _indrv_audio_playEvent, marker, 0xE, -1);
                }
            }
            {
                s32 i;
            
                for (i = 0; i < 2; i++) {
                    _anseq_pushStep3Args(seq, D_808052AC_chintrochar[i], _indrv_audio_playEvent, marker, 0xF, -1);
                }
            }
            _anseq_pushStep3Args(seq, 0.17f, _indrv_audio_playEvent, marker, 0x10, -1);
            break;
        case 0x463:
            _anseq_pushStep3Args(seq, 0.5708f, _indrv_audio_playEvent, marker, 0x11, -1);
            break;
        case 0x466:
            _anseq_pushStep3Args(seq, 0.1f, _indrv_audio_playEvent, marker, 0x13, -1);
            _anseq_pushStep3Args(seq, 0.536f, _indrv_audio_playEvent, marker, 0xB0, -1);
            _anseq_pushStep3Args(seq, 0.5727f, _indrv_audio_playEvent, marker, 0xB1, -1);
            _anseq_pushStep3Args(seq, 0.6092f, _indrv_audio_playEvent, marker, 0xB2, -1);
            break;
        case 0x48C:
            _anseq_pushStep3Args(seq, 0.01f, _indrv_audio_playEvent, marker, 0x78, -1);
            _anseq_pushStep3Args(seq, 0.58f, _indrv_audio_playEvent, marker, 0x67, -2);
            _anseq_pushStep3Args(seq, 0.7f, _indrv_audio_playEvent, marker, 0xB0, -2);
            _anseq_pushStep3Args(seq, 0.73f, _indrv_audio_playEvent, marker, 0xB1, -2);
            _anseq_pushStep3Args(seq, 0.76f, _indrv_audio_playEvent, marker, 0xB2, -2);
            break;
        case 0x521:
            _anseq_pushStep3Args(seq, 0.2218f, _indrv_audio_playEvent, marker, 0xAE, -1);
            _anseq_pushStep3Args(seq, 0.3564f, _indrv_audio_playEvent, marker, 0x7D, -1);
            _anseq_pushStep3Args(seq, 0.4507f, _indrv_audio_playEvent, marker, 0xAF, -1);
            _anseq_pushStep3Args(seq, 0.7054f, _indrv_audio_playEvent, marker, 0x7E, -1);
            break;
        case 0x536:
            _anseq_pushStep3Args(seq, 0.0469f, _indrv_audio_playEvent, marker, 0x9F, -1);
            _anseq_pushStep3Args(seq, 0.1034f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.1074f, _indrv_audio_playEvent, marker, 0x9C, -1);
            _anseq_pushStep3Args(seq, 0.2039f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.2079f, _indrv_audio_playEvent, marker, 0x9D, -1);
            _anseq_pushStep3Args(seq, 0.3116f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.3156f, _indrv_audio_playEvent, marker, 0x9E, -1);
            _anseq_pushStep3Args(seq, 0.441f, _indrv_audio_playEvent, marker, 0xA1, -1);
            _anseq_pushStep3Args(seq, 0.445f, _indrv_audio_playEvent, marker, 0x9C, -1);
            _anseq_pushStep3Args(seq, 0.6096f, _indrv_audio_playEvent, marker, 0xA1, -1);
            _anseq_pushStep3Args(seq, 0.6136f, _indrv_audio_playEvent, marker, 0x9D, -1);
            _anseq_pushStep3Args(seq, 0.7606f, _indrv_audio_playEvent, marker, 0xA1, -1);
            _anseq_pushStep3Args(seq, 0.7646f, _indrv_audio_playEvent, marker, 0x9E, -1);
            _anseq_pushStep3Args(seq, 0.9055f, _indrv_audio_playEvent, marker, 0xA2, -1);
            _anseq_pushStep3Args(seq, 0.9095f, _indrv_audio_playEvent, marker, 0x83, -1);
            break;
        case 0xB4:
            _anSeq_PushStep_2Arg(seq, 0.2262f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.7165f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x462:
            _anSeq_PushStep_2Arg(seq, 0.2262f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.7165f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x465:
            {
                s32 i;
            
                for (i = 0; i < 3; i++) {
                    _anseq_pushStep3Args(seq, D_808052B4_chintrochar[i], _indrv_audio_playEvent, marker, 0x17, -1);
                }
            }
            break;
        case 0x467:
            _anseq_pushStep3Args(seq, 0.0423f, _indrv_audio_playEvent, marker, 0x18, -1);
            _anseq_pushStep3Args(seq, 0.174f, _indrv_audio_playEvent, marker, 0x19, -1);
            _anseq_pushStep3Args(seq, 0.2292f, _indrv_audio_playEvent, marker, 0x19, -1);
            break;
        case 0x468:
            _anseq_pushStep3Args(seq, 0.6787f, _indrv_audio_playEvent, marker, 0x1A, -1);
            _anseq_pushStep3Args(seq, 0.9612f, _indrv_audio_playEvent, marker, 0x1B, -1);
            _anseq_pushStep3Args(seq, 0.9668f, _indrv_audio_playEvent, marker, 0x19, -1);
            _anseq_pushStep3Args(seq, 0.98f, _indrv_audio_playEvent, marker, 0x1C, -1);
            break;
        case 0x46A:
            _anseq_pushStep3Args(seq, 0.109f, _indrv_audio_playEvent, marker, 0x1D, -1);
            _anseq_pushStep3Args(seq, 0.2597f, _indrv_audio_playEvent, marker, 0x19, -1);
            _anseq_pushStep3Args(seq, 0.22806f, _indrv_audio_playEvent, marker, 0x19, -1);
            break;
        case 0x470:
            _anseq_pushStep3Args(seq, 0.4592f, _indrv_audio_playEvent, marker, 0x1E, -1);
            break;
        case 0x51F:
            _anseq_pushStep3Args(seq, 0.0588f, _indrv_audio_playEvent, marker, 0x90, -1);
            _anseq_pushStep3Args(seq, 0.063f, _indrv_audio_playEvent, marker, 0x9C, -1);
            _anseq_pushStep3Args(seq, 0.2207f, _indrv_audio_playEvent, marker, 0x90, -1);
            _anseq_pushStep3Args(seq, 0.226f, _indrv_audio_playEvent, marker, 0x9E, -1);
            _anseq_pushStep3Args(seq, 0.3848f, _indrv_audio_playEvent, marker, 0x90, -1);
            _anseq_pushStep3Args(seq, 0.389f, _indrv_audio_playEvent, marker, 0x9D, -1);
            _anseq_pushStep3Args(seq, 0.5445f, _indrv_audio_playEvent, marker, 0x90, -1);
            _anseq_pushStep3Args(seq, 0.5495f, _indrv_audio_playEvent, marker, 0x9C, -1);
            _anseq_pushStep3Args(seq, 0.7007f, _indrv_audio_playEvent, marker, 0x90, -1);
            _anseq_pushStep3Args(seq, 0.7059f, _indrv_audio_playEvent, marker, 0x9D, -1);
            _anseq_pushStep3Args(seq, 0.8867f, _indrv_audio_playEvent, marker, 0x91, -1);
            _anseq_pushStep3Args(seq, 0.8907f, _indrv_audio_playEvent, marker, 0x83, -1);
            break;
        case 0x46B:
            {
                s32 i;
            
                for (i = 0; i < 6; i++) {
                    _anseq_pushStep3Args(seq, D_808052C0_chintrochar[i], _indrv_audio_playEvent, marker, 0x1F, -1);
                }
            }
            break;
        case 0x46C:
            _anseq_pushStep3Args(seq, 0.0384f, _indrv_audio_playEvent, marker, 0x20, -1);
            break;
        case 0x46E:
            _anseq_pushStep3Args(seq, 0.8038f, _indrv_audio_playEvent, marker, 0x21, -1);
            break;
        case 0x513:
            _anseq_pushStep3Args(seq, 0.2147f, _indrv_audio_playEvent, marker, 0x93, -1);
            _anseq_pushStep3Args(seq, 0.8433f, _indrv_audio_playEvent, marker, 0x94, -1);
            break;
        case 0x519:
            _anseq_pushStep3Args(seq, 0.7f, _indrv_audio_playEvent, marker, 0xA6, -1);
            _anseq_pushStep3Args(seq, 0.9152f, _indrv_audio_playEvent, marker, 0x97, -1);
            _anseq_pushStep3Args(seq, 0.9152f, _indrv_audio_playEvent, marker, 0xAA, -1);
            break;
        case 0x511:
            _anseq_pushStep3Args(seq, 0.6686f, _indrv_audio_playEvent, marker, 0x98, -1);
            break;
        case 0x512:
            _anseq_pushStep3Args(seq, 0.8164f, _indrv_audio_playEvent, marker, 0x99, -1);
            _anseq_pushStep3Args(seq, 0.9059f, _indrv_audio_playEvent, marker, 0x99, -1);
            _anseq_pushStep3Args(seq, 0.9972f, _indrv_audio_playEvent, marker, 0x99, -1);
            _anseq_pushStep3Args(seq, 0.1483f, _indrv_audio_playEvent, marker, 0x99, -1);
            _anseq_pushStep3Args(seq, 0.2543f, _indrv_audio_playEvent, marker, 0x99, -1);
            break;
        case 0x4B0:
            _anSeq_PushStep_2Arg(seq, 0.0556f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.5594f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x3AB:
            _anseq_pushStep3Args(seq, 0.1312f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.1602f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2172f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2306f, _indrv_audio_playEvent, marker, 0x5B, -1);
            _anseq_pushStep3Args(seq, 0.2512f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2578f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2725f, _indrv_audio_playEvent, marker, 0x5B, -1);
            _anseq_pushStep3Args(seq, 0.2827f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2913f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2948f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.3109f, _indrv_audio_playEvent, marker, 0x5B, -1);
            _anseq_pushStep3Args(seq, 0.3176f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.3433f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.3539f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.378f, _indrv_audio_playEvent, marker, 0x5B, -1);
            _anseq_pushStep3Args(seq, 0.4003f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.4154f, _indrv_audio_playEvent, marker, 0x22, -1);
            break;
        case 0x410:
            _anseq_pushStep3Args(seq, 0.2456f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2613f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2664f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2777f, _indrv_audio_playEvent, marker, 0x5B, -1);
            _anseq_pushStep3Args(seq, 0.2883f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.2965f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.3141f, _indrv_audio_playEvent, marker, 0x5B, -1);
            _anseq_pushStep3Args(seq, 0.348f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.3668f, _indrv_audio_playEvent, marker, 0x5B, -1);
            _anseq_pushStep3Args(seq, 0.3908f, _indrv_audio_playEvent, marker, 0x22, -1);
            _anseq_pushStep3Args(seq, 0.4052f, _indrv_audio_playEvent, marker, 0x22, -1);
            break;
        case 0x40F:
            _anseq_pushStep3Args(seq, 0.6331f, _indrv_audio_playEvent, marker, 0x27, -1);
            _anseq_pushStep3Args(seq, 0.6818f, _indrv_audio_playEvent, marker, 0x27, -1);
            _anseq_pushStep3Args(seq, 0.7217f, _indrv_audio_playEvent, marker, 0x27, -1);
            _anseq_pushStep3Args(seq, 0.7217f, _indrv_audio_playEvent, marker, 0x27, -1);
            break;
        case 0x411:
            _anseq_pushStep3Args(seq, 0.6963f, _indrv_audio_playEvent, marker, 0x29, -1);
            _anseq_pushStep3Args(seq, 0.99f, _indrv_audio_playEvent, marker, 0x2B, -1);
            break;
        case 0x447:
            _anseq_pushStep3Args(seq, 0.0f, _indrv_audio_playEvent, marker, 0x2C, -1);
            _anseq_pushStep3Args(seq, 0.35f, _indrv_audio_playEvent, marker, 0x2D, -1);
            _anseq_pushStep3Args(seq, 0.4363f, _indrv_audio_playEvent, marker, 0x2E, -1);
            _anseq_pushStep3Args(seq, 0.7912f, _indrv_audio_playEvent, marker, 0x30, -1);
            break;
        case 0x414:
            _anSeq_PushStep_2Arg(seq, 0.6171f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.0604f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x415:
            _anSeq_PushStep_2Arg(seq, 0.6171f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.0604f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x417:
            _anseq_pushStep3Args(seq, 0.2363f, _indrv_audio_playEvent, marker, 0x35, -1);
            _anseq_pushStep3Args(seq, 0.2363f, _indrv_audio_playEvent, marker, 0x5C, -1);
            break;
        case 0x418:
            _anseq_pushStep3Args(seq, 0.7346f, _indrv_audio_playEvent, marker, 0x36, -1);
            break;
        case 0x41C:
            _anseq_pushStep3Args(seq, 0.65f, _indrv_audio_playEvent, marker, 0x37, -1);
            break;
        case 0x421:
            _anseq_pushStep3Args(seq, 0.0f, _indrv_audio_playEvent, marker, 0x38, -1);
            break;
        case 0x425:
            _anseq_pushStep3Args(seq, 0.0976f, _indrv_audio_playEvent, marker, 0x39, -1);
            break;
        case 0x457:
            _anseq_pushStep3Args(seq, 0.5518f, _indrv_audio_playEvent, marker, 0x3A, -1);
            _anseq_pushStep3Args(seq, 0.6288f, _indrv_audio_playEvent, marker, 0x3A, -1);
            _anseq_pushStep3Args(seq, 0.7087f, _indrv_audio_playEvent, marker, 0x3A, -1);
            _anseq_pushStep3Args(seq, 0.9147f, _indrv_audio_playEvent, marker, 0x3C, -1);
            break;
        case 0x45A:
            _anseq_pushStep3Args(seq, 0.3607f, _indrv_audio_playEvent, marker, 0x3B, -1);
            _anseq_pushStep3Args(seq, 0.6853f, _indrv_audio_playEvent, marker, 0x3D, -1);
            _anseq_pushStep3Args(seq, 0.7503f, _indrv_audio_playEvent, marker, 0x3D, -1);
            _anseq_pushStep3Args(seq, 0.805f, _indrv_audio_playEvent, marker, 0x3D, -1);
            break;
        case 0x45E:
            _anseq_pushStep3Args(seq, 0.3607f, _indrv_audio_playEvent, marker, 0x3B, -1);
            _anseq_pushStep3Args(seq, 0.6853f, _indrv_audio_playEvent, marker, 0x3D, -1);
            _anseq_pushStep3Args(seq, 0.7503f, _indrv_audio_playEvent, marker, 0x3D, -1);
            _anseq_pushStep3Args(seq, 0.805f, _indrv_audio_playEvent, marker, 0x3D, -1);
            break;
        case 0x50E:
            _anseq_pushStep3Args(seq, 0.3607f, _indrv_audio_playEvent, marker, 0x3B, -1);
            _anseq_pushStep3Args(seq, 0.6853f, _indrv_audio_playEvent, marker, 0x3D, -1);
            _anseq_pushStep3Args(seq, 0.7503f, _indrv_audio_playEvent, marker, 0x3D, -1);
            _anseq_pushStep3Args(seq, 0.805f, _indrv_audio_playEvent, marker, 0x3D, -1);
            break;
        case 0x4F1:
            _anseq_pushStep3Args(seq, 0.2404f, _indrv_audio_playEvent, marker, 0x82, -1);
            break;
        case 0x41A:
            _anSeq_PushStep_2Arg(seq, 0.4917f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.9823f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x41E:
            _anseq_pushStep3Args(seq, 0.0435f, _indrv_audio_playEvent, marker, 0x40, -1);
            _anseq_pushStep3Args(seq, 0.3748f, _indrv_audio_playEvent, marker, 0x41, -1);
            break;
        case 0x420:
            _anseq_pushStep3Args(seq, 0.1112f, _indrv_audio_playEvent, marker, 0x42, -1);
            break;
        case 0x45B:
            _anseq_pushStep3Args(seq, 0.0f, _indrv_audio_playEvent, marker, 0x45, -1);
            break;
        case 0x45C:
            _anseq_pushStep3Args(seq, 0.3423f, _indrv_audio_playEvent, marker, 0x46, -1);
            _anseq_pushStep3Args(seq, 0.6316f, _indrv_audio_playEvent, marker, 0x47, -1);
            _anseq_pushStep3Args(seq, 0.9195f, _indrv_audio_playEvent, marker, 0x47, -1);
            break;
        case 0x501:
            _anseq_setCurrentSequenceFlag(seq, 1);
            _anseq_pushStep3Args(seq, 0.7473f, _indrv_audio_playEvent, marker, 0x80, -1);
            break;
        case 0x446:
            _anseq_pushStep3Args(seq, 0.3201f, _indrv_audio_playEvent, marker, 0x48, -1);
            _anseq_pushStep3Args(seq, 0.661f, _indrv_audio_playEvent, marker, 0x48, -1);
            break;
        case 0x44F:
            _anSeq_PushStep_2Arg(seq, 0.0f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.5f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x450:
            _anseq_pushStep3Args(seq, 0.7324f, _indrv_audio_playEvent, marker, 0x4C, -1);
            {
                s32 i;
            
                for (i = 0; i < 4; i++) {
                    _anSeq_PushStep_2Arg(seq, D_808052D8_chintrochar[i], _inantab_entrypoint_2, marker, 0);
                }
            }
            {
                s32 i;
            
                for (i = 0; i < 4; i++) {
                    _anSeq_PushStep_2Arg(seq, D_808052E8_chintrochar[i], _inantab_entrypoint_2, marker, 1);
                }
            }
            break;
        case 0x451:
            _anseq_pushStep3Args(seq, 0.0352f, _indrv_audio_playEvent, marker, 0x4D, -1);
            _anseq_pushStep3Args(seq, 0.0623f, _indrv_audio_playEvent, marker, 0x4E, -1);
            _anseq_pushStep3Args(seq, 0.0623f, _indrv_audio_playEvent, marker, 0x4F, -1);
            _anseq_pushStep3Args(seq, 0.4408f, _indrv_audio_playEvent, marker, 0x52, -1);
            break;
        case 0x492:
            _anseq_pushStep3Args(seq, 0.6206f, _indrv_audio_playEvent, marker, 0x53, -1);
            _anseq_pushStep3Args(seq, 0.6861f, _indrv_audio_playEvent, marker, 0x53, -1);
            _anseq_pushStep3Args(seq, 0.7631f, _indrv_audio_playEvent, marker, 0x53, -1);
            _anseq_pushStep3Args(seq, 0.9322f, _indrv_audio_playEvent, marker, 0x55, -1);
            break;
        case 0x4FC:
            _anseq_pushStep3Args(seq, 0.3064f, _indrv_audio_playEvent, marker, 0x79, -1);
            break;
        case 0x4FE:
            _anseq_pushStep3Args(seq, 0.2319f, _indrv_audio_playEvent, marker, 0x7A, -1);
            break;
        case 0x500:
            _anseq_setCurrentSequenceFlag(seq, 1);
            _anseq_pushStep3Args(seq, 0.3456f, _indrv_audio_playEvent, marker, 0x7B, -1);
            break;
        case 0x190:
            _anseq_pushStep3Args(seq, 0.55f, _indrv_audio_playEvent, marker, 0x66, -1);
            break;
        case 0x1E6:
            _anSeq_PushStep_2Arg(seq, 0.0f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.5f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x1E9:
            _anseq_pushStep3Args(seq, 0.1f, _indrv_audio_playEvent, marker, 0x65, -1);
            break;
        case 0x45F:
            _anSeq_PushStep_2Arg(seq, 0.401f, _inantab_entrypoint_2, marker, 0);
            _anSeq_PushStep_2Arg(seq, 0.8978f, _inantab_entrypoint_2, marker, 1);
            break;
        case 0x460:
            _anseq_pushStep3Args(seq, 0.7838f, _indrv_audio_playEvent, marker, 0x59, -1);
            _anseq_pushStep3Args(seq, 0.8626f, _indrv_audio_playEvent, marker, 0x5A, -1);
            break;
        case 0x538:
            _anseq_pushStep3Args(seq, 0.0567f, _indrv_audio_playEvent, marker, 0xA7, -1);
            _anseq_pushStep3Args(seq, 0.0567f, _indrv_audio_playEvent, marker, 0x9D, -1);
            _anseq_pushStep3Args(seq, 0.2458f, _indrv_audio_playEvent, marker, 0xA8, -1);
            _anseq_pushStep3Args(seq, 0.2458f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.2458f, _indrv_audio_playEvent, marker, 0x9C, -1);
            _anseq_pushStep3Args(seq, 0.3446f, _indrv_audio_playEvent, marker, 0xA8, -1);
            _anseq_pushStep3Args(seq, 0.3446f, _indrv_audio_playEvent, marker, 0x9E, -1);
            _anseq_pushStep3Args(seq, 0.3446f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.4654f, _indrv_audio_playEvent, marker, 0xA8, -1);
            _anseq_pushStep3Args(seq, 0.4654f, _indrv_audio_playEvent, marker, 0x9C, -1);
            _anseq_pushStep3Args(seq, 0.4654f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.5848f, _indrv_audio_playEvent, marker, 0xA8, -1);
            _anseq_pushStep3Args(seq, 0.5848f, _indrv_audio_playEvent, marker, 0x9D, -1);
            _anseq_pushStep3Args(seq, 0.5848f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.6758f, _indrv_audio_playEvent, marker, 0xA8, -1);
            _anseq_pushStep3Args(seq, 0.6758f, _indrv_audio_playEvent, marker, 0x9E, -1);
            _anseq_pushStep3Args(seq, 0.6758f, _indrv_audio_playEvent, marker, 0xA0, -1);
            _anseq_pushStep3Args(seq, 0.8244f, _indrv_audio_playEvent, marker, 0xA9, -1);
            _anseq_pushStep3Args(seq, 0.8244f, _indrv_audio_playEvent, marker, 0x9C, -1);
            _anseq_pushStep3Args(seq, 0.8244f, _indrv_audio_playEvent, marker, 0xA2, -1);
            break;
        case 0x523:
            _anseq_pushStep3Args(seq, 0.5449f, _indrv_audio_playEvent, marker, 0x78, -1);
            break;
        case 0x4DC:
            _anseq_pushStep3Args(seq, 0.01f, _indrv_audio_playEvent, marker, 0xA2, -1);
            _anseq_pushStep3Args(seq, 0.31f, _indrv_audio_playEvent, marker, 0x83, -2);
            break;
        case 0x4EC:
            _anseq_pushStep3Args(seq, 0.0459f, _indrv_audio_playEvent, marker, 0x84, -1);
            _anseq_pushStep3Args(seq, 0.8119f, _indrv_audio_playEvent, marker, 0x85, -1);
            _anseq_pushStep3Args(seq, 0.8661f, _indrv_audio_playEvent, marker, 0x85, -1);
            break;
        case 0x4ED:
            _anseq_pushStep3Args(seq, 0.7114f, _indrv_audio_playEvent, marker, 0x86, -1);
            break;
        case 0x502:
            _anseq_pushStep3Args(seq, 0.2169f, _indrv_audio_playEvent, marker, 0x8D, -1);
            _anseq_pushStep3Args(seq, 0.5548f, _indrv_audio_playEvent, marker, 0x8F, -1);
            break;
        case 0x533:
            _anseq_pushStep3Args(seq, 0.0621f, _indrv_audio_playEvent, marker, 0xA3, -1);
            _anseq_pushStep3Args(seq, 0.1569f, _indrv_audio_playEvent, marker, 0xA4, -1);
            _anseq_pushStep3Args(seq, 0.5547f, _indrv_audio_playEvent, marker, 0xA4, -1);
            _anseq_pushStep3Args(seq, 0.91f, _indrv_audio_playEvent, marker, 0xA5, -4);
            _anseq_pushStep3Args(seq, 0.91f, _indrv_audio_playEvent, marker, 0xAB, -4);
            break;
        case 0x535:
            _anseq_pushStep3Args(seq, 0.65f, _indrv_audio_playEvent, marker, 0xA5, -1);
            _anseq_pushStep3Args(seq, 0.65f, _indrv_audio_playEvent, marker, 0xAB, -1);
            break;
        case 0x50A:
            _anseq_pushStep3Args(seq, 0.1049f, _indrv_audio_playEvent, marker, 0x9B, -1);
            _anseq_pushStep3Args(seq, 0.2766f, _indrv_audio_playEvent, marker, 0x9B, -1);
            _anseq_pushStep3Args(seq, 0.4496f, _indrv_audio_playEvent, marker, 0x9B, -1);
            break;
        case 0x53B:
            _anseq_pushStep3Args(seq, 0.1744f, _indrv_audio_playEvent, marker, 0xAC, -1);
            _anseq_pushStep3Args(seq, 0.6107f, _indrv_audio_playEvent, marker, 0xAC, -1);
            break;
        case 0x540:
            _anseq_pushStep3Args(seq, 0.66f, _indrv_audio_playEvent, marker, 0xB3, -1);
            break;
        case 0x541:
            _anseq_pushStep3Args(seq, 0.1273f, _indrv_audio_playEvent, marker, 0xB4, -1);
            _anseq_pushStep3Args(seq, 0.2008f, _indrv_audio_playEvent, marker, 0xB4, -1);
            _anseq_pushStep3Args(seq, 0.2438f, _indrv_audio_playEvent, marker, 0xB4, -1);
            break;
        // no steps for these; 0x39D-0x39E and 0x493-0x497 are guesses, they only set the size of the jump tables
        case 0xB3:
        case 0x1E7:
        case 0x408:
        case 0x445:
        case 0x4DB:
        case 0x39D:
        case 0x39E:
        case 0x493:
        case 0x494:
        case 0x495:
        case 0x496:
        case 0x497:
            break;
    }
}

void chintrochar_updateFloorType(Actor* arg0, Struct_chintrochar_mem* arg1)
{
	f32 sp3C[3];
	f32 sp30[3];
	f32 sp24[3];
	s32* temp_v0;

	ml_vec3f_copy(sp30, arg0->position);
	ml_vec3f_copy(sp3C, arg0->position);
	sp30[1] -= 100.0f;
	sp3C[1] += 100.0f;
	temp_v0 = collision_findLineHit(sp3C, sp30, sp24, arg0->unk14);
	if (temp_v0 != 0)
	{
		arg1->unkCC = floor_getSurfaceType(temp_v0[2]);
	}
}

void chintrochar_playFootstep(Actor* arg0, s32 arg1) {
	Struct_chintrochar_mem* sp34;
	s32 sp30;
	f32 sp2C;
	s32 sp28;
	s32 var_a1;

	sp34 = actor_getAdditionalMem(arg0, 2U);
	chintrochar_updateFloorType(arg0, sp34);
	if (arg1 == 0)
	{
		var_a1 = 0;
	}
	else
	{
		var_a1 = 1;
	}
	if (_fxstep_findSound(sp34->unkCC, var_a1, &sp30, &sp28, &sp2C) != 0)
	{
		sfxsource_setSoundListPitch(sp2C);
		sfxsource_setSoundListVolume(sp28);
		sfxsource_setSoundId(sp30);
		sfxsource_playPooled(2, arg0->unk70_0, arg0->position, (s32 *)D_808052F8_chintrochar);
	}
}

void chintrochar_update(Actor *actor) {
    Struct_chintrochar_mem *mem;
    s16 *seq;
    s32 flags;
    s32 i;
    s32 animIndex;
    f32 sp40[3];
    f32 sp34[3];

    mem = actor_getAdditionalMem(actor, 2);
    seq = _anseq_getSequencePointer(mem->unkC0);
    flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk10;
    actor_advancePathWithoutCollision(actor);
    if (flags & 0x100) {
        actor->rotation[0] = 0.0f;
    }
    if (flags & 0x10000) {
        chintrochar_updateScarf(actor);
    }
    if (flags & 0x20000) {
        for (i = 0; i < 2; i++) {
            chintrochar_updateLinkedPosition(actor, actorList_getFromMarker(mem->unk104[i]), i);
        }
    }
    animIndex = actor_getAnimIndex(actor);
    if (animIndex != mem->unkC8) {
        mem->unkC8 = animIndex;
        chintrochar_setAnimationSequence(actor, animIndex);
    }
    _anseq_update(seq, actor_getAnimCtrl(actor));
    if (mem->unkC2 != 0) {
        _chblink_update(mem->unkC2);
    }
    if (mem->unkC4 != 0) {
        _chblink_update(mem->unkC4);
    }
    _chanim_updateSequence(actor);
    if (flags & 0x80000) {
        _chanim_setFlag(actor->marker, 0xD, flag_getValue(FLAG0_00D_UNK));
    }
    if (flags & 0x40) {
        if (flags & 0x40000) {
            camera_getPositionRotation(activePlayer_getCameraIndex(), (s32)sp40, (s32)sp34);
            _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, (u32)sp40);
        } else {
            _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
        }
    }
    if (mem->unkC6 != 0) {
        _suexpression_update(heap_getHandlePointer(mem->unkC6), actor->marker, 0);
    }
    if (_subaddiefade_getAlpha(actor) == 0) {
        actor->unk64_16 = FALSE;
    } else {
        actor->unk64_16 = actor->unk64_19;
    }
    if (D_80804790_chintrochar[actor->unk74_7 + -0x32].unk1C > 0.0f) {
        _chbadshad_updateShadow(actor, actor->position, D_80804790_chintrochar[actor->unk74_7 + -0x32].unk1C);
    }
}

void chintrochar_updateBoneRotations(Actor *actor, s32 arg1) {
    Struct_chintrochar_mem *mem;
    Unkfunc_800E0960_1 *model;
    Struct_chintrochar_mem *mem2;
    s32 i;

    mem = actor_getAdditionalMem(actor, 2);
    if (mem->unkC6 != 0) {
        _suexpression_applyJointRotation(heap_getHandlePointer(mem->unkC6), actor);
    }
    if (D_80804790_chintrochar[actor->unk74_7 + -0x32].unk10 & 0x10000) {
        model = actor_getBoneOverrides(actor->marker, 6);
        if (model != NULL) {
            mem2 = actor_getAdditionalMem(actor, 2);
            for (i = 0; i < 3; i++) {
                boneList_addRotation(model, D_80805308_chintrochar[i], -1.0f, mem2->unkD0[0], 0.0f, 0.0f);
            }
            for (i = 0; i < 3; i++) {
                boneList_addRotation(model, D_80805310_chintrochar[i], -1.0f, mem2->unkD0[1], 0.0f, 0.0f);
            }
        }
    }
}

void chintrochar_draw(Actor *actor) {
    Struct_chintrochar_mem *sp24;
    s32 sp20;

    sp24 = actor_getAdditionalMem(actor, 2);
    sp20 = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk10;
    actor_lockModelAsset(actor);
    _chanim_updateAppendageVisibility(actor);
    if (sp24->unkC2 != 0) {
        _chblink_updateVisibility(sp24->unkC2);
    }
    if (sp24->unkC4 != 0) {
        _chblink_updateVisibility(sp24->unkC4);
    }
    actor_preDraw(actor);
    if (sp24->unkC6 != 0) {
        _suexpression_drawMorph(heap_getHandlePointer(sp24->unkC6), actor);
    }
    if (sp20 & 0x10) {
        func_800DF830(2);
    } else if (sp20 & 8) {
        func_800DF830(0);
    } else if (sp20 & 0x20) {
        func_800DF830(3);
    }
    actor_unlockModelAsset(actor);
}

void chintrochar_drawText(Actor *actor, GraphicsBuffers *arg1) {
    Struct_chintrochar_mem *mem = actor_getAdditionalMem(actor, 2);
    Struct_chintrochar_mem *text;

    graphics_resetTextParams();
    graphics_setTextAlpha(_subaddiefade_getAlpha(actor));
    graphics_setTextFont(0);
    graphics_setProportionalText(1);
    graphics_startTextDraw(arg1);
    switch (actor->unk74_7 - 0x32) {
        case 0xC:
            graphics_drawStringHorizCentered(arg1, 0xB6, (text = *(Struct_chintrochar_mem **)&mem)->unk0);
            graphics_drawStringHorizCentered(arg1, 0xC2, text->unk40);
            break;
        case 3:
            graphics_drawStringHorizCentered(arg1, 0xB6, (text = *(Struct_chintrochar_mem **)&mem)->unk0);
            graphics_drawStringHorizCentered(arg1, 0xC2, text->unk40);
            graphics_drawStringHorizCentered(arg1, 0xCE, text->unk80);
            break;
    }
    graphics_stopTextDraw(arg1);
}

void chintrochar_drawModel(Actor* arg0, GraphicsBuffers* arg1)
{
	s32 sp74;
	sp74 = D_80804790_chintrochar[arg0->unk74_7 + -0x32].unk10;
	if (sp74 & 2)
	{
		if (sp74 & 0x8000)
		{
			f32 sp68[3];
			f32 sp60[2] = D_80805318_chintrochar;
			switch ((arg0->unk74_7) - 0x32)
			{
			case 3:
			case 4:
				sp60[1] -= 20.0f;
			}
			if (!(sp74 & 4))
			{
				if (arg0->rotation[1] != 0)
				{
					ml_vec3f_assign_value(sp68, 0.0f, arg0->rotation[1], 0.0f);
					modelRender_setExtraRotation(sp68);
				}
			}
			modelRender_setPreDrawCallback(actor_sendOnscreenEvent, arg0);
			modelRender_drawOnScreen(arg1, sp60, 0.0f, arg0->scale * 0.35f, 0U, 1U, actor_setSecondaryModel(arg0->marker));
		}
		else
		{
			f32 sp54[3];
			f32 sp48[3];
			f32 sp3C[3];
			coords_setView(sp54, sp48);
			ml_rotateOffsetByRotation(sp3C, sp48, 0, 0, -1000.0f);
			ml_vec3f_add(sp3C, sp54);
			modelRender_setPreDrawCallback(actor_sendOnscreenEvent, arg0);
			if (sp74 & 4)
			{
				modelRender_drawModel(sp3C, sp48, arg0->scale, NULL, marker_loadModel(arg0->marker));
			}
			else
			{
				modelRender_drawModel(sp3C, arg0->rotation, arg0->scale, NULL, marker_loadModel(arg0->marker));
			}
		}
	}
	else
	{
		if (arg0->unk94_30)
		{
			modelRender_setVisibilityCheck(0);
		}
		else
		{
			actor_setRenderSettings(arg0);
		}
		if (sp74 & 0x200)
		{
			modelRender_setDrawDistanceScale(D_80804790_chintrochar[arg0->unk74_7 + -0x32].unk18);
		}
		modelRender_setPreDrawCallback(actor_sendOnscreenEvent, arg0);
		modelRender_drawModel(arg0->position, arg0->rotation, arg0->scale, NULL, marker_loadModel(arg0->marker));
	}
	if (sp74 & 0x1000)
	{
		chintrochar_drawText(arg0, arg1);
	}
}

s32 chintrochar_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chintrochar_mem *mem;
    Actor *child;
    s32 i;
    s32 flags;
    void *unused = &arg2;

    switch (arg1) {
    case 0x29:
        chintrochar_newModelResources(actor);
        break;
    case 0x9C:
        chintrochar_updateBoneRotations(actor, arg2);
        break;
    case 0x1F:
        chintrochar_draw(actor);
        break;
    case 0x5A:
        if (arg2 == 0 || arg2 == 1) {
            chintrochar_playFootstep(actor, arg2);
        }
        break;
    case 0x3D:
        flags = D_80804790_chintrochar[actor->unk74_7 + -0x32].unk10;
        if (flags & 0x20000) {
            mem = actor_getAdditionalMem(actor, 2);
            for (i = 0; i < 2; i++) {
                child = func_80108528(0x50A, actor->position, 0xA, &actor);
                mem->unk104[i] = child->marker;
                func_80103110(child, 1);
                actor_setScale(child, 1.5f);
            }
        }
        break;
    default:
        return 0;
    }
    return 1;
}

ActorData* gctransitionDll_getActorData()
{
    return &D_8080532C_chintrochar;
}

void chintrochar_initTextureScroll(Actor* arg0)
{
	Struct_chintrochar_mem* temp_v0;
	s32 var_v1;

	temp_v0 = actor_getAdditionalMem(arg0, 2U);
	for (var_v1 = 0; var_v1 < 2; var_v1++)
	{
		temp_v0->unkD0[var_v1] = 0.0f;
	}
	ml_vec3f_copy(temp_v0->unkF4, arg0->position);
	ml_vec3f_copy(temp_v0->unkE4, arg0->position);
	temp_v0->unk100 = (f32)arg0->rotation[1];
	temp_v0->unkF0 = (f32)arg0->rotation[1];
}

void chintrochar_updateLinkedPosition(Actor* arg0, Actor* arg1, s32 arg2)
{
	if (arg0->unk7C_12)
	{
		refPoints_getPosition(arg0->marker->unk4, D_80805374_chintrochar[arg2], arg1->position);
	}
	actor_updateMarkerTransform(arg1);
}

void chintrochar_updateScarf(Actor *actor) {
    Struct_chintrochar_mem *mem;
    f32 sp28[3];

    mem = actor_getAdditionalMem(actor, 2);
    if (actor->unk7C_12) {
        refPoints_getPosition(actor->marker->unk4, 7, mem->unkE4);
        refPoints_getPosition(actor->marker->unk4, 8, sp28);
        mem->unkF0 = ml_getYawBetween(sp28, mem->unkF4);
    }
    chintrochar_updateTextureScroll(actor, 0, -1.0f, D_80805388_chintrochar);
    chintrochar_updateTextureScroll(actor, 1, 1.0f, D_8080537C_chintrochar);
    chintrochar_registerTextureCallbacks(actor);
    ml_vec3f_copy(mem->unkF4, mem->unkE4);
    mem->unk100 = mem->unkF0;
}

void chintrochar_updateTextureScroll(Actor *actor, s32 arg1, f32 arg2, f32 *arg3) {
    Struct_chintrochar_mem *mem;
    f32 delta;
    f32 sp54[3];
    f32 sp48[3];
    f32 distance;
    f32 direction;
    s32 scroll;
    s32 pad[2];

    mem = actor_getAdditionalMem(actor, 2);
    delta = time_getDelta();
    ml_vec3f_rotate_yaw(sp54, arg3, mem->unkF0);
    ml_vec3f_add(sp54, mem->unkE4);
    ml_vec3f_rotate_yaw(sp48, arg3, mem->unk100);
    ml_vec3f_add(sp48, mem->unkF4);
    distance = ml_vec3f_distance(sp54, sp48);
    if (ml_vec3f_is_equal(actor->position, mem->unkF4)) {
        direction = ((ml_balancedNormalizeAngle_diff_f(mem->unk100, mem->unkF0) <= 0.0f) ? 1.0f : -1.0f) * arg2;
    } else {
        direction = 1.0f;
    }
    mem->unkD8[arg1] += distance * 12.0f * direction * 64.0f * delta;
    scroll = mem->unkD8[arg1];
    if (scroll >= 0x2000) {
        mem->unkD8[arg1] -= 8192.0f;
    } else if (scroll < 0) {
        mem->unkD8[arg1] += 8192.0f;
    }
    mem->unkE0[arg1] = mem->unkD8[arg1];
    mem->unkD0[arg1] += distance * 0.013333334f * direction * 57.29578f;
}

void chintrochar_registerTextureCallbacks(Actor* arg0)
{
	s32 sp1C;
	sp1C = actor_getGlidOwner();
	if (sp1C != 0)
	{
		_glid_applyRangeCallbacks(sp1C, 1, _chintrochar_scrollTexture, arg0->marker);
		_glid_applyRangeCallbacks(sp1C, 2, _chintrochar_scrollTexture, arg0->marker);
	}
}

void chintrochar_scrollTexture(s32 arg0, Vtx *arg1, Vtx *arg2, s32 arg3, ActorMarker *arg4) {
    Struct_chintrochar_mem *mem;
    Vtx *end;
    s16 scroll;

    mem = actor_getAdditionalMem(actorList_getFromMarker(arg4), 2);
    switch (arg0) {
        case 1:
            scroll = mem->unkE0[0];
            for (end = arg1 + arg3; arg1 < end; arg1++, arg2++) {
                arg2->v.tc[1] = arg1->v.tc[1] + scroll;
            }
            break;
        case 2:
            scroll = mem->unkE0[1];
            for (end = arg1 + arg3; arg1 < end; arg1++, arg2++) {
                arg2->v.tc[1] = arg1->v.tc[1] + scroll;
            }
            break;
    }
}
