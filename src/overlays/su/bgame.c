#include "common.h"

typedef struct {
    f32 pos[3];
    f32 unkC;
    f32 yaw;
    u8 pad14[4];
} Struct_susubgame_10;

typedef struct {
    u8 pad0[0x1];
    u8 unk1;
    u8 pad2[0x2];
    s16 unk4;
} Struct_su_bgame_arg1;

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    s16 unk4;
    f32 unk8[4];
} Struct_susubgame;

s32 gcbound_getCamera(s32);
void *camera_getPod(s32);
void _ncpod_entrypoint_12(void *, s32);
void _ncpod_entrypoint_22(void *, s32, f32 *);
void _ncpod_entrypoint_23(void *, s32, f32 *);
void _ncpod_entrypoint_24(void *, s32, f32 *);
f32 player_getCharacterYawFromActor(Actor *, s32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void _ncpod_setDialogState(s32, s32, s32);
s32 _ncpod_entrypoint_32(s32, s32, s32, s32);
s32 _gcdialogcamera_isDialogStateDifferent(s32, s32);             /* extern */
void character_resetDrone(s32);
void func_800F49A8(s32, s32);
void character_setDroneCallback(s32 arg0, void *arg1, ActorMarker *arg2);
void character_droneToPositionAtSpeed(s32, f32 *, f32);
void character_applySwapControlState(s32, s32);
void character_warpToPosition(s32, f32 *);
void character_setRotation(s32, f32 *);
void func_8010D5DC();
void _gcdialogcamera_getPlayerView(s32, f32 *);
void character_getIdealRotation(s32, f32 *);
void character_getCoords(s32, f32[3]);
s32 gcbound_isCameraSelected(s32);
s32 func_800F6438(u32);
s32 game_isMultiplayer();

void susubgame_setPlayerViews(Actor *actor, Struct_susubgame *state, s32 arg2, s32 arg3, s32 arg4);
void susubgame_setPlayerCamera(s32 arg0, s32 arg1);
void susubgame_startPlayerCameras();
int susubgame_isPlayerEligible(s32 arg0);
void susubgame_setViewBounds(u8 *arg0, f32 *arg1);

f32 D_80800970_susubgame[4] = { 0.0f, 0.0f, 0.0f, 0.0f };

void susubgame_init(s32 arg0, u8 *arg1, s32 arg2) {
    arg1[0] = 0;
    *(s16 *)(arg1 + 2) = arg2;
    arg1[1] = 0;
    *(s16 *)(arg1 + 4) = 0x15;
    susubgame_setViewBounds(arg1, (f32 *)D_80800970_susubgame);
}

void susubgame_setDuration(s32 arg0, u8 *arg1, s32 arg2) {
    *(s16 *)(arg1 + 4) = arg2;
}

u8 susubgame_getState(s32 arg0, u8 *arg1) {
    return *arg1;
}

s32 susubgame_handleDialogCamera(s32 arg0, u8 *arg1, s32 arg2, s32 arg3) {
    if (_gcdialogcamera_isDialogStateDifferent(arg2, arg3) != 0) {
        if (*arg1 != 2) {
            susubgame_setPlayerViews(arg0, arg1, 5, 1, 0);
        }
        return 2;
    }
    return 1;
}

s32 susubgame_stopCameras(s32 arg0, u8 *state) {
    void *unused = &arg0;
    s32 i;
    if (state[0] != 0) {
        for (i = 0; i < 8; i++) {
            if (susubgame_isPlayerEligible(i) != 0) {
                _ncpod_entrypoint_17(gcbound_getCamera(i), 0);
            }
        }
        state[0] = 0;
        if (state[1] != 0) {
            state[1] = 0;
            _glcutDll_finishMapTransition();
        }
        return 1;
    }
    return 0;
}

void susubgame_setPlayerViews(Actor *actor, Struct_susubgame *state, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;
    s32 camera;
    void *pod;
    f32 view[4];
    f32 rotation[3];

    if (game_isMultiplayer()) {
        arg4 |= 4;
    }
    switch (state->unk0) {
        case 0:
            susubgame_startPlayerCameras(actor, state, arg4);
        case 1:
        case 3:
            for (i = 0; i < 4; i++) {
                view[i] = state->unk8[i] * actor->scale;
            }
            for (i = 0; i < 8; i++) {
                if (susubgame_isPlayerEligible(i)) {
                    camera = gcbound_getCamera(i);
                    pod = camera_getPod(gcbound_getCamera(i));
                    _ncpod_entrypoint_12(pod, 1);
                    _ncpod_entrypoint_22(pod, 0, view);
                    _ncpod_entrypoint_23(pod, 0, actor->position);
                    if (state->unk2 & 1) {
                        ml_vec3f_assign_value(rotation, 0.0f, player_getCharacterYawFromActor(actor, i), 0.0f);
                        _ncpod_entrypoint_24(pod, 0, rotation);
                    } else {
                        _ncpod_entrypoint_24(pod, 0, actor->rotation);
                    }
                    susubgame_setPlayerCamera(camera, i);
                }
            }
            state->unk0 = 2;
        case 2:
            for (i = 0; i < 8; i++) {
                if (susubgame_isPlayerEligible(i)) {
                    _ncpod_setDialogState(gcbound_getCamera(i), arg2, arg3);
                }
            }
            break;
    }
}

void susubgame_switchPlayerToUcam(s32 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg4 == 0) {
        arg4 = *arg0;
    }
    switch (*arg1) {
        case 0:
            susubgame_startPlayerCameras(arg0, arg1, arg3);
        case 2:
        case 3:
            *arg1 = 1;
        case 1:
            _ncpod_entrypoint_20(gcbound_getCamera(character_getActiveIndex()), arg4, arg2, arg3 | 0x800);
            break;
    }
}

void susubgame_switchPlayersToUcam(s32 *arg0, u8 *arg1, s32 *arg2, s32 arg3, s32 arg4) {
    s32 i;

    if (arg4 == 0) {
        arg4 = *arg0;
    }
    switch (*arg1) {
        case 0:
            susubgame_startPlayerCameras(arg0, arg1, arg3);
        case 2:
        case 3:
            *arg1 = 1;
        case 1:
            break;
        default:
            return;
    }
    for (i = 0; i < 8; i++) {
        if (susubgame_isPlayerEligible(i)) {
            _ncpod_entrypoint_20(gcbound_getCamera(i), arg4, arg2[i], arg3 | 0x800);
        }
    }
}

void susubgame_switchPlayersToFixedCamera(s32 *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 i;
    s32 flags;

    if (arg4 == 0) {
        arg4 = *arg0;
    }
    switch (*arg1) {
        case 0:
            susubgame_startPlayerCameras(arg0, arg1, arg3);
        case 1:
        case 2:
            *arg1 = 3;
        case 3:
            for (i = 0; i < 8; i++) {
                if (susubgame_isPlayerEligible(i)) {
                    flags = arg3 | 0x800;
                    _ncpod_entrypoint_32(gcbound_getCamera(i), arg4, arg2, flags);
                }
            }
            break;
    }
}

s32 susubgame_arePlayersMotionless(void) {
    s32 var_s0;

    var_s0 = 0;
loop_1:
    if ((susubgame_isPlayerEligible(var_s0) != 0) && (character_isMotionless(var_s0) == 0)) {
        return 0;
    }
    var_s0 += 1;
    if (var_s0 == 8) {
        return 1;
    }
    goto loop_1;
}

s32 susubgame_movePlayerToMarker(ActorMarker **arg0, s32 arg1, s32 arg2, s32 flag) {
    Struct_susubgame_10 sp38;
    s32 first;
    s32 idx;

    first = !flag_getAndSetValue(flag, 1);
    idx = character_getActiveIndex();

    if (!_subaddiemarker_getPoints(arg0, arg2, (f32 *)&sp38, 1)) {
        return 0;
    }
    if (first) {
        character_applySwapControlState(idx, arg1);
        character_resetDrone(idx);
        func_800F49A8(idx, 1);
        character_setDroneCallback(idx, func_8010D5DC, *arg0);
        character_droneToPositionAtSpeed(idx, sp38.pos, 200.0f);
    } else {
        f32 sp24[3];

        ml_vec3f_assign_value(sp24, 0.0f, sp38.yaw, 0.0f);
        character_applySwapControlState(idx, arg1);
        character_warpToPosition(idx, sp38.pos);
        character_setRotation(idx, sp24);
        character_resetDrone(idx);
    }
    return first;
}

void susubgame_disableMeter(s32 arg0) {
    if (meter_isActive() != 0) {
        func_800CE88C(arg0, 0);
    }
}

void susubgame_setPlayerCamera(s32 arg0, s32 arg1) {
    f32 position[3];
    f32 rotation[3];
    f32 sp20[4];
    void *pod = camera_getPod(gcbound_getCamera(arg1));

    character_getCoords(arg1, position);
    character_getIdealRotation(arg1, rotation);
    _ncpod_entrypoint_23(pod, 1, position);
    _ncpod_entrypoint_24(pod, 1, rotation);
    _gcdialogcamera_getPlayerView(arg1, sp20);
    _ncpod_entrypoint_22(pod, 1, sp20);
}

void susubgame_startPlayerCameras(s32 *arg0, Struct_su_bgame_arg1 *arg1, s32 arg2) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if (susubgame_isPlayerEligible(var_s0) != 0) {
            _ncpod_entrypoint_16(gcbound_getCamera(var_s0), *arg0, arg1->unk4, arg2 | 0x800);
        }
        var_s0 += 1;
    } while (var_s0 != 8);
    if (arg2 & 0x800) {
        arg1->unk1 = 0U;
    } else {
        arg1->unk1 = 1U;
    }
    if (arg1->unk1 != 0) {
        _glcutDll_startCutscene(map_getCurrent(), 0x79);
    }
}

int susubgame_isPlayerEligible(s32 arg0) {
    if (game_isMultiplayer()) {
        return func_800F6438(arg0) && gcbound_isCameraSelected(arg0);
    }
    return character_getActiveIndex() == arg0;
}

void susubgame_setViewBounds(u8 *arg0, f32 *arg1) {
    *(f32 *)(arg0 + 0x8) = arg1[0];
    *(f32 *)(arg0 + 0xC) = arg1[1];
    *(f32 *)(arg0 + 0x10) = arg1[2];
    *(f32 *)(arg0 + 0x14) = arg1[3];
}
