#include "common.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
} Struct_ch_dumbwaiterlift_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chdumbwaiterlift_arg2;

typedef struct {
    u8 unk0;
    u8 pad1[7];
} Struct_chdumbwaiterlift_BC6;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 pad7;
} Struct_chdumbwaiterlift_9B8;

void _subaddieaudioloop_update(Actor *, f32 *, s32, s32 *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void *actor_getAdditionalMem(Actor *, u32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
s32 timer_reachedZero(f32 *);
void _gcnewoption_entrypoint_16();
void _gcnewoption_setNoTitle();
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void func_80101FDC(Actor *, u32);
s32 _capod_entrypoint_22(void);
void _gcnewoption_update(s32);
void _gcnewoption_freeActor(Actor *, u32);
void actor_setDrawListMask(Actor*, u32);
void flag_setValueTrue(s32);
u32 _gcgoto_warpToMap(u32, u32);
void _gcnewoption_initActor(Actor *, u32, u32 (*)(), u32, s32);
void _gcnewoption_setOptionCount(void *, u32);
void _gcnewoption_setTotalOptionCount(void *, u32);
void _gcnewoption_setMode(void *, u8);
void _gcnewoption_start(void *);
s32 map_getCurrent(void);
u32 character_getActiveIndex(void);
void character_setIdealRotation(s32, f32*);
void _capod_entrypoint_2(ActorMarker *, u32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_updatePlayerCamera(void);
s32 _capod_entrypoint_11(s32, void *);
void _capod_entrypoint_7(s32, s32);
void _gcnewoption_setOptionText(s32, s32, s16);
s32 map_getReturnMap(void);
void _subaddieDll_entrypoint_4(Actor *, u32);
void character_applySwapControlState(s32, s32);
void character_warpToPosition(s32, f32 *);
void character_setRotation(s32, f32 *);
s32 _capod_entrypoint_21(ActorMarker *, ActorMarker *, s32, s32);
s32 _gcnewoption_setTitleScroll(s32, s32, s32, s32, f32);    /* extern */
s32 _gcnewoption_setTitleTextId(s32, s32);               /* extern */
s32 _gcnewoption_setLayout(s32, s32, s32, s32, f32, f32); /* extern */
void _chmrtannoy_playAlarmSound(void);
void _capod_entrypoint_3(u32);

void chdumbwaiterlift_startRide(Actor *this);
void chdumbwaiterlift_initMenuOptions(s32 arg0, s32 arg1);
void chdumbwaiterlift_updateOptions(s32 arg0);
void chdumbwaiterlift_updateMenuEvent(Actor *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 chdumbwaiterlift_openConversation(Actor *arg0);
void chdumbwaiterlift_openMenu(Actor *this);
s32 chdumbwaiterlift_getCurrentFloor(void);
s32 chdumbwaiterlift_getPendingFloor(void);
s32 chdumbwaiterlift_getDestinationFloor(s32 arg0);
void chdumbwaiterlift_startCamera(Actor *this);
void chdumbwaiterlift_stopCamera(Actor *arg0);

void chdumbwaiterlift_update(Actor *this);
void func_80105834(Actor *);
void chdumbwaiterlift_draw(Struct_ch_dumbwaiterlift_arg0 *arg0, s32 arg1);
void chdumbwaiterlift_free(Struct_ch_dumbwaiterlift_arg0 *arg0);
void chdumbwaiterlift_init(s32 arg0);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chdumbwaiterlift_eventHandler(Actor *this, s32 arg1, Struct_chdumbwaiterlift_arg2 arg2);

Struct_chdumbwaiterlift_9B8 D_80800BC0_chdumbwaiterlift[5] = {
    { 257, 15, 0xA09, 28, 142 },
    { 262, 15, 0xA0A, 5, 64 },
    { 264, 9, 0xA0B, 2, 16 },
    { 267, 9, 0xA0C, 3, 4 },
    { 270, 9, 0xA0D, 1, 12 },
};

ActorData D_80800BE8_chdumbwaiterlift = {
    /*0x0*/ 0xA6,
    /*0x2*/ 0x3E0,
    /*0x4*/ 0x7AB,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chdumbwaiterlift_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chdumbwaiterlift_draw,
    /*0x18*/ 0x1F4,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2000,
    /*0x26*/ 0x804,
    /*0x28*/ chdumbwaiterlift_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdumbwaiterlift_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8008,
    /*0x3E*/ 0x412,
    /*0x40*/ chdumbwaiterlift_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_80800C30_chdumbwaiterlift[4] = { 0x001305B9, 0x0002000E, 0x00F3010C, 0x00190000 };
s32 D_80800C40_chdumbwaiterlift[3] = { 0x001304C7, 0x00180002, 0x00000000 };

ActorData* chdumbwaiterlift_getActorData()
{
    return &D_80800BE8_chdumbwaiterlift;
}

void chdumbwaiterlift_init(s32 arg0) {
    ml_vec3f_copy(arg0 + 0x28, arg0 + 4, arg0);
    actor_setDrawListMask(arg0, 2);
}

void chdumbwaiterlift_update(Actor *this) {
    s32 playing = (s32)this->unk70_10 == 2 || (s32)this->unk70_10 == 6;

    if (playing || (!playing && this->unk5F)) {
        _subaddieaudioloop_update(this, this->position, playing, D_80800C30_chdumbwaiterlift);
    }
    switch (this->unk70_10) {
        case 1:
            chdumbwaiterlift_openConversation(this);
            break;
        case 2: {
            s32 done = timer_reachedZero(&this->unk58);
            f32 progress;

            progress = ml_map_f(this->unk58, 0.0f, 3.0f, 1.0f, 0.0f);
            ml_vec3f_interpolate(this->position, &this->actorDataf[4], this->actorDataf, progress);
            if (done) {
                _subaddieaudioquick_playSound(this, this->position, D_80800C40_chdumbwaiterlift);
                func_80101FDC(this, 1);
                _subaddieDll_entrypoint_4(this, 0);
                _capod_entrypoint_22();
            }
            break;
        }
        case 3:
            chdumbwaiterlift_openMenu(this);
            break;
        case 4:
            _gcnewoption_update(actor_getAdditionalMem(this, 0));
            break;
        case 5:
            _gcnewoption_freeActor(this, 0);
            func_80101FDC(this, 1);
            actor_setDrawListMask(this, 2);
            break;
        case 6: {
            s32 done = timer_reachedZero(&this->unk58);
            f32 progress;

            progress = ml_map_f(this->unk58, 0.0f, 3.0f, 1.0f, 0.0f);
            ml_vec3f_interpolate(this->position, &this->actorDataf[4], this->actorDataf, progress);
            if (done) {
                flag_setValueTrue(D_80800BC0_chdumbwaiterlift[chdumbwaiterlift_getCurrentFloor()].unk4);
                _subaddieDll_entrypoint_4(this, 0);
                _gcgoto_warpToMap(D_80800BC0_chdumbwaiterlift[this->unk6C_0].unk0, D_80800BC0_chdumbwaiterlift[this->unk6C_0].unk2);
            }
            break;
        }
    }
}

void chdumbwaiterlift_free(Struct_ch_dumbwaiterlift_arg0 *arg0) {
    if (((u32) arg0->unk72 >> 0xA) == 6) {
        camera_stopLetterbox(0, 0);
    }
    if (actor_getAdditionalMem(arg0, 0) != 0) {
        _gcnewoption_freeActor(arg0, 0);
    }
}

s32 chdumbwaiterlift_eventHandler(Actor *this, s32 arg1, Struct_chdumbwaiterlift_arg2 arg2) {
    switch (arg1) {
        case 0x2E:
            chdumbwaiterlift_stopCamera(this);
            func_80101FDC(this, 1);
            break;
        case 0x95:
            chdumbwaiterlift_startRide(this);
            break;
        case 0x20:
            chdumbwaiterlift_updateMenuEvent(this, event_getPointerArg(this), arg2.unk0, arg2.unk2);
            break;
        default:
            return 0;
    }
    return 1;
}

void chdumbwaiterlift_draw(Struct_ch_dumbwaiterlift_arg0 *arg0, s32 arg1) {
    if (actor_getDrawListIndex() == 3) {
        if (((u32) arg0->unk72 >> 0xA) == 4) {
            _gcnewoption_draw(actor_getAdditionalMem(arg0, 0), arg1);
        }
    } else {
        func_80101870(arg0, arg1);
    }
}

void chdumbwaiterlift_startRide(Actor *this) {
    s32 player;
    s32 map;
    s32 floor;
    s32 targetFloor;

    player = character_getActiveIndex();
    map = map_getReturnMap();
    floor = chdumbwaiterlift_getCurrentFloor();
    if (map == D_80800BC0_chdumbwaiterlift[floor].unk2) {
        targetFloor = chdumbwaiterlift_getPendingFloor();
        ml_vec3f_copy(this->actorDataf, this->position);
        this->position[1] += (targetFloor < floor) ? -150.0f : 150.0f;
        ml_vec3f_copy(&this->actorDataf[4], this->position);
        this->unk58 = 3.0f;
        func_80101FDC(this, 2);
        _subaddieDll_entrypoint_4(this, 1);
        character_applySwapControlState(player, 1);
        character_warpToPosition(player, this->position);
        character_setRotation(player, this->rotation);
        _capod_entrypoint_21(this->marker, NULL, D_80800BC0_chdumbwaiterlift[floor].unk6, 0x2010);
    }
}

void chdumbwaiterlift_initMenuOptions(s32 arg0, s32 arg1) {
    _gcnewoption_setTitleScroll(arg1, 0, 1, 4, 4.0f);
    _gcnewoption_setLayout(arg1, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_setTitleTextId(arg1, 0xA3);
}

void chdumbwaiterlift_updateOptions(s32 arg0) {
    s32 option;
    s32 i;

    option = 0;
    for (i = 0; i != 5; i++) {
        if (map_getCurrent() != D_80800BC0_chdumbwaiterlift[i].unk0) {
            _gcnewoption_setOptionText(arg0, option, i + 0xA);
            _gcnewoption_setOptionOff(arg0, option);
            _gcnewoption_setOptionTextId(arg0, option, D_80800BC0_chdumbwaiterlift[i].pad7);
            option++;
        }
    }
}

void chdumbwaiterlift_updateMenuEvent(Actor *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp34;
    s32 sp30;

    switch (arg3) {
    case 0:
        chdumbwaiterlift_updateOptions(arg1);
        break;
    case 2:
        chdumbwaiterlift_stopCamera(arg0);
        func_80101FDC(arg0, 5);
        break;
    case 3:
        sp34 = chdumbwaiterlift_getDestinationFloor(arg2);
        sp30 = chdumbwaiterlift_getCurrentFloor();
        arg0->unk6C_0 = sp34;
        ml_vec3f_copy(&arg0->actorDataf[4], arg0->position);
        ml_vec3f_copy(arg0->actorDataf, arg0->position);
        arg0->actorDataf[1] += (sp34 < sp30) ? -150.0f : 150.0f;
        arg0->unk58 = 3.0f;
        func_80101FDC(arg0, 6);
        character_setPendingCoords(character_getActiveIndex(), arg0->position);
        character_setIdealRotation(character_getActiveIndex(), arg0->rotation);
        chdumbwaiterlift_stopCamera(arg0);
        _capod_entrypoint_21(arg0->marker, 0, D_80800BC0_chdumbwaiterlift[sp30].unk6, 0x2010);
        _subaddieDll_entrypoint_4(arg0, 1);
        break;
    }
}

s32 chdumbwaiterlift_openConversation(Actor *arg0) {
    if (_subaddiedialog_isPlayerPressingButton(arg0->position, 0x50, 0) == 0) return;
    if (activePlayer_includedInTransformMask(0x40) == 0) {
        _chmrtannoy_playAlarmSound();
        chdumbwaiterlift_startCamera(arg0);
        _subaddiedialog_show(arg0->marker, 0x133F, 0xF, 0, 0xA3);
        func_80101FDC(arg0, 7);
    } else {
        func_80101FDC(arg0, 3);
    }
}

void chdumbwaiterlift_openMenu(Actor *this) {
    void *mem;

    _gcnewoption_initActor(this, 0, _gcnewoption_entrypoint_16, _gcnewoption_setNoTitle, 0x184E);
    mem = actor_getAdditionalMem(this, 0);
    _gcnewoption_setOptionCount(mem, 4);
    _gcnewoption_setTotalOptionCount(mem, 4);
    _gcnewoption_setMode(mem, 0);
    chdumbwaiterlift_initMenuOptions(this, mem);
    _gcnewoption_start(mem);
    func_80101FDC(this, 4);
    chdumbwaiterlift_startCamera(this);
    actor_setDrawListMask(this, 0xA);
}

s32 chdumbwaiterlift_getCurrentFloor(void) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 5; i++) {
        if (map == D_80800BC0_chdumbwaiterlift[i].unk0) {
            return i;
        }
    }
    return -1;
}

s32 chdumbwaiterlift_getPendingFloor(void) {
    s32 i;
    for (i = 0; i < 5; i++) {
        if (flag_getValue(D_80800BC0_chdumbwaiterlift[i].unk4)) {
            flag_setValueFalse(D_80800BC0_chdumbwaiterlift[i].unk4);
            return i;
        }
    }
    return -1;
}

s32 chdumbwaiterlift_getDestinationFloor(s32 arg0) {
    s32 map = map_getCurrent();
    s32 n = 0;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (map != D_80800BC0_chdumbwaiterlift[i].unk0) {
            if (arg0 == n) {
                return i;
            }
            n++;
        }
    }
    return -1;
}

void chdumbwaiterlift_startCamera(Actor *this) {
    f32 rotation[3];

    if (!this->unk64_20) {
        ml_vec3f_assign_value(rotation, 0.0f, this->rotation[1], 0.0f);
        character_setIdealRotation(character_getActiveIndex(), rotation);
        _capod_entrypoint_2(this->marker, 0x1B, 0x10);
        _capod_entrypoint_8(1);
        _gcdialogcamera_updatePlayerCamera();
        _capod_entrypoint_11(1, rotation);
        _capod_entrypoint_7(5, 0);
        _subaddieDll_entrypoint_4(this, 1);
        this->unk64_20 = TRUE;
    }
}

void chdumbwaiterlift_stopCamera(Actor *arg0) {
    if (arg0->unk64_20) {
        _capod_entrypoint_3(0);
        _subaddieDll_entrypoint_4(arg0, 0);
        arg0->unk64_20 = FALSE;
    }
}
