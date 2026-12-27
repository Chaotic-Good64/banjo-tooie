#include "ch/door.h"
#include "gameflags.h"

typedef struct {
    u16 unk0;
    u8 cutscene;
    u8 unk3;
    u16 hasCamera : 1;
    u16 flag : 15;
    s16 unk6;
} Struct_chdoor_Camera;

typedef struct {
    s16 open;
    s16 close;
    s16 sfxId;
    s16 unk6;
    s16 unk8;
} Struct_chdoor_Sfx;

typedef struct {
    u32 flags;
    s16 openFlag;
    s16 unk6;
    u32 type : 6;
    u32 toggle : 1; // open or close as soon as the current movement is done
    u32 unk8_16 : 9;
    s32 duration : 16; // the times are in 1/256 s
    s16 openDelay;
    s16 closeDelay;
    s16 closedPosition[3]; // rotating doors: [0] open angle, [1] closed angle
    s16 openPosition[3];
    s16 openRoll;
    Struct_chdoor_Camera camera[2]; // 0: open, 1: close
    s16 loopSfxId;
    s16 unk30;
    s16 unk32;
    Struct_chdoor_Sfx startSfx;
    Struct_chdoor_Sfx endSfx;
} Struct_chdoor;

s32 _capod_hasUcamPassedTime(f32);
void _capod_entrypoint_13(ActorMarker *, ActorMarker *, u32, u32);
s32 _glcutDll_isCutsceneActive(u32);
s32 _subaddieaudioloop_update(Actor *, f32 *, u32, u32 *);
void _subaddieaudioloop_freeActorSource(Actor *);
void _subaddieaudioquick_playSound(Actor *, f32 *, s32 *);
void _subaddiefade_setAlpha(Actor *, s32);
s32 _sudeflect_updateBoxPlayerCollisions(f32 *, f32 *, f32 *, f32 *, s32);
void _chdoormake_setMotionSpeed(Actor *, f32);
void actor_mark_delete(Actor *);
void character_getCoords(s32, f32[3]);
f32 character_getYaw(u32);
s32 event_sendToActor(Actor *, s32, s32);
s32 flag_getValue(GameFlag);
s32 flag_getAndSetValue(GameFlag, s32);
void flag_setValue(GameFlag, s32);
void sfxsource_setSoundListPitch(f32);
void sfxsource_setSoundListVolume(s32);
void sfxsource_setSoundId(s32);
void camShake_setFalloffRange(s32, f32, f32);
s32 func_800E1610(s32, f32, f32, f32 *);
s32 ml_isSegmentCrossingXZ(f32[3], f32[3], f32[3], f32[3]);
f32 ml_mapEaseInOut_f(f32, f32, f32, f32, f32);
void func_80101FDC(Actor *, u32);
void actor_updateMarkerTransform(Actor *);
void func_80103110(Actor *, u32);
s32 actor_getModelBoundingBox(Actor *, f32 *, f32 *);
void actor_disableMarkerCollision(Actor *);
void actor_enableMarkerCollision(Actor *);
f32 mlAbsF(f32);
f32 ml_balancedNormalizeAngle_diff_f(f32, f32);
f32 ml_cosf(f32);
f32 ml_sinf();
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_interpolate(f32 *, f32 *, f32 *, f32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void rumble_playEven(s32, f32, f32);
void soundEffect_play(s32);
s32 timer_reachedZero(f32 *);

void chdoor_updateMotion(Actor *arg0);
void chdoor_updateLoopSound(Actor *arg0);
void chdoor_startOpening(Actor *arg0);
void chdoor_restoreMotionState(Actor *arg0);
void chdoor_setState(Actor *arg0, s32 arg1);
void chdoor_startConfiguredCamera(Actor *arg0, s32 arg1);
void chdoor_setOpenFlag(Actor *arg0, s32 arg1);
s32 chdoor_toggleWhenCrossed(Actor *arg0, s32 arg1);

s32 D_808015B0_chdoor[3] = { 0x0021001D, 0x001E0002, 0x00000000 };

void chdoor_update(Actor *arg0) {
    chdoor_updateMotion(arg0);
    chdoor_updateLoopSound(arg0);
}

void chdoor_setMotionProgress(Actor *arg0, f32 arg1);
void chdoor_playEndSound(Actor *arg0, s32 arg1);

void chdoor_updateMotion(Actor *arg0) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);
    s32 cutscene;
    f32 openTime;
    s32 opened;
    s32 pad[2];
    f32 closeTime;
    s32 closed;

    switch (arg0->unk70_10) {
    case 1:
        if (mem->flags & 4) {
            if (flag_getValue(mem->openFlag)) {
                chdoor_startOpening(arg0);
            }
        } else if ((cutscene = mem->camera[0].cutscene) && _glcutDll_isCutsceneActive(cutscene)) {
            chdoor_startOpening(arg0);
        }
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            chdoor_setState(arg0, 3);
        }
        break;
    case 3:
        openTime = arg0->unk58;
        opened = timer_reachedZero(&arg0->unk58);
        chdoor_setMotionProgress(arg0, ml_mapEaseInOut_f(arg0->unk58, 0.0f, mem->duration * 0.00390625f, 1.0f, 0.0f));
        if (0.2f <= openTime && arg0->unk58 < 0.2f) {
            chdoor_playEndSound(arg0, 1);
        }
        if (opened) {
            chdoor_setState(arg0, 4);
            event_sendToActor(arg0, 0x9D, 0);
        }
        break;
    case 4:
        if (mem->flags & 2) {
            if (mem->flags & 4) {
                if (!flag_getValue(mem->openFlag)) {
                    chdoor_restoreMotionState(arg0);
                }
            } else if ((cutscene = mem->camera[1].cutscene) && _glcutDll_isCutsceneActive(cutscene)) {
                chdoor_restoreMotionState(arg0);
            }
            if (mem->flags & 0x400) {
                chdoor_restoreMotionState(arg0);
            }
        }
        break;
    case 5:
        if (timer_reachedZero(&arg0->unk58)) {
            chdoor_setState(arg0, 6);
        }
        break;
    case 6:
        closeTime = arg0->unk58;
        closed = timer_reachedZero(&arg0->unk58);
        chdoor_setMotionProgress(arg0, ml_mapEaseInOut_f(arg0->unk58, 0.0f, mem->duration * 0.00390625f, 0.0f, 1.0f));
        if (0.2f <= closeTime && arg0->unk58 < 0.2f) {
            chdoor_playEndSound(arg0, 0);
        }
        if (closed) {
            chdoor_setState(arg0, 1);
            event_sendToActor(arg0, 0x9E, 0);
        }
        break;
    }
}

// Places the door between closed (0.0) and open (1.0).
void chdoor_setMotionProgress(Actor *arg0, f32 arg1) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);
    f32 sp78[3];
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    s32 pad;
    f32 sp44[3];
    f32 sp38[3];

    switch (mem->type) {
    case 1:
        arg0->rotation[1] = mem->closedPosition[1] + ml_balancedNormalizeAngle_diff_f(mem->closedPosition[0], mem->closedPosition[1]) * arg1;
        break;
    case 2:
        ml_vec3s_to_vec3f(sp78, mem->closedPosition);
        ml_vec3s_to_vec3f(sp6C, mem->openPosition);
        ml_vec3f_interpolate(arg0->position, sp78, sp6C, arg1);
        break;
    case 3:
        arg0->rotation[0] = mem->closedPosition[1] + ml_balancedNormalizeAngle_diff_f(mem->closedPosition[0], mem->closedPosition[1]) * arg1;
        break;
    case 4:
        ml_vec3s_to_vec3f(sp60, mem->closedPosition);
        ml_vec3s_to_vec3f(sp54, mem->openPosition);
        ml_vec3f_interpolate(arg0->position, sp60, sp54, arg1);
        arg0->rotation[2] = mem->openRoll * 0.00390625f * arg1;
        break;
    case 5:
        _subaddiefade_setAlpha(arg0, (s32)((1.0f - arg1) * 255.0f));
        break;
    }
    actor_updateMarkerTransform(arg0);
    if (mem->flags & 0x10000) {
        actor_getModelBoundingBox(arg0, sp44, sp38);
        _sudeflect_updateBoxPlayerCollisions(arg0->position, arg0->rotation, sp44, sp38, 2);
    }
}

void chdoor_updateLoopSound(Actor *arg0) {
    s32 moving = FALSE;
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);

    if (arg0->unk70_10 == 3 || arg0->unk70_10 == 6) {
        moving = TRUE;
    }
    if (mem->loopSfxId && (moving || (!moving && arg0->unk5F))) {
        sfxsource_setSoundId(mem->loopSfxId);
        sfxsource_setSoundListVolume(mem->unk30);
        sfxsource_setSoundListPitch(mem->unk32 * 0.00390625f);
        _subaddieaudioloop_update(arg0, arg0->position, moving, (u32 *)D_808015B0_chdoor);
    }
}

void chdoor_playStartSound(Actor *arg0, s32 opening) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->startSfx.sfxId && ((opening && mem->startSfx.open) || (!opening && mem->startSfx.close))) {
        sfxsource_setSoundId(mem->startSfx.sfxId);
        sfxsource_setSoundListVolume(mem->startSfx.unk6);
        sfxsource_setSoundListPitch(mem->startSfx.unk8 * 0.00390625f);
        _subaddieaudioquick_playSound(arg0, arg0->position, D_808015B0_chdoor);
    }
}

void chdoor_playEndSound(Actor *arg0, s32 opening) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->endSfx.sfxId && ((opening && mem->endSfx.open) || (!opening && mem->endSfx.close))) {
        sfxsource_setSoundId(mem->endSfx.sfxId);
        sfxsource_setSoundListVolume(mem->endSfx.unk6);
        sfxsource_setSoundListPitch(mem->endSfx.unk8 * 0.00390625f);
        _subaddieaudioquick_playSound(arg0, arg0->position, D_808015B0_chdoor);
    }
}

void chdoor_startOpening(Actor *arg0) {
    Struct_chdoor *mem;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    state = mem->openDelay ? 2 : 3;
    if (flag_getValue(FLAG3_9CC_UNK)) {
        if ((mem->flags & 0x4000) && (!(mem->flags & 0x80) || !flag_getValue(mem->camera[0].flag))) {
            state = 7;
        }
        chdoor_setState(arg0, state);
        switch (mem->type) {
            case 1:
                arg0->rotation[1] = mem->closedPosition[1];
                break;
            case 2:
                ml_vec3s_to_vec3f(arg0->position, mem->closedPosition);
                break;
            case 3:
                arg0->rotation[0] = mem->closedPosition[1];
                break;
            case 4:
                ml_vec3s_to_vec3f(arg0->position, mem->closedPosition);
                arg0->rotation[2] = 0.0f;
                break;
            case 5:
                _subaddiefade_setAlpha(arg0, 0xFF);
                break;
        }
        actor_updateMarkerTransform(arg0);
    }
}

void chdoor_restoreMotionState(Actor *arg0) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);
    s32 state = mem->closeDelay ? 5 : 6;

    if ((mem->flags & 0x4000) && (!(mem->flags & 0x80) || !flag_getValue(mem->camera[1].flag))) {
        state = 8;
    }
    chdoor_setState(arg0, state);
    switch (mem->type) {
        case 1:
            arg0->rotation[1] = mem->closedPosition[0];
            break;
        case 2:
            ml_vec3s_to_vec3f(arg0->position, mem->openPosition);
            break;
        case 3:
            arg0->rotation[0] = mem->closedPosition[0];
            break;
        case 4:
            ml_vec3s_to_vec3f(arg0->position, mem->openPosition);
            arg0->rotation[2] = mem->openRoll * 0.00390625f;
            break;
        case 5:
            _subaddiefade_setAlpha(arg0, 0);
            break;
    }
    actor_updateMarkerTransform(arg0);
}

void chdoor_reverseMotion(Actor *arg0) {
    Struct_chdoor *mem;
    f32 sp28;
    s16 sp26;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 1:
    case 2:
    case 7:
        sp26 = mem->openDelay;
        mem->openDelay = 0;
        chdoor_startOpening(arg0);
        mem->openDelay = sp26;
        break;
    case 6:
        sp28 = (mem->duration * 0.00390625f) - arg0->unk58;
        chdoor_setState(arg0, 3);
        arg0->unk58 = sp28;
        break;
    case 3:
        sp28 = (mem->duration * 0.00390625f) - arg0->unk58;
        chdoor_setState(arg0, 6);
        arg0->unk58 = sp28;
        break;
    case 4:
    case 5:
    case 8:
        sp26 = mem->closeDelay;
        mem->closeDelay = 0;
        chdoor_restoreMotionState(arg0);
        mem->closeDelay = sp26;
        break;
    }
}

// Changes the state of the door.
void chdoor_setState(Actor *arg0, s32 arg1) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);
    s32 state = arg0->unk70_10;
    s32 sp24 = (mem->flags & 4) ? TRUE : FALSE;
    s32 sp20 = (mem->flags & 8) ? TRUE : FALSE;

    if (mem->toggle) {
        switch (state) {
        case 3:
            func_80101FDC(arg0, 6);
            chdoor_startConfiguredCamera(arg0, 1);
            arg0->unk58 = mem->duration * 0.00390625f;
            break;
        case 6:
            func_80101FDC(arg0, 3);
            if (mem->openDelay == 0) {
                chdoor_startConfiguredCamera(arg0, 0);
            }
            arg0->unk58 = mem->duration * 0.00390625f;
            break;
        }
        mem->toggle = FALSE;
        return;
    }
    func_80101FDC(arg0, arg1);
    switch (arg1) {
    case 1:
        _subaddieaudioloop_freeActorSource(arg0);
        func_80103110(arg0, sp24 | sp20);
        chdoor_setOpenFlag(arg0, 0);
        if (mem->flags & 0x100) {
            camShake_setFalloffRange(func_800E1610(2, 100.0f, 0.85f, arg0->position), 1000.0f, 4000.0f);
            rumble_playEven(0, 1.0f, 0.4f);
        }
        break;
    case 2:
        chdoor_startConfiguredCamera(arg0, 0);
        arg0->unk58 = mem->openDelay * 0.00390625f;
        func_80103110(arg0, 1);
        break;
    case 3:
        if (mem->flags & 0x40) {
            soundEffect_play(0x10);
        }
        if (mem->openDelay == 0) {
            chdoor_startConfiguredCamera(arg0, 0);
        }
        arg0->unk58 = mem->duration * 0.00390625f;
        chdoor_playStartSound(arg0, 1);
        func_80103110(arg0, 1);
        chdoor_setOpenFlag(arg0, 1);
        break;
    case 4:
        _subaddieaudioloop_freeActorSource(arg0);
        func_80103110(arg0, sp24 | sp20);
        if (mem->flags & 0x800) {
            actor_disableMarkerCollision(arg0);
        }
        if (mem->flags & 0x2000) {
            arg0->unk64_16 = FALSE;
        }
        if (mem->flags & 1) {
            actor_mark_delete(arg0);
        }
        break;
    case 5:
        chdoor_startConfiguredCamera(arg0, 1);
        arg0->unk58 = mem->closeDelay * 0.00390625f;
        func_80103110(arg0, 1);
        break;
    case 6:
        if (mem->flags & 0x1000) {
            soundEffect_play(0x17);
        }
        if (mem->closeDelay == 0) {
            chdoor_startConfiguredCamera(arg0, 1);
        }
        if (mem->flags & 0x800) {
            actor_enableMarkerCollision(arg0);
        }
        if (mem->flags & 0x2000) {
            arg0->unk64_16 = TRUE;
        }
        arg0->unk58 = mem->duration * 0.00390625f;
        chdoor_playStartSound(arg0, 0);
        func_80103110(arg0, 1);
        break;
    case 7:
        chdoor_startConfiguredCamera(arg0, 0);
        func_80103110(arg0, sp20);
        break;
    case 8:
        chdoor_startConfiguredCamera(arg0, 1);
        func_80103110(arg0, sp20);
        break;
    }
}

void chdoor_startConfiguredCamera(Actor *arg0, s32 arg1) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->camera[arg1].hasCamera) {
        if ((mem->flags & 0x80) && mem->camera[arg1].flag) {
            if (!flag_getAndSetValue(mem->camera[arg1].flag, TRUE)) {
                _capod_entrypoint_13(arg0->marker, NULL, mem->camera[arg1].unk3, mem->camera[arg1].unk0);
            }
        } else {
            _capod_entrypoint_13(arg0->marker, NULL, mem->camera[arg1].unk3, mem->camera[arg1].unk0);
        }
    }
}

s32 chdoor_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);
    s32 openCutscene;
    s32 closeCutscene;

    switch (arg1) {
    case 7:
        if (arg2 != 0 && 0.0f == mem->duration * 0.00390625f) {
            _chdoormake_setMotionSpeed(arg0, arg2);
        }
        switch (arg0->unk70_10) {
        case 6:
            mem->toggle = TRUE;
            break;
        case 1:
            chdoor_startOpening(arg0);
            break;
        }
        break;
    case 8:
        if (!(mem->flags & 2)) {
            return 0;
        }
        switch (arg0->unk70_10) {
        case 3:
            mem->toggle = TRUE;
            break;
        case 4:
            chdoor_restoreMotionState(arg0);
            break;
        }
        break;
    case 0x49:
        openCutscene = mem->camera[0].cutscene;
        closeCutscene = mem->camera[1].cutscene;
        if (openCutscene != -1 && _glcutDll_isCutsceneActive(openCutscene)) {
            chdoor_startOpening(arg0);
            return 1;
        }
        if (closeCutscene != -1 && _glcutDll_isCutsceneActive(closeCutscene)) {
            chdoor_restoreMotionState(arg0);
            return 1;
        }
        return 0;
    case 0x6F:
        if (!(mem->flags & 0x200)) {
            return 0;
        }
        return chdoor_toggleWhenCrossed(arg0, arg2);
    case 0xE:
        if (!(mem->flags & 0x4000)) {
            return 2;
        }
        if (arg2 == mem->camera[0].unk3) {
            if (_capod_hasUcamPassedTime(mem->camera[0].unk6 * 0.00390625f)) {
                chdoor_setState(arg0, 3);
            }
        } else if (arg2 == mem->camera[1].unk3) {
            if (_capod_hasUcamPassedTime(mem->camera[1].unk6 * 0.00390625f)) {
                chdoor_setState(arg0, 6);
            }
        }
        return 3;
    default:
        return 0;
    }
    return 1;
}

void chdoor_setOpenFlag(Actor *arg0, s32 arg1) {
    Struct_chdoor *mem = actor_getAdditionalMem(arg0, 0);
    s32 value;

    if (mem->openFlag != -1 && !(mem->flags & 0x20)) {
        value = arg1 ? TRUE : FALSE;
        if (mem->flags & 0x10) {
            flag_setValue(mem->openFlag, value ? FALSE : TRUE);
        } else {
            flag_setValue(mem->openFlag, value);
        }
    }
}

s32 chdoor_toggleWhenCrossed(Actor *arg0, s32 arg1) {
    Struct_chdoor *mem;
    f32 pos[3];
    f32 y;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 dx;
    f32 dz;

    mem = actor_getAdditionalMem(arg0, 0);
    character_getCoords(arg1, pos);
    y = (mem->type == 2) ? mem->closedPosition[1] : arg0->position[1];
    if (mlAbsF(pos[1] - y) > 100.0f) {
        return 0;
    }
    dx = ml_cosf(arg0->rotation[1]) * 100.0f;
    dz = ml_sinf() * 100.0f;
    sp48[0] = arg0->position[0] - dx;
    sp48[2] = arg0->position[2] - dz;
    sp3C[0] = arg0->position[0] + dx;
    sp3C[2] = arg0->position[2] + dz;
    ml_vec3f_getVecFromYaw(sp30, character_getYaw(arg1), 200.0f);
    ml_vec3f_add(sp30, pos);
    if (!ml_isSegmentCrossingXZ(sp48, sp3C, pos, sp30)) {
        return 0;
    }
    chdoor_reverseMotion(arg0);
    return 1;
}
