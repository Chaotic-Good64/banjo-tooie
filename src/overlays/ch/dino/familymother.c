#include "ch/dino/familymother.h"

typedef struct
{
    f32 duration;
    u16 animId;
    u16 unk6;
}unkDinoFamilyMother;

void chdinofamilymother_setState(Actor*, s32);
void chdinofamilymother_setClimbParams(Actor*);
void chdinofamilymother_updateEffects(Actor*);
void chdinofamilymother_switchCamera(Actor*, ActorMarker*, s32, s32);
void chdinofamilymother_updateCamera(Actor*, s32, s32, s32);
void chdinofamilymother_stopCamera(Actor*);

void chdinofamilymother_update(Actor* arg0);
void chdinofamilymother_init(Actor* arg0);
s32 chdinofamilymother_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

unkDinoFamilyMother D_80801340_chdinofamilymother[11] = {
    { 0.0f, 0, 0 },
    { 7.0f, 940, 1 },
    { 7.0f, 940, 1 },
    { 7.0f, 940, 1 },
    { 7.0f, 940, 1 },
    { 7.0f, 940, 1 },
    { 7.0f, 941, 1 },
    { 7.0f, 941, 1 },
    { 7.0f, 941, 1 },
    { 7.0f, 941, 1 },
    { 7.0f, 941, 1 },
};

subaddiedialog_UnkStruct0 D_80801398_chdinofamilymother = { 349, 0x4B0, 0x17BA, 0x17C0, 0x601, 0x120B, 0, 101, 0, 12, 32, 60, 0 };
subaddiedialog_UnkStruct0 D_808013B4_chdinofamilymother = { 349, 0x4B0, 0x17BB, 0x17C0, 0x601, 0x120B, 0, 101, 0, 12, 32, 60, 0 };
f32 D_808013D0_chdinofamilymother[3] = { -800.0f, 0.0f, -2300.0f };
f32 D_808013DC_chdinofamilymother[4] = { 600.0f, 600.0f, 700.0f, 200.0f };
f32 D_808013EC_chdinofamilymother[3] = { -500.0f, 0.0f, -1800.0f };
f32 D_808013F8_chdinofamilymother[3] = { 370.0f, 0.0f, -1935.0f };

s16 D_80801404_chdinofamilymother[30] = {
    0x001D, 0x09C9, 0x0016, 0x1004, 0x002B, 0x0100, 0x0180, 0x0022,
    0x0080, 0x0100, 0x0200, 0x0400, 0x0015, 0x0033, 0x0033, 0x0019,
    0x0000, 0x0007, 0x002C, 0xFFD8, 0x0028, 0xFFD8, 0x0028, 0x0050,
    0x0028, 0x0020, 0x8C78, 0x28A0, 0x0000, 0x0000,
};

s16 D_80801440_chdinofamilymother[26] = {
    0x001D, 0x08A3, 0x0016, 0x1400, 0x002B, 0x0180, 0x0200, 0x0022,
    0x0180, 0x0100, 0x0033, 0x0080, 0x0015, 0x0019, 0x00E6, 0x001B,
    0xFF38, 0xFED4, 0x0027, 0x0064, 0x0064, 0x00C8, 0x00C8, 0x000D,
    0x0032, 0x0000,
};

ActorData D_80801474_chdinofamilymother = {
    /*0x0*/ 0x128,
    /*0x2*/ 0x290,
    /*0x4*/ 0x899,
    /*0x6*/ 1,
    /*0x8*/ D_80801340_chdinofamilymother,
    /*0xC*/ chdinofamilymother_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0x1388,
    /*0x1A*/ 0,
    /*0x1C*/ 2.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x528,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chdinofamilymother_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x7406,
    /*0x40*/ chdinofamilymother_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chdinofamilymother_init(Actor* arg0)
{
    if (_glcutDll_isSpecialCutsceneActive() != 0)
    {
        chdinofamilymother_setState(arg0, 0xA);
    }
    else if ((flag_getValue(FLAG_15E_UNK) != 0) && (flag_getValue(FLAG_189_UNK) == 0) && (flag_getValue(FLAG_15F_UNK) != 0) && (flag_getValue(FLAG_08A_UNK) != 0))
    {
        chdinofamilymother_setState(arg0, 9);
    }
    ml_vec3f_copy(arg0->actorData, arg0->position);
    arg0->actorData[7] = 0;
    arg0->actorDataf[1] = 0.0f;
}

void chdinofamilymother_update(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    case 1:
        if (flag_getValue(FLAG_08A_UNK) != 0) {
            if (character_getTransform(character_getActiveIndex()) == TRANSFORM_B_KAZOOIE)
            {
                D_808013B4_chdinofamilymother.unk4 = 0x1814;
            }
            if (_subaddiedialog_tryStartConfiguredDialog(arg0, arg0->actorData, (s32 *)&D_808013B4_chdinofamilymother) != 0)
            {
                chdinofamilymother_updateCamera(arg0, 2, 0, 0);
            }
        }
        else
        {
            switch (character_getTransform(character_getActiveIndex()))
            {
            case TRANSFORM_A_BANJO:
                D_80801398_chdinofamilymother.unk4 = 0x1812;
                break;
            case TRANSFORM_B_KAZOOIE:
                D_80801398_chdinofamilymother.unk4 = 0x1813;
                break;
            }
            if (_subaddiedialog_tryStartConfiguredDialog(arg0, (s32)arg0->actorData, (s32 *)&D_80801398_chdinofamilymother) != 0)
            {
                chdinofamilymother_updateCamera(arg0, 2, 0, 0);
            }
        }
        break;
    case 9:
        if (_subaddiedialog_isPlayerPressingButton(arg0->actorDataf, 0x4B0, 0) != 0)
        {
            _subaddiedialog_show(arg0->marker, 0x17C6U, 0xCU, arg0->actorDataf, 0x65U);
        }
        break;
    }
    chdinofamilymother_setClimbParams(arg0);
    chdinofamilymother_updateEffects(arg0);
}

s32 chdinofamilymother_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp24;
    s32 sp20;

    switch (arg1)
    {
    case 0x1F:
        actor_preDraw(arg0);
        if (D_80801340_chdinofamilymother[arg0->unk70_10].animId != 0x3AC)
        {
            modelRender_setAppendageVisibility(2, 1);
            modelRender_setAppendageVisibility(3, 2);
        }
        else
        {
            modelRender_setAppendageVisibility(3, 1);
        }
        return 1;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        switch (*(s16*)&arg2)
        {
        case 0x17BA:
        case 0x17BB:
        case 0x1812:
        case 0x1813:
        case 0x1814:
            chdinofamilymother_setState(arg0, 2);
            break;
        case 0x17BC:
        case 0x1815:
            chdinofamilymother_setState(arg0, 3);
            break;
        case 0x17BD:
            chdinofamilymother_setState(arg0, 4);
            break;
        case 0x17BE:
        case 0x1816:
        case 0x1817:
            chdinofamilymother_setState(arg0, 5);
            break;
        case 0x17BF:
        case 0x17C0:
            chdinofamilymother_setState(arg0, 1);
            break;
        case 0x17C1:
        case 0x180A:
            chdinofamilymother_setState(arg0, 7);
            break;
        case 0x17C2:
        case 0x17C6:
        case 0x1818:
            chdinofamilymother_setState(arg0, 9);
            if (_glcutDll_isMapTransitioning())
            {
                _glcutDll_finishMapTransition();
            }
            break;
        case 0x1208:
            chdinofamilymother_stopCamera(arg0);
            break;
        case 0x17C3:
        case 0x17C4:
        case 0x17C5:
            chdinofamilymother_setState(arg0, 1);
            break;
        default:
            chdinofamilymother_stopCamera(arg0);
            break;
        }
        return 1;
    case 0xB:
        switch (arg2)
        {
        case 9:
            chdinofamilymother_setState(arg0, 9);
            break;
        case 0:
        case 2:
        case 4:
            chdinofamilymother_updateCamera(arg0, 2, 1, 0);
            break;
        }
        return 4;
    case 0x52:
        _gcdialogcamera_setFocusPosition(D_808013D0_chdinofamilymother);
        _gcdialogcamera_setScaledView(D_808013DC_chdinofamilymother, arg0->scale);
        return 3;
    case 0x57:
        sp24 = arg2 & 0xFFFF;
        sp20 = (arg2 & 0xFFFF0000) >> 16;
        if (_gcdialogcamera_isDialogStateDifferent(sp24, sp20) != 0)
        {
            chdinofamilymother_updateCamera(arg0, sp24, sp20, 0);
            return 2;
        }
        return 1;
    case 0x33:
        if ((flag_getValue(FLAG_15E_UNK) != 0) && (flag_getValue(FLAG_189_UNK) == 0) && (flag_getValue(FLAG_15F_UNK) != 0) && (flag_getValue(FLAG_08A_UNK) != 0))
        {
            chdinofamilymother_setState(arg0, 6);
            return 1;
        }
        chdinofamilymother_setState(arg0, 8);
        switch (arg2)
        {
        case 0:
            _subaddiedialog_show(arg0->marker, 0x17C3, 0xC, arg0->actorDataf, 0x65);
            break;
        case 1:
            _subaddiedialog_show(arg0->marker, 0x17C4, 0xC, arg0->actorDataf, 0x65);
            chdinofamilymother_updateCamera(arg0, 3, 1, 0x2000);
            break;
        case 2:
            _subaddiedialog_show(arg0->marker, 0x17C5, 0xC, arg0->actorDataf, 0x65);
            break;
        }
        return 1;
    default:
        return 0;
    }
}

void chdinofamilymother_setState(Actor* arg0, s32 arg1)
{
    u32 sp2C;

    switch (arg1)
    {
    case 1:
        chdinofamilymother_stopCamera(arg0);
        break;
    case 2:
        if ((_subaddiefind_findActorByPropId(0x52D, 0) != NULL) || (_subaddiefind_findActorByPropId(0x291, 0) != NULL))
        {
            chdinofamilymother_switchCamera(arg0, arg0->marker, 0, 0x10);
            if (character_getTransform(character_getActiveIndex()) == TRANSFORM_A_BANJO)
            {
                _subaddiedialog_show(arg0->marker, 0x1815U, 0xCU, arg0->actorDataf, 0x65U);
            }
            else
            {
                _subaddiedialog_show(arg0->marker, 0x17BCU, 0xCU, arg0->actorDataf, 0x65U);
            }
            event_sendToActorsOfType(0x291, 0x37, 0);
            break;
        }
    case 3:
        arg1 = 3;
        if (flag_getValue(FLAG_15F_UNK) == 0)
        {
            _subaddiedialog_show(arg0->marker, 0x17BDU, 0xCU, arg0->actorDataf, 0x65U);
            chdinofamilymother_switchCamera(arg0, arg0->marker, 2, 0x10);
            break;
        }

    case 4:
        arg1 = 4;
        if (flag_getValue(FLAG_08A_UNK) == 0)
        {
            switch (character_getTransform(character_getActiveIndex()))
            {
            case TRANSFORM_1_BK:
                sp2C = 0x17BE;
                break;
            case TRANSFORM_A_BANJO:
                sp2C = 0x1816;
                break;
            case TRANSFORM_B_KAZOOIE:
                sp2C = 0x1817;
                break;
            }
            _subaddiedialog_show(arg0->marker, sp2C, 0xCU, arg0->actorDataf, 0x65U);
            chdinofamilymother_switchCamera(arg0, arg0->marker, 4, 0x10);
            break;
        }
    case 5:
        _subaddiedialog_show(arg0->marker, 0x17BFU, 0xCU, arg0->actorDataf, 0x65U);
        break;
    case 6:
        _subaddiedialog_show(arg0->marker, 0x17C1U, 0xCU, arg0->actorDataf, 0x65U);
        chdinofamilymother_switchCamera(arg0, arg0->marker, 0x1D, 0x30);
        break;
    case 7:
        if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_MUMBO) != 0)
        {
            collectable_spawnItem(TDL_SCROTTY, TYPE_1_JIGGY, NULL, 1U, NULL);
            chdinofamilymother_switchCamera(arg0, arg0->marker, 9, 0x10);
            _subaddiedialog_show(arg0->marker, 0x1818U, 0xCU, arg0->actorDataf, 0x65U);
        }
        else
        {
            collectable_setJiggySpawnedAndCollected(TDL_SCROTTY, TYPE_1_JIGGY, 0U);
            _subaddiedialog_show(arg0->marker, 0x17C2U, 0xCU, arg0->actorDataf, 0x65U);
        }
        break;
    case 9:
        chdinofamilymother_stopCamera(arg0);
        break;
    }
    func_80102424(arg0, arg1);
}

void chdinofamilymother_setClimbParams(Actor* arg0)
{
    f32 sp24[3] = D_808013EC_chdinofamilymother;
    f32 sp18[3] = D_808013F8_chdinofamilymother;

    player_setClimbParams(arg0, sp24, 0.1f);
    player_setClimbParams(arg0, sp18, 0.3f);
}

void chdinofamilymother_updateEffects(Actor* arg0)
{
    f32 spDC[3];
    f32 spD0[3];
    s32 spCC;
    s32 spC8;
    f32 spBC[3];
    f32 spB0[3];
    f32 spA4[3];
    s32 spA0;
    f32 sp94[3];
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    s32 sp30;

    if (D_80801340_chdinofamilymother[arg0->unk70_10].animId == 0x3AC)
    {
        if ((actor_isAnimAt(arg0, 0.23f) != 0) || (actor_isAnimAt(arg0, 0.57f) != 0) || (actor_isAnimAt(arg0, 0.79f) != 0) || (actor_isAnimAt(arg0, 0.94f) != 0) || (actor_isAnimAt(arg0, 0.99f) != 0)) {
            spCC = func_800B53A4(2);
            spC8 = func_800B53A4(3);
            _subaddieskeleton_getBonePosition(arg0, 0x35, spDC);
            _subaddieskeleton_getBonePosition(arg0, 0x37, spD0);
            func_800BABB8(spCC, spDC, NULL, 1.0f, D_80801404_chdinofamilymother);
            particleEmitter_emitAlongLine(spCC, spDC, spD0, 2);
            spD0[1] -= 50.0f;
            func_800BA670(spC8, rand_f() < 0.5f ? 0x8A2 : 0x8A3);
            particleEmitter_setVelocityToPoint(spC8, spD0, 0x64, 0xC8);
            spD0[1] += 50.0f;
            func_800BABB8(spC8, spD0, NULL, 1.0f, D_80801440_chdinofamilymother);
            particleEmitter_emitN(spC8, 3);
            sfxsource_playPackedAtPosition(0x59957C4B, spD0, 0x0BB80190);
        }
        if (actor_isAnimAt(arg0, 0.92f) != 0)
        {
            spA0 = func_800B53A4(6);
            _subaddieskeleton_getBonePosition(arg0, 0x10, spBC);
            ml_vec3f_copy(spB0, spBC);
            spB0[1] -= 300.0f;
            mapModel_checkFloorCollision(spBC, spB0, spA4, 0);
            func_800BA670(spA0, rand_f() < 0.5f ? 0x8A2 : 0x8A3);
            particleEmitter_setVelocityRange(spA0, -0x15E, 0x96, -0xC8, -0x12C, 0xC8, -0x96);
            particleEmitter_setAccelerationRange(spA0, 0x64, -0x64, 0x32, 0xAF, -0xC8, 0x64);
            func_800BABB8(spA0, spB0, NULL, 1.0f, D_80801440_chdinofamilymother);
            particleEmitter_emitN(spA0, 6);
            particleEmitter_spawnFromCommands(spB0, NULL, 1.0f, 3, D_80801404_chdinofamilymother);
            sfxsource_playPackedAtPosition(0x4CAEA44B, spB0, 0x0BB80190);
        }
        else if ((actor_isAnimAt(arg0, 0.1f) != 0) || (actor_isAnimAt(arg0, 0.18f) != 0) || (actor_isAnimAt(arg0, 0.25f) != 0))
        {
            _subaddieskeleton_getBonePosition(arg0, 0x10, sp94);
            ml_vec3f_copy(sp88, sp94);
            sp88[1] -= 300.0f;
            mapModel_checkFloorCollision(sp94, sp88, sp7C, 0);
            particleEmitter_spawnFromCommands(sp88, NULL, 1.0f, 1, D_80801404_chdinofamilymother);
            sfxsource_playPackedAtPosition(0x4CAEA44B, sp88, 0x0BB80190);
        }
        if (actor_isAnimAt(arg0, 0.42f) != 0)
        {
            _subaddieskeleton_getBonePosition(arg0, 0x2B, sp70);
            sfxsource_playPackedAtPosition((((u16)(rand_fBounded(0.45f, 0.55f) * 1023.0f)) << 0x15) + 0xBBCCA, sp70, 0x0BB80190);
        }
        if (actor_isAnimAt(arg0, 0.772f) != 0)
        {
            _subaddieskeleton_getBonePosition(arg0, 0x2B, sp64);
            sfxsource_playPackedAtPosition((((u16)(rand_fBounded(0.75f, 0.85f) * 1023.0f)) << 0x15) + 0xBBCCA, sp64, 0x0BB80190);
        }
    }
    else
    {
        if ((actor_isAnimAt(arg0, 0.025f) != 0) || (actor_isAnimAt(arg0, 0.19f) != 0) || (actor_isAnimAt(arg0, 0.36f) != 0) || (actor_isAnimAt(arg0, 0.52f) != 0) || (actor_isAnimAt(arg0, 0.7f) != 0) || (actor_isAnimAt(arg0, 0.85f) != 0))
        {
            _subaddieskeleton_getBonePosition(arg0, 0x37, sp58);
            particleEmitter_spawnFromCommands(sp58, NULL, 1.0f, 1, D_80801404_chdinofamilymother);
            sfxsource_playPackedAtPosition(0x4CB57C4B, sp58, 0x0BB80190);
        }
        if ((actor_isAnimAt(arg0, 0.5f) != 0) || (actor_isAnimAt(arg0, 0.7f) != 0))
        {
            sp30 = func_800B53A4(6);
            _subaddieskeleton_getBonePosition(arg0, 0x10, sp4C);
            ml_vec3f_copy(sp40, sp4C);
            sp40[1] -= 300.0f;
            mapModel_checkFloorCollision(sp4C, sp40, sp34, 0);
            particleEmitter_setVelocityRange(sp30, 0x96, 0x96, 0x12C, 0xC8, 0xC8, 0x15E);
            particleEmitter_setAccelerationRange(sp30, -0x32, -0x64, -0x64, -0x64, -0xC8, -0xAF);
            func_800BABB8(sp30, sp40, NULL, 1.0f, D_80801440_chdinofamilymother);
            particleEmitter_emitN(sp30, 6);
            particleEmitter_spawnFromCommands(sp40, NULL, 1.0f, 1, D_80801404_chdinofamilymother);
            sfxsource_playPackedAtPosition(0x3FEDAC11, sp40, 0x0BB80190);
        }
    }
}

void chdinofamilymother_switchCamera(Actor* arg0, ActorMarker* arg1, s32 arg2, s32 arg3)
{
    switch (arg0->actorData[7])
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 0x27U, arg3 | 0x10);
    case 1:
        arg0->actorData[7] = 2;
    case 2:
        _capod_entrypoint_6(arg1, arg2, arg3);
        return;
    }
}

void chdinofamilymother_updateCamera(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    switch (arg0->actorData[7])
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 0x27U, arg3 | 0x10);
    case 2:
        _capod_entrypoint_8(1);
        arg0->actorData[7] = 1;
        _gcdialogcamera_updateActorFocus(arg0->marker);
        _gcdialogcamera_updatePlayerCamera();
    case 1:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void chdinofamilymother_stopCamera(Actor* arg0)
{
    if (arg0->actorData[7] != 0)
    {
        _capod_entrypoint_3(0U);
        arg0->actorData[7] = 0;
    }
}

ActorData* chdinofamilymother_getActorData()
{
    return &D_80801474_chdinofamilymother;
}
