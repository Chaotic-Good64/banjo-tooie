#include "common.h"
#include "ba/playerstate.h"
#include "physicstypes.h"

PlayerState *character_getPlayerState(s32);
s32 yaw_getStickMode(PlayerState *);
BaPhysicsType baphysics_get_physics_type(PlayerState *);

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} Struct_1EEBEA0_4C;
typedef struct {
    u8 pad0[0x4C];
    Struct_1EEBEA0_4C *unk4C;
} Struct_1EEBEA0;

s32 func_801125B0() 
{
    return 0x10;
}

void camera_resetTurn(Struct_1EEBEA0 *obj) {
    obj->unk4C->unk0 = 0.0f;
    obj->unk4C->unk4 = 0.0f;
    obj->unk4C->unk8 = 0.0f;
}

void camera_setStickTurnScale(Struct_1EEBEA0 *obj, f32 arg1) {
    obj->unk4C->unk8 = arg1;
}

f32 camera_getStickTurnDelta(Struct_1EEBEA0 *obj) {
    return obj->unk4C->unkC;
}

int camera_isStickTurning(s32 index) {
    PlayerState *player;
    s32 state;
    BaPhysicsType type;
    player = character_getPlayerState(index);
    state = yaw_getStickMode(player);
    type = baphysics_get_physics_type(player);
    return state == 1 && type == 2;
}

f32 character_bastickGetAngle(s32);
f32 character_bastickGetDistance(s32);
void character_get_velocity_vec3f(s32, f32 *);
s32 character_getControlState(s32);
s32 func_80110840(Struct_1EEBEA0 *);
int camera_isStickTurning(s32);
f32 ml_balancedNormalizeAngle_f(f32);
f32 ml_vec2f_magnitude(f32 *);

void camera_updateStickTurn(Struct_1EEBEA0 *obj) {
    s32 index;
    f32 sp30[3];

    index = func_80110840(obj);
    obj->unk4C->unk0 = ml_balancedNormalizeAngle_f(character_bastickGetAngle(index) + 90.0f);
    if (obj->unk4C->unk0 > 90.0f) {
        obj->unk4C->unk0 = 180.0f - obj->unk4C->unk0;
    } else if (obj->unk4C->unk0 < -90.0f) {
        obj->unk4C->unk0 = -180.0f - obj->unk4C->unk0;
    }
    obj->unk4C->unk4 = character_bastickGetDistance(index);
    character_get_velocity_vec3f(index, sp30);
    if ((ml_vec2f_magnitude(sp30) < 0.01f) || character_getControlState(index) || !camera_isStickTurning(index)) {
        obj->unk4C->unk4 = 0.0f;
    }
    obj->unk4C->unkC = -obj->unk4C->unk0 * obj->unk4C->unk4 * obj->unk4C->unk8;
}

f32 func_80112788(Struct_1EEBEA0 *obj) {
    return obj->unk4C->unk8;
}
