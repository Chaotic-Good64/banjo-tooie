#include "common.h"

typedef struct {
    ActorMarker *marker;
    u8 pad4[4];
    u32 unk8;
} Struct_sudeflect_BEC_prop;

typedef struct {
    s32 *cubes;
    s32 unk4[8];
    s32 unk24;
} Struct_sudeflect_1020;

extern Struct_sudeflect_1020 B_80801020_sudeflect;

s32 func_800F6438(s32);
s32 character_pushOutOfBox(s32, f32 *, f32 *);
s32 character_pushOutOfBoxAtSpeed(s32, s32, s32, s32, s32);
void character_interruptWithPosition(s32, s32, s32);
Struct_sudeflect_BEC_prop *cube_getProps(s32);
Struct_sudeflect_BEC_prop *cube_getPropsEnd(s32);
s32 _sueggmisc_isEggActor(ActorMarker *);
s32 *cube_getNearbyCubeList(f32 *);
s32 character_pushOutOfSphere(s32, f32 *, f32, f32);
void playerCamera_startSimpleDeflect(f32 *, f32, f32);
s32 character_pushOutOfCylinder(s32, f32 *, f32, f32, f32);
void playerCamera_startDeflect(f32 *, f32, f32, f32);
int ml_isSphereTouchingSphere(f32 *, f32, f32 *, f32);
void ml_vec3f_copy(f32 *, f32 *);
int ml_vec3f_within_horizontal_distance(f32 *, f32, f32 *);

s32 sudeflect_isPlayerDeflectible(s32 arg0);
s32 sudeflect_updateSphereActorCollisions(f32 *arg0, f32 arg1, f32 arg2);
s32 sudeflect_updateCylinderActorCollisions(f32 *arg0, f32 arg1, f32 arg2, f32 arg3);
s32 sudeflect_updateSpecialSphereCollisions(f32 *arg0, f32 arg1, f32 arg2);
s32 sudeflect_updateSpecialCylinderCollisions(f32 *arg0, f32 arg1, f32 arg2, f32 arg3);
s32 sudeflect_updateBoxActorCollisions(f32 *arg0, f32 *arg1);
s32 sudeflect_updateSpecialBoxCollisions(f32 *arg0, f32 *arg1);
s32 sudeflect_isCylinderTouchingSphere(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4, f32 arg5);
s32 sudeflect_isBoxTouchingSphere(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3);

s32 sudeflect_updateSphereCollisions(f32 *arg0, f32 arg1, f32 arg2, s32 arg3) {
    s32 ret;
    s32 i;

    ret = 0;
    B_80801020_sudeflect.unk24 = 0;
    if (arg3 & 0x18) {
        B_80801020_sudeflect.cubes = cube_getNearbyCubeList(arg0);
    }
    if (arg3 & 2) {
        for (i = 0; i < 8; i++) {
            if (func_800F6438(i) && character_pushOutOfSphere(i, arg0, arg1, arg2)) {
                B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
                B_80801020_sudeflect.unk24++;
                ret |= 2;
            }
        }
    }
    if (arg3 & 4) {
        playerCamera_startSimpleDeflect(arg0, arg1, arg2);
    }
    if (arg3 & 8) {
        if (sudeflect_updateSphereActorCollisions(arg0, arg1, arg2)) {
            ret |= 8;
        }
    }
    if (arg3 & 0x10) {
        if (sudeflect_updateSpecialSphereCollisions(arg0, arg1, arg2)) {
            ret |= 0x10;
        }
    }
    B_80801020_sudeflect.cubes = NULL;
    return ret;
}

s32 sudeflect_updateCylinderCollisions(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    s32 ret;
    s32 i;

    ret = 0;
    B_80801020_sudeflect.unk24 = 0;
    if (arg4 & 0x18) {
        B_80801020_sudeflect.cubes = cube_getNearbyCubeList(arg0);
    }
    if (arg4 & 2) {
        for (i = 0; i < 8; i++) {
            if (func_800F6438(i) && character_pushOutOfCylinder(i, arg0, arg1, arg2, arg3)) {
                B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
                B_80801020_sudeflect.unk24++;
                ret |= 2;
            }
        }
    }
    if (arg4 & 4) {
        playerCamera_startDeflect(arg0, arg1, arg2, arg3);
    }
    if (arg4 & 8) {
        if (sudeflect_updateCylinderActorCollisions(arg0, arg1, arg2, arg3)) {
            ret |= 8;
        }
    }
    if (arg4 & 0x10) {
        if (sudeflect_updateSpecialCylinderCollisions(arg0, arg1, arg2, arg3)) {
            ret |= 0x10;
        }
    }
    B_80801020_sudeflect.cubes = NULL;
    return ret;
}

s32 sudeflect_updateBoxCollisions(f32 *arg0, f32 *arg1, s32 arg2) {
    f32 middle[3];
    s32 ret;
    s32 i;
    s32 j;

    ret = 0;
    for (j = 0; j < 3; j++) {
        middle[j] = arg0[j] + (arg1[j] - arg0[j]) * 0.5f;
    }
    B_80801020_sudeflect.unk24 = 0;
    if (arg2 & 0x18) {
        B_80801020_sudeflect.cubes = cube_getNearbyCubeList(middle);
    }
    if (arg2 & 2) {
        for (i = 0; i < 8; i++) {
            if (!func_800F6438(i) || !character_pushOutOfBox(i, arg0, arg1)) {
                continue;
            }
            B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
            B_80801020_sudeflect.unk24++;
            ret |= 2;
        }
    }
    if (arg2 & 8) {
        if (sudeflect_updateBoxActorCollisions(arg0, arg1)) {
            ret |= 8;
        }
    }
    if (arg2 & 0x10) {
        if (sudeflect_updateSpecialBoxCollisions(arg0, arg1)) {
            ret |= 0x10;
        }
    }
    B_80801020_sudeflect.cubes = NULL;
    return ret;
}

s32 sudeflect_updateBoxPlayerCollisions(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;
    s32 i;

    ret = 0;
    B_80801020_sudeflect.unk24 = 0;
    if (arg4 & 2) {
        for (i = 0; i < 8; i++) {
            if (func_800F6438(i) && character_pushOutOfBoxAtSpeed(i, arg0, arg1, arg2, arg3)) {
                B_80801020_sudeflect.unk4[B_80801020_sudeflect.unk24] = i;
                B_80801020_sudeflect.unk24++;
                ret |= 2;
            }
        }
    }
    return ret;
}

void sudeflect_applyPlayerDeflect(s32 arg0, s32 arg1) {
    s32 i;
    s32 playerIndex;

    for (i = 0; i < B_80801020_sudeflect.unk24; i++) {
        playerIndex = B_80801020_sudeflect.unk4[i];
        if (sudeflect_isPlayerDeflectible(playerIndex)) {
            character_interruptWithPosition(playerIndex, arg0, arg1);
        }
    }
}

s32 sudeflect_isPlayerDeflectible(s32 arg0) {
    s32 temp_v0;

    if (character_isFlying() != 0) {
        return 1;
    }
    if (character_getTransform(arg0) == 0x11) {
        return 1;
    }
    temp_v0 = character_getActionForTarget(arg0, 0);
    if ((temp_v0 == 1) || (temp_v0 == 0xB)) {
        return 1;
    }
    return 0;
}

s32 sudeflect_updateSphereActorCollisions(f32 *arg0, f32 arg1, f32 arg2) {
    s32 *cubes;
    Struct_sudeflect_BEC_prop *prop;
    Struct_sudeflect_BEC_prop *end;
    f32 sp58[3];
    ActorMarker *marker;
    Actor *actor;
    s32 count;
    s32 pad[2];

    cubes = B_80801020_sudeflect.cubes;
    count = 0;
    ml_vec3f_copy(sp58, arg0);
    sp58[1] += arg1;
    for (; *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if (prop->unk8 & 1) {
                marker = prop->marker;
                if (_sueggmisc_isEggActor(marker)) {
                    actor = actorList_getFromMarker(marker);
                    if (!actor->unk64_17 && ml_isSphereTouchingSphere(sp58, arg2, actor->position, 38.0f)) {
                        count++;
                        event_sendToActor(actor, 5, 0);
                    }
                }
            }
        }
    }
    return count;
}

s32 sudeflect_updateCylinderActorCollisions(f32 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 *cubes;
    Struct_sudeflect_BEC_prop *prop;
    Struct_sudeflect_BEC_prop *end;
    ActorMarker *marker;
    Actor *actor;
    s32 count;

    count = 0;
    for (cubes = B_80801020_sudeflect.cubes; *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if (!(prop->unk8 & 1)) {
                continue;
            }
            marker = prop->marker;
            if (!_sueggmisc_isEggActor(marker)) {
                continue;
            }
            actor = actorList_getFromMarker(marker);
            if (!actor->unk64_17 && sudeflect_isCylinderTouchingSphere(arg0, arg1, arg2, arg3, actor->position, 38.0f)) {
                count++;
                event_sendToActor(actor, 5, 0);
            }
        }
    }
    return count;
}

s32 sudeflect_updateSpecialSphereCollisions(f32 *arg0, f32 arg1, f32 arg2) {
    s32 *cubes;
    Struct_sudeflect_BEC_prop *prop;
    Struct_sudeflect_BEC_prop *end;
    f32 sp60[3];
    Actor *actor;
    s32 count;
    s32 pad[3];

    cubes = B_80801020_sudeflect.cubes;
    count = 0;
    ml_vec3f_copy(sp60, arg0);
    sp60[1] += arg1;
    for (; *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if (!(prop->unk8 & 1) || (prop->marker->unk24_22 != 0x27A)) {
                continue;
            }
            actor = actorList_getFromMarker(prop->marker);
            if (!actor->unk64_17 && ml_isSphereTouchingSphere(sp60, arg2, actor->position, 40.0f)) {
                count++;
                event_sendToActor(actor, 5, -1);
            }
        }
    }
    return count;
}

s32 sudeflect_updateSpecialCylinderCollisions(f32 *arg0, f32 arg1, f32 arg2, f32 arg3) {
    s32 *cubes;
    Struct_sudeflect_BEC_prop *prop;
    Struct_sudeflect_BEC_prop *end;
    Actor *actor;
    s32 count;

    count = 0;
    for (cubes = B_80801020_sudeflect.cubes; *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if ((prop->unk8 & 1) && (prop->marker->unk24_22 == 0x27A)) {
                actor = actorList_getFromMarker(prop->marker);
                if (!actor->unk64_17 && sudeflect_isCylinderTouchingSphere(arg0, arg1, arg2, arg3, actor->position, 40.0f)) {
                    count++;
                    event_sendToActor(actor, 5, -1);
                }
            }
        }
    }
    return count;
}

s32 sudeflect_updateBoxActorCollisions(f32 *arg0, f32 *arg1) {
    s32 *cubes;
    Struct_sudeflect_BEC_prop *prop;
    Struct_sudeflect_BEC_prop *end;
    ActorMarker *marker;
    Actor *actor;
    s32 count;

    count = 0;
    for (cubes = B_80801020_sudeflect.cubes; *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if (prop->unk8 & 1) {
                marker = prop->marker;
                if (_sueggmisc_isEggActor(marker)) {
                    actor = actorList_getFromMarker(marker);
                    if (!actor->unk64_17 && sudeflect_isBoxTouchingSphere(arg0, arg1, actor->position, 38.0f)) {
                        count++;
                        event_sendToActor(actor, 5, 0);
                    }
                }
            }
        }
    }
    return count;
}

s32 sudeflect_updateSpecialBoxCollisions(f32 *arg0, f32 *arg1) {
    s32 *cubes;
    Struct_sudeflect_BEC_prop *prop;
    Struct_sudeflect_BEC_prop *end;
    Actor *actor;
    s32 count;

    count = 0;
    for (cubes = B_80801020_sudeflect.cubes; *cubes != 0; cubes++) {
        prop = cube_getProps(*cubes);
        end = cube_getPropsEnd(*cubes);
        for (; prop < end; prop++) {
            if ((prop->unk8 & 1) && (prop->marker->unk24_22 == 0x27A)) {
                actor = actorList_getFromMarker(prop->marker);
                if (!actor->unk64_17 && sudeflect_isBoxTouchingSphere(arg0, arg1, actor->position, 40.0f)) {
                    count++;
                    event_sendToActor(actor, 5, -1);
                }
            }
        }
    }
    return count;
}

s32 sudeflect_isCylinderTouchingSphere(f32 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 *arg4, f32 arg5) {
    f32 bottom;
    f32 top;
    f32 radius;
    f32 delta;
    f32 value;
    bottom = arg1;
    top = arg2;
    radius = arg5;
    delta = arg4[1] - arg0[1];
    value = delta - radius;
    if (bottom < value) return 0;
    value = delta + radius;
    if (value < top) return 0;
    value = arg3 + radius;
    return ml_vec3f_within_horizontal_distance(arg0, value, arg4);
}

s32 sudeflect_isBoxTouchingSphere(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    f32 lo;
    f32 hi;
    f32 min[3];
    f32 max[3];
    s32 i;

    ml_vec3f_copy(min, arg2);
    ml_vec3f_copy(max, arg2);
    for (i = 0; i < 3; i++) {
        min[i] -= arg3;
        max[i] += arg3;
    }
    if ((min[1] >= arg1[1]) || (max[1] <= arg0[1])) {
        return 0;
    }
    hi = max[0] - arg0[0];
    lo = min[0] - arg1[0];
    if ((lo >= 0.0f) || (hi <= 0.0f)) {
        return 0;
    }
    hi = max[2] - arg0[2];
    lo = min[2] - arg1[2];
    if ((lo >= 0.0f) || (hi <= 0.0f)) {
        return 0;
    }
    return 1;
}
