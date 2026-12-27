#include "ch/baddiesetup.h"

s32 chbaddiesetup_isQueueAvailable(D_80127110_Data* arg0)
{
    if (arg0->unk0 == 0)
    {
        return 0;
    }
    if (arg0->unk4 == 0x16)
    {
        return 0;
    }
    return 1;
}

void chbaddiesetup_addCallback(s32 arg0)
{
    D_80127110_Data* temp_v0;

    temp_v0 = actor_getManager();
    if (chbaddiesetup_isQueueAvailable(temp_v0) != 0)
    {
        temp_v0->unk0[temp_v0->unk4].unk0 = arg0;
        temp_v0->unk0[temp_v0->unk4].unk1C = 0;
        temp_v0->unk4 += 1;
    }
}

void chbaddiesetup_addCallbackWithArg(s32 arg0, s32 arg1)
{
    D_80127110_Data* temp_v0;

    temp_v0 = actor_getManager();
    if (chbaddiesetup_isQueueAvailable(temp_v0) != 0)
    {
        temp_v0->unk0[temp_v0->unk4].unk0 = arg0;
        temp_v0->unk0[temp_v0->unk4].unk4 = arg1;
        temp_v0->unk0[temp_v0->unk4].unk1C = 1;
        temp_v0->unk4 += 1;
    }
}

void chbaddiesetup_addCallbackWithTwoArgs(s32 arg0, s32 arg1, s32 arg2)
{
    D_80127110_Data* temp_v0;

    temp_v0 = actor_getManager();
    if (chbaddiesetup_isQueueAvailable(temp_v0) != 0)
    {
        temp_v0->unk0[temp_v0->unk4].unk0 = arg0;
        temp_v0->unk0[temp_v0->unk4].unk4 = arg1;
        temp_v0->unk0[temp_v0->unk4].unk8 = arg2;
        temp_v0->unk0[temp_v0->unk4].unk1C = 2;
        temp_v0->unk4 += 1;
    }
}

void chbaddiesetup_addCallbackWithThreeArgs(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    D_80127110_Data* temp_v0;

    temp_v0 = actor_getManager();
    if (chbaddiesetup_isQueueAvailable(temp_v0) != 0)
    {
        temp_v0->unk0[temp_v0->unk4].unk0 = arg0;
        temp_v0->unk0[temp_v0->unk4].unk4 = arg1;
        temp_v0->unk0[temp_v0->unk4].unk8 = arg2;
        temp_v0->unk0[temp_v0->unk4].unkC = arg3;
        temp_v0->unk0[temp_v0->unk4].unk1C = 3;
        temp_v0->unk4 += 1;
    }
}

void chbaddiesetup_addCallbackWithFourArgs(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    D_80127110_Data* temp_v0;

    temp_v0 = actor_getManager();
    if (chbaddiesetup_isQueueAvailable(temp_v0) != 0)
    {
        temp_v0->unk0[temp_v0->unk4].unk0 = arg0;
        temp_v0->unk0[temp_v0->unk4].unk4 = arg1;
        temp_v0->unk0[temp_v0->unk4].unk8 = arg2;
        temp_v0->unk0[temp_v0->unk4].unkC = arg3;
        temp_v0->unk0[temp_v0->unk4].unk10 = arg4;
        temp_v0->unk0[temp_v0->unk4].unk1C = 4;
        temp_v0->unk4 += 1;
    }
}

void chbaddiesetup_addCallbackWithFiveArgs(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    D_80127110_Data* temp_v0;

    temp_v0 = actor_getManager();
    if (chbaddiesetup_isQueueAvailable(temp_v0) != 0)
    {
        temp_v0->unk0[temp_v0->unk4].unk0 = arg0;
        temp_v0->unk0[temp_v0->unk4].unk4 = arg1;
        temp_v0->unk0[temp_v0->unk4].unk8 = arg2;
        temp_v0->unk0[temp_v0->unk4].unkC = arg3;
        temp_v0->unk0[temp_v0->unk4].unk10 = arg4;
        temp_v0->unk0[temp_v0->unk4].unk14 = arg5;
        temp_v0->unk0[temp_v0->unk4].unk1C = 5;
        temp_v0->unk4 += 1;
    }
}

void chbaddiesetup_addCallbackWithSixArgs(void* callback, s32 arg1, s32 x, s32 y, s32 z, s32 arg5, s32 arg6)
{
    D_80127110_Data* temp_v0;

    temp_v0 = actor_getManager();
    if (chbaddiesetup_isQueueAvailable(temp_v0) != 0)
    {
        temp_v0->unk0[temp_v0->unk4].unk0 = callback;
        temp_v0->unk0[temp_v0->unk4].unk4 = arg1;
        temp_v0->unk0[temp_v0->unk4].unk8 = x;
        temp_v0->unk0[temp_v0->unk4].unkC = y;
        temp_v0->unk0[temp_v0->unk4].unk10 = z;
        temp_v0->unk0[temp_v0->unk4].unk14 = arg5; 
        temp_v0->unk0[temp_v0->unk4].unk18 = arg6;
        temp_v0->unk0[temp_v0->unk4].unk1C = 6;
        temp_v0->unk4 += 1;
    }
}

void spawnQueue_actor_f32(u32 arg0, Vec3f arg1)
{
    f32 sp1C[3];
    if (&arg0) {}
    sp1C[0] = arg1.pos.x;
    sp1C[1] = arg1.pos.y;
    sp1C[2] = arg1.pos.z;

    actor_spawnWithYaw_f32(arg0, sp1C, 0);
}

Actor* spawnQueue_actor_s32(PropId arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 sp1C[4];

    sp1C[1] = arg1;
    sp1C[2] = arg2;
    sp1C[4] = arg0;
    sp1C[7] = arg3;
    sp1C[3] = arg3;

    return actor_spawnWithYaw_s32(arg0, &sp1C[1], 0);
}

void spawnQueue_bundle_f32(s32 arg0, Vec3f arg1)
{
    f32 sp1C[3];
    if (&arg0) {}
    sp1C[0] = arg1.pos.x;
    sp1C[1] = arg1.pos.y;
    sp1C[2] = arg1.pos.z;
    _chbounce_spawnBundleAtCoords(arg0, sp1C);
}

void spawnQueue_bundleWithYaw_f32(s32 arg0, Vec3f arg1, f32 arg2)
{
    f32 sp1C[3];

    sp1C[0] = arg1.pos.x;
    sp1C[1] = arg1.pos.y;
    sp1C[2] = arg1.pos.z;
    _chbounce_setSpawnAngle(arg2);
    _chbounce_spawnBundleAtCoords(arg0, sp1C);
}
