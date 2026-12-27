#include "common.h"
#include "gameflags.h"

typedef struct {
    u8 pad0[0x72];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chklungospiral_60;

typedef struct {
    u8 pad0[0x6C];
    s32 unk6C;
} Struct_klungo_spiral_arg0;

typedef struct {
    u8 pad0[0x6C];
    u32 pad6C_9 : 23;
    u32 unk6C_0 : 9;
} Struct_chklungospiral_2FC;

typedef struct {
    u8 pad0[0x6C];
    u8 pad6C[2];
    u16 unk6E;
} Struct_chklungospiral_430;

s32 actor_findReachedAnimTime(Actor *, f32 *);
void camShake_play(s32, f32, f32);
void rumble_playEven(s32, f32, f32);
s32 actor_isAnimAt(Actor *, f32);
s32 _subaddiemarker_findPoints(Actor *, s32, s32, f32 *, s32);
s32 subaddieDll_findSurfaceRegion(Actor *, f32 *);
void actor_setPathSpeed(Actor *, f32);
void func_80105BAC(Actor *);
s32 _subaddiedialog_show(ActorMarker *, u32, u32, f32 *, u32);
void func_80102424(Actor *, s32);
void *_suexpression_initActorData(Actor *, u32, s16);
void _suexpression_free(Actor *, u32);
s32 actor_preDraw(Actor *);
void modelRender_setAppendageVisibility(s32, s32);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void func_80105834(Actor *);
void actor_playFootstep(Actor *, s32);
s32 actor_isAtPathEnd(Actor *);
void _suexpression_update(void *, ActorMarker *, u32);
void _gcdialogcamera_setScaledView(f32 *, f32);
void _gcdialogcamera_setFocusPosition(f32 *);
void _gcdialogcamera_setFocusRotation(f32 *);
void _gcdialogcamera_updatePlayerCamera(void);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);

s32 chklungospiral_handleCameraEvent(Struct_klungo_spiral_arg0 *arg0, s32 arg1, s32 arg2);
void chklungospiral_startDialogueCamera(Actor *this, s32 arg1, s32 arg2);
void chklungospiral_switchToActorCamera(s32 *arg0, s32 arg1, s32 arg2);
s32 chklungospiral_stopCamera(Actor *actor);
void chklungospiral_playImpactSound(Actor *actor);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chklungospiral_Anim;

void func_80102EC0(Actor *);
void chklungospiral_updateState(Actor *this);
void actor_drawWithOnscreenEvent(Actor *, GraphicsBuffers *);
void chklungospiral_init(Actor *actor);
Actor *func_80107C2C(void *, s32, void *, s32, Prop *);
s32 chklungospiral_eventHandler(Actor *actor, s32 event, s32 arg2);

f32 D_808005F0_chklungospiral[4] = { 180.0f, 200.0f, 200.0f, 130.0f };

Struct_chklungospiral_Anim D_80800600_chklungospiral[4] = {
    { 0.0f, 0, 0 },
    { 7.67f, 0x25C, 1 },
    { 7.67f, 0x25C, 1 },
    { 0.7f, 0x264, 1 },
};

ActorData D_80800620_chklungospiral = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4EC,
    /*0x4*/ 0x707,
    /*0x6*/ 1,
    /*0x8*/ D_80800600_chklungospiral,
    /*0xC*/ func_80102EC0,
    /*0x10*/ chklungospiral_updateState,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0x3C,
    /*0x22*/ 0,
    /*0x24*/ 0x4004,
    /*0x26*/ 0x120,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chklungospiral_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x1416,
    /*0x40*/ chklungospiral_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80800668_chklungospiral[3] = { 0.0f, 0.5f, -1.0f };
s32 D_80800674_chklungospiral[5] = { 0x00130417, 0x000D00F3, 0x010C0001, 0x03201D4C, 0x00000000 };
f32 D_80800688_chklungospiral[6] = { 0.06f, 0.15f, 0.24f, 0.53f, 0.61f, -1.0f };

ActorData* chklungospiral_getActorData()
{
    return &D_80800620_chklungospiral;
}

void chklungospiral_init(Actor *actor) {
    f32 position[6];

    _subaddiemarker_findPoints(actor, 0x154, 0x33, position, 1);
    _subaddieDll_findSurfaceRegion(actor, position);
    actor_setPathSpeed(actor, 300.0f);
    func_80105BAC(actor);
}

void chklungospiral_updateState(Actor *this) {
    switch (((Struct_chklungospiral_60 *)this)->unk72_10) {
        case 1:
            if (actor_isWithinActiveRegion(this)) {
                func_80102424(this, 2);
                chklungospiral_switchToActorCamera(this, 0xF, 0x30);
            }
            break;
        case 2:
            chklungospiral_playImpactSound(this);
            break;
        case 3:
            func_80105834(this);
            actor_playFootstep(this, (s32)D_80800668_chklungospiral);
            if (actor_isAtPathEnd(this)) {
                chklungospiral_stopCamera(this);
                actor_mark_delete(this);
                flag_setValueTrue(FLAG_03C_FTT_CS_KLUNGO_INTRO);
            }
            break;
    }
    if (actor_getAdditionalMem(this, 1) != NULL) {
        _suexpression_update(actor_getAdditionalMem(this, 1), this->marker, 0);
    }
}

s32 chklungospiral_eventHandler(Actor *actor, s32 event, s32 arg2) {
    switch (event) {
        case 0xB:
            if (arg2 == 0xF) {
                chklungospiral_startDialogueCamera(actor, 3, 1);
                _subaddiedialog_show(actor->marker, 0x1638, 0xE, NULL, 0xAB);
                return 4;
            }
            return 3;
        case 0x2E:
            chklungospiral_switchToActorCamera(actor, 0x16, 0x30);
            func_80102424(actor, 3);
            break;
        case 0x57:
            return chklungospiral_handleCameraEvent(actor, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
        case 0x29:
            _suexpression_initActorData(actor, 1, 0xAB);
            break;
        case 0x2A:
            _suexpression_free(actor, 1);
            break;
        case 0x1F:
            actor_preDraw(actor);
            modelRender_setAppendageVisibility(3, 0);
            break;
        default:
            return 0;
    }
    return 1;
}

s32 chklungospiral_handleCameraEvent(Struct_klungo_spiral_arg0 *arg0, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0) {
        if ((arg0->unk6C & 0x1FF) != 2) {
            chklungospiral_startDialogueCamera(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chklungospiral_startDialogueCamera(Actor *this, s32 arg1, s32 arg2) {
    switch (((Struct_chklungospiral_2FC *)this)->unk6C_0) {
        case 0:
            _capod_entrypoint_2(this->marker, 0xC, 0);
        case 1:
            _capod_entrypoint_8(1);
            ((Struct_chklungospiral_2FC *)this)->unk6C_0 = 2;
            _gcdialogcamera_setScaledView(D_808005F0_chklungospiral, *(f32 *)((u8 *)this + 0x38));
            _gcdialogcamera_setFocusPosition(this->position);
            _gcdialogcamera_setFocusRotation((f32 *)((u8 *)this + 0x44));
            _gcdialogcamera_updatePlayerCamera();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}

void chklungospiral_switchToActorCamera(s32 *arg0, s32 arg1, s32 arg2) {
    s32 temp_t6;

    temp_t6 = (*(s32 *)((s8 *)(arg0) + 0x6C)) & 0x1FF;
    switch (temp_t6) {                              /* irregular */
    case 0:
        _capod_entrypoint_2((*(s32 *)((s8 *)(arg0) + 0)), 0xC, arg2, arg0);
        /* fallthrough */
    case 2:
        (*(u16 *)((s8 *)(arg0) + 0x6E)) = (u16) (((*(u16 *)((s8 *)(arg0) + 0x6E)) & 0xFE00) | 1);
        /* fallthrough */
    case 1:
        _capod_entrypoint_6((*(s32 *)((s8 *)(arg0) + 0)), arg1, arg2, arg0);
        return;
    }
}

s32 chklungospiral_stopCamera(Actor *actor) {
    Struct_chklungospiral_430 *data = (Struct_chklungospiral_430 *)actor;
    if (actor->unk6C_0 != 0) {
        _capod_entrypoint_3(0);
        data->unk6E &= 0xFE00;
        return 1;
    }
    return 0;
}

void chklungospiral_playImpactSound(Actor *actor) {
    if (actor->unk7C_12) {
        if (actor_findReachedAnimTime(actor, D_80800688_chklungospiral)) {
            rumble_playEven(0, 0.8f, 0.3f);
            camShake_play(0, 5.0f, 0.7f);
            _subaddieaudioquick_playSound(actor, actor->position, D_80800674_chklungospiral);
        } else if (actor_isAnimAt(actor, 0.7f)) {
            rumble_playEven(0, 1.0f, 0.4f);
            camShake_play(0, 10.0f, 0.8f);
            _subaddieaudioquick_playSound(actor, actor->position, D_80800674_chklungospiral);
        }
    }
}
