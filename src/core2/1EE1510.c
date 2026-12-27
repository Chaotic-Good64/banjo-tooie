#include "core2/1EE1510.h"

// View of ActorMarker's 15-bit field at 0x12 (the shared struct doesn't have it yet).
typedef struct { u8 pad0[0x12]; u16 unk12_1 : 15; u16 unk12_0 : 1; } Unk80132ED0_12;
void _chbaddiesetup_addCallbackWithThreeArgs(void *, s32, u32, u32);
void actor_sendEventIfValid(ActorMarker *, s32, s32);
void func_80108B8C(ActorMarker *, s32, s32);

extern u8 D_80124580[];

void *func_80107C20(void) {
    return D_80124580;
}

Actor* func_80107C2C(s32 coords[3], s32 arg1, ActorData* actorData, s32 arg3, Prop* prop)
{
    Actor* actor;
    s32 sp38;
    s32 i;

    actor = actorList_pushback(&sp38);
    actor->pointerToSyscallEntry = arg3;
    actor->unk70_10 = actorData->unk6;
    actor->position[0] = coords[0];
    actor->position[1] = coords[1];
    actor->position[2] = coords[2];
    actor->rotation[1] = arg1;
    actor->unk64_16 = 1;
    actor->scale = 1.0f;
    actor->unk54 = arg1;
    actor->unk6C_9 = actorData->unk2;
    (actor->actorDataf)[7] = 0/*.0f*/;
    actor->unk74_0 = 0;
    actor->unk7A_14 = 1;
    actor->unk64_18 = 1;
    actor->unk7C = actorData->unk18;
    if (actorData->unk1C != 0.0f)
    {
        actor->unk74_20 = 1;
    }
    else
    {
        actor->unk74_20 = 0;
    }
    actor->unk94_16 = actor->unk74_20;
    actor_resizeAdditionalMem(actor, 0U, actorData->unk30);
    actor_resizeAdditionalMem(actor, 1U, actorData->unk32);
    if (actorData->Model == 0xFFFF)
    {
        actor->marker = actorMarker_newAtIntegerPosition(coords, 1, actorData->unk0, (actorData->unk24w & 0x400) ? 1 : 0);
    }
    else
    {
        actor->marker = actorMarker_newAtIntegerPosition(coords, asset_getAssetType(actorData->Model) == 7 ? 0 : 1, actorData->unk0, (actorData->unk24w & 0x400) ? 1 : 0);
    }
    actor->marker->unk18_16 = 1;
    if (actorData->unk2C_func != NULL)
    {
        actor->marker->unk8 = actorData->unk2C_func;
    }
    else
    {
        actor->marker->unk8 = func_80107C20;
    }
    actorMarker_setPlayerIndex(actor->marker, sp38);
    actorMarker_setModel(actor->marker, actorData->Model);
    actorMarker_setType(actor->marker, actorData->unk22);
    actor->unk74_16 = 1;
    actor->unk74_19 = ((u16*)actor)[0x74 / 2];
    if (actorData_hasFlags(actorData, 1) != 0) {
        _subaddieDll_updateActorSurface(actor);
    }
    if (actorData_hasFlags(actorData, 0x800000) != 0) {
        actor->unk70_21 = 1;
    }
    if (actorData_hasFlags(actorData, 8) != 0) {
        actor->unk70_24 = 1;
    }
    if (actorData_hasFlags(actorData, 0x100) != 0) {
        actor->unk74_0 = 1;
    }
    if (actorData_hasFlags(actorData, 0x200000) != 0) {
        actor->unk64_25 = 1;
    }
    if (actorData_hasFlags(actorData, 0x04000000) != 0) {
        actor->unk70_22 = 1;
    }
    if (actorData_hasFlags(actorData, 4) == 0) {
        actor->unk74_17 = 1;
    }
    if (actorData_hasFlags(actorData, 0x100000) == 0) {
        actor->unk70_20 = 1;
    }
    if (actorData_hasFlags(actorData, 0x08000000) != 0) {
        actor->unk70_18 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000002) != 0) {
        actor->marker->unk28_9 = 0;
    }
    if (actorData_hasFlags(actorData, 0x80000004) != 0) {
        actor->unk64_31 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000008) != 0) {
        actor->unk64_30 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000400) != 0) {
        actor->unk70_17 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80001000) != 0) {
        actor->unk70_16 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80002000) != 0) {
        actor->unk74_5 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80004000) != 0) {
        actor->unk7C_13 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000100) != 0) {
        actor->unk74_26 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80100000) != 0) {
        actor->unk74_23 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000001) != 0) {
        actor->unk64_24 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000010) != 0) {
        actor->unk7A_1 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80400000) != 0) {
        actor->unk94_31 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80800000) != 0) {
        actor->unk94_30 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000040) != 0) {
        actor->unk70_2 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80040000) != 0) {
        actor->unk79_3 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80200000) != 0) {
        actor->unk94_17 = 1;
    }
    if (actorData_hasFlags(actorData, 0x84000000) != 0) {
        actor->unk94_14 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000080) != 0) {
        actor->unk70_19 = 1;
    }
    if (actorData_hasFlags(actorData, 0x82000000) != 0) {
        actor->unk94_16 = 0;
    }
    actor_setDrawListBit(actor, 0);
    if (actorData_hasFlags(actorData, 0x800) != 0) {
        actor_setDrawListBit(actor, 1);
        actor_enableMarkerCollision(actor);
    }
    if (actorData_hasFlags(actorData, 0x20000) != 0)
    {
        actor_setDrawListBit(actor, 2);
    }
    else if (actorData_hasFlags(actorData, 0x400000) != 0)
    {
        actor_setDrawListBit(actor, 3);
    }
    else if (actorData_hasFlags(actorData, 0x80008000) != 0)
    {
        actor_setDrawListBit(actor, 4);
    }
    if (actorData_hasFlags(actorData, 0x80000800) != 0)
    {
        actor->unk7C_14 = 0;
    }
    else
    {
        actor->unk7C_14 = 1;
    }
    if (actorData_hasFlags(actorData, 0x80000200) != 0)
    {
        actor->unk64_16 = 0;
    }
    else
    {
        actor->unk64_16 = 1;
    }
    if (prop != NULL)
    {
        actor->unk6C_21 = prop->unk10_5;
        actor->unk70_0 = (s32)prop->unk12_1;
    }
    func_80108658(actor, actorData->unk24w, actorData->unk3Cw, prop);
    actor->unk14 = 0x4A0021;
    for (i = 0; i < 3; i++)
    {
        actor->unk5C[i] = 0x63;
    }
    ml_vec4u8_set(&actor->unk98, 0xFF, 0xFF, 0xFF, 0xFF);
    actor->unk74_28 = actorData->eventHandler != 0 ? 1 : 0;
    actor->unk74_27 = 1;
    func_80102424(actor, actor->unk70_10);
    func_80103930(actor);
    actor_setCollisionScale(actor, 1.0f);
    actor_initStorageRecord(actor);
    actor_updateGroundContact(actor, actorData_hasFlags(actorData, 0x40000000), actorData_hasFlags(actorData, 0x10));
    if (mapModel_getZoneData() != 0)
    {
        _subaddiezone_update(actor);
    }

    return actor;
}

Actor* actor_spawnWithYaw_s32(PropId arg0, s32* arg1, s32 arg2)
{
	return actor_spawn(arg0, arg1, (u32)arg2, NULL);
}

Actor *actor_spawnWithYaw_f32(u32 id, f32 *pos, s32 arg2) {
    s32 ipos[3];

    ml_vec3f_to_vec3i(ipos, pos);
    return actor_spawn(id, ipos, arg2, NULL);
}

Actor *actor_spawnChild(s32 id, Actor **arg1) {
    Actor *spawned;
    ActorMarker *marker;
    s32 position[3];

    marker = (*arg1)->marker;
    ml_vec3f_to_vec3i(position, (*arg1)->position);
    spawned = actor_spawn(id, position, (s32)(*arg1)->rotation[1], NULL);
    *arg1 = actorList_getFromMarker(marker);
    return spawned;
}

Actor *func_80108528(s32 id, f32 *pos, s32 arg2, Actor **ref) {
    ActorMarker *marker = (*ref)->marker;
    Actor *actor = actor_spawnWithYaw_f32(id, pos, arg2);

    *ref = actorList_getFromMarker(marker);
    return actor;
}

Actor *actor_spawnWithSpline(PropId, s32 *, u32, s32, s32, Prop *);

Actor *actor_spawnWithPitchYaw(PropId id, f32 position[3], f32 *rotation) {
    Actor *actor;
    s32 coords[3];

    ml_vec3f_to_vec3i(coords, position);
    actor = actor_spawnWithSpline(id, coords, (s32) rotation[1], 0, 0, NULL);
    actor->rotation[0] = rotation[0];
    return actor;
}

Actor *actor_spawnWithYaw_s16(PropId id, s16 pos[3], u32 yaw) {
    s32 sp24[3];
    int i;
    for (i = 0; i < 3; i++) {
        sp24[i] = pos[i];
    }
    return actor_spawn(id, sp24, yaw, NULL);
}

s32 actor_removeIfFlagSet(Actor *actor, s32 flag) {
    if (flag_getValue(flag)) {
        actor_mark_delete(actor);
        return TRUE;
    }
    return FALSE;
}

typedef struct {
    u8 pad0[0x74];
    u8 pad74_2 : 6;
    u8 unk74_1 : 1;
    u8 pad74_0 : 1;
    u8 pad75[2];
    u8 pad77_7 : 1;
    u8 unk77_6 : 1;
    u8 pad77_0 : 6;
    u8 pad78[3];
    u8 unk7B_6 : 2;
    u8 pad7B_0 : 6;
    u8 pad7C[0x1A];
    u8 unk96_7 : 1;
    u8 pad96_0 : 7;
} Struct_801088A8_b;
typedef struct {
    u8 pad0[0x96];
    u16 unk96_15 : 1;
    u16 pad96_0 : 15;
} Struct_801088A8_h;

// Prop's second half, read as one word.
typedef struct {
    u8 pad0[0x10];
    u32 pad10_5 : 27;
    u32 unk10_4 : 1;
    u32 unk10_2 : 2;
    u32 pad10_0 : 2;
} Struct_80108658;

typedef struct {
    u8 pad0[0x74];
    u32 pad74;
    u32 pad78_8 : 24;
    u32 unk78_6 : 2;
    u32 pad78_2 : 4;
    u32 unk78_1 : 1;
    u32 pad78_0 : 1;
} Struct_80108944;

void actor_freeModelResources(Actor *);
void _subaddiefade_getColor(Actor *, s32 *);
void _subaddiefade_setColor(Actor *, s32 *);
s32 _gccubesearch_findPropAndCubeByActorId(s32, s32);

#define SET_70_21(actor)                               \
    if (!(actor)->unk70_21 && !(actor)->unk70_24) {    \
        (actor)->unk70_21 = TRUE;                      \
    }

void func_80108658(Actor *actor, s32 flags, s32 flags2, Prop *prop) {
    Struct_801088A8_b *b = (Struct_801088A8_b *) actor;

    b->unk96_7 = 0;
    b->unk7B_6 = (b->unk77_6 = (b->unk74_1 = ((Struct_801088A8_h *) actor)->unk96_15));
    if (flags & 0x10000000) {
        b->unk7B_6 += 1;
        SET_70_21(actor)
    }
    if (flags & 0x20000000) {
        b->unk7B_6 += 2;
        SET_70_21(actor)
    }
    if (flags & 0x2000) {
        if (!b->unk7B_6) {
            b->unk7B_6 = 1;
        }
        b->unk77_6 = 1;
    }
    if ((flags2 & 0x80010000) == 0x80010000) {
        b->unk74_1 = 1;
    }
    if ((flags2 & 0x80080000) == 0x80080000) {
        b->unk96_7 = 1;
    }
    if (prop != NULL) {
        if (flags & 0x30002000) {
            if (((Struct_80108658 *) prop)->unk10_2) {
            }
        } else {
            b->unk7B_6 = ((Struct_80108658 *) prop)->unk10_2;
            b->unk77_6 = ((Struct_80108658 *) prop)->unk10_4;
            if (b->unk7B_6 || actor->unk74_6) {
                SET_70_21(actor)
            }
        }
    }
    if (b->unk7B_6 && actor->unk70_3) {
        actor_freeModelResources(actor);
    }
}

void func_801088A8(Actor *actor, s32 arg1, s32 arg2, s32 arg3) {
    Struct_801088A8_b *b = (Struct_801088A8_b *)actor;
    b->unk96_7 = 0;
    b->unk7B_6 = (b->unk77_6 = (b->unk74_1 = ((Struct_801088A8_h *)actor)->unk96_15));
    if (mapModel_getLightingType(actor)) {
        func_80108658(actor, arg1, arg2, (Prop *)arg3);
    }
}

void actor_copySpawnSettings(Actor *child, Actor *parent) {
    u32 flags;
    s32 flags2;

    flags2 = 0;
    flags = 0;
    switch (((Struct_80108944 *) parent)->unk78_6) {
        case 1:
            flags = 0x10000000;
            break;
        case 2:
            flags = 0x20000000;
            break;
        case 3:
            flags = 0x30000000;
            break;
    }
    if (parent->unk74_6) {
        flags |= 0x2000;
    }
    if (((Struct_80108944 *) parent)->unk78_1) {
        s32 fade[3];

        ((Struct_80108944 *) child)->unk78_1 = 1;
        _subaddiefade_getColor(parent, fade);
        _subaddiefade_setColor(child, fade);
    }
    if (((Struct_801088A8_h *) parent)->unk96_15) {
        flags2 = 0x80080000;
    }
    func_80108658(child, flags, flags2, NULL);
}

void actor_spawnWithYawAndParam(s32, s32, s32, s32, s32, s32);

void actor_scheduleSpawn(s32 arg0, s32 *arg1, f32 arg2, s32 arg3) {
    _chbaddiesetup_addCallbackWithSixArgs((s32 *)actor_spawnWithYawAndParam, arg0, arg1[0], arg1[1], arg1[2], *(u32 *)&arg2, (ActorMarker *)arg3);
}

// The callback gets its floats as raw words.
void actor_spawnWithYawAndParam(s32 id, s32 x, s32 y, s32 z, s32 yawBits, s32 arg5) {
    f32 position[3];
    f32 yaw;
    Actor *actor;

    yaw = *(f32 *) &yawBits;
    position[0] = *(f32 *) &x;
    position[1] = *(f32 *) &y;
    position[2] = *(f32 *) &z;
    actor = actor_spawnWithYaw_f32(id, position, yaw);
    if (actor != NULL) {
        actor->rotation[1] = yaw;
        actor->unk74_7 = arg5;
    }
}

void func_80108B04(Actor *actor, u32 arg1) {
    _chbaddiesetup_addCallbackWithThreeArgs(actor_sendEventIfValid, *(s32 *) &actor->marker, arg1, ((Unk80132ED0_12 *) actor->marker)->unk12_1);
}

void actor_sendEventIfValid(ActorMarker *marker, s32 arg1, s32 arg2) {
    if (arg2 == ((Unk80132ED0_12 *)marker)->unk12_1 && actorList_isMarkerValid(marker)) {
        event_sendToActorByMarker(marker, 0x3D, arg1);
    }
}

void func_80108B8C(ActorMarker *marker, s32 arg1, s32 arg2) {
    if (arg2 == ((Unk80132ED0_12 *)marker)->unk12_1 && actorList_isMarkerValid(marker)) {
        event_sendToActorByMarker(marker, 0x59, arg1);
    }
}

void actor_scheduleEventToMarker(Actor *actor, u32 arg1) {
    _chbaddiesetup_addCallbackWithThreeArgs(func_80108B8C, *(s32 *) &actor->marker, arg1, ((Unk80132ED0_12 *) actor->marker)->unk12_1);
}

// Removes every actor whose own flag is already set.
void actor_removeByGameFlags(void) {
    s32 iterator;
    Actor *actor;
    ActorData *data;

    for (actor = actorList_getLast(&iterator); actor != NULL; actor = actorList_getNext(&iterator)) {
        data = actor_getActorData(actor);
        if ((u16) data->unk20 && flag_getValue((u16) data->unk20)) {
            actor_mark_delete(actor);
            ovl_unloadSyscall(actor->pointerToSyscallEntry);
        }
    }
}

Actor* actor_spawn(PropId prop, s32* coords, u32 arg2, Prop* arg3)
{
	ActorData* (*temp_v0_2)(void);
	ActorData* actorData;
	temp_v0_2 = (ActorData * (*)(void))_gemarkersDll_getActorData(prop);
	if (temp_v0_2 == NULL)
	{
		return NULL;
	}
	actorData = temp_v0_2();
	return actorData->unk38_func(coords, arg2, actorData, temp_v0_2, arg3);
}

typedef struct {
    s32 unk0;
    u32 pad4_1 : 31;
    u32 unk4_0 : 1;
    s32 pad8[2];
    u32 pad10_21 : 11;
    u32 unk10_10 : 11;
    u32 pad10_0 : 10;
} Struct_80108CF4;

s32 func_80108CF4(s32 id) {
    Struct_80108CF4 *prop;
    u32 isFirst;

    prop = (Struct_80108CF4 *) _gccubesearch_findPropAndCubeByActorId(id, 0);
    isFirst = TRUE;
    while (prop != NULL && (isFirst == TRUE || prop->unk4_0 == TRUE) && prop->unk10_10) {
        isFirst = FALSE;
        prop = (Struct_80108CF4 *) _gccubesearch_findPropAndCubeByActorId(prop->unk10_10, 0);
    }
    return (isFirst == TRUE || prop == NULL || prop->unk4_0 == TRUE) ? 0 : (s32) prop;
}

typedef struct {
    s16 unk0;
    s16 unk2_11 : 5;
    s16 unk2_1 : 10;
    s16 unk2_0 : 1;
    u8 pad4[8];
    f32 unkC;
} Struct_80108DC0;

s32 func_80108CF4(s32);
void _gspropctrl_getIntegerPosition(s32, f32 *);
s32 _glsplinefind_findBySegment(s32 *, f32 *);
s32 _glsplinefind_getIndexAtIntegerPosition(s32 *);
Struct_80108DC0 *actor_newPathState(Actor *, s32);

Actor *actor_spawnWithSpline(PropId prop, s32 *coords, u32 yaw, s32 arg3, s32 arg4, Prop *arg5) {
    s32 temp;
    s32 spline;
    f32 sp38[4];
    f32 pos[3];
    Struct_80108DC0 *sp28;
    Actor *actor;

    actor = actor_spawn(prop, coords, yaw, arg5);
    if (actor != NULL) {
        temp = func_80108CF4(arg3);
        if (temp != 0) {
            _gspropctrl_getIntegerPosition(temp, sp38);
            spline = _glsplinefind_findBySegment(coords, sp38);
        } else {
            spline = _glsplinefind_getIndexAtIntegerPosition(coords);
        }
        if (spline >= 0) {
            sp28 = actor_newPathState(actor, spline);
            sp28->unk2_1 = spline;
            pos[0] = coords[0];
            pos[1] = coords[1];
            pos[2] = coords[2];
            sp28->unkC = spline_findProgressAtPosition(spline_get(spline), pos);
            actor->unk74_4 = TRUE;
        }
    }
    return actor;
}
