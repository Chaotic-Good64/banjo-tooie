#include "ch/temple/lobbydoor.h"
#include "gameflags.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    u16 unk6;
    s16 unk8[16];
} Struct_chtemplelobbydoor_dialog;

void _subaddiedialog_tryStartConfiguredDialog(Actor *, f32 *, void *);
s32 ability_getValue(AbilityId);
s32 map_getReturnMap(void);
void func_80101FDC(Actor*, u32);
s32 _chdoormake_openToOffset(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor*, f32);
void _chdoormake_setPreset(Actor*, u32);
void timedFunc_showDialog(f32, ActorMarker *, u32, u32, f32 *, s16);
void _bsfirstp_enterFirstPersonForPlayer();

void chtemplelobbydoor_tryStartDialog(Actor *this);
void chtemplelobbydoor_startEventCutscene(Actor *this, s32 arg1);

void chtemplelobbydoor_update(Actor* arg0);
void func_80105834(Actor *);
void func_80101870(Actor *, GraphicsBuffers *);
void chtemplelobbydoor_free(s32 arg0);
void chtemplelobbydoor_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chtemplelobbydoor_eventHandler(Actor *arg0, s32 arg1, s32 arg2);

ActorData D_808003A0_chtemplelobbydoor = {
    /*0x0*/ 0xAC,
    /*0x2*/ 0x2B5,
    /*0x4*/ 0x849,
    /*0x6*/ 4,
    /*0x8*/ NULL,
    /*0xC*/ chtemplelobbydoor_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x800,
    /*0x28*/ chtemplelobbydoor_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chtemplelobbydoor_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chtemplelobbydoor_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chtemplelobbydoor_dialog D_808003E8_chtemplelobbydoor = { 400, 0xF37, 0xF38, { 0, 257, 0x120A, 0, 178, 0, 10, 0x4000, 0, 0, 0, 0, 0, 0, 0, 0 } };

ActorData* chtemplelobbydoor_getActorData()
{
    return &D_808003A0_chtemplelobbydoor;
}

void chtemplelobbydoor_init(s32 arg0) {
    s32 sp24;
    s32 temp_t8;

    if ((map_getReturnMap() == 1) && ((sp24 = collectable_getCollected(5) < 0x14, temp_t8 = character_getTransform(0) ^ 1, (sp24 != 0)) || (temp_t8 != 0))) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_openToOffset(arg0, 0, 90.0f, 180.0f, 8, -1) != 0) {
        _chdoormake_setMotionSpeed(arg0, 1.5f);
        _chdoormake_setPreset(arg0, 5);
    }
}

void chtemplelobbydoor_free(s32 arg0) 
{
}

void chtemplelobbydoor_update(Actor* arg0)
{
    chtemplelobbydoor_tryStartDialog(arg0);
    _chdoor_update(arg0);
}

void chtemplelobbydoor_tryStartDialog(Actor *this) {
    Struct_chtemplelobbydoor_dialog *dialog = &D_808003E8_chtemplelobbydoor;

    if (ability_getValue(0x15)) {
        dialog->unk4 = 0xF39;
        dialog->unk6 = 0xF39;
    }
    _subaddiedialog_tryStartConfiguredDialog(this, this->position, &D_808003E8_chtemplelobbydoor);
}

void chtemplelobbydoor_startEventCutscene(Actor *this, s32 arg1) {
    u8 *local = (u8 *)actor_getAdditionalMem(this, 0);

    *local = FALSE;
    switch (map_getReturnMap()) {
        case 1:
            if (ability_getValue(0x15) && (bs_getStoredTransformation() == 1) && !flag_getAndSetValue(FLAG2_6B8_UNK, 1)) {
                *local = TRUE;
                _capod_entrypoint_13(this->marker, NULL, 3, 0x2020);
                character_setDroneCallback(character_getActiveIndex(), _bsfirstp_enterFirstPersonForPlayer, NULL);
            }
            break;
        case 2:
            if (!flag_getValue(FLAG_36F_UNK)) {
                timedFunc_showDialog(0.8f, this->marker, 0xF50, 2, NULL, 0xB2);
                _capod_entrypoint_13(this->marker, NULL, 1, 0x2020);
            }
            break;
    }
}

s32 chtemplelobbydoor_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    u8 *mem;
    s32 index;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x49:
        chtemplelobbydoor_startEventCutscene(arg0, arg2);
        return 1;
    case 0x2E:
        switch (*(s16 *)&arg2) {
        case 0xF39:
            event_sendToActor(arg0, 7, 0);
            return 1;
        case 0xF50:
            character_checkInterrupt(character_getActiveIndex(), 0x73);
            character_setControlsLocked(character_getActiveIndex(), 0);
            _capod_entrypoint_14();
            character_checkInterrupt(character_getActiveIndex(), 0x99);
            return 1;
        }
    case 0x77:
        if (*mem == 1) {
            index = arg2;
            *mem = 0;
            character_checkInterrupt(index, 0x73);
            _capod_entrypoint_14();
            character_checkInterrupt(character_getActiveIndex(), 0x99);
            return 1;
        }
        break;
    }
    return _chdoor_eventHandler(arg0, arg1, arg2);
}
