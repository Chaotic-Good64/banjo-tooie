#include "ch/handcart.h"

#define HANDCART_DATA(arg0) ((HandcartActorData*)(arg0->actorData))

extern f32 func_80013970(f32);

extern u32 D_808046C0_chhandcart;
extern u32 D_808046D4_chhandcart;
extern u32 D_808046E8_chhandcart;
extern unk80804B84* D_80804B84_chhandcart[4];
extern s32 D_80804B94_chhandcart[4];
extern unk80804D84* (D_80804D84_chhandcart[4]);
extern s32 D_80804D94_chhandcart[4];
extern s32 D_80804DA4_chhandcart;
extern f32 D_80804DB8_chhandcart[3];
extern void* D_80804DC4_chhandcart;
extern void* D_80804E6C_chhandcart;
extern u32 D_80804E0C_chhandcart;
extern u32 D_80804E18_chhandcart;
extern u32 D_80804E2C_chhandcart;
extern u32 D_80804E38_chhandcart;
extern f32 D_80804E4C_chhandcart[];
extern f32 D_80804E5C_chhandcart[];
extern f32 D_808046F4_chhandcart;
extern u32 D_80804704_chhandcart;
extern u32 D_80804714_chhandcart;

s32 chhandcart_getRaceMode(void)
{
    return flag_getMultipleValue(FLAG3_A4C_UNK, 3);
}

//Start/End
void chhandcart_setRaceMode(s32 arg0)
{
    flag_setMultipleValue(FLAG3_9DC_UNK, arg0, 2);
    func_800FDC28(0U);
    switch (arg0) 
    {
    case 1: //Lose
        soundEffect_play(0x17U);
        return;
    case 2: //Win
        soundEffect_play(0x16U);
        return;
    }
}

//Get Cart Progress
s32 chhandcart_getGameMode(void) 
{
    return flag_getMultipleValue(FLAG3_9DC_UNK, 2);
}

//Goto Map
void chhandcart_setExitMap(Actor* arg0)
{
    switch (((CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U))->RaceState)
    {
    case 1:
        //Control which race to go to
        _gcgoto_warpToMap(arg0->unk64_19>0 ? MAP_170_GGM_RACE_2 : MAP_16F_GGM_RACE_1, 1);
        return;
    case 0:
    case 2:
        if (chhandcart_getGameMode() == 2)
        {
            //Success Teleport
            _gcgoto_warpToMap(MAP_C7_GGM_GLITTER_GULCH_MINE, arg0->unk64_19>0 ? 0x15 : 0x16);
            return;
        }
        else
        {
            //Failure Teleport
            _gcgoto_warpToMap(MAP_C7_GGM_GLITTER_GULCH_MINE, arg0->unk64_19>0 ? 0x16 : 0x15);
            return;
        }

    }

}

//Get the Race State
s32 chhandcart_getRaceState(Actor* arg0)
{
    CanaryMaryMemory* new_var;
    u8 tempRaceState;
    new_var = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    //Load the Race State into the actor's memory
    tempRaceState = flag_getMultipleValue(FLAG3_A4C_UNK, 3);
    return new_var->RaceState = tempRaceState;
}

//Set Cart Progress State
void chhandcart_setRaceState(Actor* arg0, s32 arg1) 
{
    CanaryMaryMemory* sp1C;

    sp1C = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    flag_setMultipleValue(FLAG3_A4C_UNK, arg1, 3);
    sp1C->RaceState = (u8)arg1;
}

//Progress the Race
void chhandcart_advanceRaceState(Actor* arg0)
{
    switch (((CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U))->RaceState)
    {
    case 0: //If we are in the default state enter the race state
        //Mid Race
        chhandcart_setRaceState(arg0, 1);
        chhandcart_setExitMap(arg0);
        return;
    case 1: //If we are in the race state enter the win state
        //Won Race
        chhandcart_setRaceState(arg0, 2);
        _gcintrotext_setPending();
        chhandcart_setExitMap(arg0);
        return;
    case 2: //If we are in the win state reset to default
        chhandcart_setRaceState(arg0, 0);
        chhandcart_setRaceMode(0);
        return;
    }
}

void chhandcart_initSpline(Actor* arg0, s32 arg1)
{
    Vec3f* sp6C[1];
    f32* sp68[1];
    s16* var_s3;
    s16* var_s4;
    s32 var_s0;
    SplineMemory* splineMemory;
    u32 tempA1;
    s32 pad;
    HandcartMemory* sp4C;

    tempA1 = arg1 - 1;
    sp4C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    splineMemory = (SplineMemory*)actor_resizeAdditionalMem(arg0, 1U, _susplinet_getSize(D_80804B94_chhandcart[tempA1], 1, 1));
    _susplinet_init(splineMemory, D_80804B94_chhandcart[tempA1], 1, 1);
    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp6C[var_s0] = _susplinet_getPointData(splineMemory, var_s0);
    }

    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp68[var_s0] = _susplinet_getValueData(splineMemory, var_s0);
    }

    var_s3 = _susplinet_getTimeData(splineMemory);
    var_s4 = _susplinet_getSpeedData(splineMemory);
    for (var_s0 = 0; var_s0 < D_80804B94_chhandcart[tempA1]; var_s0++)
    {
        ml_vec3f_copy(sp68[1], D_80804B84_chhandcart[tempA1][var_s0].unk0);
        var_s3[0] = D_80804B84_chhandcart[tempA1][var_s0].unk10;
        var_s4[0] = -1;
        *sp68[0] = D_80804B84_chhandcart[tempA1][var_s0].unk0[3];
        _susplinet_setPointFlags(splineMemory, var_s0, 2, ((D_80804B84_chhandcart[tempA1][var_s0].unk12 & 1) != 0) ? (1) : (0));
        _susplinet_setPointFlags(splineMemory, var_s0, 4, ((D_80804B84_chhandcart[tempA1][var_s0].unk12 & 2) != 0) ? (1) : (0));
        var_s3++;
        var_s4++;
        sp68[0]++;
        sp6C[0]++;
    }

    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp6C[var_s0] = _susplinet_getPointData(splineMemory, var_s0);
    }

    for (var_s0 = 0; var_s0 <= 0; var_s0++)
    {
        sp68[var_s0] = _susplinet_getValueData(splineMemory, var_s0);
    }

    ml_unwrapAngleSequence_vec3f(D_80804B94_chhandcart[tempA1], sp6C[0]->f);
    sp4C->unk8F5 = arg1;
    sp4C->unk8F6 = 0;
}

void chhandcart_updateSplineRide(Actor* arg0)
{
    SplineMemory* splineMemory;
    HandcartMemory* handcartMemory;
    f32 gamespeed;
    Actor* sp78;
    f32 sp74;
    f32 new_var;
    f32 sp6C;
    f32 sp60[3];
    f32 sp5c;
    f32 sp58;
    f32 sp54;
    f32 sp50;
    f32 sp4C;
    f32 sp48;
    f32 sp44;
    s32 sp40;
    f32 sp34[3];
    splineMemory = (SplineMemory*)actor_getAdditionalMem(arg0, 1U);
    handcartMemory = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    gamespeed = time_getDelta();
    sp78 = NULL;
    if (handcartMemory->unk8F4 == 3)
    {
        switch (handcartMemory->unk8F5)
        {
        case 1:

        case 3:
            sp40 = 0;
            sp78 = arg0;
            break;

        case 2:

        case 4:
            sp78 = actorList_getFromMarker(arg0->unk3C);
            sp40 = 1;
            break;

        }

        _susplinet_setTimeCursor(splineMemory, _susplinet_getTime(splineMemory));
        _susplinet_setTime(splineMemory, actor_getPathProgress(sp78) * 1000.0f);
        _susplinet_update(splineMemory);
        _susplinet_getPoint(splineMemory, 0, &sp6C);
        ml_rotateOffsetByRotation(sp60, &sp6C, 0.0f, 0.0f, -_susplinet_getValue(splineMemory, 0.0f));
        if (sp40 == 1)
        {
            ml_vec3f_assign_value(sp34, 0.0f, 75.0f, 150.0f);
        }
        else
        {
            ml_vec3f_assign_value(sp34, 0.0f, 75.0f, 0.0f);
        }
        if (_susplinet_isSplineFlagSet(splineMemory) != 0)
        {
            handcartMemory->unk8F6 = 0U;
        }
        if (handcartMemory->unk8F6 != 0)
        {
            new_var = 3.0f * gamespeed;
            handcartMemory->unk904 += (ml_balancedNormalizeAngle_diff_f(sp78->rotation[0], handcartMemory->unk904) * new_var);
            handcartMemory->unk908 += (ml_balancedNormalizeAngle_diff_f(sp78->rotation[1], handcartMemory->unk908) * new_var);
        }
        else
        {
            handcartMemory->unk904 = sp78->rotation[0];
            handcartMemory->unk908 = sp78->rotation[1];
            handcartMemory->unk8F6 = 1U;
        }
        ml_rotateOffsetPitchYaw(sp60, handcartMemory->unk904, handcartMemory->unk908, sp60[0], sp60[1], sp60[2]);
        ml_rotateOffsetPitchYaw(&sp48, handcartMemory->unk904, handcartMemory->unk908, sp34[0], sp34[1], sp34[2] * 1.0f);
        ml_vec3f_add(sp60, sp78->position);
        ml_vec3f_add(&sp48, sp78->position);
        camera_getLookRotation(&sp54, &sp48, sp60);
        _capod_entrypoint_1(sp60, &sp54);
    }
}

void chhandcart_startCamera(Actor* arg0, s32 arg1) 
{
    _capod_entrypoint_2(arg0->marker, 0x1D, arg1 | 0x800);
}

void chhandcart_freeSpline(Actor* arg0)
{
    if (((HandcartMemory*)actor_getAdditionalMem(arg0, 0U))->unk8F4 == 3)
    {
        actor_resizeAdditionalMem(arg0, 1, 0);
    }
}

void chhandcart_pushPlayer(Actor *arg0) 
{
    activePlayer_pushOutOfSphere(arg0->position, -25.0f, 100.0f);
}

void chhandcart_updateCamera(Actor* arg0, Actor* arg1, s32 arg2, s32 arg3)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    chhandcart_freeSpline(arg0);
    if (arg1 == NULL)
    {
        arg1 = arg0;
    }
    switch (sp1C->unk8F4)
    {
    case 0:
        chhandcart_startCamera(arg0, 0);
    case 1:
    case 3:
    case 4:
        _capod_entrypoint_8(1);
        sp1C->unk8F4 = 2U;
        _gcdialogcamera_updateActorFocus(arg1->marker);
        _gcdialogcamera_updatePlayerCamera();
    case 2:
        _capod_entrypoint_7(arg2, arg3);
        break;
    }
}

void chhandcart_switchCamera(Actor* arg0, s32 arg1, s32 arg2, ActorMarker *arg3)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    chhandcart_freeSpline(arg0);
    switch (sp1C->unk8F4)
    {
    case 0:
        chhandcart_startCamera(arg0, arg2);
    case 2:
    case 3:
    case 4:
        sp1C->unk8F4 = 1U;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

void chhandcart_startFixedCamera(Actor* arg0, u32 arg1, u32 arg2, ActorMarker* arg3) {
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*) actor_getAdditionalMem(arg0, 0U);
    chhandcart_freeSpline(arg0);
    switch (sp1C->unk8F4) 
    {
    case 0:
        chhandcart_startCamera(arg0, (s32)arg2);
    case 1:
    case 2:
    case 3:
        sp1C->unk8F4 = 4U;
    case 4:
        _capod_entrypoint_20(arg3, arg1, arg2);
        break;
    }
}

void chhandcart_startSplineCamera(Actor* arg0, s32 arg1, s32 arg2) {
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    chhandcart_freeSpline(arg0);
    switch (sp1C->unk8F4)
    {
    case 0:
        chhandcart_startCamera(arg0, arg2);
    case 1:
    case 2:
    case 4:
        sp1C->unk8F4 = 3U;
    case 3:
        _capod_entrypoint_8(0);
        chhandcart_initSpline(arg0, arg1);
        break;
    }
}

void chhandcart_stopCamera(Actor* arg0) 
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    chhandcart_freeSpline(arg0);
    if (sp1C->unk8F4 != 0)
    {
        _capod_entrypoint_3(0);
        sp1C->unk8F4 = 0U;
    }
}

void chhandcart_updatePathCameras(Actor* arg0) 
{
    s32 temp_v1;
    s32 var_s4;
    HandcartMemory* temp_v0;

    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    temp_v1 = temp_v0->unk8F5 - 1;
    if (D_80804D84_chhandcart[temp_v1] != 0) 
    {
        if (arg0->unk7C_0)
        {
            for (var_s4 = 0; var_s4 < D_80804D94_chhandcart[temp_v1]; var_s4++) 
            {
                if (actor_hasPassedPathProgress(arg0, D_80804D84_chhandcart[temp_v1][var_s4].unk0) != 0) 
                {
                    switch (D_80804D84_chhandcart[temp_v1][var_s4].unkC) 
                    {
                    case 1:
                        if (temp_v0->unk8F8 != 0)
                        {
                            chhandcart_startSplineCamera(arg0, temp_v0->unk8F5, 4);
                        }
                        break;
                    case 2:
                        if (temp_v0->unk8F8 != 0)
                        {
                            chhandcart_startFixedCamera(arg0, D_80804D84_chhandcart[temp_v1][var_s4].unkE, 5U, arg0->marker);
                        }
                        break;
                    case 3:
                        if (temp_v0->unk8F8 != 0) {
                            temp_v0->unk8FC = D_80804D84_chhandcart[temp_v1][var_s4].unk4;
                            temp_v0->unk900 = D_80804D84_chhandcart[temp_v1][var_s4].unk8;
                            chhandcart_switchCamera(arg0, D_80804D84_chhandcart[temp_v1][var_s4].unkE, 4, arg0->marker);
                        }
                        break;
                    }
                    temp_v0->unk8F9 = D_80804D84_chhandcart[temp_v1][var_s4].unkC;
                }
            }
        }
    }
}

void chhandcart_updateWheelRotation(Actor* arg0)
{
    HandcartMemory* temp_v0;


    Unkfunc_800E0960_1 *sp30;

    f32 temp_f0_2;
    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    if (!arg0->unk5F)
    {
    }
    sp30 = (Unkfunc_800E0960_1 *)actor_getBoneOverrides(arg0->marker, 2);
    temp_v0->unk918 = ml_normalizeAngle_f(temp_v0->unk918 + (HANDCART_DATA(arg0)->unkC * 0.5f));
    if (sp30 != 0)
    {
        boneList_addRotation(sp30, 0x2B, -1.0f, temp_v0->unk918, 0.0f, 0.0f);
        boneList_addRotation(sp30, 0x2C, -1.0f, temp_v0->unk918, 0.0f, 0.0f);
    }
    if (HANDCART_DATA(arg0)->unkC > 10.0f)
    {
        temp_f0_2 = ml_map_f(1.0f - (HANDCART_DATA(arg0)->unkC / 90.0f), 0.0f, 1.f, 0.5f, 3.0f);
        actor_setAnimDuration(arg0, temp_f0_2);
        if (arg0->unk5F == 0)
        {
            arg0->unk5F = sfxsource_playSoundList(arg0->unk5F, arg0->position, &D_80804DA4_chhandcart);
            return;
        }
        sfxsource_setPitch(arg0->unk5F, ml_map_f(temp_f0_2, 0.5f, 3.0f, 1.2f, 0.8f));
        sfxsource_playSoundList(arg0->unk5F, arg0->position, 0);
        return;
    }
    actor_setAnimDuration(arg0, 1e7f);
}

void chhandcart_interruptPlayer(Actor* arg0, s32 arg1)
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    activePlayer_checkInterrupt(0x28);
    if (arg1 != 0)
    {
        activePlayer_launchToPosition((sp1C->unk928));
    }
}

void chhandcart_playCartSounds(Actor *arg0)
{
    _subaddieaudioquick_playSound(arg0, arg0->position, &D_80804704_chhandcart);
    _subaddieaudioquick_playSound(arg0, arg0->position, &D_80804714_chhandcart);
}

void chhandcart_resetRaceMotion(Actor* arg0, s32 arg1) 
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    if ((bs_getStoredRidePropId() == 0x38A) && (sp1C->unk8FA != 0))
    {
        sp1C->unk8FA = 0U;
        chhandcart_interruptPlayer(arg0, arg1);
        HANDCART_DATA(arg0)->unkC = 0;
        chhandcart_updateWheelRotation(arg0);
    }
}

void chhandcart_setDrawMode(Actor* arg0) 
{
    u32 temp_t6;

    temp_t6 = arg0->unk70_10;
    if ((temp_t6 == 0) || (temp_t6 == 1) || (temp_t6 == 2))
    {
        _subaddieDll_entrypoint_4(arg0, 0);
        return;
    }
    _subaddieDll_entrypoint_4(arg0, 1);
}

void chhandcart_setState(Actor* arg0, s32 arg1)
{
    HandcartMemory* sp24;
    u32 temp_t6;

    sp24 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    temp_t6 = arg0->unk70_10;
    switch (temp_t6)
    {
    case 11:
        break;
    case 4:
        character_popControlFlags(character_getActiveIndex());
        break;
    case 23:
        func_80103140(arg0, 0x67C, arg0->marker->unk16);
        break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
        break;
    case 3:
        activePlayer_launchToPosition(arg0->position);
        break;
    case 4:
        sp24->unk8FA = 1;
        activePlayer_checkInterruptWithMarker(0x27, arg0->marker);
        character_pushControlFlags(character_getActiveIndex(), 0x3B);
        break;
    case 5:
        sp24->unk8FA = 1;
        activePlayer_checkInterruptWithMarker(0x27, arg0->marker);
        break;
    case 7:
        chhandcart_resetRaceMotion(arg0, 1);
        break;
    }
    chhandcart_setDrawMode(arg0);
}

void chhandcart_updateLinkedState(Actor* arg0, s32 arg1) {
    Actor* sp1C;

    sp1C = actorList_getFromMarker(arg0->unk3C);
    chhandcart_setState(arg0, arg1);
    chhandcart_updateMaryState(sp1C, arg1);
}

void chhandcart_setPlayerPendingPosition(Actor* arg0)
{
    if (bs_getStoredRidePropId() == 0x38A) 
    {
        //Position
        activePlayer_setPendingCoords(arg0->position);
        //Rotation
        activePlayer_setRotation(arg0->rotation);
    }
}

f32 chhandcart_updateSpeed(f32* arg0, f32 arg1)
{
    f32 gamespeed;
    f32 temp_f2;
    f32 temp_f12;
    s32 temp_v0;
    gamespeed = time_getDelta();

    //Get Button Hold Time
    temp_v0 = controller_getButtonFrames(0, 0);
    temp_f12 = *arg0;
    //If the button has not been pressed in a bit
    if (temp_f12 < 0.0f)
    {
        //If we're holding the button
        if (temp_v0 != 0)
        {
            arg1 += ml_map_f(temp_f12, -1.0f, -0.01f, 0.0f, 3.0f);
            *arg0 = 0.01f;
            return arg1;
        }
        else //Slow the player
        {
            *arg0 = temp_f12 - gamespeed;
            arg1 *= 0.98f;
        }
    }
    //If the button has just been pressed
    else
    {
        //If we're not holding the button
        if (temp_v0 == 0)
        {
            arg1 += ml_map_f(temp_f12, 1.0f, 0.01f, 0.0f, 3.0f);
            *arg0 = -0.01f;
            return arg1;
        }
        else//Slow the player
        {

            *arg0 = temp_f12 + gamespeed;
            arg1 *= 0.98f;
        }
    }
    //Cap the player speed at 90
    if (arg1 > 90.0f)
    {
        arg1 = 90.0f;
    }
    return arg1;
}


void chhandcart_updateDebris(Actor* arg0)
{
    HandcartMemory* spBC;
    f32 gamespeed;
    s32 temp_v0;
    s32 i;
    f32 spAC;
    f32 sp7C[4][3];
    s32 pad;
    spBC = (HandcartMemory*)actor_getAdditionalMem(arg0, 0);
    gamespeed = time_getDelta();
    ml_rotateOffsetByRotation(sp7C[0], arg0->rotation, -52.0f, 0, -49.0f);
    ml_rotateOffsetByRotation(sp7C[1], arg0->rotation, -52.0f, 0, 30.0f);
    ml_rotateOffsetByRotation(sp7C[2], arg0->rotation, 52.0f, 0, -49.0f);
    ml_rotateOffsetByRotation(sp7C[3], arg0->rotation, 52.0f, 0, 30.0f);
    for (i = 0; i < 4; i++) {
        ml_vec3f_add(sp7C[i], arg0->position);
    }
    for (i = 0; i < 0x3C; i++) {

        if (spBC->unk87C[i] != 0)
        {
            ml_vec3f_scaled_sum(spBC->unkC[i], spBC->unkC[i], spBC->unkC[i + 0x78], gamespeed);
            if (spBC->unkC[i][1] < (0.0f * 1.0f))
            {
                spBC->unk87C[i] = 0U;
            }
            else
            {
                temp_v0 = rand_iBounded(8, 0xF);
                if (temp_v0 < spBC->unk87C[i])
                {
                    spBC->unk87C[i] -= temp_v0;
                }
                spBC->unkC[i + 0x78][1] += -300.0f * gamespeed;
                ml_vec3f_copy(spBC->unkC[i + 0x3C], sp7C[spBC->unk87C[i + 0x3C]]);
                ml_rotateOffsetPitchYaw(&spAC, arg0->rotation[0], arg0->rotation[1], spBC->unkC[i][0], spBC->unkC[i][1], spBC->unkC[i][2]);
                ml_vec3f_add(spBC->unkC[i + 0x3C], &spAC);
            }
        }
    }
}

void chhandcart_spawnDebris(Actor* arg0, u32 arg1)
{
    s32 var_s1;
    s32 var_s2;
    HandcartMemory* temp_v0;
    u8* var_s0;
    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    var_s1 = 0;
    var_s2 = 0;
    var_s0 = (u8*)temp_v0;
    for (; var_s2 < 0x3C; var_s2++)
    {
        if (var_s0[0x87C] == 0)
        {
            var_s0[0x87C] = 0xFFU;
            var_s0[0x87C + 0x3C] = (s8)arg1;
            ml_vec3f_clear(temp_v0->unkC[var_s2]);
            ml_vec3f_assign_value(temp_v0->unkC[var_s2] + 0x168, rand_fBounded(-15.0f, 15.0f), rand_fBounded(80.0f, 120.0), rand_fBounded(-50.0f, -85.0f));
            var_s1 += 1;
            if (var_s1 >= 0x4)
            {
                return;
            }
        }
        var_s0++;
    }

}

void chhandcart_updateWheelEffects(Actor* arg0, s32 arg1)
{
    if (arg0->unk7C_12)
    {
        if (arg1 != 0)
        {
            chhandcart_spawnDebris(arg0, 0);
            chhandcart_spawnDebris(arg0, 1);
            return;
        }
        chhandcart_spawnDebris(arg0, 2);
        chhandcart_spawnDebris(arg0, 3);
    }
}

f32 chhandcart_getWheelPosition(Actor* arg0, u32 arg1, f32* arg2)
{
    f32 var_f0;

    f32 sp38[3];
    f32 sp2C[3];

    if (arg1 != 0)
    {
        var_f0 = 58.0f;
    }
    else
    {
        var_f0 = -58.0f;
    }
    ml_rotateOffsetPitchYaw(arg2, arg0->rotation[0], arg0->rotation[1], var_f0, 0.0f, 0.0f);
    ml_vec3f_add(arg2, arg0->position);
    ml_vec3f_copy(sp38, arg2);
    sp38[1] += 150.0f;
    arg2[1] -= 150.0f;
    if (mapModel_checkFloorCollision(sp38, arg2, sp2C, 0x20020U) == 0)
    {
        arg2[1] = arg0->position[1];
    }
    return arg2[1];
}

void chhandcart_updateCartTilt(Actor* arg0) 
{
    HandcartMemory* sp44;
    f32 sp38[3];
    f32 sp2C[3];
    f32 temp_f0;

    sp44 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    chhandcart_getWheelPosition(arg0, 0, sp2C);
    chhandcart_getWheelPosition(arg0, 1, sp38);
    temp_f0 = ml_getPitchBetween(sp2C, sp38);
    arg0->position[1] = (sp2C[1] + sp38[1]) * 0.5f;
    arg0->rotation[2] = sp44->unk934[2] + temp_f0;
    if (arg0->rotation[2] > 0.0f) 
    {
        arg0->position[1] += func_80013970(sp44->unk934[2]) * 58.0f;
        return;
    }
    arg0->position[1] -= func_80013970(sp44->unk934[2]) * 58.0f;
}

void chhandcart_updateSway(Actor* arg0)
{
    HandcartMemory* temp_v0;
    f32 a0;
    f32 sp2C;

    s32 var_s0;
    f32* f0;

    temp_v0 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    temp_v0->unk91C = temp_v0->unk934[2];
    if (HANDCART_DATA(arg0)->unkC > 12.0f)
    {
        if (temp_v0->unk934[2] < temp_v0->unk920)
        {
            temp_v0->unk934[2] = (f32)(temp_v0->unk934[2] + 1.0f);
        }
        else if (temp_v0->unk920 < temp_v0->unk934[2])
        {
            temp_v0->unk934[2] = (f32)(temp_v0->unk934[2] - 1.0f);
        }
        if (temp_v0->unk920 > 0.0f)
        {
            if (temp_v0->unk920 < temp_v0->unk934[2])
            {
                temp_v0->unk934[2] = temp_v0->unk920;
            }
        }
        else if (temp_v0->unk934[2] < temp_v0->unk920)
        {
            temp_v0->unk934[2] = temp_v0->unk920;
        }
    }
    else
    {
        temp_v0->unk934[2] = (f32)(temp_v0->unk934[2] * 0.65f);
    }
    if (((temp_v0->unk934[2] < -5.0f) || (temp_v0->unk934[2] > 5.0f)) && (temp_v0->unk924 != 0))
    {
        sfxsource_playSoundList(temp_v0->unk924, arg0->position, 0);
    }
    if ((temp_v0->unk91C >= 2.0f) && (temp_v0->unk934[2] < 2.0f))
    {
        _subaddieaudioquick_playSound(arg0, arg0->position, &D_808046F4_chhandcart);
        temp_v0->unk934[0] = 0.1f;
        if (rand_f() < 0.5f)
        {
            temp_v0->unk934[2] = -3.0f;
        }
    }
    if ((temp_v0->unk91C <= -2.0f) && (temp_v0->unk934[2] > -2.0f))
    {
        _subaddieaudioquick_playSound(arg0, arg0->position, &D_808046F4_chhandcart);
        temp_v0->unk934[1] = 0.1f;
        if (rand_f() < 0.5f)
        {
            temp_v0->unk934[2] = 3.0f;
        }
    }
    if ((rand_f() < 0.1f) && (HANDCART_DATA(arg0)->unkC > 5.0f))
    {
        if (temp_v0->unk934[2] < 0.0f)
        {
            temp_v0->unk934[0] = 0.1f;
        }
        if (temp_v0->unk934[2] > 0.0f)
        {
            temp_v0->unk934[1] = 0.1f;
        }
    }
    sp2C = time_getDelta();
    var_s0 = 0;
    f0 = (f32*)temp_v0;
    do {
        if (f0[0x24D] >= 0.0f)
        {
            f0[0x24D] = (f0[0x24D] - sp2C);
            chhandcart_updateWheelEffects(arg0, var_s0);
        }
        var_s0 += 1;
        f0 += 1;
    } while (var_s0 != 2);
    chhandcart_updateCartTilt(arg0);
}

void chhandcart_updateCart(Actor* arg0)
{
    HandcartMemory* temp_s1;
    f32 sp28;

    sp28 = 0.1f;
    temp_s1 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    actor_setPathSpeed(arg0, HANDCART_DATA(arg0)->unkC * 10.0f);
    func_80105834(arg0);
    temp_s1->unk920 = ml_map_f(HANDCART_DATA(arg0)->unkC, 0.0f, 100.0f, 0.0f, ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], temp_s1->unk8) * 3.0f);
    temp_s1->unk8 = (f32)arg0->rotation[1];
    if (temp_s1->unk8F7 == 0)
    {
        sp28 = 1.0f;
        temp_s1->unk8F7 = 1U;
    }
    arg0->rotation[0] += ml_balancedNormalizeAngle_diff_f(arg0->unk50, arg0->rotation[0]) * sp28;
    arg0->rotation[1] += ml_balancedNormalizeAngle_diff_f(arg0->unk54, arg0->rotation[1]) * sp28;
    chhandcart_updateSway(arg0);
    chhandcart_updateWheelRotation(arg0);
    chhandcart_updateDebris(arg0);
}

void chhandcart_slowCart(Actor* arg0)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    HANDCART_DATA(arg0)->unkC *= 0.95f;
    arg0->rotation[0] += ml_balancedNormalizeAngle_diff_f(0.0f, arg0->rotation[0]) * 0.05f;
    sp1C->unk934[2] += (ml_balancedNormalizeAngle_diff_f(0, sp1C->unk934[2]) * 0.05f);
}

void chhandcart_cart_update(Actor* arg0)
{
    Actor* sp3C;
    f32 gameSpeed;
    HandcartMemory* sp34;

    if (arg0->unk3C == 0)
    {
        chhandcart_pushPlayer(arg0);
        return;
    }
    gameSpeed = time_getDelta();
    sp3C = actorList_getFromMarker(arg0->unk3C);
    sp34 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    switch (arg0->unk70_10)
    {
    case 2:
        chhandcart_pushPlayer(arg0);
        //Check if the player is Banjo and Kazooie
        if ((activePlayer_includedInTransformMask(ALLOW_BK) != 0) && (func_8010C9B0(arg0->position, 0x64) != 0))
        {
            //Set Flag True Canary Mary Race Intro
            flag_setValueTrue(FLAG_508_FTT_GGM_CANARY_MARY_RACE_INTRO);
            chhandcart_advanceRaceState(sp3C);
        }
        break;
    case 3:
        if (player_isCachedInCylinder(arg0->position, 0x32, 0x32, 0) != 0)
        {
            //Set Flag True Canary Mary Race Intro
            flag_setValueTrue(FLAG_508_FTT_GGM_CANARY_MARY_RACE_INTRO);
            chhandcart_updateLinkedState(arg0, 4);
        }
        break;
    case 4:
    {
        f32 sp28[3] = D_80804DB8_chhandcart;
        f32 temp_f0;
        activePlayer_setPendingCoords(arg0->position);
        sp28[1] = activePlayer_getYaw();
        temp_f0 = ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], sp28[1]);
        if ((temp_f0 < -35.0f) || (temp_f0 > 35.0f))
        {
            sp28[1] += temp_f0 * gameSpeed * 5.0f;
            activePlayer_setRotation(sp28);
        }
        else
        {
            chhandcart_advanceRaceState(sp3C);
        }
        break;
    }
    case 5:
        chhandcart_setPlayerPendingPosition(arg0);
        break;
    case 6:
        HANDCART_DATA(arg0)->unkC = chhandcart_updateSpeed(&(sp34->unk4), HANDCART_DATA(arg0)->unkC);
        chhandcart_updateCart(arg0);
        chhandcart_setPlayerPendingPosition(arg0);
        if (actor_isAtPathEnd(arg0) != 0)
        {
            chhandcart_playCartSounds(arg0);
            chhandcart_updateLinkedState(arg0, 7);
        }
        break;
    case 9:
    case 10:
    case 11:
        HANDCART_DATA(arg0)->unkC = chhandcart_updateSpeed(&(sp34->unk4), HANDCART_DATA(arg0)->unkC);
        chhandcart_updateCart(arg0);
        chhandcart_setPlayerPendingPosition(arg0);
        break;
    case 7:
    case 8:
    case 12:
    case 13:
        chhandcart_slowCart(arg0);
        chhandcart_updateDebris(arg0);
        break;
    case 14:
    case 15:
        chhandcart_pushPlayer(arg0);
        chhandcart_slowCart(arg0);
        break;
    }
    if ((sp34->unk8F5 == 1) || (sp34->unk8F5 == 3))
    {
        chhandcart_updatePathCameras(arg0);
        chhandcart_updateSplineRide(arg0);
    }
}

void func_80801FF4_chhandcart(s32 arg0) 
{

}

void chhandcart_spawnRailActor(Actor* arg0)
{
    Actor* temp_v0;
    f32 sp28;
    f32 sp1C[3];

    _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(0x226, arg0->position), sp1C);
    temp_v0 = func_80108528(0x51E, sp1C, 0, &arg0);
    arg0->unk3C = temp_v0->marker;
    temp_v0->unk3C = arg0->marker;
    actor_callInitOnce(temp_v0);
}

void chhandcart_moveToTrack(Actor* arg0, s32 arg1) {
    Prop* var_v0;
    if (chhandcart_getGameMode() == 1)
    {
        arg1 = 1 - arg1;
    }
    if (arg1 != 0)
    {
        var_v0 = _nodeprop_findByActorIdAndPosition_f32(0x314, arg0->position);
    }
    else
    {
        var_v0 = _nodeprop_findByActorIdAndPosition_f32(0x313, arg0->position);
    }
    ml_vec3s_to_vec3f(arg0->position, var_v0->position);
    //Controls the rotation of the cart when spawned in normal GGM
    arg0->rotation[1] = var_v0->FlagOrRotation;
}

void chhandcart_init(Actor* arg0)
{
    HandcartMemory* sp34;
    Prop* var_v0;
    Prop* var_v0_2;
    sp34 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    arg0->scale = 0.425f;
    //Based on if we've spawned the first Item set which location canary mary should think we're at
    arg0->unk64_19 = collectable_isSpawned(0xC, 1);
    sp34->unk8F4 = 0;
    sp34->unk4 = 0.0f;
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        if (map_getCurrent() == MAP_C7_GGM_GLITTER_GULCH_MINE)
        {
            func_80108B04(arg0, 0);
        }
    }
    else
    {
        if ((flag_getValue(FLAG_066_PROGRESS_GGM_CANARY_MARY_FREED_1) == 0) || (collectable_isSpawned(4, 4) != 0))
        {
            func_80103140(arg0, 0x68BU, arg0->marker->unk16);
            return;
        }
        switch (chhandcart_getRaceMode())
        {
        case 0:
            if (flag_getValue(FLAG_507_PROGRESS_GGM_CANARY_MARY_FREED_READY_TO_RACE) == 0)
            {
                func_80103140(arg0, 0x68BU, arg0->marker->unk16);
            }
            chhandcart_moveToTrack(arg0, 1 - arg0->unk64_19);
            break;

        case 1:
            if (arg0->unk64_19)
            {
                sp34->unk0 = _glsplinefind_getIndexFromActorId(0x314, arg0->position);
                var_v0 = _nodeprop_findByActorIdAndPosition_f32(0x15U, arg0->position);
            }
            else
            {
                sp34->unk0 = _glsplinefind_getIndexFromActorId(0x313, arg0->position);
                var_v0 = _nodeprop_findByActorIdAndPosition_f32(0x16U, arg0->position);
            }
            // @fake
            if (sp34->unk928[0]) {}
            ml_vec3s_to_vec3f(sp34->unk928, var_v0->position);
            actor_startPath(arg0, (s16)sp34->unk0, HANDCART_DATA(arg0)->unkC, 0);
            chhandcart_updateCart(arg0);
            break;

        case 2:
            if (arg0->unk64_19)
            {
                var_v0_2 = _nodeprop_findByActorIdAndActorPosition(PROP_201_CHEATOPAGE_SPAWN, arg0);
            }
            else
            {
                var_v0_2 = _nodeprop_findByActorIdAndActorPosition(PROP_1F6_JIGGY_SPAWN, arg0);
            }
            ml_vec3s_to_vec3f(sp34->rewardSpawn, var_v0_2->position);
            chhandcart_moveToTrack(arg0, arg0->unk64_19);
            if (arg0->unk64_19 && (chhandcart_getGameMode() == 2))
            {
                func_80103140(arg0, 0x68BU, arg0->marker->unk16);
            }
            break;

        }

        func_80108B04(arg0, 0);
    }
}

void chhandcart_prepareDraw(Actor* arg0) 
{
    actor_preDraw(arg0);
}

//Play Canary Mary Dialog
void chhandcart_showDialog(Actor* arg0, u32 arg1, u32 arg2)
{
    arg2 = arg2 | 0x4;
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0x36);
    arg0->unk74_30 = 1;
}

void chhandcart_setCameraTarget(Actor* arg0, s32 arg1) 
{
    f32 sp1C[3];

    ml_vec3f_copy(sp1C, arg0->position);
    sp1C[1] += 75.0f;
    if ((arg1 == 0) || (arg1 == 0x1B) || (arg1 == 0x1F)) 
    {
        _capod_entrypoint_19(sp1C);
    }
}

s32 chhandcart_cart_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_a1;
    s32 var_v1;

    switch (arg1)
    {
    case EVENT_1F_ACTOR_ONSCREEN:
        chhandcart_prepareDraw(arg0);
        break;
    case 0xE:
        chhandcart_setCameraTarget(actorList_getFromMarker(arg0->unk3C), arg2);
        return 3;

    case 0xB:
        temp_a1 = actorList_getFromMarker(arg0->unk3C);
        var_v1 = 0;
        if (arg2 != 0x19)
        {
            if (arg2 == 0x1D)
            {
                var_v1 = 0xF85;
            }
        }
        else
        {
            var_v1 = 0xFAF;
        }
        if (var_v1 != 0)
        {
            chhandcart_updateCamera(arg0, temp_a1, 2, 1);
            chhandcart_showDialog(temp_a1, var_v1, 0xB);
        }
        return 4;

    case 0x3D:
        chhandcart_spawnRailActor(arg0);
        break;
    default:
        return 0;
    }
    return 1;

}

void chhandcart_draw(Actor* arg0, GraphicsBuffers* arg1)
{
    ImageStruct *imageStruct;
    s32 var_s0;
    f32 filler;
    f32 sp50[3];
    HandcartMemory* temp_s5;
    temp_s5 = (HandcartMemory*)actor_getAdditionalMem(arg0, 0U);
    actor_drawWithOnscreenEvent(arg0, arg1);
    if (arg0->unk7C_12)
    {
        imageStruct = asset_load(ASSET_9E2_GOLD_SPARKLE);
        draw_setRenderMode(2);
        draw_setImageRenderState(arg1, imageStruct);
        ml_vec3f_assign_value(sp50, 0.06f, 0.03f, 0.06f);
        var_s0 = 0;
        for (var_s0 = 0; var_s0 != 0x3C; var_s0++)
        {
            if (temp_s5->unk87C[var_s0] != 0)
            {
                draw_drawImageAtPosition(arg1, 0, 0, temp_s5->unkC[var_s0 + 0x3C], sp50, temp_s5->unk87C[var_s0]);
            }
        }

        draw_finishImage(arg1);
    }
}

ActorData* chhandcart_getActorData(void) 
{
    return &D_80804DC4_chhandcart;
}

void chhandcart_updateAnimationSounds(Actor* arg0)
{
    CanaryMaryMemory* temp_v0;
    f32* sp24;

    temp_v0 = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    //GameSpeed
    temp_v0->unk0 = temp_v0->unk0 - time_getDelta();
    switch (actor_getAnimIndex(arg0))
    {
    case 0x7D:
        _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_808046C0_chhandcart, 0.1f);
        if (((f32)temp_v0->unk0 <= 0.0f) && (rand_percentChance(0.03f) != 0) && (func_800C0638() == 0))
        {
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_808046D4_chhandcart);
            temp_v0->unk0 = 1.5f;
            return;
        }
    default:
        return;
    case 0x89:
        _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_808046C0_chhandcart, &D_80804E0C_chhandcart);
        return;
    case 0x8A:
        _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_808046C0_chhandcart, &D_80804E18_chhandcart);
        return;
    case 0x85:
        _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_808046E8_chhandcart, &D_80804E2C_chhandcart);
        return;
    case 0x80:
        _subaddieaudioquick_playAtAnimTimes(arg0, arg0->position, &D_808046C0_chhandcart, &D_80804E38_chhandcart);
        _subaddieaudioquick_playAtAnimTime(arg0, arg0->position, &D_808046E8_chhandcart, 0.9f);
        break;
    }
}

void chhandcart_moveToRaceTrack(Actor* arg0, s32 arg1, s32 arg2) 
{
    Prop* var_v0;

    if (chhandcart_getGameMode() == 1)
    {
        arg1 = 1 - arg1;
    }
    if ((arg1 != 0) || (arg2 != 0))
    {
        var_v0 = _nodeprop_findByActorIdAndPosition_f32(0x385, arg0->position);
    }
    else
    {
        var_v0 = _nodeprop_findByActorIdAndPosition_f32(0x384, arg0->position);
    }
    ml_vec3s_to_vec3f(arg0->position, var_v0->position);
    //Controls the rotation of canary mary when spawned in normal GGM
    arg0->rotation[1] = var_v0->FlagOrRotation;
}

void chhandcart_initMary(Actor* arg0)
{
    f32 sp2C[3];
    CanaryMaryMemory* maryMemory;
    maryMemory = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    arg0->unk64_19 = collectable_isSpawned(0xC, 1);
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        //Are we in GGM
        if (map_getCurrent() == MAP_C7_GGM_GLITTER_GULCH_MINE)
        {
            chhandcart_moveToRaceTrack(arg0, 0, 1);
            chhandcart_setMaryState(arg0, 0x11);
        }
        else //If we're not in GGM
        {
            actor_mark_delete(arg0);
            return;
        }
    }
    else if (flag_getValue(FLAG_066_PROGRESS_GGM_CANARY_MARY_FREED_1) != 0) //Canary Mary has been freed from Cage
    {
        //Are we in Canary Cave
        if (map_getCurrent() == MAP_DB_GGM_CANARY_CAVE)
        {
            actor_mark_delete(arg0);
            return;
        }
        switch (chhandcart_getRaceState(arg0))
        {
            case 0: //Default State
                chhandcart_moveToRaceTrack(arg0, 1 - arg0->unk64_19, 0);
                break;

            case 1: //In Race
                //Race Starting (in the Race Map)
                if (arg0->unk64_19)
                {
                    maryMemory->unkC = _glsplinefind_getIndexFromActorId(0x385, sp2C);
                }
                else
                {
                    maryMemory->unkC = _glsplinefind_getIndexFromActorId(0x384, sp2C);
                }
                chhandcart_setRaceMode(0);
                chhandcart_setMaryState(arg0, 5);
                break;

            case 2: //Won Race
                chhandcart_moveToRaceTrack(arg0, arg0->unk64_19, 0);
                chhandcart_setMaryState(arg0, 0xF);
                if (arg0->unk64_19)
                {
                    maryMemory->unkC = _glsplinefind_getIndexFromActorId(0x389, sp2C);
                }
                chhandcart_advanceRaceState(arg0);
                break;
        }

        if (flag_getValue(FLAG_507_PROGRESS_GGM_CANARY_MARY_FREED_READY_TO_RACE) == 0) //If Canary Mary isn't ready yet
        {
            maryMemory->unkC = _glsplinefind_getIndexFromActorId(0x388, arg0->position);
            actor_startPath(arg0, (s16)maryMemory->unkC, HANDCART_DATA(arg0)->unkC, 0);
            chhandcart_setMaryState(arg0, 0x14);
        }
    }
    else if (map_getCurrent() != MAP_DB_GGM_CANARY_CAVE) //If we aren't in Canary Cave
    {
        actor_mark_delete(arg0);
        return;
    }
    else
    {
        maryMemory->unkC = _glsplinefind_getIndexFromActorId(0x384, sp2C);
        chhandcart_updateMaryState(arg0, 0x18);
    }
    _suexpression_initActorData(arg0, 1, 0x36);
    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 45.0f, 15.0f);
}

void chhandcart_freeActor(Actor* arg0) 
{
    if (arg0->unk70_10 == 0x10) 
    {
        activePlayer_checkInterrupt(0x28);
    }
    if (actor_getAdditionalMem(arg0, 1U) != NULL) 
    {
        _suexpression_free(arg0, 1);
    }
}

void chhandcart_followMaryPath(Actor* arg0)
{
    CanaryMaryMemory* canaryMary;
    f32 sp20;
    float new_var;
    sp20 = 0.1f;
    canaryMary = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    actor_setPathSpeed(arg0, HANDCART_DATA(arg0)->unkC * 10.0f);
    func_80105834(arg0);
    new_var = (ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], canaryMary->unk4) * HANDCART_DATA(arg0)->unkC) * 0.5f;
    canaryMary->unk8 = (f32)((new_var - canaryMary->unk8) * 0.02f);    arg0->rotation[2] = canaryMary->unk8;
    canaryMary->unk4 = (f32)arg0->rotation[1];
    if (canaryMary->unkE == 0)
    {
        sp20 = 1.0f;
        canaryMary->unkE = 1U;
    }
    arg0->rotation[0] += ml_balancedNormalizeAngle_diff_f(arg0->unk50 * 0.1f, arg0->rotation[0]) * sp20;
    arg0->rotation[1] += ml_balancedNormalizeAngle_diff_f(arg0->unk54, arg0->rotation[1]) * sp20;
}

void chhandcart_updateMaryState(Actor* arg0, s32 arg1)
{
    Actor* sp2C;
    CanaryMaryMemory* canaryMary;
    s32 sp24;
    s32 sp20;
    s32 temp_v0;
    s32 temp_v0_2;
    u32 temp_t1;
    u32 temp_t6;
    canaryMary = (CanaryMaryMemory*)actor_getAdditionalMem(arg0, 0U);
    if (arg0->unk3C != 0)
    {
        sp2C = actorList_getFromMarker(arg0->unk3C);
    }
    else
    {
        sp2C = NULL;
    }
    switch (arg0->unk70_10)
    {
    case 19:
        arg0->unk64_16 = 1;
        break;

    case 23:
        chhandcart_stopCamera(sp2C);
        break;

    case 15:
        func_80090708(0);
        break;

    }

    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 24:
            _subaddieDll_updateMarkerTransform(arg0);
            break;

        case 25:
            temp_v0 = activePlayer_getTransformationBit();
            if (temp_v0 != 1)
            {
                if (temp_v0 == 0x4000)
                {
                    chhandcart_showDialog(arg0, 0xFA9, 0xB);
                    break;
                }
            }
            else //Play Open
            {
                chhandcart_showDialog(arg0, 0xF7F, 0xB);
                break;
            }
            chhandcart_updateMaryState(arg0, 0x1A);
            break;

    case 26:
        HANDCART_DATA(arg0)->unkC = 40.0f;
        actor_startPath(arg0, *((s16*)(&canaryMary->unkC)), 40.0f, 0);
        chhandcart_followMaryPath(arg0);
        func_800C01A8(0x6B, 0);
        _capod_entrypoint_13(arg0->marker, arg0->marker, 0, 0x28B0);
        break;

        case 19:
            arg0->unk64_16 = 0;
            break;

        case 20:
            //Loading into GGM from canary cave for cutscene
            //Canary Mary Freed and ready to race
            flag_setValueTrue(FLAG_507_PROGRESS_GGM_CANARY_MARY_FREED_READY_TO_RACE);
            HANDCART_DATA(arg0)->unkC = 40.0f;
            chhandcart_switchCamera(sp2C, 0x1F, 0x28B0, arg0->marker);
            break;

        case 23:
            arg0->unk58 = 1.0f;
            break;

        case 5:
            chhandcart_startFixedCamera(sp2C, 0U, 5U, sp2C->marker);
            chhandcart_showDialog(arg0, 0xCEC, 3);
            actor_startPath(arg0, *((s16*)(&canaryMary->unkC)), HANDCART_DATA(arg0)->unkC, 0);
            break;

        case 6:
            func_800FDC28(0x15U);
            if (arg0->unk64_19)
            {
                HANDCART_DATA(arg0)->unkC = 25.0f;
            }
            else
            {
                HANDCART_DATA(arg0)->unkC = 15.0f;
            }
            break;

        case 7:
            //Win the Race
            chhandcart_setRaceMode(2);
            activePlayer_setControlsLocked(1);
            break;

        case 8:
            if (actor_getPathProgress(arg0) < 0.93f)
            {
                chhandcart_startSplineCamera(sp2C, arg0->unk64_19 ? (4) : (2), 4);
            }
            else
            {
                chhandcart_startFixedCamera(sp2C, 1U, 5U, arg0->marker);
            }
            break;

        case 9:
            //Start the Race (Touching the Cart)
            chhandcart_setRaceMode(1);
            func_800FDC28(0U);
            chhandcart_resetRaceMotion(sp2C, 0);
            chhandcart_advanceRaceState(arg0);
            break;

        case 10:
            if (actor_getPathProgress(sp2C) < 0.93f)
            {
                chhandcart_startSplineCamera(sp2C, arg0->unk64_19 ? (3) : (1), 4);
            }
            else
            {
                chhandcart_startFixedCamera(sp2C, 1U, 5U, sp2C->marker);
            }
            break;

        case 14:
            arg0->unk58 = 0.5f;
            break;

        case 16:
            if (collectable_isSpawned(0xC, 1) != 0) //If we've spawned the first object
            {
                sp24 = 0xF88;
            }
            else
            {
                sp24 = 0xF83;
            }
            chhandcart_updateCamera(sp2C, arg0, 3, 1);
            chhandcart_showDialog(arg0, sp24, 3);
            func_800FDC28(0U);
            soundEffect_play(0x17U);
            break;

        case 15:
            sp20 = 0;
            activePlayer_setControlsLocked(0);
            activePlayer_setControlStateAtPosition(1, arg0->position);
            chhandcart_updateCamera(sp2C, arg0, 2, 1);
            temp_v0_2 = chhandcart_getGameMode();
            switch (temp_v0_2)
            {
            case 1:
                if (collectable_isSpawned(0xC, 1) != 0)
                {
                    sp20 = 0xF87;
                }
                else
                {
                    sp20 = 0xF82;
                }
                break;

            case 2:
                if (collectable_isSpawned(0xC, 1) != 0)
                {
                    sp20 = 0xF89;
                }
                else
                {
                    sp20 = 0xF84;
                }
                break;

            }

            chhandcart_showDialog(arg0, sp20, 0xB);
            break;

        case 18:
            HANDCART_DATA(arg0)->unkC = 40.0f;
            actor_startPath(arg0, *((s16*)(&canaryMary->unkC)), 40.0f, 0);
            chhandcart_followMaryPath(arg0);
            chhandcart_switchCamera(sp2C, 0x1B, 0x20B0, arg0->marker);
            break;

    }

    chhandcart_setDrawMode(arg0);
}

void chhandcart_setMaryState(Actor* arg0, s32 arg1) {
    chhandcart_updateMaryState(arg0, arg1);
    if (arg0->unk3C != 0) 
    {
        chhandcart_setState(actorList_getFromMarker(arg0->unk3C), arg1);
    }
}

void chhandcart_updateRaceSpeed(Actor* arg0, Actor* arg1)
{
    f32 var_f12;
    f32 sp18;
    f32 gamespeed;
    float new_var;
    u32 temp_v0;
    if (arg1->unk7C_0)
    {
        var_f12 = actor_getPathProgress(arg1);
    }
    else
    {
        var_f12 = 1.0f;
    }
    sp18 = actor_getPathProgress(arg0);
    gamespeed = time_getDelta();
    if (gamespeed && gamespeed)
    {
    }
    temp_v0 = arg0->unk64_19;
    if (var_f12 <= (sp18 - 6553 / 65536.0f))
    {
        chhandcart_setMaryState(arg0, 0x10);
        return;
    }
    if (var_f12 <= (sp18 - ((temp_v0 != 0) ? (1310 / 65536.0f) : (655 / 65536.0f))))
    {
        if ((((temp_v0 != 0) ? (80.0f) : (75.0f)) - 10.0f) < HANDCART_DATA(arg0)->unkC)
        {
            HANDCART_DATA(arg0)->unkC = HANDCART_DATA(arg0)->unkC - (((temp_v0 != 0) ? (30.0f) : (20.0f)) * gamespeed);
        }
    }
    else if ((1310 / 65536.0f + sp18) <= var_f12)
    {
        new_var = (temp_v0 != 0) ? (80.0f) : (75.0f);
        if (HANDCART_DATA(arg0)->unkC < (10.0f + new_var))
        {
            HANDCART_DATA(arg0)->unkC += ((temp_v0 != 0) ? (30.0f) : (20.0f)) * gamespeed;
        }
    }
    else if (HANDCART_DATA(arg0)->unkC < ((temp_v0 != 0) ? (80.0f) : (75.0f)))
    {
        HANDCART_DATA(arg0)->unkC += ((temp_v0 != 0) ? (30.0f) : (20.0f)) * gamespeed;
    }
}

s32 chhandcart_followGround(Actor* arg0)
{
    u32 sp48;
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];
    f32 gamespeed;
    gamespeed = time_getDelta();
    ml_vec3f_copy(sp38, arg0->position);
    sp38[1] = sp38[1] + 50.0f;
    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] -= 50.0f;
    if ((mapModel_checkFloorCollision(sp38, sp2C, sp20, 0x20020U) == 0) || sp2C[1] < arg0->position[1])
    {
        arg0->position[1] = (arg0->position[1] - (250.0f * gamespeed));
        return 0;
    }
    return 1;
}

void chhandcart_updateTurning(Actor* arg0)
{
    f32 temp_f0_2;
    f32 sp20;
    f32 var_f0;
    s32 temp_v0;

    arg0->unk54 = func_8010CD28(arg0);
    temp_f0_2 = ml_balancedNormalizeAngle_diff_f(arg0->rotation[1], arg0->unk54);
    if ((temp_f0_2 < (-10.0f)) || (temp_f0_2 > 10.0f))
    {
        sp20 = actor_getAnimTimer(arg0);
        temp_v0 = actor_getAnimIndex(arg0);
        switch (temp_v0)
        {
        case 0x80:
            if ((sp20 > 0.75f) && (sp20 < 0.88f))
            {
                actor_turnToIdealYaw(arg0, 6.0f);
                return;
            }
            break;

        case 0x85:
            if (((sp20 > 0.76f) && (sp20 < 0.99f)) || ((sp20 > 0.25f) && (sp20 < 0.51f)))
            {
                if (temp_f0_2 > 0.0f)
                {
                    var_f0 = -6.0f;
                }
                else
                {
                    var_f0 = 6.0f;
                }
                if (!arg0)
                {
                }
                arg0->rotation[1] = (f32)(arg0->rotation[1] + var_f0);
            }
            break;

        }

    }
}

void chhandcart_deflectPlayer(Actor *arg0) 
{
    _sudeflect_updateCylinderCollisions(arg0->position, 180.0f, 0.0f, 65.0f, 0x1E);
}

void chhandcart_checkFinishPath(s32 arg0, Actor* arg1) 
{
    HandcartMemory* sp1C;

    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg1, 0U);

    if (0) {}
    if (actor_hasPassedPathProgress(arg1, 0.9399872f) != 0)
    {
        sp1C->unk8F8 = 0;
        chhandcart_startFixedCamera(arg1, 1, 5, arg1->marker);
    }
}

void chhandcart_checkLinkedFinish(Actor* arg0, Actor* arg1)
{
    HandcartMemory* sp1C;
    sp1C = (HandcartMemory*)actor_getAdditionalMem(arg1, 0U);
    if (arg0->marker)
    {
    }
    if (actor_hasPassedPathProgress(arg0, 0.9399872f) != 0)
    {
        sp1C->unk8F8 = 0;
        chhandcart_startFixedCamera(arg1, 1, 5, arg0->marker);
    }
}

void chhandcart_canary_update(Actor* arg0)
{
    f32 sp44;
    Actor* sp40;
    HandcartMemory* sp3C;
    s32 pad[2];

    sp44 = time_getDelta();
    if (arg0->unk3C != 0)
    {
        sp40 = actorList_getFromMarker(arg0->unk3C);
        sp3C = (HandcartMemory*)actor_getAdditionalMem(sp40, 0U);
    }
    else
    {
        sp40 = NULL;
        sp3C = NULL;
    }
    _suexpression_update(actor_getAdditionalMem(arg0, 1U), arg0->marker, 0);
    switch (arg0->unk70_10)
    {
    case 24:
        if (flag_getValue(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG) != 0) //If we have spoken to canary mary in the cage
        {
            if (func_80090270() == 0)
            {
                chhandcart_updateMaryState(arg0, 0x19);
            }
        }
        else if (flag_getValue(FLAG0_001_STATE_CANARY_MARY_CAGE_BROKEN) == 0) //If we haven't spoken to canary mary in the cage
        {
            if ((_subaddiedialog_canStartAtYaw(arg0->position, (s32)arg0->rotation[1], 0x1F4, 0x46, 6) != 0) && (activePlayer_includedInTransformMask(ALLOW_BK | ALLOW_DETONATOR) != 0))
            {
                if (flag_getAndSetValue(FLAG_42A_FTT_CANARY_MARY_CANARY_CAVE, 1) == 0) //If we havent spoken to canary mary set flag to true
                {
                    chhandcart_showDialog(arg0, 0xF7E, 0xB);
                }
                else if (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0x1F4, 0x46, 6) != 0)
                {
                    chhandcart_showDialog(arg0, 0xFA7, 0xB);
                }
            }
        }
        break;
    case 26:
        chhandcart_followMaryPath(arg0);
        if (actor_isAtPathEnd(arg0) != 0)
        {
            //Set Canary Mary Freed (Cutscene leaving Canary Cave inside)
            flag_setValueTrue(FLAG_066_PROGRESS_GGM_CANARY_MARY_FREED_1);
            _glcutDll_startCutscene(MAP_C7_GGM_GLITTER_GULCH_MINE, 0x1A);
        }
        break;
    case 20:
        chhandcart_followMaryPath(arg0);
        if (actor_isAtPathEnd(arg0) != 0)
        {
            actor_removePathState(arg0);
            chhandcart_setMaryState(arg0, 0x15);
        }
        break;
    case 21:
        if ((chhandcart_followGround(arg0) != 0) && (actor_isAnimAt(arg0, 0.999f) != 0))
        {
            chhandcart_setMaryState(arg0, 0x16);
        }
        break;
    case 22:
        if (actor_isAnimStopped(arg0) != 0)
        {
            chhandcart_setMaryState(arg0, 0x17);
        }
        break;
    case 23:
        if (arg0->unk58 > 0.0f)
        {
            arg0->unk58 = (f32)(arg0->unk58 - sp44);
        }
        else
        {
            _glcutDll_finishMapTransition();
            chhandcart_setMaryState(arg0, 2);
        }
        break;
    case 2:
        chhandcart_deflectPlayer(arg0);
        chhandcart_updateTurning(arg0);
        if (!arg0->unk74_30)
        {
            if (activePlayer_includedInTransformMask(ALLOW_BK) != 0)
            {
                if (flag_getValue(FLAG_508_FTT_GGM_CANARY_MARY_RACE_INTRO) != 0)
                {
                    if (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
                    {
                        //Play the dialog for interacting with Canary Mary while she's next to the cart
                        chhandcart_showDialog(arg0, arg0->unk64_19 ? 0xFAE : 0xFAD, 0xB);
                    }
                }
                else if (_subaddiedialog_canStartAtYaw(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
                {
                    flag_setValueTrue(FLAG_508_FTT_GGM_CANARY_MARY_RACE_INTRO);
                    chhandcart_updateCamera(sp40, arg0, 2, 0);
                    if (flag_getValue(FLAG_57A_PROGRESS_GGM_CANARY_MARY_FREED_3) != 0) //If canary Mary has been freed get the race rules talk
                    {
                        chhandcart_showDialog(arg0, 0xF80, 0xB);
                    }
                    else //Alternate canary Mary introduces herself them gives the race rules talk
                    {
                        chhandcart_showDialog(arg0, 0xFB7, 0xB);
                    }
                }
            }
            else if (flag_getValue(FLAG_054_FTT_GGM_DetonatorTalkToCanaryMary) != 0) //if the Detonator has talked to canary mary
            {
                if (_subaddiedialog_isPlayerPressingChoiceButton(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
                {
                    chhandcart_showDialog(arg0, arg0->unk64_19 ? 0xFB2 : 0xFB1, 0xB);
                }
            }
            else if (_subaddiedialog_canStartAtYaw(arg0->position, (s32)arg0->rotation[1], 0xC8, 0x46, 6) != 0)
            {
                //Set Detonator talks to canary mary flag
                flag_setValueTrue(FLAG_054_FTT_GGM_DetonatorTalkToCanaryMary);
                chhandcart_showDialog(arg0, 0xFB0, 0xB);
            }
        }
        break;
    case 5:
        chhandcart_updateTurning(arg0);
        chhandcart_deflectPlayer(arg0);
        chhandcart_followMaryPath(arg0);
        break;
    case 6:
        chhandcart_updateRaceSpeed(arg0, sp40);
        chhandcart_followMaryPath(arg0);
        if (actor_hasPassedPathProgress(sp40, 0.05f) != 0)
        {
            sp3C->unk8F8 = 1;
            chhandcart_startSplineCamera(sp40, sp40->unk64_19 ? 3 : 1, 4);
        }
        chhandcart_checkFinishPath((s32)arg0, sp40);
        if (actor_isAtPathEnd(arg0) != 0)
        {
            chhandcart_setMaryState(arg0, 9);
        }
        break;
    case 7:
        chhandcart_updateRaceSpeed(arg0, sp40);
        chhandcart_followMaryPath(arg0);
        chhandcart_checkLinkedFinish(arg0, sp40);
        if (activePlayer_isStable() != 0)
        {
            chhandcart_setMaryState(arg0, 8);
        }
        if (actor_isAtPathEnd(arg0) != 0)
        {
            chhandcart_setMaryState(arg0, 0xC);
        }
        break;
    case 8:
        chhandcart_updateRaceSpeed(arg0, sp40);
        chhandcart_followMaryPath(arg0);
        chhandcart_checkLinkedFinish(arg0, sp40);
        if (actor_isAtPathEnd(arg0) != 0)
        {
            chhandcart_setMaryState(arg0, 0xC);
        }
        break;
    case 9:
        chhandcart_checkFinishPath((s32)arg0, sp40);
        if (actor_isAtPathEnd(sp40) != 0)
        {
            chhandcart_playCartSounds(sp40);
            chhandcart_resetRaceMotion(sp40, 0);
        }
        if ((chhandcart_followGround(arg0) != 0) && (actor_isAnimAt(arg0, 0.999f) != 0))
        {
            chhandcart_setMaryState(arg0, 0xA);
        }
        break;
    case 10:
        chhandcart_checkFinishPath((s32)arg0, sp40);
        chhandcart_deflectPlayer(arg0);
        if (actor_isAtPathEnd(sp40) != 0)
        {
            chhandcart_playCartSounds(sp40);
            chhandcart_resetRaceMotion(sp40, 0);
        }
        if (actor_isAnimStopped(arg0) != 0)
        {
            chhandcart_setMaryState(arg0, 0xB);
        }
        break;
    case 11:
        chhandcart_checkFinishPath((s32)arg0, sp40);
        chhandcart_deflectPlayer(arg0);
        chhandcart_updateTurning(arg0);
        if (actor_isAtPathEnd(sp40) != 0)
        {
            chhandcart_resetRaceMotion(sp40, 0);
            chhandcart_setMaryState(arg0, 0xE);
        }
        break;
    case 12:
        if ((chhandcart_followGround(arg0) != 0) && (actor_isAnimAt(arg0, 0.999f) != 0))
        {
            chhandcart_setMaryState(arg0, 0xD);
        }
        break;
    case 13:
        chhandcart_deflectPlayer(arg0);
        if (actor_isAnimStopped(arg0) != 0)
        {
            chhandcart_setMaryState(arg0, 0xE);
        }
        break;
    case 14:
        if (arg0->unk58 > 0.0f)
        {
            arg0->unk58 = (f32)(arg0->unk58 - sp44);
        }
        else
        {
            chhandcart_advanceRaceState(arg0);
        }
        break;
    case 15:
        chhandcart_updateTurning(arg0);
        chhandcart_deflectPlayer(arg0);
        break;
    case 18:
        if (HANDCART_DATA(arg0)->unkC < 150.0f)
        {
            HANDCART_DATA(arg0)->unkC = HANDCART_DATA(arg0)->unkC + (50.0f * sp44);
        }
        chhandcart_followMaryPath(arg0);
        if (actor_isAtPathEnd(arg0) != 0)
        {
            actor_removePathState(arg0);
            if (_gclevel_isLevelComplete(0x18) != 0)
            {
                _glcutDll_startCutscene(MAP_136_CCL_CLOUD_CUCKOOLAND, 0x55);
            }
            else
            {
                chhandcart_stopCamera(sp40);
                sp40->unk3C = 0;
                actor_mark_delete(arg0);
            }
        }
        break;
    }
    chhandcart_updateAnimationSounds(arg0);
    if ((sp3C != NULL))
    {
        switch (sp3C->unk8F5)
        {
        case 2:
        case 4:
            chhandcart_updatePathCameras(sp40);
            chhandcart_updateSplineRide(sp40);
            break;
        }
    }
}

s32 chhandcart_canary_eventHandler(Actor* arg0, s32 eventType, u32 arg2)
{
    HandcartMemory* temp_t0;
    u32 temp_a0;
    Actor* temp_s0;
    Actor* var_a2;

    switch (eventType)
    {
		case 14:
			chhandcart_setCameraTarget(arg0, arg2);
			return 3;
		case 47: //Callback from dialog ending
			temp_t0 = (HandcartMemory*)actor_getAdditionalMem(actorList_getFromMarker(arg0->unk3C), 0U);
			switch (*(s16*)&arg2)
			{
				case 0xF84:
					//Won Race 1
					//Spawn jiggy of flag C
					collectable_spawnItem(0xC, 0x1, temp_t0->rewardSpawn, 1, arg0->marker);
					break;
				case 0xF89:
					//Won Race 2
					//Spawn Cheato page of flag 4
					collectable_spawnItem(0x4, 0x4, temp_t0->rewardSpawn, 1, arg0->marker);
					break;
			}
			break;
		case 13:
			temp_s0 = actorList_getFromMarker(arg0->unk3C);
			switch (arg2 & 0xFFFF)
			{
			case 1:
				chhandcart_switchCamera(temp_s0, 0x1D, 0x2000, event_getPointerArg());
				break;
			case 4:
				chhandcart_switchCamera(temp_s0, 0x19, 0x2000, event_getPointerArg());
				break;
			}
			break;
		case EVENT_2E_ACTOR_DIALOG_ENDED: //Callback from dialog ending
			if (arg0->unk3C != 0)
			{
				var_a2 = actorList_getFromMarker(arg0->unk3C);
			}
			else
			{
				var_a2 = NULL;
			}
			switch (*(s16*)&arg2)
			{
				case 0xF7F:
				case 0xFA9:
					//Set Canary Mary Cage Opened
					flag_setValueTrue(FLAG_57A_PROGRESS_GGM_CANARY_MARY_FREED_3);
					chhandcart_updateMaryState(arg0, 0x1A);
					break;
				case 0xF80:
				case 0xFB7:
					//Canary Mary talk before race 1
					chhandcart_stopCamera(var_a2);
					chhandcart_setMaryState(arg0, 2);
					break;
				case 0xCEC:
					//3..2..1..Go
					chhandcart_setMaryState(arg0, 6);
					break;
				case 0xF83:
				case 0xF88:
					//Just too slow Reset the race state
					chhandcart_setRaceState(arg0, 0);
					chhandcart_setExitMap(arg0);
					activePlayer_checkInterrupt(0x28U);
					break;
				case 0xF82:
					//Mary Wins
					chhandcart_stopCamera(var_a2);
					chhandcart_setMaryState(arg0, 2);
					break;
				case 0xF87:
					//Mary Wins
					chhandcart_stopCamera(var_a2);
					chhandcart_setMaryState(arg0, 2);
					break;
				case 0xF85:
					//Canary Mary Wants another Race
					chhandcart_stopCamera(var_a2);
					chhandcart_setMaryState(arg0, 2);
					arg0->unk64_19 = 1;
					var_a2->unk64_19 = 1;
					break;
				case 0xFAF:
					//Canary Mary Leaves CCL
					chhandcart_stopCamera(var_a2);
					chhandcart_setMaryState(arg0, 0x12);
					break;
			}
			arg0->unk74_30 = 0;
			break;
		case 0x52:
			if (actor_getAnimIndex(arg0) == 0x7D)
			{
				_gcdialogcamera_setScaledView(D_80804E4C_chhandcart, arg0->scale);
			}
			else
			{
				_gcdialogcamera_setScaledView(D_80804E5C_chhandcart, arg0->scale);
			}
			break;
		case EVENT_1F_ACTOR_ONSCREEN:
			actor_preDraw(arg0);
			if ((arg0->unk70_10 == 0x18) || (arg0->unk70_10 == 0x19))
			{
				modelRender_setAppendageVisibility(3, 1);
			}
			else
			{
				modelRender_setAppendageVisibility(3, 0);
			}
			break;
		default:
			return 0;
    }
    return 1;
}

void chhandcart_drawMary(Actor* arg0, GraphicsBuffers* buf)
{
    actor_drawWithOnscreenEvent(arg0,buf);
}

f32 chhandcart_getAnimTimer(ActorMarker* arg0)
{
    return actor_getAnimTimer(actorList_getFromMarker(arg0));
}

ActorData* chhandcart_getActorData2(void) 
{
    return &D_80804E6C_chhandcart;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/handcart/R_808043C0_chhandcart.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/handcart/R_808043C8_chhandcart.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/handcart/R_808043D0_chhandcart.s")
