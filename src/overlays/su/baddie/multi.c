#include "common.h"


void subaddiemulti_setPlayerControlState(s32 arg0) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if (func_800F6438(var_s0) != 0) {
            character_setControlState(var_s0, 2);
            if (arg0 != 0) {
                character_applySwapControlState(var_s0, arg0);
            }
        }
        var_s0 += 1;
    } while (var_s0 != 8);
}


void subaddiemulti_setPlayerControlPosition(s32 arg0, s32 arg1) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if (func_800F6438(var_s0) != 0) {
            character_setControlStateWithPosition(var_s0, 2, arg1);
            if (arg0 != 0) {
                character_applySwapControlState(var_s0, arg0);
            }
        }
        var_s0 += 1;
    } while (var_s0 != 8);
}


void subaddiemulti_resetPlayerControlState(void) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if (func_800F6438(var_s0) != 0) {
            character_setControlState(var_s0, 0);
        }
        var_s0 += 1;
    } while (var_s0 != 8);
}

typedef struct {
    s16 unk0[3];
    u8 pad6[0x6];
    u32 unkC_23 : 9;
    u32 unkC_0 : 23;
} Struct_subaddiemulti_3;

Struct_subaddiemulti_3 *_gccubesearch_findByActorIdNearPosition(s32, s32);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
void character_warpToPosition(s32, f32 *);
void character_setRotation(s32, f32 *);
void _plcamera_resetBehindCharacter(s32);

void subaddiemulti_warpPlayersToProps(s32 arg0) {
    Struct_subaddiemulti_3 *temp_v0;
    s32 i;
    f32 sp3C[3];
    f32 sp30[3];

    ml_vec3f_clear(sp30);
    for (i = 0; i != 8; i++, arg0++) {
        if (func_800F6438(i)) {
            temp_v0 = _gccubesearch_findByActorIdNearPosition(arg0, 0);
            ml_vec3s_to_vec3f(sp3C, temp_v0->unk0);
            sp30[1] = temp_v0->unkC_23;
            character_warpToPosition(i, sp3C);
            character_setRotation(i, sp30);
            _plcamera_resetBehindCharacter(i);
        }
    }
}


void subaddiemulti_restorePlayerPositions(s32 arg0) {
    s32 var_s0;

    var_s0 = 0;
    do {
        if (func_800F6438(var_s0) != 0) {
            _ncfixposrot_setTarget(character_getCameraIndex(var_s0), arg0);
        }
        var_s0 += 1;
    } while (var_s0 != 8);
}


typedef struct {
    u8 pad0[0x1A];
    u16 unk1A;
    u8 pad1C[0x8];
    u32 unk24;
} Struct_baddie_multi_arg0;

u32 subaddiemulti_getPlayerIndex(Struct_baddie_multi_arg0 *arg0) {
    if (_sueggmisc_isEggActor() != 0) {
        return _suegg_getOwnerIndex(arg0);
    }
    if (((u32) arg0->unk24 >> 0x16) == 0) {
        return (u32) arg0->unk1A >> 5;
    }
    return character_getActiveIndex(arg0);
}

f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);
f32 ml_getYawBetween(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
f32 sqrtf(f32);

void subaddiemulti_pushPlayersToRadius(f32 *arg0, f32 arg1) {
    s32 pad;
    f32 pos[3];
    f32 y;
    f32 yaw;
    s32 i;

    i = 0;
    do {
        if (func_800F6438(i) != 0) {
            character_getCoords(i, pos);
            if (arg1 < ml_get_dist_sq_horiz_vec3f(arg0, pos)) {
                y = pos[1];
                yaw = ml_getYawBetween(arg0, pos);
                ml_vec3f_getVecFromYaw(pos, yaw, sqrtf(arg1));
                ml_vec3f_add(pos, arg0);
                pos[1] = y;
                character_setPendingCoords(i, pos);
            }
        }
        i += 1;
    } while (i != 8);
}
