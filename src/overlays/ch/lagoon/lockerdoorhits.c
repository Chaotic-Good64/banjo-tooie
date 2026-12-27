#include "common.h"
#include "gameflags.h"

void mapModel_setAppendageVisibility(s32, s32);
void chlagoonlockerdoorhits_updateLights(void);
void chlagoonlockerdoorhits_updateDoorModel(Actor *);
void func_800C4AF0(f32 *, void *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Struct_chlagoonlockerdoorhits_pos;

void func_80102EC0(Actor *);
void func_80105834(Actor *);
void actorMarker_loadModel(Actor *, GraphicsBuffers *);
void *func_80108ED0();
void chlagoonlockerdoorhits_init(Actor *this);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chlagoonlockerdoorhits_eventHandler(Actor *, ActorEventId, s32);

s32 D_808003A0_chlagoonlockerdoorhits[11] = {
    0x1910001D, 0x08FB0014, 0x002D0190, 0x0258001B, 0xFCE0FDA8, 0x002201B3, 0x01CC01B3, 0x01B3001E,
    0x00320046, 0x000D004B, 0x191A0000,
};

s32 D_808003CC_chlagoonlockerdoorhits[6] = { 0x00130413, 0x001B000A, 0x00E60016, 0x7FF80001, 0x04E209C4, 0x00000000 };

u16 D_808003E4_chlagoonlockerdoorhits[10] = {
    0x08E4, 0x08E5, 0x08E6, 0x08E7, 0x08E8, 0x08E9, 0x08EA, 0x08EB,
    0x08EC, 0x0000,
};

s16 D_808003F8_chlagoonlockerdoorhits[28] = {
    17, 0, 25, 5, 0, 10, -13, -3,
    9, -31, -11, 10, -23, -11, -11, -5,
    -6, -3, 6, -4, -9, 21, -4, -8,
    0, -10, -27, 0,
};

u8 D_80800430_chlagoonlockerdoorhits[44] = {
    1, 2, 3, 4, 5, 6, 7, 8,
    9, 10, 11, 12, 13, 14, 4, 1,
    7, 3, 8, 2, 11, 5, 10, 6,
    13, 9, 14, 12, 2, 8, 11, 4,
    10, 1, 13, 6, 14, 5, 3, 12,
    9, 7, 0, 0,
};

ActorData D_8080045C_chlagoonlockerdoorhits = {
    /*0x0*/ 0x375,
    /*0x2*/ 0x496,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ func_80102EC0,
    /*0x10*/ func_80105834,
    /*0x14*/ actorMarker_loadModel,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chlagoonlockerdoorhits_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chlagoonlockerdoorhits_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chlagoonlockerdoorhits_init(Actor *this) {
    s32 index = this->unk74_7 - 0x33;
    s16 *pos;

    if (flag_getValue(FLAG_3A8_RANDOMISER_JRL_TO_HIDE_DAVY_JONES_LOCKER_DOOR) && ((s32)(flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4) + 0x32) == (s32)this->unk74_7)) {
        actor_mark_delete(this);
        return;
    }
    pos = &D_808003F8_chlagoonlockerdoorhits[index * 3];
    this->position[0] = pos[0] * 100.0f + 8500.0f;
    this->position[1] = pos[1] * 100.0f + -8000.0f;
    this->position[2] = pos[2] * 100.0f + -8200.0f;
    actor_updateMarkerTransform(this);
}

s32 chlagoonlockerdoorhits_eventHandler(Actor *actor, ActorEventId event, s32 arg2) {
    if (event == 0x40) {
        flag_setValue(0x3A8, 1);
        actor_mark_delete(actor);
        func_800C4AF0(actor->position, D_808003CC_chlagoonlockerdoorhits);
        func_800BABB8(0, actor->position, actor->position, actor->scale, D_808003A0_chlagoonlockerdoorhits);
        chlagoonlockerdoorhits_updateLights();
        return 1;
    }
    if (event == 0x95) {
        chlagoonlockerdoorhits_updateDoorModel(actor);
        return 1;
    }
    return 0;
}

void chlagoonlockerdoorhits_updateLights(void) {
    s32 index = flag_getMultipleValue(0x3A4, 4);

    mapModel_setAppendageVisibility(index * 2 + 9, flag_getValue(0x3A8) != 0 ? 0 : 1);
    mapModel_setAppendageVisibility(index * 2 + 10, flag_getValue(0x3A8) != 0 ? 0 : 0xF);
}

s32 func_80103140(Actor *, u32, u16);

void chlagoonlockerdoorhits_updateDoorModel(Actor *arg0) {
    s32 index;
    s32 target;
    s32 i;
    u8 *values;

    index = arg0->unk74_7 - 0x33;
    target = flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4);
    if (target == 0) {
        while (target == 0 || target >= 10) {
            target = rand_i() & 0xF;
            flag_setMultipleValue(0x39F, rand_i() & 0x1F, 5);
        }
        flag_setMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, target, 4);
    }
    values = D_80800430_chlagoonlockerdoorhits + flag_getMultipleValue(FLAG_39F_RANDOMISER_JRL_LOCKER_NAMEPLATES_1, 5);
    for (i = 0; i < 9; i++) {
        mapModel_setAppendageVisibility(i * 2 + 0xB, 1);
        mapModel_setAppendageVisibility(i * 2 + 0xC, values[i]);
    }
    chlagoonlockerdoorhits_updateLights();
    if ((s32)(flag_getMultipleValue(FLAG_3A4_RANDOMISER_JRL_DAVY_LOCKER_1, 4) + 0x32) == (s32)arg0->unk74_7) {
        actor_enableCollision(arg0);
    }
    func_80103140(arg0, D_808003E4_chlagoonlockerdoorhits[index], 0);
}

ActorData* chlagoonlockerdoorhits_getActorData()
{
    return &D_8080045C_chlagoonlockerdoorhits;
}
