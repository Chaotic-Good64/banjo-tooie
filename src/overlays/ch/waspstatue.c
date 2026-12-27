#include "common.h"
#include "gameflags.h"

s32 chwaspstatue_updateMode(s32, s32);

void chwaspstatue_init(Actor *actor) {
    chwaspstatue_updateMode((s32)actor, flag_getValue(FLAG_35A_UNK) ? 6 : 1);
}

s32 timer_reachedValueInc(f32 *, f32);
s32 timer_reachedZero_dupe(f32 *);
void hud_setItemValue(u32 itemDisplayUI, u32 value, u32 a2);
void player_setClimbParams(Actor *, f32 *, f32);
s32 chwaspstatue_updateMode(s32, s32);

void chwaspstatue_update(Actor *this) {
    switch (this->unk70_10) {
    case 1:
        break;
    case 2:
        if (timer_reachedValueInc(&this->unk58, 2.0f) && flag_getValue(FLAG2_6D8_UNK)) {
            chwaspstatue_updateMode((s32)this, 3);
        }
        hud_setItemValue(0xFF, this->unk6C_0, 0);
        break;
    case 3:
        hud_setItemValue(0xFF, this->unk6C_0, 0);
        break;
    case 4:
        if (timer_reachedZero_dupe(&this->unk58)) {
            chwaspstatue_updateMode((s32)this, 1);
        }
        break;
    case 5:
        chwaspstatue_updateMode((s32)this, 6);
        break;
    case 6:
        break;
    }
    player_setClimbParams(this, this->position, 0.75f);
}

extern s32 _chwaspstatue_setState;

s32 chwaspstatue_updateMode(s32 arg0, s32 arg1) {
    s32 temp_a0;
    s32 temp_a0_2;

    switch (arg1) {
    case 1:
        _subaddieDll_entrypoint_4(arg0, 0);
        break;
    case 2:
        _subaddieDll_entrypoint_4(arg0, 1);
        func_800CE8D8(0, 0x41200000, 0xA);
        meter_setEmptyCallback(0, &_chwaspstatue_setState, (*(s32 *)((s8 *)(arg0) + 0)));
        (*(u16 *)((s8 *)(arg0) + 0x6E)) = (u16) (((*(u16 *)((s8 *)(arg0) + 0x6E)) & 0xFE00) | 0x14);
        (*(f32 *)((s8 *)(arg0) + 0x58)) = 0.0f;
        if (flag_getValue(FLAG2_6D8_UNK) == 0) {
            temp_a0 = (*(s32 *)((s8 *)(arg0) + 0));
            _capod_entrypoint_13(temp_a0, temp_a0, 0x15, 0x810);
            _subaddiedialog_show((*(s32 *)((s8 *)(arg0) + 0)), 0x1416, 0xF, arg0 + 4, 0x6D);
        } else {
            func_800CE88C(0, 1);
        }
        break;
    case 3:
        if (flag_getValue(FLAG2_6D8_UNK) == 0) {
            func_800CE88C(0, 1);
        }
        (*(f32 *)((s8 *)(arg0) + 0x58)) = 2.0f;
        break;
    case 4:
        if (flag_getValue(FLAG2_6D9_UNK) == 0) {
            flag_setValueTrue(FLAG2_6D9_UNK);
            _subaddiedialog_show((*(s32 *)((s8 *)(arg0) + 0)), 0x1419, 0xF, arg0 + 4, 0x6D);
            temp_a0_2 = (*(s32 *)((s8 *)(arg0) + 0));
            _capod_entrypoint_13(temp_a0_2, temp_a0_2, 0x1B, 0x810);
        }
        func_800FC6B0(0x19);
        (*(f32 *)((s8 *)(arg0) + 0x58)) = 2.0f;
        break;
    case 5:
        func_800FC6B0(0x10);
        hud_setItemValue(0xFF, 0, 0);
        _subaddiedialog_show((*(s32 *)((s8 *)(arg0) + 0)), 0x1418, 0xF, arg0 + 4, 0x6D);
        event_sendToActorsOfType(0x411, 7, 0);
        flag_setValueTrue(FLAG_35A_UNK);
        (*(f32 *)((s8 *)(arg0) + 0x58)) = 2.0f;
        func_800CE88C(0, 0);
        break;
    case 6:
        _subaddieDll_entrypoint_4(arg0, 0);
        (*(f32 *)((s8 *)(arg0) + 0x58)) = 2.0f;
        break;
    }
    return func_80101FDC(arg0, arg1);
}

void soundEffect_play(s32);
s32 actor_preDraw(Actor*);
void modelRender_setAlpha(s32, s32);

typedef struct {
    s16 textId;
    s16 unk2;
} WaspStatueDialogMsg;

f32 ml_map_f(f32, f32, f32, f32, f32);

s32 chwaspstatue_eventHandler(Actor *this, s32 arg1, s32 arg2) {
    WaspStatueDialogMsg *msg;

    switch (arg1) {
    case 0x3F:
        if (!flag_getValue(FLAG2_6DA_UNK)) {
            flag_setValueTrue(FLAG2_6DA_UNK);
            _subaddiedialog_show(this->marker, 0x1417, 0xF, this->position, 0x6D);
        }
        return 1;
    case 0x40:
        if (this->unk70_10 == 1) {
            chwaspstatue_updateMode((s32)this, 2);
            soundEffect_play(0xE);
            return 1;
        }
        if (this->unk70_10 == 3) {
            this->unk6C_0--;
            if (this->unk6C_0 == 0) {
                chwaspstatue_updateMode((s32)this, 5);
            }
            soundEffect_play(0xE);
        }
        return 1;
    case 0xB:
        if (arg2 == 0x15) {
            chwaspstatue_updateMode((s32)this, 3);
            flag_setValueTrue(FLAG2_6D8_UNK);
        }
        return 3;
    case 0x1F:
        actor_preDraw(this);
        modelRender_setAlpha((s32)ml_map_f(this->unk58, 0.0f, 2.0f, 0, 255.0f), 0xFF);
        return 1;
    case 0x30:
        msg = (WaspStatueDialogMsg *)&arg2;
        if (msg->textId == 0x1416) {
            if (msg->unk2 != 0) {
                return 0x14;
            }
            return 0xA;
        }
        return 0;
    }
    return 0;
}

s32 actorList_getFromMarker(s32);                               /* extern */
s32 chwaspstatue_updateMode(s32, s32);               /* extern */

void chwaspstatue_setState(s32 arg0, s32 arg1) {
    chwaspstatue_updateMode(actorList_getFromMarker(arg1), 4);
}

extern ActorData D_80800740_chwaspstatue;
ActorData* chwaspstatue_actor40F_getActorData()
{
    return &D_80800740_chwaspstatue;
}
s32 _chdoormake_openToOffset(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_setPreset(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoormake_setEntryValue(Actor *, s32, s32);

void chwaspstatue_initDoor(Actor *this) {
    flag_setValue(FLAG3_9FD_UNK, character_includedInTransformMask(character_getActiveIndex(), 0x20) && flag_getValue(FLAG_35A_UNK));
    _chdoormake_openToOffset(this, this->rotation[1], this->rotation[0] + 90.0f, this->scale * 346.0f, 0x83, FLAG3_9FD_UNK);
    _chdoormake_setMotionSpeed(this, 2.0f);
    _chdoormake_entrypoint_6(this, 0.5f);
    _chdoormake_setPreset(this, 5);
    _chdoormake_entrypoint_9(this, 0, 0x1D, 0x810);
    _chdoormake_setEntryValue(this, 0, 0x3DF);
}

extern ActorData D_80800788_chwaspstatue;
ActorData* chwaspstatue_actor411_getActorData()
{
    return &D_80800788_chwaspstatue;
}
