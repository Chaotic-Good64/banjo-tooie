#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chminelobbydoor_arg2;

typedef struct {
    s32 unk0;
    s16 unk4;
    u16 unk6;
    s16 unk8[16];
} Struct_chminelobbydoor_dialog;

void _subaddiedialog_tryStartConfiguredDialog(Actor *, f32 *, void *);
s32 ability_getValue(AbilityId);
s32 _chdoormake_openToOffset(s32, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(s32, f32);

void chminelobbydoor_startDialog(Actor *this);

void chminelobbydoor_update(Actor *arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chminelobbydoor_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chminelobbydoor_eventHandler(Actor *this, s32 arg1, Struct_chminelobbydoor_arg2 arg2);

ActorData D_808001F0_chminelobbydoor = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x2B9,
    /*0x4*/ 0x850,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chminelobbydoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x4002,
    /*0x26*/ 0x800,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chminelobbydoor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x2412,
    /*0x40*/ chminelobbydoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chminelobbydoor_dialog D_80800238_chminelobbydoor = { 400, 0xFAA, 0xFAA, { 0, 257, 0x120A, 0, 63, 0, 10, 0x4000, 0, 0, 0, 0, 0, 0, 0, 0 } };

ActorData* chminelobbydoor_getActorData()
{
    return &D_808001F0_chminelobbydoor;
}

void chminelobbydoor_init(s32 arg0) {
    if ((map_getReturnMap() == 1) && ((collectable_isSpawned(0xF, 1) == 0) || (bs_getStoredTransformation() != 1))) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_openToOffset(arg0, 0.0f, 90.0f, 200.0f, 8, -1) != 0) {
        _chdoormake_setMotionSpeed(arg0, 1.5f);
        _chdoormake_setPreset(arg0, 0xE);
    }
}

void chminelobbydoor_update(Actor *arg0)
{
    chminelobbydoor_startDialog(arg0);
    _chdoor_update(arg0);
}

void chminelobbydoor_startDialog(Actor *this) {
    s32 abilities;
    Struct_chminelobbydoor_dialog *dialog = &D_80800238_chminelobbydoor;

    abilities = ability_getValue(0x15) ? 1 : 0;
    abilities += ability_getValue(0x1A) ? 2 : 0;
    switch (abilities) {
        case 0:
            break;
        case 1:
            dialog->unk4 = 0xF9F;
            dialog->unk6 = 0xFA0;
            break;
        case 2:
            break;
        case 3:
            dialog->unk4 = 0xFA1;
            dialog->unk6 = 0xFA1;
            break;
    }
    _subaddiedialog_tryStartConfiguredDialog(this, this->position, &D_80800238_chminelobbydoor);
}

s32 chminelobbydoor_eventHandler(Actor *this, s32 arg1, Struct_chminelobbydoor_arg2 arg2) {
    if (arg1 == 0x2E) {
        if (arg2.unk0 == 0xFA1) {
            event_sendToActor(this, 7, 0);
            return 1;
        }
        return 1;
    }
    _chdoor_eventHandler(this, arg1, *(s32 *)&arg2);
}
