#include "common.h"

#include "core2/anctrl.h"

typedef struct Struct_1EE73D0_DD20 Struct_1EE73D0_DD20;
Struct_1EE73D0_DD20 *func_80104148(s32);
void *actor_newAnimCtrl(s16 *);
s16 animMtxList_newId(void);
void actor_freeAnimCtrlByIndex(s16 *);
void animMtxList_freeById(s16);
void vtxList_markBuffersForFree(s16);

struct Struct_1EE73D0_DD20 {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    s32 unkC;
    Mtx *unk10;
};

typedef struct {
    f32 unk0;
    u32 unk4_18 : 14;
    u32 unk4_16 : 2;
    u32 unk4_0 : 16;
} Struct_80124740;

extern Struct_80124740 D_80124740[];
f32 rand_f(void);
int rand_percentChance(f32);

void actor_setAnimation(AnimCtrl *arg0, s32 arg1) {
    s32 flags = D_80124740[arg1].unk4_0;

    anctrl_reset(arg0);
    anctrl_setIndex(arg0, D_80124740[arg1].unk4_18);
    anctrl_setDuration(arg0, D_80124740[arg1].unk0);
    if (flags & 1) {
        anctrl_setPlaybackType(arg0, 2);
        anctrl_setTransitionMode(arg0, (flags & 0x100) ? 0 : 1);
    }
    if (flags & 2) {
        anctrl_setPlaybackType(arg0, 1);
    }
    if (flags & 4) {
        anctrl_setPlaybackType(arg0, 3);
    }
    if (flags & 8) {
        anctrl_setDirection(arg0, 1);
    }
    if (flags & 0x10) {
        anctrl_setDirection(arg0, 0);
    }
    if (flags & 0x800) {
        anctrl_setDirection(arg0, rand_percentChance(0.5f) ? 1 : 0);
    }
    if (flags & 0x40) {
        anctrl_setAnimTimer(arg0, 0.0f);
    }
    if (flags & 0x80) {
        anctrl_setAnimTimer(arg0, 0.999f);
    }
    if (flags & 0x400) {
        anctrl_setAnimTimer(arg0, rand_f());
    }
    anctrl_start(arg0);
}

void actor_startAnimation(s32 arg0) {
    Struct_1EE73D0_DD20 *entry = func_80104148(arg0);
    if (entry->unk4 == 0) {
        AnimCtrl *anctrl = actor_newAnimCtrl(&entry->unk2);
        actor_setAnimation(anctrl, arg0);
        entry->unk0 = animMtxList_newId();
    }
    entry->unk4++;
}

void actor_stopAnimation(s32 arg0) {
    s16 value;
    Struct_1EE73D0_DD20 *entry = func_80104148(arg0);
    if (entry->unk4 > 0) {
        entry->unk4--;
        if (entry->unk4 == 0) {
            actor_freeAnimCtrlByIndex(&entry->unk2);
            animMtxList_freeById(entry->unk0);
            value = entry->unk8;
            entry->unk0 = 0;
            if (value != 0) {
                vtxList_markBuffersForFree(value);
                entry->unk8 = 0;
            }
        }
    }
}

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
} Struct_1EE73D0_DD20_arg2;

AnimCtrl *actor_getAnimCtrlByIndex(s16);
void actor_preDraw(Actor *);
s32 modelbin_getSkeleton(Struct_1EE73D0_DD20_arg2 *);
void anim_buildModelMatrices(s16, s32, Animation *);
GraphicsBuffers *graphics_getGraphicsBuffer(void);
s32 animMtxList_getFromId(s16);
void animMtxList_toFixed(s32, Mtx **);
void modelRender_setAnimMtxList(s32);
void modelRender_setVertexList(s32);
void modelRender_setFixedBoneMatrices(Mtx *);
s16 vtxList_createBuffers(Struct_1EE73D0_DD20_arg2 *, s32, s32, s32, s32, s32);
s32 vtxList_getVertexBuffer(s16, u8);

void actor_updateAnimation(Actor *actor, s32 arg1, Struct_1EE73D0_DD20_arg2 *arg2) {
    Struct_1EE73D0_DD20 *temp_s0 = func_80104148(arg1);
    AnimCtrl *anctrl;
    GraphicsBuffers *buffers;


    actor_preDraw(actor);
    if (actor->unk74_27) {
        anctrl = actor_getAnimCtrlByIndex(temp_s0->unk2);
        if (anctrl != NULL && temp_s0->unk0 != 0) {
            if (temp_s0->unk5 == 0) {
                anctrl_updateAnimation(anctrl);

                anim_buildModelMatrices(temp_s0->unk0, modelbin_getSkeleton(arg2), anctrl_getAnimation(anctrl));
                if (D_80124740[arg1].unk4_16 == 2) {
                    buffers = graphics_getGraphicsBuffer();
                    temp_s0->unk10 = buffers->mtx + 1;
                    animMtxList_toFixed(animMtxList_getFromId(temp_s0->unk0), &buffers->mtx);
                }
            }

            modelRender_setAnimMtxList(animMtxList_getFromId(temp_s0->unk0));
            switch (D_80124740[arg1].unk4_16) {
                case 1:
                    if (temp_s0->unk8 == 0) {
                        temp_s0->unk8 = vtxList_createBuffers(arg2, actor->marker->unk14, 2, 0, actor->marker->unk16, 0);
                        temp_s0->unkC = arg2->unk28;
                    }
                    modelRender_setVertexList(vtxList_getVertexBuffer(temp_s0->unk8, temp_s0->unk6));
                    if (temp_s0->unk5 != 0) { arg2->unk28 = 0; } else { arg2->unk28 = temp_s0->unkC; }
                    break;
                case 2:
                    modelRender_setFixedBoneMatrices(temp_s0->unk10);
                    break;
            }
        }
        temp_s0->unk5 = 1;
    }
}


typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    s8 unk5;
    u8 pad6[0x2];
    s16 unk8;
} Struct_1EE73D0_temp_v0;

void actor_resetAnimationFlags(void) {
    s32 var_s0;
    Struct_1EE73D0_temp_v0 *temp_v0;

    var_s0 = 0;
    do {
        temp_v0 = func_80104148(var_s0);
        var_s0 += 1;
        temp_v0->unk5 = 0;
    } while (var_s0 != 0xB);
}


void actor_updateAnimations(void) {
    s32 var_s0;
    Struct_1EE73D0_temp_v0 *temp_v0;

    var_s0 = 0;
    do {
        temp_v0 = func_80104148(var_s0);
        if (temp_v0->unk2 != 0) {
            anctrl_update(actor_getAnimCtrlByIndex(temp_v0->unk2));
        }
        var_s0 += 1;
    } while (var_s0 != 0xB);
}


void actor_freeAnimations(void) {
    s32 var_s0;
    Struct_1EE73D0_temp_v0 *temp_v0;

    var_s0 = 0;
    do {
        temp_v0 = func_80104148(var_s0);
        if ((temp_v0->unk4 != 0) || (temp_v0->unk2 != 0) || (temp_v0->unk8 != 0)) {
            temp_v0->unk4 = 0U;
            temp_v0->unk2 = 0;
            temp_v0->unk8 = 0;
        }
        if (temp_v0->unk0 != 0) {
            animMtxList_freeById(temp_v0->unk0);
            temp_v0->unk0 = 0;
        }
        var_s0 += 1;
    } while (var_s0 != 0xB);
}
