#define MERGE_OWN_character_getRotation
#define MERGE_OWN_func_80110730
#include "core2/1EE9AB0.h"
s32 character_getRotation();

// Field layout seen in this file's helper functions (offsets only; real meaning still unknown).
typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    u8 pad1C[8];
    f32 unk24[3];
    f32 unk30;
    f32 unk34;
    f32 unk38[3];
    f32 unk44[3];
    f32 unk50[3];
    f32 unk5C[3];
    f32 unk68[3];
    f32 unk74;
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
} Struct_1EE9AB0_34;

typedef struct {
    s32 unk0;
} Struct_1EE9AB0_5C;

typedef struct {
    u8 pad0[0x34];
    Struct_1EE9AB0_34 *unk34;
    u8 pad38[0x24];
    Struct_1EE9AB0_5C *unk5C;
    u8 pad60[4];
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    u8 unk70;
    u8 unk71;
    u8 unk72;
    u8 pad73;
    f32 unk74[3];
    f32 unk80[3];
    f32 unk8C[3];
} Struct_1EE9AB0;

void bacamera_freeCollisionSamples(PlayerState *);
void camera_setDistance(PlayerState *, f32, s32);
void camera_setStickTurnScale(PlayerState *, f32);
void bacamera_startRotation(Struct_1EE9AB0 *, f32, f32);
void bacamera_getPosition(Struct_1EE9AB0 *arg0, f32 *arg1);
void bacamera_initCollisionSamples(PlayerState *);
void bacamera_setFocusOffset();
void func_80115D08(PlayerState *, f32, f32, f32, f32);
s32 bacamera_startButtonTurn(Struct_1EE9AB0 *, s32);
void bacamera_setComponentPointers(Struct_1EE9AB0 *);
void _ncbatarget_setFocusBlend(void *, s32);
void _ncbatarget_setFocusTarget();
void bacamera_startTurn(Struct_1EE9AB0 *, f32, f32, s32, s32);
typedef struct {
    void (*unk0)(void *);
    void (*unk4)(void *);
    void (*unk8)(void *);
    s16 unkC;
    s16 unkE;
} Struct_801247A0;
extern Struct_801247A0 D_801247A0[];
extern s32 (*D_80124950[])(void); // size of each part
extern s16 D_80137340[25];        // the same sizes, filled in by func_801101C0
extern s16 D_80137372;            // size of the whole block

#define PAD4(size) ((size) % 4 ? 4 - (size) % 4 : 0)

void _ncba1p_init(void *);
void _ncba1p_update(void *, f32 *, f32 *);
void _ncbaspline_resetState(void *);
s32 _ncbastring_updateFocusDistance(void *);
void _ncbawaypoint_removeAll(void *);
s32 character_isInControlState(u32);
s32 func_800F6690(s32);
void camera_moveForward(s32, f32);
s32 camera_getPointer(s32);
void bacamera_resetFocus(PlayerState *);
void bacamera_updateFocus(void *);
void camera_resetTurn(void *);
void camera_updateStickTurn(void *);
void bacamera_updateTargetRotation(void *);
s16 bacamera_getTurnMode(void *);
void bacamera_getPositionForUpdate(void *);
s32 bacamera_isPositionClear(f32 *, f32 *);
void bacamera_updateFocusVisibility(void *);
void camera_startButtonRotation(void *, s32);
void camera_updateButtonRotation(void *);
void bacamera_updateFocusDistance(void *);
void bacamera_updateRotation(void *);
f32 bacamera_getTargetMaxYaw(void *);
void camera_resetState(void *);
void camera_updatePosition(void *, f32 *);
void func_8011607C(void *, s32);
void bacamera_setActive(Struct_1EE9AB0 *, s32);
void bacamera_setPosition(Struct_1EE9AB0 *, f32 *);
void bacamera_setRotation(Struct_1EE9AB0 *, f32 *);
s32 func_80110840();
s32 bacamera_getParentCamera(Struct_1EE9AB0 *);
void bacamera_setDefaultFocusOffset(PlayerState *);
void bacamera_getPositionOffset(Struct_1EE9AB0 *, f32 *);
s32 bacamera_startButtonYawTurn(Struct_1EE9AB0 *, f32);
s32 bacamera_startButtonPitchTurn(Struct_1EE9AB0 *, f32);
s32 bacamera_startTurnByAngle(Struct_1EE9AB0 *, f32);
f32 bacamera_getCharacterYaw(Struct_1EE9AB0 *);
void bacamera_initFollowSettings(Struct_1EE9AB0 *);

void func_801101C0(void) {
    s32 i;
    s32 size;

    D_80137372 = 0x98;
    for (i = 0; i < 25; i++) {
        D_80137340[i] = D_80124950[i]();
        size = D_80137340[i];
        D_80137372 += size + PAD4(size);
    }
}

// Sets the pointers to the parts, which all follow the camera itself in one block.
void bacamera_setComponentPointers(Struct_1EE9AB0 *arg0) {
    s32 i;
    s32 offset;
    s32 size;

    offset = 0x98;
    for (i = 0; i < 25; i++) {
        *(void **)((s32)arg0 + (i << 2)) = (void *)((s32)arg0 + offset);
        size = D_80137340[i];
        offset += size + PAD4(size);
    }
}

Struct_1EE9AB0 *bacamera_init(s32 arg0, s32 arg1) {
    s32 size;
    Struct_1EE9AB0 *camera;

    size = D_80137372;
    camera = heap_alloc(size);
    bzero(camera, size);
    bacamera_setComponentPointers(camera);
    camera->unk64 = arg0;
    camera->unk68 = arg1;
    bacamera_setActive(camera, 1);
    camera_getPositionRotation(camera->unk64, (s32)camera->unk74, (s32)camera->unk80);
    _ncba1p_init(camera);
    bacamera_resetFocus((PlayerState *)camera);
    _ncbaspline_resetState(camera);
    bacamera_initCollisionSamples((PlayerState *)camera);
    bacamera_initFollowSettings(camera);
    camera_resetState(camera);
    camera_resetTurn(camera);
    bacamera_setDefaultFocusOffset((PlayerState *)camera);
    camera->unk6C = 0;
    camera->unk72 = 0;
    camera->unk71 = 0;
    ml_vec3f_clear(camera->unk8C);
    return camera;
}

void bacamera_free(PlayerState *arg0) {
    bacamera_setState(arg0, 0);
    bacamera_freeCollisionSamples(arg0);
    heap_free(arg0);
}

void bacamera_getLookRotation(Struct_1EE9AB0 *, f32 *, f32 *);
s32 bacamera_isCollisionStable(void *);
void bacamera_updateFocusLookRotation(PlayerState *arg0) {
    f32 sp2C[3];
    f32 sp20[3];
    if (bacamera_isCollisionStable(arg0) != 0) {
        bacamera_followCharacterFocus(arg0);
    }
    bacamera_getFocusPosition(arg0, sp2C);
    bacamera_getLookRotation((Struct_1EE9AB0 *)arg0, sp20, sp2C);
    bacamera_setRotation((Struct_1EE9AB0 *)arg0, sp20);
}

void bacamera_update(PlayerState *arg0) {
    f32 position[3];
    f32 rotation[3];
    Struct_1EE9AB0 *camera = (Struct_1EE9AB0 *)arg0;

    if (camera->unk70 != 0) {
        func_8011607C(arg0, 0);
        if (camera->unk72 == 0) {
            bacamera_getPositionForUpdate(arg0);
            bacamera_updateFocus(arg0);
            bacamera_updateRotation(arg0);
            bacamera_updateTargetRotation(arg0);
            bacamera_updateFocusDistance(arg0);
            camera_updateStickTurn(arg0);
            camera_updateButtonRotation(arg0);
            bacamera_updateFocusVisibility(arg0);
            if (D_801247A0[camera->unk6C].unk4 != NULL) {
                D_801247A0[camera->unk6C].unk4(arg0);
            }
        }
        ml_vec3f_clear(camera->unk8C);
        ml_vec3f_copy(position, camera->unk74);
        ml_vec3f_copy(rotation, camera->unk80);
        if (camera->unk71 != 0) {
            _ncba1p_update(arg0, position, rotation);
        }
        camera_updatePosition(arg0, rotation);
        camera_setPositionRotation(camera->unk64, position, rotation);
        if (camera->unk5C->unk0 != 0) {
            _ncbawaypoint_removeAll(arg0);
        }
    }
}

s32 bacamera_getState(Struct_1EE9AB0 *arg0) {
    return arg0->unk6C;
}

s32 bacamera_setState(PlayerState *arg0, s32 arg1) {
    s32 cur = ((Struct_1EE9AB0 *)arg0)->unk6C;

    if (arg1 != cur) {
        if (D_801247A0[cur].unk8 != NULL) {
            D_801247A0[cur].unk8(arg0);
        }
        if (D_801247A0[arg1].unk0 != NULL) {
            D_801247A0[arg1].unk0(arg0);
        }
        ((Struct_1EE9AB0 *)arg0)->unk6C = arg1;
    }
}

void bacamera_setActive(Struct_1EE9AB0 *arg0, s32 arg1) {
    arg0->unk70 = arg1;
}

void bacamera_setFirstPersonEnabled(Struct_1EE9AB0 *arg0, s32 arg1) {
    arg0->unk71 = arg1;
}

void bacamera_setSuspended(Struct_1EE9AB0 *arg0, s32 arg1) {
    arg0->unk72 = arg1;
    bacamera_freeCollisionSamples((PlayerState *)arg0);
    if (arg1 == 0) {
        bacamera_initCollisionSamples((PlayerState *)arg0);
    }
}

void bacamera_setPosition(Struct_1EE9AB0 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg0->unk74, arg1);
}

void bacamera_setRotation(Struct_1EE9AB0 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg0->unk80, arg1);
}

void bacamera_getCharacterCoords(Struct_1EE9AB0 *arg0, f32 *arg1) {
    character_getCoords(arg0->unk68, arg1);
}

void bacamera_getCharacterRotation(Struct_1EE9AB0 *arg0) {
    character_getRotation(arg0->unk68);
}

void bacamera_getPosition(Struct_1EE9AB0 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, arg0->unk74);
}

void bacamera_getRotation(s32 arg0, Vec3f *arg1) {
    ml_vec3f_copy(&arg1->pos.x, arg0 + 0x80);
}

s32 func_80110840(arg0)
    Struct_1EE9AB0 *arg0;
{
    return arg0->unk68;
}

void bacamera_getPositionRotation(Struct_1EE9AB0 *arg0, f32 *arg1, f32 *arg2) {
    ml_vec3f_copy(arg1, arg0->unk74);
    ml_vec3f_copy(arg2, arg0->unk80);
}

u8 bacamera_isFirstPersonEnabled(Struct_1EE9AB0 *arg0) {
    return arg0->unk71;
}

u8 bacamera_isSuspended(Struct_1EE9AB0 *arg0) {
    return arg0->unk72;
}

s32 bacamera_getParentCamera(Struct_1EE9AB0 *arg0) {
    return arg0->unk64;
}

void bacamera_resetToCurrentView(PlayerState *arg0) {
    s32 sp3C;
    f32 sp30[3];
    f32 sp24[3];
    camera_getPositionRotation(((Struct_1EE9AB0 *)arg0)->unk64, (s32)sp30, (s32)sp24);
    bacamera_setPosition((Struct_1EE9AB0 *)arg0, sp30);
    bacamera_setRotation((Struct_1EE9AB0 *)arg0, sp24);
    bacamera_initFollowSettings((Struct_1EE9AB0 *)arg0);
    sp3C = bacamera_getState((Struct_1EE9AB0 *)arg0);
    bacamera_setState(arg0, 0);
    bacamera_setState(arg0, sp3C);
    _ncba1p_init(arg0);
    bacamera_resetFocus(arg0);
}

void bacamera_resetAtYaw(Struct_1EE9AB0 *, f32);
void bacamera_resetBehindCharacter(PlayerState *arg0) {
    f32 sp1C[3];
    character_getRotation(((Struct_1EE9AB0 *)arg0)->unk68, sp1C);
    bacamera_resetAtYaw((Struct_1EE9AB0 *)arg0, ml_normalizeAngle_f(sp1C[1] + 180.0f));
}

void bacamera_resetAtYaw(Struct_1EE9AB0 *arg0, f32 yaw) {
    f32 position[3];
    f32 rotation[3];

    if (arg0->unk6C == 8 || arg0->unk6C == 0x11 || arg0->unk6C == 0x13 || arg0->unk6C == 2) {
        character_getCoords(arg0->unk68, position);
        position[1] += 100.0f;
        ml_vec3f_assign_value(rotation, 0.0f, yaw, 0.0f);
        camera_setPositionRotation(arg0->unk64, position, rotation);
        camera_moveForward(camera_getPointer(arg0->unk64), 300.0f);
        bacamera_resetToCurrentView((PlayerState *)arg0);
    }
}

void bacamera_getRotationToFocus(s32 arg0, f32 *arg1, s32 arg2) {
    f32 sp1C[3];

    bacamera_getFocusPosition(arg0, sp1C);
    camera_getLookRotation(arg1, sp1C, arg2);
    arg1[2] = 0.0f;
}

void bacamera_getLookRotation(Struct_1EE9AB0 *arg0, f32 *arg1, f32 *arg2) {
    camera_getLookRotation(arg1, arg2, arg0->unk74);
}

s32 bacamera_getFocusDistanceToPoint(Struct_1EE9AB0 *arg0, f32 *arg1, f32 *arg2) {
    f32 focus[3];
    f32 diff[3];
    f32 distance;

    if (!character_existsAtIndex(arg0->unk68) || !func_800F6438(arg0->unk68) || !character_isInControlState(arg0->unk68) ||
        !func_800F6690(arg0->unk68)) {
        return FALSE;
    }
    distance = bacamera_getCharacterFocus((PlayerState *)arg0, focus);
    ml_getdiff_vec3f(diff, arg1, focus);
    *arg2 = sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]) - distance;
    return TRUE;
}

void bacamera_setCharacterInterrupt(Struct_1EE9AB0 *arg0, s32 arg1) {
    if (arg1 != 0) {
        if (character_existsAtIndex(arg0->unk68) != 0) {
            character_checkInterrupt(arg0->unk68, 0x6C);
            func_80093700(character_getPlayerState(arg0->unk68), 1);
        }
    } else if (character_existsAtIndex(arg0->unk68) != 0) {
        character_checkInterrupt(arg0->unk68, 0x6B);
        func_80093700(character_getPlayerState(arg0->unk68), 0);
    }
}

void _ncba1p_setState(PlayerState *, s32);
void bacamera_startFirstPerson(PlayerState *self) {
    _ncba1p_setState(self, 1);
    _ncba1p_entrypoint_6(self, (f32 *)((u8 *)self + 0x74));
    _ncba1p_setTargetRotation(self, (f32 *)((u8 *)self + 0x80));
}

void bacamera_stopFirstPerson(PlayerState *arg0) {
    s32 v = _ncba1p_getState(arg0);

    if ((v != 0) && (v != 3)) {
        if (*((u8 *)arg0 + 0x72) != 0) {
            _ncba1p_getPositionRotation(arg0, (u8 *)arg0 + 0x74, (u8 *)arg0 + 0x80);
        }
        _ncba1p_setState(arg0, 3);
    }
}

void bacamera_setDefaultFocusOffset(PlayerState *arg0) {
    bacamera_setFocusOffsetAndYawLimits(arg0, 550.0f, 620.0f, 150.0f, 10.0f);
}

void bacamera_setFocusOffsetAndYawLimits(PlayerState *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    bacamera_setFocusOffset();
    func_80115D08(arg0, arg1, arg2, arg3, arg4);
}

void func_80110D08()
{
    bacamera_setYawLimitTrackingDisabled();
}

void bacamera_setDistance(PlayerState *arg0, s32 arg1) {
    camera_setDistance(arg0, arg1, arg1);
}

void func_80110D58(PlayerState *arg0, f32 arg1) {
    camera_setStickTurnScale(arg0, arg1);
}

void func_80110D80()
{
    bacamera_setCollisionTurnDisabled();
}

void func_80110DA0()
{
    bacamera_getFocusHeight();
}

void func_80110DC0()
{
    bacamera_getFocusOffsetX();
}

void func_80110DE0()
{
    bacamera_getFocusOffsetY();
}

s32 bacamera_startButtonTurn(Struct_1EE9AB0 *arg0, s32 arg1) {
    camera_startButtonRotation(arg0, arg1);
    switch (arg1) {
        case 2:
            switch (D_801247A0[arg0->unk6C].unkE) {
                case 1:
                    bacamera_startButtonPitchTurn(arg0, character_getPitch(arg0->unk68));
                    break;
                case 2:
                    bacamera_startButtonPitchTurn(arg0, bacamera_getTargetMaxYaw(arg0));
                    break;
            }
            return bacamera_startButtonYawTurn(arg0, bacamera_getCharacterYaw(arg0) + 180.0f);
        case 0:
            return bacamera_startTurnByAngle(arg0, -45.0f);
        case 1:
            return bacamera_startTurnByAngle(arg0, 45.0f);
    }
    return 0;
}

s32 bacamera_tryStartButtonTurn(Struct_1EE9AB0 *arg0, s32 arg1) {
    if (D_801247A0[arg0->unk6C].unkC != 0) {
        return bacamera_startButtonTurn(arg0, arg1);
    }
    return 0;
}

s32 bacamera_setNearestZoomLevel(PlayerState *arg0) {
    f32 focus[3];
    f32 position[3];
    f32 diff[3];

    bacamera_getFocusPosition(arg0, focus);
    bacamera_getPosition((Struct_1EE9AB0 *)arg0, position);
    ml_getdiff_vec3f(diff, position, focus);
    bacamctrl_setNearestZoomLevel(character_getPlayerState(func_80110840(arg0)), ml_vec2f_magnitude(diff));
    if (((Struct_1EE9AB0 *)arg0)->unk6C == 0x11) {
        _ncbastring_updateFocusDistance(arg0);
    }
}

Struct_1EE9AB0 *bacamera_defrag(Struct_1EE9AB0 *arg0, s32 arg1) {
    Struct_1EE9AB0 *old = arg0;

    arg0 = defrag(arg0);
    if (old != arg0) {
        bacamera_setComponentPointers(arg0);
    }
    arg0->unk64 = arg1;
    return arg0;
}

void bacamera_copyState(PlayerState *arg0, PlayerState *arg1) {
    bacamera_freeCollisionSamples(arg0);
    rare_memcpy((u8 *)arg0 + 0x98, (u8 *)arg1 + 0x98, D_80137372 - 0x98);
    bacamera_initCollisionSamples(arg0);
    _ncba1p_init(arg0);
}

void bacamera_getPositionOffset(Struct_1EE9AB0 *arg0, f32 *arg1) {
    ml_vec3f_copy(arg1, arg0->unk8C);
}

void bacamera_getOffsetPosition(s32 arg0, f32 *arg1) {
    ml_vec3f_sum(arg1, arg0 + 0x74, arg0 + 0x8C);
}

void bacamera_setOffsetPosition(s32 arg0, f32 *arg1) {
    ml_getdiff_vec3f(arg0 + 0x8C, arg1, arg0 + 0x74);
}

s32 bacamera_setTargetParams(u8 *arg0, s32 arg1, s32 arg2) {
    if (*(s32 *)(arg0 + 0x6C) == 0x14) {
        _ncbatarget_setFocusTarget(arg0, arg1);
        _ncbatarget_setFocusBlend(arg0, arg2);
    } else {
        return 0;
    }
    return 1;
}

s32 func_8011113C(void) {
    return 0;
}

s32 func_80111144(void) {
    return 0;
}

s32 func_8011114C(void) {
    return 0;
}

s32 bacamera_startButtonYawTurn(Struct_1EE9AB0 *arg0, f32 angle) {
    bacamera_startTurn(arg0, ml_normalizeAngle_f(angle), 75.0f, 2, 2);
    return TRUE;
}

s32 bacamera_startButtonPitchTurn(Struct_1EE9AB0 *arg0, f32 arg1) {
    bacamera_startRotation(arg0, ml_normalizeAngle_f(arg1), 75.0f);
    return TRUE;
}

s32 bacamera_startTurnByAngle(Struct_1EE9AB0 *arg0, f32 angle) {
    f32 position[3];
    f32 diff[3];
    f32 focus[3];
    f32 yaw;
    f32 targetYaw;
    f32 target[3];

    bacamera_getPosition(arg0, position);
    bacamera_getCharacterFocus((PlayerState *)arg0, focus);
    ml_getdiff_vec3f(diff, position, focus);
    ml_getYawFromVector(diff, &yaw);
    targetYaw = ml_normalizeAngle_f(yaw + angle);
    if (bacamera_getTurnMode(arg0) != 1) {
        ml_vec3f_rotate_yaw(target, diff, angle * 0.2f);
        ml_vec3f_add(target, focus);
        if (!bacamera_isPositionClear(position, target)) {
            return FALSE;
        }
    }
    bacamera_startTurn(arg0, targetYaw, 45.0f, 1, 2);
    return TRUE;
}

f32 bacamera_getCharacterYaw(Struct_1EE9AB0 *arg0) {
    PlayerState *sp1C;
    f32 var_f2;
    sp1C = character_getPlayerState(arg0->unk68);
    if (player_isModelYawOverrideEnabled(sp1C) != 0) {
        var_f2 = player_getModelYawOverride(sp1C) - 180.0f;
    } else {
        var_f2 = character_getYaw((u32)arg0->unk68);
    }
    return var_f2;
}


void func_80111310(void) {
    func_800A509C(character_getPlayerState(func_80110840()));
}
