#include "common.h"
#include "gameflags.h"
#include "maps.h"

void func_80102424();

void func_80800830_chfriendlystonehead(ActorMarker **arg0, s16 arg1);
extern f32 D_80800968_chfriendlystonehead[];
extern s32 D_80800908_chfriendlystonehead[];
extern s16 D_8080099C_chfriendlystonehead[];
extern s16 D_808009A4_chfriendlystonehead[];
extern s16 D_80800998_chfriendlystonehead[];
void _gcdialogcamera_setScaledView(f32 *, f32);
void func_808006C4_chfriendlystonehead(s32 *, s32, s32);

void chfriendlystonehead_init(s32 arg0)
{
    func_80102424(arg0,1);
}

extern s16 D_80800950_chfriendlystonehead[];
extern s16 D_8080095C_chfriendlystonehead[];
void _subaddieaudioquick_playAtAnimTime(Actor *, f32 *, s16 *, f32);
void func_80800238_chfriendlystonehead();
void func_80800284_chfriendlystonehead();
void func_808002BC_chfriendlystonehead();
s32 func_80800540_chfriendlystonehead(Actor *);

void chfriendlystonehead_update(Actor *actor) {
    func_8010C820(actor, 0xA0, 0x50);
    switch (actor->unk70_10) {
    case 1:
        func_80800238_chfriendlystonehead(actor);
        break;
    case 2:
        _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80800950_chfriendlystonehead, 0.2f);
        func_80800284_chfriendlystonehead(actor);
        func_808002BC_chfriendlystonehead(actor);
        if (actor_isAnimStopped(actor)) {
            func_80102424(actor, 3);
        }
        break;
    case 3:
        func_80800284_chfriendlystonehead(actor);
        func_808002BC_chfriendlystonehead(actor);
        func_80800540_chfriendlystonehead(actor);
        break;
    case 4:
        func_808002BC_chfriendlystonehead(actor);
        break;
    case 5:
        _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080095C_chfriendlystonehead, 0.15f);
        func_80800238_chfriendlystonehead(actor);
        if (actor_isAnimStopped(actor)) {
            func_80102424(actor, 1);
            actor->marker->unk28_13 = FALSE;
        }
        break;
    case 6:
        func_808002BC_chfriendlystonehead(actor);
        break;
    }
}


void func_80800160_chfriendlystonehead(void **arg0, s32 arg1) {
    modelRender_setAppendageVisibility(3, (u32) ((*(s32 *)((s8 *)(*arg0) + 0x28)) << 0x12) >> 0x1F);
    func_80101870(arg0, arg1);
}

typedef struct { s16 arg0; s16 arg1; } Struct_chfriendlystonehead_event_args;
s32 chfriendlystonehead_eventHandler(Actor *arg0, s32 arg1, Struct_chfriendlystonehead_event_args arg2) {
    switch (arg1) {
    case 0x2E:
        func_80102424(arg0, 3);
        break;
    case 0x2F:
        func_808006C4_chfriendlystonehead((s32 *)arg0, arg2.arg0, arg2.arg1);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(&D_80800968_chfriendlystonehead, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800238_chfriendlystonehead(Actor *this) {
    if (func_8010C9B0(this->position, 0x1F4)) {
        func_80102424(this, 2);
        this->marker->unk28_13 = TRUE;
    }
}


void func_80800284_chfriendlystonehead(s32 arg0) {
    if (func_8010C9B0(arg0 + 4, 0x1F4) == 0) {
        func_80102424(arg0, 5);
    }
}

f32 func_8010CD28(void);
void func_80102BF8(u8 *, f32, f32, f32);
void func_808002BC_chfriendlystonehead(u8 *arg0) {
    *(f32 *)(arg0 + 0x54) = func_8010CD28();
    func_80102BF8(arg0, 0.1f, 4.0f, 120.0f);
}


void func_808002F8_chfriendlystonehead(void) {
    flag_setValueFalse(FLAG_425_UNK);
    flag_setValueFalse(FLAG_426_UNK);
    flag_setValueFalse(FLAG_427_UNK);
}

extern s32 D_808008C0_chfriendlystonehead;
extern s32 D_80800978_chfriendlystonehead;

void func_80800328_chfriendlystonehead(s32 arg0) {
    s32 var_v1;

    var_v1 = flag_getValue(FLAG3_9CB_UNK) != 0;
    if (var_v1 != 0) {
        var_v1 = flag_getValue(FLAG_05F_UNK) != 0;
    }
    if ((var_v1 != 0) && (collectable_isSpawned(3, 1) == 0)) {
        func_80800830_chfriendlystonehead(arg0, 0xF20);
        _capod_entrypoint_13(*(s32 *)arg0, 0, 1, 0x2010);
        return;
    }
    if (flag_getAndSetValue(FLAG3_9CA_UNK, 0) != 0) {
        func_80800830_chfriendlystonehead(arg0, 0xF22);
        return;
    }
    if (flag_getAndSetValue(FLAG3_9CB_UNK, 0) != 0) {
        func_808002F8_chfriendlystonehead();
        if (flag_getValue(FLAG_05E_UNK) == 0) {
            func_80800830_chfriendlystonehead(arg0, 0xF1E);
            return;
        }
        if (flag_getValue(FLAG_05F_UNK) == 0) {
            func_80800830_chfriendlystonehead(arg0, 0xF1F);
        }
    } else {
        _subaddiedialog_tryStartDialogSet(arg0, arg0 + 4, &D_80800978_chfriendlystonehead, &D_808008C0_chfriendlystonehead, 4);
    }
}

extern s32 D_808008E0_chfriendlystonehead;
extern s32 D_80800988_chfriendlystonehead;

void func_80800444_chfriendlystonehead(s32 arg0) {
    s32 var_v1;

    var_v1 = flag_getValue(FLAG3_A17_UNK) != 0;
    if (var_v1 != 0) {
        var_v1 = flag_getValue(FLAG_369_UNK) != 0;
    }
    if ((var_v1 != 0) && (collectable_isSpawned(0x44, 1) == 0)) {
        func_80800830_chfriendlystonehead(arg0, 0x127E);
        return;
    }
    if (flag_getAndSetValue(FLAG3_A16_UNK, 0) != 0) {
        func_80800830_chfriendlystonehead(arg0, 0x1280);
        return;
    }
    if (flag_getAndSetValue(FLAG3_A17_UNK, 0) != 0) {
        if (flag_getValue(FLAG_368_UNK) == 0) {
            func_80800830_chfriendlystonehead(arg0, 0x127C);
            return;
        }
        if (flag_getValue(FLAG_369_UNK) == 0) {
            func_80800830_chfriendlystonehead(arg0, 0x127D);
        }
    } else {
        _subaddiedialog_tryStartDialogSet(arg0, arg0 + 4, &D_80800988_chfriendlystonehead, &D_808008E0_chfriendlystonehead, 5);
    }
}

extern s16 D_8080099E_chfriendlystonehead[];

typedef struct {
    u16 replacement; // for one transformation (mask 0x1000)
    u16 text;
} StoneheadDialog;

typedef struct {
    u8 pad0[0x76];
    u16 dialogId : 9; // 1-based
    u16 unk77 : 7;
} Struct_chfriendlystonehead_540;

/* starts the stone head's dialog; at 0xF30 it says one of several lines, picked once and kept in flag 0x32B */
s32 func_80800540_chfriendlystonehead(Actor *actor) {
    u16 text;
    u16 otherText;
    s32 index;

    switch (map_getCurrent()) {
    case MAP_BB_MT_KICKBALL_STADIUM:
        func_80800328_chfriendlystonehead(actor);
        return 1;
    case MAP_12D_HP_KICKBALL_LOBBY:
        func_80800444_chfriendlystonehead(actor);
        return 1;
    }
    index = ((Struct_chfriendlystonehead_540 *)actor)->dialogId - 1;
    text = ((StoneheadDialog *)D_80800908_chfriendlystonehead)[index].text;
    otherText = character_includedInTransformMask(character_getActiveIndex(), 0x1000) ? 0xF5A : ((StoneheadDialog *)D_80800908_chfriendlystonehead)[index].replacement;
    // `<< 0` keeps the value in its own temporary, needed for matching
    if ((text << 0) == 0xF30) {
        if (flag_getMultipleValue(FLAG_32B_RANDOMISER_MT_PRISON_CODE_1, 2) == 0) {
            flag_setMultipleValue(0x32B, rand_iBounded(0, 3) + 1, 2);
        }
        text = (text << 0) - (1 - flag_getMultipleValue(FLAG_32B_RANDOMISER_MT_PRISON_CODE_1, 2));
        if (text) {
        }
    }
    D_8080099C_chfriendlystonehead[0] = text;
    D_808009A4_chfriendlystonehead[0] = otherText;
    D_8080099E_chfriendlystonehead[0] = text;
    return _subaddiedialog_tryStartConfiguredDialog(actor, actor->position, D_80800998_chfriendlystonehead);
}


void func_80800680_chfriendlystonehead(s32 *arg0, s32 arg1) {
    func_800C01A8(0x6B, 0);
    _capod_entrypoint_13(*arg0, 0, arg1, 0x2010);
}


void func_808006C4_chfriendlystonehead(s32 *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {                                 /* irregular */
    case 0xF1E:
        flag_setValueTrue(FLAG_05E_UNK);
        func_80800680_chfriendlystonehead(arg0, 8);
        return;
    case 0xF1F:
        flag_setValueTrue(FLAG_05F_UNK);
        func_80800680_chfriendlystonehead(arg0, 0xA);
        return;
    case 0xF19:
        flag_setValueTrue(FLAG_576_UNK);
        func_80800680_chfriendlystonehead(arg0, 6);
        return;
    case 0xF20:
        collectable_spawnItem(3, 1, 0, 1, 0);
        return;
    case 0x127C:
        flag_setValueTrue(FLAG_368_UNK);
        func_80800680_chfriendlystonehead(arg0, 2);
        return;
    case 0x127D:
        flag_setValueTrue(FLAG_369_UNK);
        func_80800680_chfriendlystonehead(arg0, 4);
        return;
    case 0x1277:
        flag_setValueTrue(FLAG_577_UNK);
        func_80800680_chfriendlystonehead(arg0, 0);
        return;
    case 0x127E:
        collectable_spawnItem(0x44, 1, 0, 1, 0);
        func_800C01A8(0x64, 0);
        _capod_entrypoint_13(*arg0, 0, 6, 0x2010);
        return;
    }
}

typedef struct {
    u8 pad0[0x2A];
    u8 unk2A_7 : 2;
    u8 unk2A_5 : 1;
} Struct_chfriendlystonehead_830;

void func_80800830_chfriendlystonehead(ActorMarker **arg0, s16 arg1) {
    _subaddiedialog_show(*arg0, arg1, 0xE, (u8 *)arg0 + 4, 0x35);
    func_80102424(arg0, 6);
    ((Struct_chfriendlystonehead_830 *)*arg0)->unk2A_5 = 1;
}

extern ActorData D_808009B4_chfriendlystonehead;
ActorData* chfriendlystonehead_entrypoint_0()
{
    return &D_808009B4_chfriendlystonehead;
}
