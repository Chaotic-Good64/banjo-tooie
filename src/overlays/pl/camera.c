#include "pl/camera.h"

extern s32 D_80800510_plcamera[];
s16 *_gccubesearch_findNearestPropHorizontal(s32 *, f32 *);
void _nodeprop_getPosition(Prop *, f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);

void _bsfirstp_initCamera(s32);


void plcamera_resetToCurrentView(void) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = character_getCameraIndex();
    sp1C = temp_v0;
    bacamera_resetToCurrentView(camera_getPlayerCamera(temp_v0));
    func_8010FD88(sp1C);
}

s32 plcamera_updateFirstPersonView(s32 arg0) {
    s32 player;
    s32 state;

    player = character_getPlayerStateBounded(arg0);
    if (player == 0) {
        return 0;
    }
    state = player;
    if (player_isFirstPersonActive(state) != 0 && character_isInFirstPersonState(arg0) != 0 && map_hasSectionFlag(8) != 0) {
        _bsfirstp_initCamera(state);
        return 1;
    }
    if (player_isFirstPersonActive(state) != 0) {
        return 1;
    }
    return 0;
}

void plcamera_setCameraState(s32 arg0, s32 arg1) {
    bacamera_setState(camera_getPlayerCamera(character_getCameraIndex(arg0)), arg1);
}

void plcamera_setCameraActive(s32 arg0, s32 arg1) {
    bacamera_setActive(camera_getPlayerCamera(character_getCameraIndex(arg0)), arg1);
}

void plcamera_setCameraPosition(s32 arg0, s32 arg1) {
    bacamera_setPosition(camera_getPlayerCamera(character_getCameraIndex(arg0)), arg1);
}

void plcamera_setCameraRotation(s32 arg0, s32 arg1) {
    bacamera_setRotation(camera_getPlayerCamera(character_getCameraIndex(arg0)), arg1);
}

void _ncbadeflect_pushFromCylinder(s32, f32 *, f32, f32, f32, f32);
void _ncbadeflect_pushFromSphere(s32, f32 *, f32, f32, f32);

void plcamera_entrypoint_6(s32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 temp_v0 = character_getCameraIndex(arg0);
    s32 temp_v0_2;

    if (temp_v0 != 0) {
        temp_v0_2 = camera_getPlayerCamera(temp_v0);
        if (temp_v0_2 != 0) {
            _ncbadeflect_pushFromCylinder(temp_v0_2, arg1, arg2, arg3, arg4, 1000.0f);
        }
    }
}

void plcamera_entrypoint_7(s32 arg0, f32 *arg1, f32 arg2, f32 arg3) {
    s32 temp_v0 = character_getCameraIndex(arg0);
    s32 temp_v0_2;

    if (temp_v0 != 0) {
        temp_v0_2 = camera_getPlayerCamera(temp_v0);
        if (temp_v0_2 != 0) {
            _ncbadeflect_pushFromSphere(temp_v0_2, arg1, arg2, arg3, 1000.0f);
        }
    }
}


void plcamera_resetBehindCharacter(void) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = character_getCameraIndex();
    sp1C = temp_v0;
    bacamera_resetBehindCharacter(camera_getPlayerCamera(temp_v0));
    func_8010FD88(sp1C);
}

void plcamera_setTargetParams(s32 arg0, s32 arg1, s32 arg2) {
    bacamera_setTargetParams(camera_getPlayerCamera(character_getCameraIndex(arg0)), arg1, arg2);
}


void plcamera_getCameraState(void) {
    bacamera_getState(camera_getPlayerCamera(character_getCameraIndex()));
}

s32 func_80800300_plcamera(f32 *position, f32 *output) {
    Prop *prop;

    prop = (Prop *)_gccubesearch_findNearestPropHorizontal(D_80800510_plcamera, position);
    if (prop == NULL) {
        return 0;
    }
    _nodeprop_getPosition(prop, output);
    return ml_vec3f_distance_sq(position, output) < 4000000.0f;
}

void bacamera_getPosition(s32, f32 *);
void camera_getLookRotation(f32[3], f32[3], f32[3]);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 ml_vec3f_dot_product(f32 *, f32 *);

void plcamera_entrypoint_11(s32 arg0, f32 *arg1) {
    s32 sp5C;
    s32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 sp24;
    f32 sp18[3];

    sp5C = character_getCameraIndex(arg0);
    sp58 = camera_getPlayerCamera(sp5C);
    character_getCoords(arg0, sp40);
    bacamera_getPosition(sp58, sp4C);
    ml_getdiff_vec3f(sp34, sp4C, sp40);
    ml_getdiff_vec3f(sp28, arg1, sp40);
    sp24 = ml_vec3f_dot_product(sp34, sp28);
    bacamera_setActive(sp58, 0);
    if (sp24 > 0.0f && func_80800300_plcamera(sp40, sp4C)) {
        camera_getLookRotation(sp18, arg1, sp4C);
        sp18[0] += 10.0f;
        camera_setPositionRotation(sp5C, sp4C, sp18);
    }
}

void plcamera_entrypoint_12(s32 arg0, s32 arg1, s32 arg2) {
    camera_setPendingPositionRotation(character_getCameraIndex(arg0), arg1, arg2);
}

void plcamera_setPendingYaw(s32 arg0, s32 arg1) {
    camera_setPendingYaw(character_getCameraIndex(arg0), arg1);
}

void plcamera_getPositionRotation(s32 arg0, s32 arg1, s32 arg2) {
    bacamera_getPositionRotation(camera_getPlayerCamera(character_getCameraIndex(arg0)), arg1, arg2);
}
