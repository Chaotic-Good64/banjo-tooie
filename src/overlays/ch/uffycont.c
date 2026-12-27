#include "common.h"
#include "gameflags.h"
#include "gc/newoption.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chchuffycont_eh_arg2;

typedef struct {
    u8 pad0[0x65];
    u8 pad65_4 : 4;
    u8 unk65_3 : 1;
    u8 pad65_0 : 3;
} Struct_chchuffycont_eh;

typedef struct {
    u8 pad0[0x38];
    f32 unk38;
} Struct_ch_uffycont_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Struct_chchuffycont_B20;

extern u8 D_8012762C;

void func_80090708(s32);
void func_80102424(Actor *, s32);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void *actor_getAdditionalMem(Actor *, u32);
void gcnewoption_setTransitionDelay(OptionState* arg0, f32 arg1);
void _glcutDll_init(void);
void _glcutDll_setTargetMap(MapId);
void glcutDll_setReturnMap(u32 arg0);
void _glcutDll_setCutsceneId(u32);
void _glcutDll_startUpdate(void);
void actor_setDrawListMask(Actor*, u32);
void map_setKeepPosition(void);
void map_setTransitionLock(void);
s32 _gcsectionDll_getMapLevel(s32);
s32 _subaddieaudioloop_update(Actor*, f32*, u32, u32*);

void chchuffycont_setState(Actor *actor, s32 state);
void chchuffycont_setMenuTitle(s32 arg0, s32 arg1);
void chchuffycont_updateOptions();
void chchuffycont_selectRoute(Actor *actor, s32 index);
void chchuffycont_selectOption(Actor *arg0, s32 arg1);
int chchuffycont_isRouteAvailable(s32 index);
s32 chchuffycont_getRouteCount(s32 arg0);
void chchuffycont_updateSound(s32 arg0);

void chchuffycont_update(Actor *actor);
void chchuffycont_draw(s32 arg0, s32 arg1);
void chchuffycont_init(Struct_ch_uffycont_arg0 *arg0);
s32 chchuffycont_eventHandler(Actor *this, s32 arg1, Struct_chchuffycont_eh_arg2 arg2);

Struct_chchuffycont_B20 D_80800B20_chchuffycont[7] = {
    { 215, 0x4ED, 0x669, -1, 63 },
    { 236, 0x4EE, 0x66A, 150, 82 },
    { 341, 0x4F3, 0x6CC, 0x403, 125 },
    { 276, 0x4F0, 0x6AA, 356, 87 },
    { 258, 0x4EF, 0x6A9, 355, 163 },
    { 297, 0x4F2, 0x6BC, 464, 170 },
    { 298, 0x4F1, 0x6BB, 463, 71 },
};

s32 D_80800B68_chchuffycont[4] = { 0x001304E9, 0x00164E20, 0x000101F4, 0x13880000 };
s32 D_80800B78_chchuffycont[3] = { 0x00000000, 0x00000000, 0xC4BB8000 };

ActorData D_80800B84_chchuffycont = {
    /*0x0*/ 0x206,
    /*0x2*/ 0x2A6,
    /*0x4*/ 0x903,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chchuffycont_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chchuffycont_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0xA,
    /*0x26*/ 0x1804,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chchuffycont_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chchuffycont_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chchuffycont_setState(Actor *actor, s32 state) {
    s32 count;
    OptionState *options;

    if (actor->unk70_10 == 5) {
        _gcnewoption_freeActor(actor, 1);
        func_80090708(0);
        actor_setDrawListMask(actor, 2);
    }
    func_80102424(actor, state);
    switch (actor->unk70_10) {
        case 2:
            _subaddiedialog_show(actor->marker, 0xF96, 0xE, actor->position, 0x42);
            break;
        case 3:
            _subaddiedialog_show(actor->marker, 0xD80, 0xE, actor->position, 0x42);
            break;
        case 6:
            _subaddiedialog_show(actor->marker, 0x12C5, 0xE, actor->position, 0x42);
            break;
        case 5:
            count = chchuffycont_getRouteCount(actor);
            _gcnewoption_initActor(actor, 1, _gcnewoption_setNoTitle, 0, 0x184B);
            options = actor_getAdditionalMem(actor, 1);
            func_80090708(2);
            _gcnewoption_setOptionCount(options, count >= 6 ? 5 : count);
            _gcnewoption_setTotalOptionCount(options, count);
            _gcnewoption_setMode(options, 0);
            chchuffycont_setMenuTitle(actor, options);
            _gcnewoption_setTitleScroll(options, 0, 1, 3, 4.0f);
            _gcnewoption_setLayout(options, 0x41, 0x22, 0x20, 0.8f, 1.0f);
            _gcnewoption_setTransitionDelay(options, 0.1f);
            _gcnewoption_start(options);
            actor_setDrawListMask(actor, 0xA);
            break;
    }
}

s32 chchuffycont_eventHandler(Actor *this, s32 arg1, Struct_chchuffycont_eh_arg2 arg2) {
    void *v;

    switch (arg1) {
        case 0x91:
            ((Struct_chchuffycont_eh *)this)->unk65_3 = 1;
            break;
        case 0x20:
            v = event_getPointerArg();
            switch (arg2.unk2) {
                case 3:
                    chchuffycont_selectOption(this, arg2.unk0);
                    chchuffycont_setState(this, 1);
                    return 1;
                case 0:
                    chchuffycont_updateOptions(this, v, arg2.unk2);
                    return 1;
                case 2:
                    chchuffycont_setState(this, 1);
                    return 1;
            }
            break;
        case 0x2E:
            chchuffycont_setState(this, 1);
            return 1;
        default:
            return 0;
    }
    return 1;
}

void chchuffycont_update(Actor *actor) {
    chchuffycont_updateSound((s32) actor);
    switch (actor->unk70_10) {
    case 1:
        if (!flag_getValue(FLAG2_66D_UNK) && !flag_getValue(FLAG_086_PROGRESS_DEFEATED_OLD_KING_COAL) && player_isCachedWithinRange(actor->position, 0xFA)) {
            _subaddiedialog_show(actor->marker, 0xFAC, 0xE, 0, 0x42);
            flag_setValueTrue(FLAG2_66D_UNK);
        }
        if (actor->unk64_19 && _subaddiedialog_isPlayerPressingButton(actor->position, 0x64, 0)) {
            if (!flag_getValue(FLAG_086_PROGRESS_DEFEATED_OLD_KING_COAL)) {
                actor->unk74_30 = FALSE;
                chchuffycont_setState(actor, 2);
            } else {
                if (chchuffycont_getRouteCount((s32) actor) <= 0) {
                    actor->unk74_30 = FALSE;
                    chchuffycont_setState(actor, 3);
                    break;
                }
                chchuffycont_setState(actor, 5);
            }
        }
        break;
    case 5:
        _gcnewoption_update(actor_getAdditionalMem(actor, 1));
        break;
    }
    if (actor->unk64_19) {
        actor->unk64_19 = FALSE;
    }
}

void chchuffycont_init(Struct_ch_uffycont_arg0 *arg0) {
    arg0->unk38 = 0.5f;
    actor_setDrawListMask(arg0, 2);
}

void chchuffycont_setMenuTitle(s32 arg0, s32 arg1) {
    _gcnewoption_setTitleTextId(arg1, 0x42);
}

void chchuffycont_updateOptions(Actor *actor, OptionState *options) {
    Struct_chchuffycont_B20 *entry;
    s32 count = 0;
    s32 i;

    for (i = 0; i != 7; i++) {
        if (chchuffycont_isRouteAvailable(i)) {
            entry = &D_80800B20_chchuffycont[i];
            _gcnewoption_setOptionText(options, count, i + 0xA);
            _gcnewoption_setOptionTextId(options, count, entry->unk8);
            count++;
        }
    }
}

void chchuffycont_selectRoute(Actor *actor, s32 index) {
    Struct_chchuffycont_B20 *entry = &D_80800B20_chchuffycont[index];
    Struct_chchuffycont_B20 *end;

    if (entry->unk0 == 0x12A && !flag_getValue(FLAG_171_PHYSICAL_HFP_ChuffysEngineCooled)) {
        chchuffycont_setState(actor, 6);
        return;
    }
    flag_setValueTrue(entry->unk4);
    entry = D_80800B20_chchuffycont; end = &D_80800B20_chchuffycont[7];
    do {
        if (flag_getValue(entry->unk2)) {
            break;
        }
        entry++;
    } while (entry != end);
    if (entry->unk0 == 0xEC) {
        flag_setValueTrue(FLAG2_6E7_UNK);
    }
    _glcutDll_init();
    _glcutDll_setTargetMap(entry->unk0);
    _glcutDll_setReturnMap(0xD0);
    _glcutDll_setCutsceneId(0x6F);
    _glcutDll_startUpdate();
}

void chchuffycont_selectOption(Actor *arg0, s32 arg1) {
    s32 i;
    s32 count = 0;
    for (i = 0; i != 7; i++) {
        if (chchuffycont_isRouteAvailable(i) != 0) {
            if (count == arg1) {
                chchuffycont_selectRoute(arg0, i);
                return;
            }
            count++;
        }
    }
}

int chchuffycont_isRouteAvailable(s32 index) {
    return (D_80800B20_chchuffycont[index].unk6 == -1 || flag_getValue(D_80800B20_chchuffycont[index].unk6)) && !flag_getValue(D_80800B20_chchuffycont[index].unk2);
}

s32 chchuffycont_getRouteCount(s32 arg0) {
    s32 cnt = 0;
    s32 i;
    for (i = 0; i < 7; i++) {
        if (chchuffycont_isRouteAvailable(i)) {
            cnt++;
        }
    }
    return cnt;
}

void chchuffycont_draw(s32 arg0, s32 arg1) {
    s32 temp_v0;

    if (actor_getDrawListIndex() == 3) {
        temp_v0 = actor_getAdditionalMem(arg0, 1);
        if (temp_v0 != 0) {
            _gcnewoption_draw(temp_v0, arg1);
        }
    } else {
        func_80101870(arg0, arg1);
    }
}

s32 chchuffycont_getNextMap(s32 *arg0, s32 *arg1) {
    Struct_chchuffycont_B20 *entry;
    Struct_chchuffycont_B20 *current;
    Struct_chchuffycont_B20 *end;
    Struct_chchuffycont_B20 *end2;
    s32 section;

    if (map_getCurrent() == 0xD0) {
        entry = D_80800B20_chchuffycont;
        end = &D_80800B20_chchuffycont[7];
        do {
            if (flag_getValue(entry->unk2)) {
                break;
            }
            entry++;
        } while (entry != end);
        *arg0 = entry->unk0;
        *arg1 = 2;
        if (flag_getValue(FLAG2_66B_UNK)) {
            map_setKeepPosition();
        } else {
            section = _gcsectionDll_getMapLevel(*arg0);
            if (_gcsectionDll_getMapLevel(0xD0) != section) {
                map_setTransitionLock();
            }
        }
        flag_setValue(FLAG2_66B_UNK, 0);
        return 1;
    }
    section = map_getCurrent();
    current = D_80800B20_chchuffycont; end2 = &D_80800B20_chchuffycont[7];
    do {
        if (section == current->unk0) {
            break;
        }
        current++;
    } while (current != end2);
    if (flag_getValue(current->unk2)) {
        *arg0 = 0xD0;
        *arg1 = 1;
        if (_gcsectionDll_getMapLevel(0xD0) != D_8012762C) {
            map_setTransitionLock();
        }
        return 1;
    }
    return 0;
}

s32 chchuffycont_getPreviousMap(s32 *arg0, s32 *arg1) {
    s32 map;
    s32 ret;
    s32 section;
    Struct_chchuffycont_B20 *entry;
    Struct_chchuffycont_B20 *current;
    Struct_chchuffycont_B20 *end;
    Struct_chchuffycont_B20 *end2;

    map = map_getCurrent();
    ret = FALSE;
    if (map == 0x121) {
        if (!flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED)) {
            *arg0 = 0xD7;
            *arg1 = 3;
        } else {
            entry = D_80800B20_chchuffycont; end = &D_80800B20_chchuffycont[7];
            do {
                if (flag_getValue(entry->unk2)) {
                    break;
                }
                entry++;
            } while (entry != end);
            *arg0 = entry->unk0;
            *arg1 = 3;
        }
        section = _gcsectionDll_getMapLevel(*arg0);
        if (section != _gcsectionDll_getMapLevel(0x121)) {
            map_setTransitionLock();
        }
        ret = TRUE;
    } else {
        current = D_80800B20_chchuffycont; end2 = &D_80800B20_chchuffycont[7];
        do {
            if (map == current->unk0) {
                break;
            }
            current++;
        } while (current != end2);
        if (flag_getValue(current->unk2) || (map == 0xD7 && !flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED))) {
            *arg0 = 0x121;
            *arg1 = 1;
            ret = TRUE;
            if (_gcsectionDll_getMapLevel(0x121) != D_8012762C) {
                map_setTransitionLock();
            }
        }
    }
    return ret;
}

void chchuffycont_updateSound(s32 arg0) {
    _subaddieaudioloop_update(arg0, D_80800B78_chchuffycont, 1, D_80800B68_chchuffycont);
}

ActorData* chchuffycont_getActorData()
{
    return &D_80800B84_chchuffycont;
}

void chchuffycont_setCameraSection(void) {
    Struct_chchuffycont_B20 *entry;
    Struct_chchuffycont_B20 *end;

    entry = D_80800B20_chchuffycont; end = &D_80800B20_chchuffycont[7];
    do {
        if (flag_getValue(entry->unk2)) {
            break;
        }
        entry++;
    } while (entry != end);
    _gcsectionDll_getMapLevel(entry->unk0);
}
