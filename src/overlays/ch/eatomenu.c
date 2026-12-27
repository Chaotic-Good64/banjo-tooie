#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_ch_eatomenu_arg0;

void _gcnewoption_update(s32);
void _gcnewoption_initActor(Actor *, s32, void (*)(), void (*)(), s32);
void _gcnewoption_updateToggleOption();
void _gcnewoption_setNoTitle();
void _gcnewoption_freeActor(Actor *, s32);
s32 event_getPointerArg();
s32 _gcnewoption_isOptionOff(s32, s32);
s32 _gcnewoption_isOptionOn(s32, s32);
s32 _gcnewoption_isOptionUnavailable(s32, s32);
void _gcnewoption_setOptionColor(s32, s32, s16 *);
void _gcnewoption_setOptionText(s32, s32, s16);
void _gcnewoption_setTitleScroll(s32, s32, s32, s32, f32);
void _gcnewoption_setLayout(s32, s32, s32, s32, f32, f32);
void _gcnewoption_setOptionCount(s32, s32);
void _gcnewoption_setTotalOptionCount(s32, s32);
void _gcnewoption_setMode(s32, s32);
void _gcnewoption_start(s32);
s32 _subaddiedialog_canStartWithChoice(f32 *, s32, s32, s32);
s32 _subaddiedialog_isPlayerPressingButtonInRange(f32 *, s32, s32, s32);
void *actor_getAdditionalMem(Actor *, u32);
void func_80090708(s32);
void cheat_setActiveValue(s32, s32);
void cheat_applyAmmoCapacities(u32);
s32 ml_min_i(s32, s32);
s32 _gcnewoption_setTitleTextId(s32, s32);
s32 activePlayer_includedInTransformMask(s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
s32 _gcnewoption_setOptionOff(s32, s32);               /* extern */
s32 _gcnewoption_setOptionOn(s32, s32);               /* extern */
s32 _gcnewoption_setOptionUnavailable(s32, s32);               /* extern */
s32 _gcnewoption_setOptionTextId(s32, s32, s16);          /* extern */
s32 cheat_isActive(s32);                            /* extern */
s32 cheat_isTypeable(s32);                             /* extern */
s32 cheat_isAvailable(s32);                             /* extern */
s16 cheat_getUnlockFlag(s32);                             /* extern */
void func_80101FDC(Actor*, u32);
s32 _capod_entrypoint_10(s32, f32 *);
s32 _capod_entrypoint_11(s32, void *);
s32 _capod_entrypoint_2(s32, s32, s32);
s32 _capod_entrypoint_7(s32, s32);
s32 _capod_entrypoint_8(s32);
s32 _capod_entrypoint_9(s32, f32 *);
s32 _gcdialogcamera_updatePlayerCamera();

void chcheatomenu_updateCheat(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void chcheatomenu_initMenu(s32 arg0, s32 arg1);
void chcheatomenu_updateOptions(s32 arg0, s32 arg1);
void chcheatomenu_updateEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void chcheatomenu_openMenu(Actor *actor);
void chcheatomenu_startMenu(Actor *actor);
void chcheatomenu_startCamera(u8 *arg0);
void chcheatomenu_stopCamera(void *arg0);
s32 chcheatomenu_getCheatCount(void);

void chcheatomenu_update(Actor *actor);
void func_80105834(Actor *);
void chcheatomenu_draw(Struct_ch_eatomenu_arg0 *arg0, s32 arg1);
void chcheatomenu_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chcheatomenu_eventHandler(Actor *actor, s32 arg1, s32 arg2);

f32 D_80800880_chcheatomenu[4] = { 250.0f, 160.0f, 60.0f, 60.0f };
f32 D_80800890_chcheatomenu[3] = { 1650.0f, 0.0f, 0.0f };

ActorData D_8080089C_chcheatomenu = {
    /*0x0*/ 0x221,
    /*0x2*/ 0x18A,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chcheatomenu_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chcheatomenu_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x40,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chcheatomenu_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chcheatomenu_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};


ActorData* chcheatomenu_getActorData()
{
    return &D_8080089C_chcheatomenu;
}

void chcheatomenu_init(s32 arg0) 
{
}

void chcheatomenu_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            chcheatomenu_openMenu(actor);
            break;
        case 3:
            chcheatomenu_startMenu(actor);
            chcheatomenu_startCamera(actor);
            break;
        case 4:
            _gcnewoption_update(actor_getAdditionalMem(actor, 0));
            break;
        case 5:
            _gcnewoption_freeActor(actor, 0);
            chcheatomenu_stopCamera(actor);
            func_80090708(0);
            func_80101FDC(actor, 1);
            break;
    }
}

s32 chcheatomenu_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2E:
            func_80101FDC(actor, 1);
            chcheatomenu_stopCamera(actor);
            break;
        case 0x20:
            chcheatomenu_updateEvent(actor, event_getPointerArg(), ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            break;
        default:
            return 0;
    }
    return 1;
}

void chcheatomenu_draw(Struct_ch_eatomenu_arg0 *arg0, s32 arg1) {
    if (((u32) arg0->unk72 >> 0xA) == 4) {
        _gcnewoption_draw(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

void chcheatomenu_updateCheat(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 count = 0;
    s32 cheat;
    s32 index;

    for (cheat = 1; cheat != 0xD; cheat++) {
        if (cheat_isAvailable(cheat) || cheat_isTypeable(cheat)) {
            if (count == arg2) {
                break;
            }
            count++;
        }
    }
    index = cheat - 1;
    if (_gcnewoption_isOptionOff(arg1, arg2)) {
        s16 color[3] = { 0, 0xFF, 0 };

        _gcnewoption_setOptionColor(arg1, arg2, color);
        _gcnewoption_setOptionText(arg1, arg2, index * 3 + 4);
        cheat_setActiveValue(index + 1, TRUE);
    } else if (_gcnewoption_isOptionOn(arg1, arg2)) {
        s16 color[3] = { 0xFF, 0, 0 };

        _gcnewoption_setOptionColor(arg1, arg2, color);
        _gcnewoption_setOptionText(arg1, arg2, index * 3 + 5);
        cheat_setActiveValue(index + 1, FALSE);
    } else if (_gcnewoption_isOptionUnavailable(arg1, arg2)) {
        s16 color[3] = { 0xFF, 0xFF, 0xFF };

        _gcnewoption_setOptionColor(arg1, arg2, color);
        _gcnewoption_setOptionText(arg1, arg2, index * 3 + 6);
    }
    if (arg3) {
        cheat_applyAmmoCapacities(1);
    }
}

void chcheatomenu_initMenu(s32 arg0, s32 arg1) {
    s32 count;
    s32 i;

    count = ml_min_i(5, chcheatomenu_getCheatCount());
    _gcnewoption_setTitleScroll(arg1, 0, 1, 3, 4.0f);
    _gcnewoption_setLayout(arg1, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_setTitleTextId(arg1, 0x37);
    for (i = 0; i < count; i++) {
        _gcnewoption_setOptionTextId(arg1, i, 0x37);
    }
}

void chcheatomenu_updateOptions(s32 arg0, s32 arg1) {
    s32 var_s0;
    s32 var_s1;

    var_s0 = 0;
    var_s1 = 1;
    do {
        _gcnewoption_setOptionTextId(arg1, var_s0, cheat_getUnlockFlag(var_s1));
        if (cheat_isAvailable(var_s1) != 0) {
            if (cheat_isActive(var_s1) != 0) {
                _gcnewoption_setOptionOff(arg1, var_s0);
            } else {
                _gcnewoption_setOptionOn(arg1, var_s0);
            }
            chcheatomenu_updateCheat(arg0, arg1, var_s0, 0);
            goto block_8;
        }
        if (cheat_isTypeable(var_s1) != 0) {
            _gcnewoption_setOptionUnavailable(arg1, var_s0);
            chcheatomenu_updateCheat(arg0, arg1, var_s0, 0);
block_8:
            var_s0 += 1;
        }
        var_s1 += 1;
    } while (var_s1 != 0xD);
}

void chcheatomenu_updateEvent(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    switch (arg3) {                                 /* irregular */
    case 1:
        chcheatomenu_updateCheat(arg0, arg1, arg2, 1);
        return;
    case 0:
        chcheatomenu_updateOptions(arg0, arg1);
        return;
    case 2:
        func_80101FDC(arg0, 5);
        return;
    }
}

void chcheatomenu_openMenu(Actor *actor) {
    if (activePlayer_includedInTransformMask(0xFFFEFFFF)) {
        if (!flag_getValue(FLAG_0D3_FTT_CHEATO_CODE_CHAMBER_MENU) ? _subaddiedialog_canStartWithChoice(actor->position, 200, 50, 0) : _subaddiedialog_isPlayerPressingButtonInRange(actor->position, 200, 50, 0)) {
            flag_setValueTrue(FLAG_0D3_FTT_CHEATO_CODE_CHAMBER_MENU);
            if (!chcheatomenu_getCheatCount()) {
                _subaddiedialog_show(actor->marker, 0x1149, 0xF, actor->position, 0x37);
                func_80101FDC(actor, 2);
                chcheatomenu_startCamera(actor);
            } else {
                func_80101FDC(actor, 3);
            }
        }
    }
}

void chcheatomenu_startMenu(Actor *actor) {
    s32 menu;
    s32 pad;
    s32 count;

    count = chcheatomenu_getCheatCount();
    _gcnewoption_initActor(actor, 0, _gcnewoption_updateToggleOption, _gcnewoption_setNoTitle, 0x1848);
    menu = actor_getAdditionalMem(actor, 0);
    _gcnewoption_setOptionCount(menu, ml_min_i(5, count));
    _gcnewoption_setTotalOptionCount(menu, count);
    _gcnewoption_setMode(menu, 1);
    chcheatomenu_initMenu(actor, menu);
    _gcnewoption_start(menu);
    func_80101FDC(actor, 4);
    func_80090708(2);
}

void chcheatomenu_startCamera(u8 *arg0)
{
  if (!((*((s32 *) (((s8 *) arg0) + 0x6C))) & 0x1FF))
  {
    _capod_entrypoint_2(*((s32 *) (((s8 *) arg0) + 0)), 0x19, 0);
    _capod_entrypoint_8(1);
    _capod_entrypoint_9(0, D_80800880_chcheatomenu);
    _capod_entrypoint_10(0, D_80800890_chcheatomenu);
    _capod_entrypoint_11(0, arg0 + 0x44);
    _gcdialogcamera_updatePlayerCamera();
    _capod_entrypoint_7(3, 0);
    *((u16 *) (((s8 *) arg0) + 0x6E)) = (u16) (((*((u16 *) (((s8 *) arg0) + 0x6E))) & 0xFE00) | 1);
  }
}

void chcheatomenu_stopCamera(void *arg0) {
    if ((*(s32 *)((s8 *)(arg0) + 0x6C)) & 0x1FF) {
        _capod_entrypoint_3(0, arg0);
        (*(u16 *)((s8 *)(arg0) + 0x6E)) = (u16) ((*(u16 *)((s8 *)(arg0) + 0x6E)) & 0xFE00);
    }
}

s32 chcheatomenu_getCheatCount(void) {
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 1;
    do {
        if ((cheat_isTypeable(var_s0) != 0) || (cheat_isAvailable(var_s0) != 0)) {
            var_s1 += 1;
        }
        var_s0 += 1;
    } while (var_s0 != 0xD);
    return var_s1;
}
