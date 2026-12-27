#include "core2/1E6F080.h"
#include "core2/1E700B0.h"

s32 func_80095790() 
{
    return sizeof(ba_unknown_94_s);
}

void player_constrainToClimb(PlayerState* arg0) {
    s32 t1;
    s32 t2;
    f32 sp3C;
    f32 sp38;
    f32 temp_f0;
    f32 sp30;
    f32 var_f2;

    sp38 = player_getClimbBase_height(arg0);
    temp_f0 = player_getClimbTop_height(arg0);
    var_f2 = arg0->unk94->unk78[1];
    if (temp_f0 < var_f2) {
        arg0->unk94->unk78[1] = temp_f0;
        var_f2 = arg0->unk94->unk78[1];
    }
    if (var_f2 < sp38) {
        arg0->unk94->unk78[1] = sp38;
    }
    player_getClimbBase_pos(arg0, &sp3C);
    ml_getYawBetweenIfDistinct(arg0->unk94->unk78, &sp3C, &sp30);
    if (mlAbsF(ml_balancedNormalizeAngle_diff_f(sp30, yaw_get(arg0))) > 1.0f) {
        yaw_setIdeal(arg0, sp30);
        yaw_applyIdeal(arg0);
    }
}

void player_getBodySize(PlayerState* arg0, f32* arg1, f32* arg2) {
    *arg1 = arg0->unk94->unk4;
    *arg2 = arg0->unk94->unk8;
}

s32 player_getCollisionMask(PlayerState* arg0) {
    return arg0->unk94->unk14;
}

u8 func_80095898(PlayerState* arg0) {
    return arg0->unk94->unkA2;
}

s32 player_hasSphereCollisionAtHeight(PlayerState* arg0, f32 arg1, f32 arg2) {
    s32 var_v1;
    f32 sp28[3];
    f32 sp1C[3];

    player_getCoords(arg0, sp28);
    sp28[1] += arg1;
    if (collision_findSphereHit(sp28, arg2, sp1C, arg0->unk94->unk14) != 0) {
        var_v1 = 1;
    } else {
        var_v1 = 0;
    }
    return var_v1;
}

void player_setGroundProbeHeight(PlayerState* arg0, f32 arg1) {
    if (arg1 == 0.0f) {
        collisions_setGroundProbeHeight(arg0->unk94->unk0, 56.0f);
        return;
    }
    collisions_setGroundProbeHeight(arg0->unk94->unk0, arg1);
}

void player_setGoliathCollisionMask(PlayerState* arg0, s32 arg1) {
    if (arg1 != 0) {
        player_setCollisionMaskBits(arg0, 8, 1);
        player_setCollisionMaskBits(arg0, 4, 0);
        return;
    }
    player_setCollisionMaskBits(arg0, 8, 0);
    player_setCollisionMaskBits(arg0, 4, 1);
}

void player_setBodySize(PlayerState* arg0, f32 arg1, f32 arg2) {
    arg0->unk94->unk64 = arg1;
    arg0->unk94->unk4 = arg0->unk94->unk64;
    arg0->unk94->unk68 = arg2;
    arg0->unk94->unk8 = arg0->unk94->unk68;
}

void player_setCollisionMask(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unk14 = arg1;
}

void player_setCollisionMaskBits(PlayerState* arg0, s32 arg1, s32 arg2) {
    ba_unknown_94_s* temp_v0;
    ba_unknown_94_s* temp_v0_2;

    if (arg2 != 0) {
        temp_v0 = arg0->unk94;
        temp_v0->unk14 |= arg1;
        return;
    }
    temp_v0_2 = arg0->unk94;
    temp_v0_2->unk14 &= ~arg1;
}

void player_resetBodySize(PlayerState* arg0) {
    player_setBodySize(arg0, 80.0f, 35.0f);
}

void func_80095A64(PlayerState* arg0) {
    arg0->unk50 = 0;
}

void func_80095A6C(s32 arg0, PlayerState* arg1) {
    arg1->unk50 = arg0;
}

void player_setMayahemTempleCollision(PlayerState* arg0, s32 arg1) {
    if (map_getCurrent() == MAP_B8_MT_MAYAHEM_TEMPLE) {
        if (arg1 != 0) {
            player_setCollisionMaskBits(arg0, 8, 1);
            return;
        }
        player_setCollisionMaskBits(arg0, 8, 0);
    }
}

void player_initCollisionState(PlayerState* arg0) {
    u8 temp_v0;

    arg0->unk94->unkA3 = 0;
    temp_v0 = arg0->unk94->unkA3;
    arg0->unk94->unk54 = temp_v0;
    arg0->unk94->atSurface = temp_v0;
    arg0->unk94->unk18[0] = temp_v0;
    arg0->unk94->unk56 = temp_v0;
    arg0->unk94->touchingWater = temp_v0;
    player_setCollisionMask(arg0, 0x400005);
    arg0->unk94->unk0 = collisions_newGroundState();
    ml_vec3f_clear(arg0->unk94->movementDelta);
    ml_vec3f_clear(arg0->unk94->unk78);
    ml_vec3f_clear(arg0->unk94->unk84);
    ml_vec3f_clear(arg0->unk94->wallNormal);
    arg0->unk94->unk1C = 0;
    arg0->unk94->unkA2 = 0;
    player_resetBodySize(arg0);
    arg0->unk94->unk4 = arg0->unk94->unk64;
    arg0->unk94->unk8 = arg0->unk94->unk68;
    player_setCollisionSpeedIndex(arg0, 1);
    player_setGroundProbeHeight(arg0, 0.0f);
    arg0->unk94->unk9C = 0;
    player_setCollisionMode(arg0, 1);
    baflag_clear(arg0, BA_FLAG_1_ON_FLIGHT_PAD);
    baflag_clear(arg0, BA_FLAG_2_ON_SPRING_PAD);
    arg0->unk94->unkC = func_80095A6C;
    arg0->unk94->unk10 = func_80095A64;
    arg0->unk94->unkA4 = 0;
}

void player_freeGroundState(PlayerState* arg0) {
    collisions_freeGroundState(arg0->unk94->unk0);
}

f32 player_approachValue(f32 arg0, f32 arg1, f32 arg2) {
    if (arg1 < arg0) {
        arg1 = ml_min_f(arg0, arg1 + arg2);
    } else if (arg0 < arg1) {
        arg1 = ml_max_f(arg0, arg1 - arg2);
    }
    return arg1;
}

void player_updateCollision(PlayerState* arg0)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp40;
    f32 temp_f0;
    UNKfunc_800C68A0_ARG0* sp38;
    f32 sp34;
    s32 pad;

    arg0->unk94->unkA4 = 1;
    arg0->unk94->unk50 = NULL;
    if ((bs_hasControlFlags(arg0, 4) != 0) && (func_8008E454(arg0) != 0))
    {
        player_getCoords(arg0, sp5C);
        if (mapModel_checkCollision(sp5C, &sp40) != 0)
        {
            collisions_setWaterState(arg0->unk94->unk0, 1, sp40);
        }
        else
        {
            collisions_setWaterState(arg0->unk94->unk0, 0, sp40);
        }
        arg0->unk94->atSurface = 0;
        arg0->unk94->unk54 = 0;
        arg0->unk94->touchingWall = 0;
        arg0->unk94->unk1C = 0;
        arg0->unk94->unk18[0] = arg0->unk94->unk56;
        collision_setSource(1, arg0->unk184);
        arg0->unk94->unk4 = player_approachValue(arg0->unk94->unk64, arg0->unk94->unk4, 1.0f);
        arg0->unk94->unk8 = player_approachValue(arg0->unk94->unk68, arg0->unk94->unk8, 1.0f);
        switch (arg0->unk94->unk9C)
        {
            case 1:
            case 3:
            case 4:
            case 9:
                player_getCoords(arg0, arg0->unk94->unk78);
                player_getPrevCoords(arg0, arg0->unk94->unk84);
                if (arg0->unk94->unk9C == 3)
                {
                    sp38 = arg0->unk94->unk0;
                    if (collisions_isInWater(sp38) != 0)
                    {
                        sp34 = collisions_getWaterHeight(sp38);
                        temp_f0 = player_getSwimCollisionDepth(arg0);
                        if ((sp34 - temp_f0) < arg0->unk94->unk78[1])
                        {
                            arg0->unk94->unk78[1] = sp34 - temp_f0;
                            arg0->unk94->atSurface = 1;
                            baphysics_set_vertical_velocity(arg0, 1.0f);
                        }
                    }
                }
                ml_getdiff_vec3f(arg0->unk94->unk58, arg0->unk94->unk78, arg0->unk94->unk84);
                player_resolveCollision(arg0->unk94, arg0->unk94->unk84, arg0->unk94->unk78, arg0->unk94->unk58);
                player_setCoords(arg0, arg0->unk94->unk78);
                break;
            case 5:
                player_getCoords(arg0, arg0->unk94->unk78);
                player_getPrevCoords(arg0, arg0->unk94->unk84);
                ml_getdiff_vec3f(arg0->unk94->unk58, arg0->unk94->unk78, arg0->unk94->unk84);
                player_resolveCollision(arg0->unk94, arg0->unk94->unk84, arg0->unk94->unk78, arg0->unk94->unk58);
                player_constrainToClimb(arg0);
                player_setCoords(arg0, arg0->unk94->unk78);
                break;
            case 7:
                player_updateGripCollision(arg0);
                break;
            case 8:
                player_updateCollisionAtPosition(arg0);
                break;
            case 10:
                _bahitspline_entrypoint_2(arg0);
            case 2:
            case 6:
                arg0->unk94->unk54 = 0;
                arg0->unk94->touchingWall = 0;
                arg0->unk94->unk56 = 0;
                break;
        }
        if (collisions_isInWater(arg0->unk94->unk0) != 0)
        {
            arg0->unk94->touchingWater = arg0->unk94->unk78[1] < collisions_getWaterHeight(arg0->unk94->unk0);
        }
        if (func_80096530(arg0) != 0)
        {
            arg0->unk94->unk56 = 1;
        }
        if (arg0->unk94->touchingWater && (arg0->unk94->unk78[1] < (collisions_getWaterHeight(arg0->unk94->unk0) - player_getSwimCollisionDepth(arg0))))
        {
            player_setCollisionSpeedIndex(arg0, 3);
            if ((arg0->unk94->unk56 != 0) && (baphysics_get_vertical_velocity(arg0) < 0.0f))
            {
                baphysics_set_vertical_velocity(arg0, -1.0f);
            }
        }
        else if (arg0->unk94->unk56 != 0)
        {
            player_setGroundSpeedIndex(arg0);
            if ((baphysics_get_vertical_velocity(arg0) < 0.0f) && !(player_getFloorProperties(arg0) & 0x8000))
            {
                baphysics_set_vertical_velocity(arg0, -1.0f);
            }
        }
        else
        {
            player_setCollisionSpeedIndex(arg0, 1);
        }
        if (arg0->unk94->unkA2 != 0)
        {
            player_setCoords(arg0, sp5C);
        }
        collision_clearSource();
        if (arg0->unk94->unk54 != 0)
        {
            arg0->unk94->unkA3 = ml_min_i(arg0->unk94->unkA3 + 1, 3);
        }
        else
        {
            arg0->unk94->unkA3 = 0;
        }
        player_getPrevCoords(arg0, sp44);
        player_getCoords(arg0, sp50);
        ml_getdiff_vec3f(arg0->unk94->movementDelta, sp50, sp44);
        if (arg0->unk94->unk1C != 0)
        {
            collision_copyTriangle(arg0->unk94->unk6C, arg0->unk94->unk1C);
            arg0->unk94->unk1C = (s32)arg0->unk94->unk6C;
        }
        baflag_clear(arg0, BA_FLAG_1_ON_FLIGHT_PAD);
        baflag_clear(arg0, BA_FLAG_2_ON_SPRING_PAD);
        if ((arg0->unk94->unk50 != NULL) && (player_isStable(arg0) != 0))
        {
            event_sendToActorByMarker(arg0->unk94->unk50, EVENT_91_ACTOR_STOOD_ON, arg0->unk184);
        }
    }
}

void func_800961A0(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unkA2 = (u8) arg1;
}

void player_setCollisionMode(PlayerState* arg0, s32 arg1) {
    switch (arg0->unk94->unk9C) 
    {
        case 7:
            player_startGripCooldown(arg0);
            break;
        case 0xA:
            _bahitspline_update(arg0);
            break;
    }
    arg0->unk94->unk9C = arg1;
    switch (arg1) 
    {
        case 7:
            player_startGripCollision(arg0);
            break;
        case 0xA:
            _bahitspline_entrypoint_1((s32) arg0);
            break;
    }
}

void player_setCollisionSpeedIndex(PlayerState* arg0, s32 arg1) {
    arg0->unk94->unkA8 = arg1;
}

void player_setGroundSpeedIndex(PlayerState* arg0) {
    if (floor_getSurfaceType(player_getFloorProperties(arg0)) == 0x18) {
        player_setCollisionSpeedIndex(arg0, 4);
    } else {
        player_setCollisionSpeedIndex(arg0, 2);
    }
}

void player_setGroundStateFlag(PlayerState* arg0, s32 arg1) {
    collisions_setGroundStateFlag(arg0->unk94->unk0, arg1);
}

f32 player_getHeightAboveFloor(PlayerState* arg0) {
    f32 sp1C;

    sp1C = player_getCoordVertical(arg0);
    return sp1C - collisions_getGroundHeight(arg0->unk94->unk0);
}

f32 player_getHeightAboveGroundOrWater(PlayerState* arg0) {
    f32 temp;
    f32 sp20;
    f32 sp1C;

    sp1C = player_getCoordVertical(arg0);
    sp20 = collisions_getGroundHeight(arg0->unk94->unk0);
    return sp1C - ml_max_f(temp = sp20, collisions_getWaterHeight(arg0->unk94->unk0));
}

//Get the height of the ground beneath the player's feet
f32 player_getGroundHeight(PlayerState* arg0) {
    return collisions_getGroundHeight(arg0->unk94->unk0);
}

s32 player_getCollisionMode(PlayerState* arg0) {
    return arg0->unk94->unk9C;
}

void player_getMovementDelta(PlayerState* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk94->movementDelta);
}

void player_getFloorNormal(PlayerState* arg0, f32 arg1[3]) {
    collisions_getGroundNormal(arg0->unk94->unk0, arg1);
}

f32 player_getSlopeAngle(PlayerState* arg0) {
    f32 sp1C[3];

    player_getFloorNormal(arg0, sp1C);
    return func_80013A7C(sp1C[1]);
}

s32 func_8009640C(PlayerState* arg0) {
    ba_unknown_94_s* temp_v1;
    s32 var_v0;

    temp_v1 = arg0->unk94;
    var_v0 = (u32)temp_v1->unk18[0] < 1;
    if (var_v0 != 0) {
        var_v0 = temp_v1->unk18[0x3E] != 0;
        return temp_v1->unk18[0x3E] != 0;
    }
}

s32 player_getWallFlags(PlayerState* arg0) {
    return arg0->unk94->unk74;
}

//player_getWallTouchNormal
void player_getWallTouchNormal(PlayerState* arg0, f32* arg1) {
    ml_vec3f_copy(arg1, arg0->unk94->wallNormal);
}

//player_getWallVertices
void player_getWallTouchVertices(PlayerState* arg0, f32 arg1[3][3]) {
    s32 i;

    for (i = 0; i < 3; i++) {
        ml_vec3f_copy(arg1[i], arg0->unk94->unk20[i]);
    }
}

s32 func_800964D0(PlayerState* arg0) {
    return arg0->unk94->unkA8;
}

//Get the water level beneath or above the player
f32 player_getWaterHeight(PlayerState* arg0) {
    return collisions_getWaterHeight(arg0->unk94->unk0);
}

s32 player_atWaterSurface(PlayerState* arg0) {
    return arg0->unk94->atSurface;
}

s32 player_touchingWall(PlayerState* arg0) {

    return (s32) arg0->unk94->touchingWall;
}

s32 player_isTouchingFloor(PlayerState* arg0) {
    return (s32) arg0->unk94->unk56;
}

s32 player_touchingWater(PlayerState* arg0) {
    return arg0->unk94->touchingWater;
}

s32 func_80096530(PlayerState* arg0) {
    return arg0->unk94->unkA3 == 3;
}

s32 player_isOverWater(PlayerState* arg0) {
    return collisions_isInWater(arg0->unk94->unk0);
}

s32 player_isOnSurfaceType(PlayerState* arg0, s32 arg1) {
    return arg1 == (collisions_getFloorProperties(arg0->unk94->unk0) & 0x1F00);
}

s32 player_floorHasGivenProperty(PlayerState* arg0, s32 arg1) {
    return collisions_getFloorProperties(arg0->unk94->unk0) & arg1;
}

s32 func_800965C8(PlayerState* arg0) {
    return arg0->unk94->unkA4;
}

ActorMarker* player_getFloorMarker(PlayerState* arg0) {
    return arg0->unk94->unk50;
}

void player_getGroundVertexColors(PlayerState* arg0, void* arg1) {
    player_getFloorColors(arg0->unk94->unk0, arg1);
}

void player_getFloorVertices(PlayerState* arg0, f32 arg1[3][3]) {
    collisions_getFloorVertices(arg0->unk94->unk0, arg1);
}

s32 player_getFloorProperties(PlayerState* arg0) {
    return collisions_getFloorProperties(arg0->unk94->unk0);
}

s32 func_8009664C(PlayerState* arg0) {
    return func_800C674C(arg0->unk94->unk0);
}

s32 func_80096670(PlayerState* arg0) {
    return func_800C67C8(arg0->unk94->unk0);
}

s32 player_getFloorSurfaceType(PlayerState* a0)
{
    return floor_getSurfaceType(player_getFloorProperties(a0));
}

s32 player_getCollisionGroundFlags(PlayerState* arg0) {
    return player_getGroundFlags(arg0->unk94->unk0);
}

void player_getGroundTriangleData(PlayerState* arg0) {
    player_getTriangleData(arg0->unk94->unk0);
}

void player_resetGroundState(PlayerState* arg0) {
    collisions_resetGroundState(arg0->unk94->unk0);
}

void player_defragGroundState(PlayerState* arg0) {
    if (arg0->unk94->unk0 != 0) {
        arg0->unk94->unk0 = collisions_defragGroundState(arg0->unk94->unk0);
    }
}

void player_updateCollisionAtPosition(PlayerState* arg0) {
    f32 sp1C[3];

    player_getCoords(arg0, sp1C);
    player_updateCollisionState(sp1C, arg0->unk94);
}

void player_resetGroundStateFlag(PlayerState* arg0) {
    collisions_resetGroundStateFlag(arg0->unk94->unk0);
}
