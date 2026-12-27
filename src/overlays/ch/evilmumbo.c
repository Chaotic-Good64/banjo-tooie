#include "ch/evilmumbo.h"
#include "gameflags.h"

typedef struct {
    f32 unk0[1][3];
    s8 padC[0x6C];
    f32 unk78[3];
    u8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    u8 unk88;
    u8 unk89;
    u8 unk8A;
    u8 unk8B;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    u8 unk90;
    u8 unk91;
    u8 unk92;
    u8 unk93;
    u8 unk94;
    u8 unk95;
    u8 unk96;
}CHEVILMUMBO;

// Same memory as Actor, with the flags at 0x78 read as one word.
typedef struct {
    u8 pad0[0x78];
    u32 pad78_12 : 20;
    u32 unk78_9 : 3;
    u32 pad78_0 : 9;
} Struct_chevilmumbo_actor;

void _chexploder_setActivePieces(Actor *, s16 *);
void _chexploder_setMaxBounces(Actor *, s32);
void _chexploder_setModel(Actor *, s32);
void _chintrotext_showPending(s32);

void chevilmumbo_updateCameraState(Actor* actor);
void chevilmumbo_stopPodCamera(Actor* arg0);
void chevilmumbo_resetCameraState(Actor* actor);
void chevilmumbo_startCameraMode(Actor* arg0, s32 arg1, s32 arg2);
void chevilmumbo_switchToCamera(Actor* arg0, s32 arg1, s32 arg2, ActorMarker* arg3);
void chevilmumbo_resetDialogCamera(Actor* arg0);
void chevilmumbo_sendPlayerDrone(Actor* arg0);
void chevilmumbo_showDialog(Actor* arg0, s16 arg1, s32 arg2);
void chevilmumbo_setState(Actor* arg0, s32 arg1);
void chevilmumbo_choosePosition(Actor* actor);
void chevilmumbo_setModel(Actor* actor);
void chevilmumbo_setStateAnimation(Actor* arg0, s32 arg1);
void chevilmumbo_advanceQuiz(Actor* actor);
s32 chevilmumbo_turnToTarget(Actor* actor);
void chevilmumbo_setActionState(Actor* actor, s32 arg1);
void chevilmumbo_snapToGround(Actor* arg0, f32* arg1, f32* arg2);
void chevilmumbo_spawnHeadParticles(Actor* arg0);
void chevilmumbo_spawnBoneParticle(Actor* actor);
void chevilmumbo_spawnParticles(Actor* arg0);
void chevilmumbo_spawnSpinParticles(Actor* actor);
void chevilmumbo_removeActor(Actor* arg0);
void func_8080362C_chevilmumbo(Actor* arg0, s32 arg1);
void chevilmumbo_setScaleState(Actor* arg0, s32 arg1);

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chevilmumbo_Anim;

void chevilmumbo_actor37C_update(Actor *actor);
void chevilmumbo_actor37C_free(Actor* arg0);
void chevilmumbo_actor37C_init(Actor *actor);
s32 chevilmumbo_actor37C_eventHandler(Actor *actor, s32 eventId, s32 arg2);
void chevilmumbo_actor37D_update(Actor* arg0);
void chevilmumbo_actor37D_draw(Actor* arg0, GraphicsBuffers* arg1);
void chevilmumbo_actor37D_free(Actor* arg0);
void chevilmumbo_actor37D_init(Actor* arg0);
s32 chevilmumbo_actor37D_eventHandler(Actor* arg0, s32 eventId, s32 arg2);
void chevilmumbo_actor37E_update(Actor* arg0);
void chevilmumbo_actor37E_free(s32 arg0);
void chevilmumbo_actor37E_init(Actor* arg0);
s32 chevilmumbo_actor37E_eventHandler(s32 arg0, s32 arg1, s32 arg2);
void chevilmumbo_actor380_update(Actor* arg0);
void chevilmumbo_actor380_draw(Actor* arg0, s32 arg1);
void chevilmumbo_actor380_free(s32 arg0);
void chevilmumbo_actor380_init(Actor* arg0);
s32 chevilmumbo_actor380_eventHandler(Actor* arg0, s32 eventId, s32 arg2);

Struct_chevilmumbo_Anim D_80804090_chevilmumbo[22] = {
    { 0.0f, 0, 0 },
    { 3.0f, 0x1AF, 1 },
    { 3.0f, 0x1AF, 1 },
    { 4.0f, 0x1B0, 2 },
    { 6.833f, 0x301, 1 },
    { 3.96f, 0xCE, 2 },
    { 1.8f, 0xCF, 514 },
    { 2.5f, 0x36E, 1 },
    { 0.7f, 0x9F, 66 },
    { 2.5f, 0x36E, 1 },
    { 3.375f, 0x36C, 66 },
    { 1.45f, 0x36D, 68 },
    { 1.45f, 0x36D, 66 },
    { 2.5f, 0x36E, 1 },
    { 1.25f, 0x377, 66 },
    { 3.75f, 0x378, 1 },
    { 3.375f, 0x379, 66 },
    { 2.5f, 0x36E, 1 },
    { 1.96f, 0x480, 1 },
    { 1.96f, 0x480, 1 },
    { 2.5f, 0x36E, 1 },
    { 2.5f, 0x36E, 1 },
};

s32 D_80804140_chevilmumbo[3] = { 0x001305FF, 0x00166D60, 0x00000000 };
s32 D_8080414C_chevilmumbo[4] = { 0x001305FD, 0x000D00F3, 0x010C0016, 0x46500000 };
u32 D_8080415C_chevilmumbo[4] = { 0x001305FE, 0x000D00F3, 0x010C0016, 0x46500000 };
s32 D_8080416C_chevilmumbo[3] = { 0x00130441, 0x00161770, 0x00000000 };
s32 D_80804178_chevilmumbo[3] = { 0x00130442, 0x00161770, 0x00000000 };
s32 D_80804184_chevilmumbo[3] = { 0x0013054D, 0x00164650, 0x00000000 };
s32 D_80804190_chevilmumbo[2] = { 0x001305FB, 0x00180000 };
s32 D_80804198_chevilmumbo[3] = { 0x001305FC, 0x000A0100, 0x00180000 };
u32 D_808041A4_chevilmumbo[7] = { 0x00130691, 0x000C0000, 0x030000CC, 0x01000016, 0x46500001, 0x0DAC1388, 0x00000000 };
s32 D_808041C0_chevilmumbo[4] = { 0x001305FA, 0x000D00F3, 0x010C0016, 0x6D600000 };
s32 D_808041D0_chevilmumbo[3] = { 0x00130404, 0x00164650, 0x00000000 };
s32 D_808041DC_chevilmumbo[3] = { 0x00130511, 0x00164650, 0x00000000 };
s32 D_808041E8_chevilmumbo[4] = { 0x0013062B, 0x000D00F3, 0x010C0016, 0x46500000 };
s32 D_808041F8_chevilmumbo[4] = { 0x001305AF, 0x000D00F3, 0x010C0016, 0x46500000 };
u32 D_80804208_chevilmumbo[6] = { 0x0013052E, 0x00161F40, 0x000103E8, 0x1F40000E, 0x00C000D9, 0x01800000 };
s32 D_80804220_chevilmumbo[5] = { 0x00130413, 0x00162EE0, 0x0002000D, 0x01260140, 0x00000000 };
u32 D_80804234_chevilmumbo[4] = { 0x001304AD, 0x00164650, 0x000107D0, 0x13880000 };
u32 D_80804244_chevilmumbo[4] = { 0x001305C4, 0x00164650, 0x000101F4, 0x13880000 };
u32 D_80804254_chevilmumbo[6] = { 0x00130662, 0x000D00F3, 0x010C0019, 0x46505DC0, 0x000109C4, 0x13880000 };
u32 D_8080426C_chevilmumbo[4] = { 0x001303FF, 0x00164E20, 0x000100FA, 0x09C40000 };
f32 D_8080427C_chevilmumbo[3] = { 0.0f, -30.0f, -275.0f };
f32 D_80804288_chevilmumbo[3] = { 0.0f, 67.0f, -440.0f };
f32 D_80804294_chevilmumbo[3] = { 0.0f, -68.0f, -75.0f };

s32 D_808042A0_chevilmumbo[12] = {
    0x0810001D, 0x09DD001B, 0xFDDAFD76, 0x002040FF, 0x40FF0022, 0x00190023, 0x00280033, 0x00150000,
    0x00E6002A, 0x0000000A, 0x02000280, 0x00000000,
};

s32 D_808042D0_chevilmumbo[9] = {
    0x0110001D, 0x081D002B, 0x04000480, 0x00220080, 0x00B30A00, 0x0F000015, 0x00190080, 0x00330003,
    0x00000000,
};

s32 D_808042F4_chevilmumbo[4] = { 0x0013041F, 0x0018000D, 0x00A600C0, 0x00000000 };

s32 D_80804304_chevilmumbo[18] = {
    0x001D09E9, 0x00160200, 0x00150000, 0x0099002B, 0x00E60180, 0x00220019, 0x004C000C, 0x0019000B,
    0x0028003C, 0x0019004B, 0x001BFE70, 0xFE0C0027, 0xFF06FF06, 0x00FA00FA, 0x002EFFD3, 0x0000015E,
    0xFFD30167, 0x015E0000,
};

s32 D_8080434C_chevilmumbo[15] = {
    0x001D09E9, 0x00160200, 0x00150000, 0x0099002B, 0x006600A6, 0x00220019, 0x004C000C, 0x0019000B,
    0x00140014, 0x0032009B, 0x001BFCE0, 0xFEA20027, 0xFF06FF06, 0x00FA00FA, 0x00000000,
};

f32 D_80804388_chevilmumbo[4] = { 0.4798f, 0.52f, 0.56f, -1.0f };
f32 D_80804398_chevilmumbo[3] = { 0.2805f, 0.46f, -1.0f };
f32 D_808043A4_chevilmumbo[4] = { 0.19f, 0.35f, 0.66f, -1.0f };
f32 D_808043B4_chevilmumbo[4] = { 0.24f, 0.4f, 0.57f, -1.0f };
f32 D_808043C4_chevilmumbo[4] = { 0.44f, 0.8f, 0.12f, -1.0f };
f32 D_808043D4_chevilmumbo[4] = { 0.15f, 0.32f, 0.55f, -1.0f };
f32 D_808043E4_chevilmumbo[4] = { 295.0f, 225.0f, 225.0f, 110.0f };
f32 D_808043F4_chevilmumbo[3] = { 0.0f, 0.0f, -400.0f };
f32 D_80804400_chevilmumbo[3] = { 0.0f, 0.0f, 0.0f };
s16 D_8080440C_chevilmumbo[4] = { 14, 8, 16, -1 };
s16 D_80804414_chevilmumbo[4] = { 28, 22, 30, -1 };
s16 D_8080441C_chevilmumbo[6] = { 10, 12, 6, 61, -1, 0 };
s16 D_80804428_chevilmumbo[4] = { 24, 26, 20, -1 };
s16 D_80804430_chevilmumbo[2] = { 18, -1 };
s16 D_80804434_chevilmumbo[2] = { 18, -1 };
s16 D_80804438_chevilmumbo[2] = { 1, -1 };
s16 D_8080443C_chevilmumbo[2] = { 18, -1 };

s16 D_80804440_chevilmumbo[16] = {
    1, 18, 24, 26, 20, 10, 12, 6,
    14, 8, 16, 28, 22, 30, 61, -1,
};

ActorData D_80804460_chevilmumbo = {
    /*0x0*/ 0x5B,
    /*0x2*/ 0x37C,
    /*0x4*/ 0x665,
    /*0x6*/ 1,
    /*0x8*/ D_80804090_chevilmumbo,
    /*0xC*/ chevilmumbo_actor37C_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x80,
    /*0x26*/ 0x164,
    /*0x28*/ chevilmumbo_actor37C_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x98,
    /*0x32*/ 0,
    /*0x34*/ chevilmumbo_actor37C_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x400,
    /*0x40*/ chevilmumbo_actor37C_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 D_808044A8_chevilmumbo[15] = {
    0x001D09E9, 0x00160200, 0x00150000, 0x0099002B, 0x00C00100, 0x002200CC, 0x01000040, 0x0059002D,
    0x006400C8, 0x000E0028, 0x003C001B, 0xFF6AFF9C, 0x0027FF38, 0xFF3800C8, 0x00C80000,
};

u32 D_808044E4_chevilmumbo[3] = { 255, 96, 255 };

ActorData D_808044F0_chevilmumbo = {
    /*0x0*/ 0x5C,
    /*0x2*/ 0x37D,
    /*0x4*/ 0x69D,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chevilmumbo_actor37D_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chevilmumbo_actor37D_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x1004,
    /*0x28*/ chevilmumbo_actor37D_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chevilmumbo_actor37D_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0,
    /*0x3E*/ 0,
    /*0x40*/ chevilmumbo_actor37D_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80804538_chevilmumbo[3] = { 661.0f, 0.0f, 310.0f };

ActorData D_80804544_chevilmumbo = {
    /*0x0*/ 0x5D,
    /*0x2*/ 0x37E,
    /*0x4*/ 0x823,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chevilmumbo_actor37E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0xC04,
    /*0x28*/ chevilmumbo_actor37E_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chevilmumbo_actor37E_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chevilmumbo_actor37E_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_8080458C_chevilmumbo = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x380,
    /*0x4*/ 0x6B6,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chevilmumbo_actor380_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chevilmumbo_actor380_draw,
    /*0x18*/ 0x7D0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x4,
    /*0x28*/ chevilmumbo_actor380_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chevilmumbo_actor380_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2,
    /*0x40*/ chevilmumbo_actor380_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

void chevilmumbo_updateCameraState(Actor* actor)
{
    CHEVILMUMBO* temp_v0;
    f32 sp20[3];

    temp_v0 = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    if ((temp_v0->unk95 == 3) && (character_inLedgeState(character_getActiveIndex()) == 0))
    {
        ml_vec3f_copy(sp20, actor->position);
        sp20[1] += 100.0f;
        if (_plcamera_setTargetParams(character_getActiveIndex(), sp20, 0.25f) == 0)
        {
            temp_v0->unk95 = 0;
            chevilmumbo_resetCameraState(actor);
        }
    }
}

void chevilmumbo_stopPodCamera(Actor* arg0) {
    _capod_entrypoint_3(0U);
}

void chevilmumbo_resetCameraState(Actor* actor)
{
    CHEVILMUMBO* sp1C;

    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    switch (sp1C->unk95)
    {
    case 1:
    case 2:
        chevilmumbo_stopPodCamera(actor);
    case 0:
    case 3:
        sp1C->unk95 = 3U;
        character_setCameraOverrideState(character_getActiveIndex(), 0x14);
        break;
    }
    chevilmumbo_updateCameraState(actor);
}

void chevilmumbo_startCameraMode(Actor* arg0, s32 arg1, s32 arg2)
{
    CHEVILMUMBO* sp1C;

    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        character_clearCameraOverrideState(character_getActiveIndex());
    case 0:
        _capod_entrypoint_2(arg0->marker, 3U, 0);
    case 1:
        _capod_entrypoint_8(1);
        sp1C->unk95 = 2;
        _gcdialogcamera_updateActorFocus(arg0->marker);
        _gcdialogcamera_updatePlayerCamera();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }

}
void chevilmumbo_switchToCamera(Actor* arg0, s32 arg1, s32 arg2, ActorMarker* arg3)
{
    CHEVILMUMBO* sp1C;

    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        character_clearCameraOverrideState(character_getActiveIndex());
    case 0:
        _capod_entrypoint_2(arg0->marker, 3U, arg2);
    case 2:
        sp1C->unk95 = 1;
    case 1:
        _capod_entrypoint_6(arg3, arg1, arg2);
        break;
    }
}

void chevilmumbo_resetDialogCamera(Actor* arg0)
{
    CHEVILMUMBO* sp1C;
    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp1C->unk95)
    {
    case 3:
        character_clearCameraOverrideState(character_getActiveIndex());
        break;
    case 1:
    case 2:
        chevilmumbo_stopPodCamera((s32)arg0);
    }
    sp1C->unk95 = 0;
}

void chevilmumbo_sendPlayerDrone(Actor* arg0)
{
    activePlayer_resetDrone();
    func_8008F8D8(1);
    func_8008F938(1);
    activePlayer_setDroneCallback(func_8010D5DC, arg0->marker);
    activePlayer_droneToPositionAtSpeed(D_80804294_chevilmumbo, 200.0f);
}

void chevilmumbo_showDialog(Actor* arg0, s16 arg1, s32 arg2)
{
    s32 var_a1;
    s32 var_v0;

    if (arg0->unk64_20)
    {
        var_v0 = 0x77;
    }
    else
    {
        var_v0 = 0x10;
    }
    if (arg2 != 0)
    {
        var_v0 = arg2;
    }
    if (arg1 == 0xCEB)
    {
        var_a1 = 0x46;
    }
    else
    {
        var_a1 = 7;
    }
    func_800C05B8((s32)arg1, var_a1, arg0->position, arg0->marker, 0, 0, var_v0);
    arg0->unk74_30 = 1;
}

void chevilmumbo_setState(Actor* arg0, s32 arg1)
{
    CHEVILMUMBO* sp3C;
    f32 sp30[3];

    sp3C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (sp3C->unk90)
    {
        case 1:
            func_80090708(0);
            break;
        case 4:
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 60.0f, 0.0f);
            break;
        case 8:
            character_popControlFlags(character_getActiveIndex());
            func_800FDC28(0xAU);
            chevilmumbo_setActionState(arg0, 1);
            break;
    }
    sp3C->unk90 = (s8)arg1;
    switch (sp3C->unk90)
    {
        case 1:
            activePlayer_setControlStateAtPosition(2, arg0->position);
            character_pushControlFlags(character_getActiveIndex(), 0x3FU);
            chevilmumbo_switchToCamera(arg0, 7, 0x20, NULL);
            return;
        case 10:
            chevilmumbo_showDialog(arg0, 0x11E0, 0);
            return;
        case 6:
            flag_setValueTrue(FLAG3_A33_UNK);
            if (sp3C->unk96 == 0)
            {
                chevilmumbo_switchToCamera(arg0, 1, 0x20, NULL);
                return;
            }
        default:
            return;
        case 8:
            chevilmumbo_showDialog(arg0, 0x11E3, 0);
            return;
        case 4:
            actor_disableCollision(arg0);
            if (game_isReplayMinigame() == 0)
            {
                collectable_spawnItem(0x47U, TYPE_1_JIGGY, NULL, 1U, arg0->marker);
                chevilmumbo_switchToCamera(arg0, 0xF, 0x20, NULL);
                arg0->unk58 = 2.0f;
                return;
            }
            chevilmumbo_setState(arg0, 9);
            return;
        case 9:
            chevilmumbo_switchToCamera(arg0, 9, 0x20, NULL);
            ml_vec3f_copy(sp30, arg0->position);
            sp30[1] -= 100.0f;
            _chexploder_queueAtPosition(arg0, sp30, 3U);
            return;
        case 5:
            if (game_isReplayMinigame() != 0) {
                _gcfrontend_resetCurrentAction();
            }
            else {
                chevilmumbo_resetDialogCamera(arg0);
                func_80090708(0);
            }
            actor_mark_delete(arg0);
            return;
        case 7:
            flag_setValueTrue(FLAG3_A32_UNK);
            chevilmumbo_switchToCamera(arg0, 3, 0x20, NULL);
            break;
    }
}

void chevilmumbo_choosePosition(Actor* actor)
{
    f32 sp44[3];
    CHEVILMUMBO* temp_s1;

    temp_s1 = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    ml_vec3f_copy(sp44, actor->position);

    while (ml_vec3f_is_equal(sp44, actor->position) || ml_vec3f_distance_sq(sp44, actor->actorDataf) < 62500.0f)
    {
        ml_vec3f_copy(sp44, temp_s1->unk0[rand_iBounded(0, temp_s1->unk91)]);
    }

    ml_vec3f_copy(actor->position, &sp44);
}

void chevilmumbo_setModel(Actor* actor)
{
    actor_setModelKeepAnimCtrl(actor, 0x816, actor->marker->unk16);
    actor->unk64_20 = 1;
    _suexpression_updateAnimation(actor_getAdditionalMem(actor, 1U), 0x77);
}

void chevilmumbo_setStateAnimation(Actor* arg0, s32 arg1)
{
    CHEVILMUMBO* sp2C;

    sp2C = (CHEVILMUMBO*)actor_getAdditionalMem(arg0, 0U);
    switch (arg0->unk70_10)
    {
        case 6:
            chevilmumbo_setModel(arg0);
            arg0->unk6C_0 = 0;
            _chintrotext_queueText(0x18B9, 8, 1, 0);
            func_800FDC28(1U);
            break;
        case 4:
            arg0->unk74_29 = 0;
            break;
        case 9:
        case 19:
            arg0->unk74_29 = 0;
            break;
        case 12:
            actor_setDrawListBit(arg0, 1);
            break;
        case 11:
            actor_enableCollision(arg0);
            arg0->unk64_16 = 1;
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 21:
            sp2C->unk84 = 2;
            sp2C->unk85 = 1;
            sp2C->unk86 = 2;
            sp2C->unk87 = 1;
            sp2C->unk88 = 2;
            sp2C->unk89 = 2;
            sp2C->unk8A = 1;
            sp2C->unk8B = 2;
            sp2C->unk8C = 2;
            sp2C->unk8D = 2;
            ml_vec3f_copy(arg0->position, D_8080427C_chevilmumbo);
            chevilmumbo_setModel(arg0);
            arg0->unk74_29 = 1;
            return;
        case 2:
            chevilmumbo_sendPlayerDrone((s32*)arg0);
            return;
        case 1:
            _suexpression_setGazeAngleLimits(actor_getAdditionalMem(arg0, 1U), 0.0f, 0.0f);
            return;
        case 5:
            chevilmumbo_switchToCamera(arg0, 5, 0x20, NULL);
            return;
        case 4:
            arg0->unk74_29 = 1;
            return;
        case 7:
        case 13:
            arg0->unk74_29 = 1;
            return;
        case 8:
            _subaddieaudioquick_playSound(arg0, arg0->position, D_8080414C_chevilmumbo);
            arg0->unk6C_0--;
            return;
        case 10:
            actor_setDrawListBit(arg0, 2);
            actor_setAnimTimer(arg0, 0.677f);
            actor_setAnimDuration(arg0, 0.75f);
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80804140_chevilmumbo);
            return;
        case 9:
            if ((s32)sp2C->unk93 < 5)
            {
                arg0->unk58 = 0.0f;
                return;
            }
            arg0->unk58 = 0.5f;
            return;
        case 19:
            if ((s32)sp2C->unk93 < 5)
            {
                arg0->unk58 = 2.0f;
            }
            else
            {
                arg0->unk58 = 3.0f;
            }
            arg0->unk74_29 = 0;
            return;
        case 14:
            ml_vec3f_copy(&arg0->actorDataf[4], arg0->position);
            (arg0->actorDataf)[3] = 500.0f;
            if (rand_percentChance(0.5f) != 0)
            {
                _subaddieaudioquick_playSound(arg0, arg0->position, D_80804190_chevilmumbo);
                return;
            }
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80804198_chevilmumbo);
            return;
        case 18:
            chevilmumbo_switchToCamera(arg0, 0xD, 0x30, NULL);
            chevilmumbo_showDialog(arg0, 0x11E5, 0);
            return;
        case 12:
            _subaddieaudioquick_playSound(arg0, arg0->position, D_80804140_chevilmumbo);
            chevilmumbo_choosePosition(arg0);
            arg0->rotation[1] = ml_getYawBetween(arg0->position, arg0->actorDataf);
            actor_setAnimDuration(arg0, 0.75f);
            return;
        case 11:
            arg0->unk58 = 0.0f;
            actor_disableCollision(arg0);
            arg0->unk64_16 = 0;
            return;
        case 15:
            _subaddieaudioquick_playSound(arg0, arg0->position, D_808041C0_chevilmumbo);
            activePlayer_setControlStateAtPosition(2, arg0->position);
            sp2C->unk92 = 0;
            chevilmumbo_startCameraMode(arg0, 3, 1);
            chevilmumbo_showDialog(arg0, 0x11E1, 0);
            arg0->unk50 = arg0->rotation[1];
            (arg0->actorDataf)[3] = 4.5f;
            return;
        case 16:
            _subaddieaudioquick_playSound(arg0, arg0->position, D_808041C0_chevilmumbo);
            arg0->unk58 = 7.0f;
            return;
        case 20:
            if (sp2C->unk95)
            {
                chevilmumbo_resetDialogCamera(arg0);
            }
            func_800FDC28(0U);
        default:
            return;
    }
}

void chevilmumbo_advanceQuiz(Actor* actor)
{
    CHEVILMUMBO* sp1C;
    sp1C = (CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U);
    actor->unk79_4++;
    sp1C->unk93--;
    switch (actor->unk79_4)
    {
        case 1:
            if (rand_f() != 0.0f)
            {
                sp1C->unk87 = 2;
                sp1C->unk94 = 0;
            }
            else
            {
                sp1C->unk88 = 2;
                sp1C->unk85 = 1;
                sp1C->unk94 = 1;
            }
            break;
        case 2:
            if (rand_f() != 0.0f)
            {
                sp1C->unk89 = 2;
                sp1C->unk94 = 2;
            }
            else
            {
                sp1C->unk8A = 2;
                sp1C->unk94 = 3;
            }
            break;
        case 3:
            if (sp1C->unk88 == 2)
            {
                sp1C->unk87 = 2;
                sp1C->unk94 = 0;
            }
            else
            {
                sp1C->unk88 = 2U;
                sp1C->unk85 = 1;
                sp1C->unk94 = 1;
            }
            break;
        case 4:
            sp1C->unk86 = 2;
            sp1C->unk94 = 5;
            break;
        case 5:
            sp1C->unk8B = 2;
            sp1C->unk8C = 2;
            sp1C->unk94 = 6;
            break;
        case 6:
            if (sp1C->unk8A == 2)
            {
                sp1C->unk89 = 2;
                sp1C->unk94 = 2;
            }
            else
            {
                sp1C->unk8A = 2U;
                sp1C->unk94 = 3;
            }
            break;
        case 7:
            sp1C->unk86 = 3;
            sp1C->unk94 = 4;
            break;
        case 8:
            sp1C->unk94 = 7;
            break;
    }
    if (sp1C->unk93 > 0)
    {
        chevilmumbo_setStateAnimation(actor, 0xE);
        _chexploder_queueAtPosition(actor, actor->position, 3U);
        return;
    }
    chevilmumbo_setStateAnimation(actor, 0xF);
}

s32 chevilmumbo_turnToTarget(Actor* actor)
{
    f32 temp_f0;
    s32 var_v0;

    temp_f0 = ml_balancedNormalizeAngle_diff_f(actor->unk54, actor->rotation[1]);

    if ((temp_f0 < -3.0f) || (temp_f0 > 3.0f))
    {

        actor->rotation[1] += temp_f0 * 0.1f;
        return 0;
    }
    else
    {
        return 1;
    }
}

void chevilmumbo_setActionState(Actor* actor, s32 arg1) 
{
    if (((CHEVILMUMBO*)actor_getAdditionalMem(actor, 0U))->unk93 < 5)
    {
        if (!(actor->unk6C_0))
        {
            actor->unk6C_0 = 4;
        }
    }
    else
    {
        actor->unk6C_0 = 4;
    }
    if (arg1 != 0)
    {
        chevilmumbo_setStateAnimation(actor, 7);
        return;
    }
    chevilmumbo_setStateAnimation(actor, 8);
}

void chevilmumbo_snapToGround(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg1);
    ml_vec3f_copy(sp28, arg1);
    sp34[1] += 50.0f;
    sp28[1] -= 50.0f;
    if (mapModel_checkFloorCollision(sp34, sp28, sp1C, arg0->unk14) != 0)
    {
        arg1[1] = sp28[1];
        ml_getSlopeRotation(arg2, sp1C, arg0->rotation[1], 1.0f);
    }
}

void chevilmumbo_spawnHeadParticles(Actor* arg0)
{
    f32 sp34[3];
    s32 sp30;

    _subaddieskeleton_tryGetReferencePosition(arg0->marker, 0xC, sp34);
    sp30 = func_800BABB8(0, sp34, NULL, arg0->scale, D_808042A0_chevilmumbo);
    particleEmitter_setSphericalVelocityRange((unkStruct800BA198*)sp30, -0x4B, arg0->unk50, 0x96, -0x4B, arg0->unk50, 0xFA);
    particleEmitter_emitN(sp30, 8);
    arg0->unk50 += (arg0->actorDataf)[3];
    if (rand_percentChance(0.2f) != 0)
    {
        (arg0->actorDataf)[3] = (f32)-(arg0->actorDataf)[3];
    }
}

void chevilmumbo_spawnBoneParticle(Actor* actor)
{
    f32 sp3C[3];
    f32 sp30[3];
    s32 temp_v0;

    _subaddieskeleton_tryGetReferencePosition(actor->marker, 0xC, sp30);
    sp3C[1] = actor->rotation[1];
    sp3C[0] = 0.0f;
    sp3C[2] = 0.0f;
    chevilmumbo_snapToGround(actor, sp30, sp3C);
    temp_v0 = func_800BABB8(0, &sp30, NULL, actor->scale * 0.25f, D_808042D0_chevilmumbo);
    particleEmitter_setRotation(temp_v0, sp3C[0], sp3C[1], sp3C[2]);
    particleEmitter_emitN(temp_v0, 1);
    _subaddieaudioquick_playSound(actor, &sp30, D_808042F4_chevilmumbo);
}

void chevilmumbo_spawnParticles(Actor* arg0)
{
    particleEmitter_spawnFromCommands(arg0->position, arg0->position, 1.0f, 1, D_80804304_chevilmumbo);
}
void chevilmumbo_spawnSpinParticles(Actor* actor)
{
    s32 sp34;
    f32 sp28[3];
    f32 tempf;

    sp34 = func_800B53A4(4);
    tempf = actor->unk58 * 720.0f;
    ml_vec3f_getVecFromYaw(sp28, tempf, 30);
    ml_vec3f_add(sp28, actor->position);
    func_800BABB8(sp34, sp28, NULL, 1.0f, D_8080434C_chevilmumbo);
    particleEmitter_emitN(sp34, 4);
    if (rand_percentChance(0.4f) != 0)
    {
        chevilmumbo_spawnParticles(actor);
    }
}

void chevilmumbo_actor37C_update(Actor *actor) {
    f32 delta;
    CHEVILMUMBO *mem;
    f32 target[3];
    f32 timer;

    delta = time_getDelta();
    mem = actor_getAdditionalMem(actor, 0);
    if (actor->unk7C_12) {
        if (mem->unk85 == 1) {
            _subaddieskeleton_tryGetReferencePosition(actor->marker, 0xB, mem->unk78);
        } else {
            _subaddieskeleton_tryGetReferencePosition(actor->marker, 0xA, mem->unk78);
        }
    }
    if (player_hasTarget() && player_getCachedTransformation() != 0x11) {
        player_getCachedCoords(actor->actorDataf);
    }
    actor->unk54 = ml_getYawBetween(actor->position, actor->actorDataf);
    activePlayer_pushOutOfCylinder(actor->position, actor->scale * 300.0f, actor->scale * -25.0f, actor->scale * 150.0f);
    _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    switch (actor->unk70_10) {
        case 4:
        case 20:
            break;
        case 1:
            actor->unk74_0 = 2;
            mem->unk8F = 1;
            mem->unk8E = 0;
            if (actor_isAnimAt(actor, 0.3f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_8080416C_chevilmumbo);
            } else if (actor_isAnimAt(actor, 0.7f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804178_chevilmumbo);
            }
            if (mem->unk90 == 0 && activePlayer_includedInTransformMask(1) && _subaddiedialog_canStartAtYaw(actor->position, (s32)actor->rotation[1], 500, 90, 6)) {
                chevilmumbo_setStateAnimation(actor, 2);
            }
            break;
        case 2:
            actor->unk74_0 = 2;
            mem->unk8F = 1;
            mem->unk8E = 0;
            if (actor_isAnimAt(actor, 0.3f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_8080416C_chevilmumbo);
            } else if (actor_isAnimAt(actor, 0.7f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804178_chevilmumbo);
            }
            if (mem->unk90 == 1 && actor_isAnimAt(actor, 0.999f)) {
                chevilmumbo_setState(actor, 0);
                actor->unk74_0 = 1;
                actor->unk7A_9 = 3;
                actor->unk7A_12 = 3;
                actor->unk6C_0 = 0;
                actor->unk70_22 = TRUE;
                chevilmumbo_setStateAnimation(actor, 3);
            }
            break;
        case 3:
            if (actor_isAnimAt(actor, 0.2f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_80804184_chevilmumbo);
            }
            if (actor->unk6C_0 < 100) {
                actor->unk6C_0++;
                if (actor->unk6C_0 < 20) {
                    actor->unk7A_9 = 3;
                } else if (actor->unk6C_0 < 40) {
                    actor->unk7A_9 = 2;
                } else if (actor->unk6C_0 < 60) {
                    actor->unk7A_9 = 1;
                } else {
                    actor->unk7A_9 = 0;
                    actor->unk7A_12 = 1;
                }
            } else if (rand_percentChance(0.3f) && (s32)((Struct_chevilmumbo_actor *)actor)->unk78_9 < 3) {
                actor->unk7A_12 = 1;
            } else if (rand_percentChance(0.05f) && (s32)((Struct_chevilmumbo_actor *)actor)->unk78_9 > 0) {
                actor->unk7A_12 = 2;
            }
            if (actor_isAnimAt(actor, 0.999f)) {
                actor->unk74_0 = 1;
                chevilmumbo_showDialog(actor, 0x11DF, 0);
                chevilmumbo_startCameraMode(actor, 3, 1);
                chevilmumbo_setStateAnimation(actor, 4);
            }
            break;
        case 5:
            if (actor_isAnimStopped(actor)) {
                mem->unk8F = 0;
                chevilmumbo_setStateAnimation(actor, 6);
                ml_vec3f_copy(actor->position, D_8080427C_chevilmumbo);
            } else if (actor_isAnimAt(actor, 0.87f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808041D0_chevilmumbo);
            } else if (actor_isAnimAt(actor, 0.76f)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808041DC_chevilmumbo);
            } else if (actor_findReachedAnimTime(actor, D_80804388_chevilmumbo)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808041E8_chevilmumbo);
            }
            break;
        case 17:
            if (!actor->unk74_30) {
                player_getCachedCoords(target);
                if (target[1] >= -70.0f && activePlayer_canStartAction(1, 0) && activePlayer_isStable()) {
                    func_800FDC28(1);
                    activePlayer_setControlStateAtPosition(1, actor->position);
                    chevilmumbo_switchToCamera(actor, 0xB, 0x20, NULL);
                    chevilmumbo_showDialog(actor, 0x11E2, 0);
                    flag_setValueTrue(FLAG3_A33_UNK);
                }
            }
            break;
        case 6:
            if (actor_isAnimAt(actor, 0.79f)) {
                mem->unk8E = 1;
            }
            if (rand_percentChance(0.2f)) {
                if (mem->unk8D == 1) {
                    mem->unk8D = 2;
                } else {
                    mem->unk8D = 1;
                }
            }
            if (actor_isAnimStopped(actor)) {
                _gcfrontend_markEntryComplete(0x2B);
                flag_setValueTrue(FLAG_408_RETRY_BOSS_MINGY_JONGO);
                chevilmumbo_setStateAnimation(actor, 8);
            } else if (actor_findReachedAnimTime(actor, D_80804398_chevilmumbo)) {
                _subaddieaudioquick_playSound(actor, actor->position, D_808041F8_chevilmumbo);
            }
            break;
        case 7:
            chevilmumbo_turnToTarget(actor);
            if (mem->unk90 == 3) {
                actor->unk74_29 = FALSE;
                if (chevilmumbo_turnToTarget(actor)) {
                    chevilmumbo_setState(actor, 0);
                    chevilmumbo_setStateAnimation(actor, 8);
                }
            } else {
                actor->unk74_29 = TRUE;
                if (actor_isAnimAt(actor, 0.999f)) {
                    chevilmumbo_setState(actor, 3);
                }
            }
            break;
        case 8:
            if (actor_isAnimAt(actor, 0.25f)) {
                func_80108B04(actor, 2);
            } else if (actor_isAnimAt(actor, 0.52f)) {
                func_80108B04(actor, 1);
                sfxsource_playPackedAtPosition(((((s32)rand_fBounded(18000.0f, 24000.0f) >> 5) & 0x3FF) << 11) + (((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x48F, actor->position, 0x138809C4);
            } else if (actor_isAnimAt(actor, 0.3f)) {
                sfxsource_playPackedAtPosition(((((s32)rand_fBounded(18000.0f, 24000.0f) >> 5) & 0x3FF) << 11) + (((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) & 0x7FF) << 21) + 0x5F9, actor->position, 0x138809C4);
            } else if (actor_isAnimStopped(actor)) {
                if (!actor->unk64_19) {
                    chevilmumbo_setState(actor, 2);
                    chevilmumbo_setStateAnimation(actor, 13);
                } else if (actor->unk6C_0) {
                    chevilmumbo_setStateAnimation(actor, 9);
                } else {
                    chevilmumbo_setStateAnimation(actor, 19);
                }
            }
            chevilmumbo_turnToTarget(actor);
            break;
        case 13:
            switch (mem->unk90) {
                case 2:
                    if (!flag_getValue(FLAG2_6AD_CURRENTLY_SHOWING_INTROTEXT)) {
                        chevilmumbo_setState(actor, 10);
                    }
                    break;
                case 6:
                    if (flag_getValue(FLAG3_A33_UNK)) {
                        chevilmumbo_setState(actor, 8);
                    }
                    break;
                case 8:
                case 10:
                    break;
            }
            break;
        case 9:
            if (mem->unk90 == 0) {
                if (actor->unk58 >= 0.0f) {
                    actor->unk58 -= delta;
                } else if (mem->unk93 >= 5) {
                    chevilmumbo_setStateAnimation(actor, 8);
                } else {
                    chevilmumbo_setStateAnimation(actor, 10);
                }
            }
            chevilmumbo_turnToTarget(actor);
            break;
        case 19:
            switch (mem->unk90) {
                case 0:
                    if (actor->unk58 >= 0.0f) {
                        actor->unk58 -= delta;
                    } else if (mem->unk93 >= 5) {
                        chevilmumbo_setStateAnimation(actor, 10);
                    } else {
                        chevilmumbo_setStateAnimation(actor, 10);
                    }
                    break;
                case 2:
                    break;
            }
            chevilmumbo_turnToTarget(actor);
            break;
        case 10:
            actor->unk58 += delta;
            if (actor_isAnimStopped(actor)) {
                chevilmumbo_setStateAnimation(actor, 11);
                _subaddiefade_setAlpha(actor, 0);
            } else {
                _subaddiefade_setAlpha(actor, ml_map_f(actor_getAnimTimer(actor), 0.66f, 0.95f, 255.0f, 0.0f));
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80804244_chevilmumbo, 0.19f);
            }
            if (actor_getAnimTimer(actor) < 0.95f) {
                chevilmumbo_spawnSpinParticles(actor);
            }
            break;
        case 11:
            actor->unk58 += delta;
            if (actor->unk58 >= 1.0f) {
                chevilmumbo_setStateAnimation(actor, 12);
            }
            break;
        case 12:
            actor->unk58 += delta;
            if (actor_isAnimStopped(actor)) {
                _subaddiefade_setAlphaClamped(actor, 255);
                chevilmumbo_setActionState(actor, 0);
            } else {
                _subaddiefade_setAlpha(actor, ml_map_f(actor_getAnimTimer(actor), 0.0f, 0.8f, 0, 255.0f));
                if (actor_getAnimTimer(actor) < 0.75f) {
                    chevilmumbo_spawnSpinParticles(actor);
                }
            }
            break;
        case 14:
            if (actor->actorDataf[3] > 0.0f || actor->position[1] > actor->actorDataf[5]) {
                actor->position[1] += actor->actorDataf[3] * delta;
                actor->actorDataf[3] -= 2500.0f * delta;
            }
            if (actor->position[1] < actor->actorDataf[5]) {
                actor->position[1] = actor->actorDataf[5];
            }
            if (actor->position[1] == actor->actorDataf[5] && actor_isAnimStopped(actor)) {
                if (!flag_getAndSetValue(0x423, TRUE)) {
                    chevilmumbo_setStateAnimation(actor, 18);
                } else {
                    chevilmumbo_setStateAnimation(actor, 10);
                }
            }
            break;
        case 18:
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80804244_chevilmumbo, 0.19f);
            break;
        case 15:
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80804244_chevilmumbo, (u32 *)D_808043A4_chevilmumbo);
            break;
        case 16:
            switch (mem->unk90) {
                case 0:
                    timer = actor_getAnimTimer(actor);
                    if (timer > 0.25f && timer < 0.6f) {
                        _subaddieaudioloop_update(actor, actor->position, 1, D_808041A4_chevilmumbo);
                    }
                    if (actor_isAnimAt(actor, 0.6f)) {
                        _chexploder_queueAtPosition(actor, actor->position, 0);
                    }
                    if (actor->unk7C_12) {
                        if (actor_getAnimTimer(actor) > 0.38f && main_getFrameCountBits(1)) {
                            chevilmumbo_spawnHeadParticles(actor);
                        }
                        if (actor_isAnimAt(actor, 0.9f)) {
                            chevilmumbo_spawnBoneParticle(actor);
                        }
                    }
                    if (actor_isAnimAt(actor, 0.8f)) {
                        func_800FDC28(0);
                    }
                    actor->unk58 -= time_getDelta();
                    if (actor_isAnimStopped(actor) && actor->unk58 <= 0.0f) {
                        chevilmumbo_setState(actor, 4);
                    }
                    break;
                case 4:
                    break;
                case 7:
                    if (!flag_getValue(FLAG3_A32_UNK)) {
                        chevilmumbo_setState(actor, 5);
                    }
                    break;
                case 9:
                    break;
            }
            break;
    }
    switch (actor_getAnimIndex(actor)) {
        case 0x36E:
            if (actor->unk74_29) {
                _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_8080415C_chevilmumbo, (u32 *)D_808043B4_chevilmumbo);
            }
            _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080426C_chevilmumbo, 0.78f);
            break;
        case 0x480:
            _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80804254_chevilmumbo, (u32 *)D_808043C4_chevilmumbo);
            break;
        case 0x36C:
            if (actor_findReachedAnimTime(actor, D_808043D4_chevilmumbo)) {
                _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_80804254_chevilmumbo, (u32 *)D_808043D4_chevilmumbo);
            }
            break;
    }
    if ((s32)actor->unk70_10 >= 7 && ((Struct_chevilmumbo_actor *)actor)->unk78_9 == 3) {
        mem->unk8D = 2;
    }
    if (mem->unk92 == 1) {
        hud_setItemValue(0xFB, mem->unk93, 0);
    }
    chevilmumbo_updateCameraState(actor);
}

void chevilmumbo_actor37C_free(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_free(arg0, 1);
    }
}

void chevilmumbo_actor37C_init(Actor *actor) {
    Prop *props[10];
    CHEVILMUMBO *mem;
    s32 inCutscene;
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    inCutscene = _glcutDll_isSpecialCutsceneActive();
    ml_vec3f_copy(actor->position, D_80804288_chevilmumbo);
    if (collectable_isSpawned(0x47, TYPE_1_JIGGY) && !inCutscene && !game_isReplayMinigame()) {
        _chintrotext_showPending(1);
        actor_mark_delete(actor);
        return;
    }
    mem->unk91 = _gccubesearch_findPropsByActorId(0x226, props, 10);
    for (i = 0; i < mem->unk91; i++) {
        ml_vec3s_to_vec3f(mem->unk0[i], (s16 *)props[i]);
    }
    actor->scale = 0.5f;
    mem->unk84 = 1;
    mem->unk85 = 0;
    mem->unk86 = 1;
    mem->unk87 = 1;
    mem->unk88 = 1;
    mem->unk89 = 1;
    mem->unk8A = 1;
    mem->unk8B = 1;
    mem->unk8C = 1;
    mem->unk8D = 1;
    _suexpression_initActorData(actor, 1, 0x10);
    if (!inCutscene) {
        func_80108B04(actor, 0);
    }
    flag_setValueFalse(FLAG3_A32_UNK);
    flag_setValueFalse(FLAG3_A33_UNK);
    mem->unk93 = 8;
    mem->unk92 = 0;
    actor->unk64_19 = flag_getValue(FLAG_408_RETRY_BOSS_MINGY_JONGO);
    if (inCutscene) {
        chevilmumbo_setStateAnimation(actor, 21);
    } else if (flag_getValue(FLAG_408_RETRY_BOSS_MINGY_JONGO)) {
        chevilmumbo_setModel(actor);
        chevilmumbo_setStateAnimation(actor, 17);
        mem->unk96 = 1;
        ml_vec3f_copy(actor->position, D_8080427C_chevilmumbo);
    } else {
        chevilmumbo_setStateAnimation(actor, 1);
    }
}

s32 chevilmumbo_actor37C_eventHandler(Actor *actor, s32 eventId, s32 arg2) {
    CHEVILMUMBO *mem = actor_getAdditionalMem(actor, 0);
    u32 lo;
    u32 hi;
    Actor *child;
    s32 pad;
    f32 position[3];
    s32 pad2;
    Actor *exploder;

    switch (eventId) {
        case 0x32:
            chevilmumbo_setState(actor, 1);
            break;
        case 0x96:
            if (!game_isReplayMinigame()) {
                return 0;
            }
            chevilmumbo_showDialog(actor, 0xCEB, 0);
            break;
        case 0x9F:
            chevilmumbo_setStateAnimation(actor, 20);
            break;
        case 0x2E:
            switch (((s16 *)&arg2)[0]) {
                case 0x11DF:
                    chevilmumbo_setStateAnimation(actor, 5);
                    break;
                case 0x11E2:
                    mem->unk92 = 1;
                    chevilmumbo_setActionState(actor, 1);
                    func_80090708(0);
                    func_800FDC28(10);
                    chevilmumbo_resetCameraState(actor);
                    break;
                case 0x11E0:
                    actor->unk64_19 = TRUE;
                    mem->unk92 = 1;
                    chevilmumbo_setState(actor, 6);
                    break;
                case 0x11E1:
                    chevilmumbo_startCameraMode(actor, 2, 1);
                    chevilmumbo_setState(actor, 0);
                    chevilmumbo_setStateAnimation(actor, 16);
                    chevilmumbo_switchToCamera(actor, 0x11, 0x20, NULL);
                    break;
                case 0x11E3:
                    playerCamera_start();
                    chevilmumbo_setState(actor, 0);
                    chevilmumbo_resetCameraState(actor);
                    break;
                case 0x11E5:
                    chevilmumbo_resetCameraState(actor);
                    chevilmumbo_setStateAnimation(actor, 10);
                    break;
                case 0xCEB:
                    if (((s16 *)&arg2)[1] == 1) {
                        _gcfrontend_resetAction();
                    } else {
                        _gcfrontend_resetCurrentAction();
                    }
                    break;
            }
            actor->unk74_30 = FALSE;
            break;
        case 0xB:
            switch (arg2) {
                case 1:
                    chevilmumbo_startCameraMode(actor, 3, 1);
                    return 4;
                case 3:
                    chevilmumbo_resetDialogCamera(actor);
                    return 4;
                case 15:
                    chevilmumbo_setState(actor, 9);
                    return 4;
                case 9:
                    chevilmumbo_setState(actor, 7);
                    return 4;
                case 2:
                    break;
            }
            return 3;
        case 0x52:
            _gcdialogcamera_setScaledView(D_808043E4_chevilmumbo, actor->scale);
            if ((s32)actor->unk70_10 < 5) {
                _gcdialogcamera_setFocusPosition(D_808043F4_chevilmumbo);
            }
            break;
        case 0x57:
            lo = arg2 & 0xFFFF;
            hi = (arg2 & 0xFFFF0000) >> 16;
            if (_gcdialogcamera_isDialogStateDifferent(lo, hi)) {
                chevilmumbo_startCameraMode(actor, lo, hi);
            }
            break;
        case 0x40:
            switch (actor->unk70_10) {
                case 7:
                case 8:
                case 9:
                case 19:
                    chevilmumbo_advanceQuiz(actor);
                    break;
                case 10:
                    if (actor_getAnimTimer(actor) < 0.75f) {
                        chevilmumbo_advanceQuiz(actor);
                    }
                    break;
                case 12:
                    if (actor_getAnimTimer(actor) > 0.25f) {
                        chevilmumbo_advanceQuiz(actor);
                    }
                    break;
            }
            break;
        case 0x3D:
            switch (arg2) {
                case 2:
                    if (actor->unk7C_12) {
                        child = actor_spawnChild(0x380, &actor);
                        child->unk3C = actor->marker;
                    }
                    break;
                case 1:
                    if (actor->unk7C_12) {
                        ml_vec3f_copy(position, mem->unk78);
                    } else {
                        ml_vec3f_copy(position, actor->position);
                        position[1] += 100.0f;
                    }
                    child = func_80108528(0x37D, position, 0, &actor);
                    child->unk3C = actor->marker;
                    break;
                case 0:
                    child = func_80108528(0x37E, D_80804400_chevilmumbo, 0, &actor);
                    child->unk3C = actor->marker;
                    break;
            }
            break;
        case 0x90:
            exploder = actorList_getFromMarker(event_getPointerArg());
            actor->unk64_16 = TRUE;
            _chexploder_setAppendageVisibility(exploder, 0x15, 0);
            switch (mem->unk94) {
                case 0:
                    _chexploder_setActivePieces(exploder, D_8080440C_chevilmumbo);
                    _chexploder_setAppendageVisibility(exploder, 0xA, 3);
                    _chexploder_setParticleEffect((s32)exploder, 3, 0.25f);
                    break;
                case 1:
                    _chexploder_setActivePieces(exploder, D_80804414_chevilmumbo);
                    _chexploder_setAppendageVisibility(exploder, 0xB, 3);
                    _chexploder_setParticleEffect((s32)exploder, 3, 0.25f);
                    break;
                case 2:
                    _chexploder_setActivePieces(exploder, D_8080441C_chevilmumbo);
                    _chexploder_setAppendageVisibility(exploder, 0xD, 3);
                    _chexploder_setParticleEffect((s32)exploder, 3, 0.25f);
                    break;
                case 3:
                    _chexploder_setActivePieces(exploder, D_80804428_chevilmumbo);
                    _chexploder_setAppendageVisibility(exploder, 0xC, 3);
                    _chexploder_setParticleEffect((s32)exploder, 3, 0.25f);
                    break;
                case 4:
                    _chexploder_setActivePieces(exploder, D_80804430_chevilmumbo);
                    _chexploder_setAppendageVisibility(exploder, 8, 5);
                    _chexploder_setParticleEffect((s32)exploder, 3, 0.5f);
                    break;
                case 5:
                    _chexploder_setActivePieces(exploder, D_80804434_chevilmumbo);
                    _chexploder_setAppendageVisibility(exploder, 8, 4);
                    _chexploder_setParticleEffect((s32)exploder, 3, 0.5f);
                    break;
                case 6:
                    _chexploder_setActivePieces(exploder, D_80804438_chevilmumbo);
                    _chexploder_setAppendageVisibility(exploder, 0xE, 3);
                    _chexploder_setParticleEffect((s32)exploder, 3, 0.4f);
                    break;
                case 7:
                    _chexploder_setModel(exploder, 0x697);
                    _chexploder_setActivePieces(exploder, D_8080443C_chevilmumbo);
                    _chexploder_setParticleEffect((s32)exploder, 2, 0.4f);
                    _chexploder_setVelocityRange(exploder, 600.0f, 800.0f);
                    _chexploder_setImpactSoundPreset((s32)exploder, 7);
                    _chexploder_setMaxBounces(exploder, 4);
                    _chexploder_setScaledCollisionRadius(exploder, 60);
                    sfxsource_playPackedAtPosition(0x7FF19413, actor->position, 0x138801F4);
                    mem->unk94 = 8;
                    break;
                case 8:
                    sfxsource_playPackedAtPosition(0x7FFF4413, actor->position, 0x138801F4);
                    _chexploder_setAppendageVisibility(exploder, 0xA, 4);
                    _chexploder_setAppendageVisibility(exploder, 0xB, 4);
                    _chexploder_setAppendageVisibility(exploder, 0xD, 4);
                    _chexploder_setAppendageVisibility(exploder, 0xC, 4);
                    _chexploder_setAppendageVisibility(exploder, 8, 0);
                    _chexploder_setAppendageVisibility(exploder, 0xE, 4);
                    _chexploder_setParticleEffect((s32)exploder, 2, 0.35f);
                    _chexploder_setActivePieces(exploder, D_80804440_chevilmumbo);
                    _chexploder_setVelocityRange(exploder, 600.0f, 800.0f);
                    timedFunc_playSfxAtPosition(0.4f, 0x5F3, 1.0f, 0x7FFF, actor->position, 250.0f, 5400.0f);
                    actor->unk64_16 = FALSE;
                    break;
            }
            break;
        case EVENT_1F_ACTOR_ONSCREEN:
            modelRender_clearAppendageVisibility();
            actor_preDraw(actor);
            if (actor->unk64_20) {
                modelRender_setAppendageVisibility(0x21, ((Struct_chevilmumbo_actor *)actor)->unk78_9 + 1);
                modelRender_setAppendageVisibility(4, mem->unk84);
                modelRender_setAppendageVisibility(0x14, mem->unk85);
                modelRender_setAppendageVisibility(8, mem->unk86);
                modelRender_setAppendageVisibility(0xA, mem->unk87);
                modelRender_setAppendageVisibility(0xB, mem->unk88);
                modelRender_setAppendageVisibility(0xD, mem->unk89);
                modelRender_setAppendageVisibility(0xC, mem->unk8A);
                modelRender_setAppendageVisibility(0xE, mem->unk8B);
                modelRender_setAppendageVisibility(0x15, mem->unk8C);
                modelRender_setAppendageVisibility(0x11, mem->unk8D);
                modelRender_setAppendageVisibility(0x16, 1);
            } else {
                if (mem->unk8F) {
                    modelRender_setAppendageVisibility(5, 1);
                    modelRender_setAppendageVisibility(6, 1);
                } else {
                    modelRender_setAppendageVisibility(5, 0);
                    modelRender_setAppendageVisibility(6, 0);
                }
                if (mem->unk8E) {
                    modelRender_setAppendageVisibility(4, 1);
                } else {
                    modelRender_setAppendageVisibility(4, 0);
                }
            }
            break;
        default:
            return 0;
    }
    return 1;
}

ActorData* chevilmumbo_actor37C_getActorData()
{
    return &D_80804460_chevilmumbo;
}
void chevilmumbo_removeActor(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        arg0->unk6C_0 = _chlightfader_updateLight(arg0->unk6C_0, 1.4f, 3);
    }
    particleEmitter_spawnFromCommands(arg0->position, arg0->position, 1.0f, 0xC, D_808044A8_chevilmumbo);
    _subaddieaudioquick_playSound(arg0, arg0->position, D_80804220_chevilmumbo);
    actor_disableCollision(arg0);
    actor_mark_delete(arg0);
}

void chevilmumbo_actor37D_update(Actor* arg0)
{
    f32 sp44;
    Actor* sp40;
    CHEVILMUMBO* sp3C;
    f32 sp30[3];
    f32 sp2C;

    sp44 = time_getDelta();
    sp40 = actorList_getFromMarker(arg0->unk3C);
    sp3C = actor_getAdditionalMem(sp40, 0U);
    _subaddieaudioloop_update(arg0, arg0->position, 1U, D_80804208_chevilmumbo);
    if (sp3C) {}
    (arg0->actorDataf)[0] += (sp44 * 500.0f);
    if (arg0->unk70_10 == 1)
    {
        light_setNearFar(arg0->unk6C_0, arg0->scale * 400.0f, arg0->scale * 1000.0f);
        light_setColors(arg0->unk6C_0, D_808044E4_chevilmumbo);
        light_setPosition(arg0->unk6C_0, arg0->position);
        if (collectable_isSpawned(0x47, TYPE_1_JIGGY) == 0)
        {
            ml_vec3f_copy(sp30, (f32*)sp40->actorData);
            sp30[1] += 100.0f;
            arg0->unk54 = ml_getYawBetween(arg0->position, sp30);
            arg0->unk50 = ml_getPitchBetween(arg0->position, sp30);
            sp2C = (arg0->actorDataf)[7] * ml_balancedNormalizeAngle_diff_f(arg0->unk54, arg0->rotation[1]);
            arg0->rotation[1] += sp2C;
            arg0->rotation[0] += ml_balancedNormalizeAngle_diff_f(arg0->unk50, arg0->rotation[0]) * (arg0->actorDataf)[7];
            if (!(arg0->unk79_0))
            {
                (arg0->actorDataf)[1] += sp2C > 0.0f ? sp2C : -sp2C;
                if ((arg0->actorDataf)[1] > 720.0f)
                {
                    _subaddiefade_startFadeOut(arg0);
                }
            }
            if ((arg0->actorDataf)[2] > 0.0f)
            {
                (arg0->actorDataf)[2] -= sp44;
            }
            else
            {
                (arg0->actorDataf)[7] *= 0.5f;
            }
        }
        ml_getOffsetFromPitchYaw(&arg0->actorDataf[4], arg0->rotation[0], arg0->rotation[1], (arg0->actorDataf)[3]);
        if (actor_updateMovement(arg0, 0x400007) & 0x20) {
            chevilmumbo_removeActor(arg0);
        }
        (arg0->actorDataf)[3] -= (200.0f * sp44);
        if (arg0->unk58 > 0.0f) {
            arg0->unk58 = arg0->unk58 - sp44;
            return;
        }
        actor_mark_delete(arg0);
    }
}

void chevilmumbo_actor37D_free(Actor* arg0)
{
    if (arg0->unk6C_0 != 0)
    {
        light_free(arg0->unk6C_0);
    }
}

void chevilmumbo_actor37D_init(Actor* arg0)
{
    Actor* sp34;
    CHEVILMUMBO* sp30;
    f32 sp24[3];

    sp34 = actorList_getFromMarker(arg0->unk3C);
    sp30 = (CHEVILMUMBO*)actor_getAdditionalMem(sp34, 0U);
    arg0->scale = 0.4f;
    arg0->unk6C_0 = light_createNew();
    if (sp30->unk93 < 5)
    {
        (arg0->actorDataf)[3] = 1000.0f;
    }
    else
    {
        (arg0->actorDataf)[3] = 1000.0f;
    }
    arg0->unk58 = 2.5f;
    if (sp30->unk93 < 5)
    {
        (arg0->actorDataf)[2] = 0.5f;
    }
    else
    {
        (arg0->actorDataf)[2] = 0.25f;
    }
    if (sp30->unk93 < 5)
    {
        (arg0->actorDataf)[7] = 0.7999878f;
    }
    else
    {
        (arg0->actorDataf)[7] = 0.3999939f;
    }
    ml_vec3f_copy(sp24, (f32*)sp34->actorData);
    sp24[1] += 100.0f;
    arg0->rotation[1] = ml_getYawBetween(arg0->position, sp24);
    arg0->rotation[0] = ml_getPitchBetween(arg0->position, sp24);
}

s32 chevilmumbo_actor37D_eventHandler(Actor* arg0, s32 eventId, s32 arg2)
{
    s32 pad2;
    s32 sp38;
    f32 sp2C[3];
    s32 pad;
    f32 sp1C[3];
    switch (eventId)
    {
        case 0x40:
            chevilmumbo_removeActor(arg0);
            break;
        case 0x1C:
            if (actorList_getFromMarker(arg0->unk3C)->unk64_19)
            {
                return 2;
            }
            else
            {
                return 1;
            }
            break;
        case EVENT_1F_ACTOR_ONSCREEN:
            sp38 = subaddietaxi_newBoneTransform();
            actor_preDraw(arg0);
            func_800DF41C(sp38);
            ml_vec3f_assign_value(sp2C, (arg0->actorDataf)[0], 0.0f, 0.0f);
            ml_quat_fromEulerYXZ(sp1C, sp2C);
            boneTransformList_setRotation(sp38, 0x2A, sp1C);
            break;

        default:
            return 0;
    }
    return 1;
}

void chevilmumbo_actor37D_draw(Actor* arg0, GraphicsBuffers* arg1)
{
    arg0->rotation[0] = -arg0->rotation[0];
    actor_setRenderSettings(arg0);
    func_800DF830(2);
    modelRender_drawModel(arg0->position, arg0->rotation, arg0->scale, NULL, asset_load(0x69E));
    actor_drawWithOnscreenEvent(arg0, arg1);
    arg0->rotation[0] = -arg0->rotation[0];
}

ActorData* chevilmumbo_actor37D_getActorData()
{
    return &D_808044F0_chevilmumbo;
}
void func_8080362C_chevilmumbo(Actor* arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10)
    {
        case 4:
            arg0->unk64_19 = 1;
            break;
        case 2:
            arg0->unk64_16 = 1;
            arg0->unk64_19 = 1;
            break;
        case 3:
            flag_setValueFalse(FLAG3_A33_UNK);
            ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
            break;

        case 1:
            flag_setValueFalse(FLAG3_A32_UNK);
            ml_vec3f_copy(arg0->position, arg0->actorDataf);
            arg0->unk64_16 = 0;
            break;
    }

    arg0->unk58 = 0.0f;
}

void chevilmumbo_actor37E_update(Actor* arg0)
{
    f32 sp2C;
    f32 temp_f12;
    f32 temp_f12_2;

    sp2C = time_getDelta();
    switch (arg0->unk70_10)
    {
    case 1:
        if (flag_getValue(FLAG3_A33_UNK) != 0)
        {
            func_8080362C_chevilmumbo(arg0, 2);
            return;
        }
        return;
    case 2:
        temp_f12 = arg0->unk58;
        if (temp_f12 <= 2.5f)
        {
            ml_getScaledVec3f(arg0->position, arg0->actorDataf, ml_map_f(temp_f12, 0.0f, 2.5f, 1.0f, 0.0f));
            arg0->unk58 += sp2C;
            _subaddieaudioloop_update(arg0, D_80804538_chevilmumbo, 1U, D_80804234_chevilmumbo);
            return;
        }
        if (arg0->unk64_19)
        {
            sfxsource_playPackedAtPosition(0x665194CCU, D_80804538_chevilmumbo, 0x138809C4U);
            arg0->unk64_19 = 0;
        }
        func_8080362C_chevilmumbo(arg0, 3);
        return;
    case 3:
        if (flag_getValue(FLAG3_A32_UNK) != 0) {
            func_8080362C_chevilmumbo(arg0, 4);
            return;
        }
        break;
    case 4:
        temp_f12_2 = arg0->unk58;
        if (temp_f12_2 <= 3.0f) {
            ml_getScaledVec3f(arg0->position, arg0->actorDataf, ml_map_f(temp_f12_2, 0.0f, 3.0f, 0.0f, 1.0f));
            arg0->unk58 += sp2C;
            _subaddieaudioloop_update(arg0, D_80804538_chevilmumbo, 1U, D_80804234_chevilmumbo);
            return;
        }
        if (arg0->unk64_19) {
            sfxsource_playPackedAtPosition(0x7FEBBCCCU, D_80804538_chevilmumbo, 0x138809C4U);
            arg0->unk64_19 = 0;
        }
        func_8080362C_chevilmumbo(arg0, 1);
        break;
    }
}

void chevilmumbo_actor37E_free(s32 arg0) 
{
}
void chevilmumbo_actor37E_init(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->actorDataf, -130.0f, 0.0f, -430.0f);
    func_8080362C_chevilmumbo(arg0, 1);
}

s32 chevilmumbo_actor37E_eventHandler(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB)
    {
        return 3;
    }
    return 0;
}

ActorData* chevilmumbo_actor37E_getActorData()
{
    return &D_80804544_chevilmumbo;
}

void chevilmumbo_actor380_draw(Actor* arg0, s32 arg1)
{
    s32 pad;
    f32 sp38[3];
    CHEVILMUMBO* temp_v0;
    temp_v0 = (CHEVILMUMBO*)actor_getAdditionalMem(actorList_getFromMarker(arg0->unk3C), 0U);
    ml_vec3f_copy(arg0->position, temp_v0->unk78);
    ml_vec3f_assign_value(sp38, 0.0f, 0.0f, 0.0f);
    modelRender_setPreDrawCallback(actor_sendOnscreenEvent, arg0);
    modelRender_drawModel(arg0->position, sp38, arg0->scale, NULL, marker_loadModel(arg0->marker));
}

void chevilmumbo_setScaleState(Actor* arg0, s32 arg1)
{
    f32 temp_f0;

    switch (arg1)
    {
    case 2:
        (arg0->actorDataf)[4] = 0.3f;
        (arg0->actorDataf)[5] = 0.0f;
        break;
    case 3:
        (arg0->actorDataf)[5] = 1.0f;
        arg0->scale = 1.0f;
        (arg0->actorDataf)[4] = 0.15f;
        break;
    case 4:
        arg0->scale = 1.0f;
        temp_f0 = ml_map_f((arg0->actorDataf)[5], 0.0f, 1.0f, 0.0f, 0.2f);
        (arg0->actorDataf)[4] = temp_f0;
        if (temp_f0 == 0.0f)
        {
            (arg0->actorDataf)[4] += +0.01f;
        }
        break;
    case 5:
        (arg0->actorDataf)[5] = 0.0f;
        break;
    }
    arg0->unk70_10 = arg1;
}

void chevilmumbo_actor380_init(Actor* arg0)
{
    chevilmumbo_setScaleState(arg0,0x2);
}

void chevilmumbo_actor380_free(s32 arg0) 
{
}
void chevilmumbo_actor380_update(Actor* arg0)
{

    switch (arg0->unk70_10)
    {
    case 2:
        (arg0->actorDataf)[5] = ml_map_f((arg0->actorDataf)[4], 0.0f, 0.3f, 1, 0.0f);
        if (timer_reachedZero(&(arg0->actorDataf)[4]) != 0)
        {
            chevilmumbo_setScaleState(arg0, 3);
            return;
        }
        return;
    case 3:
        if (arg0->scale == 1.0f)
        {
            arg0->scale = 0.75f;
        }
        else
        {
            arg0->scale = 1.0f;
        }
        if (timer_reachedZero(&(arg0->actorDataf)[4]) != 0)
        {
            chevilmumbo_setScaleState(arg0, 4);
            return;
        }
        break;
    case 4:
        (arg0->actorDataf)[5] = ml_map_f((arg0->actorDataf)[4], 0, 0.2f, 0, 1);
        if (timer_reachedZero(&(arg0->actorDataf)[4]) != 0)
        {
            chevilmumbo_setScaleState(arg0, 5);
            return;
        }
        break;
    case 5:
        actor_mark_delete(arg0);
        break;
    }
}
s32 chevilmumbo_actor380_eventHandler(Actor* arg0, s32 eventId, s32 arg2)
{
    switch (eventId)
    {
        case EVENT_1F_ACTOR_ONSCREEN:
        {
            modelRender_setEnvAlpha((s32)ml_map_f((arg0->actorDataf)[5], 0.0f, 1.0f, 0.0f, 255.0f));
            func_800DF830(2);
            break;
        }
        default:
            return 0;
    }
    return 1;
}

ActorData* chevilmumbo_actor380_getActorData()
{
    return &D_8080458C_chevilmumbo;
}
