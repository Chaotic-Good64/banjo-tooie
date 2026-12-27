#include "common.h"

typedef struct {
    u8 pad[0x13];
    u8 hi : 7;
    u8 b : 1;
} BF_b13_0;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[0x74];
    u16 unk7C;
} Struct_baddie_Dll_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 pad4[0x16];
    u16 unk1A;
    u8 pad1C[0x8];
    u32 unk24;
} Struct_baddie_Dll_arg1;

s32 _gccubesearch_findPropsByIds(s32 *, Prop **, s32);
u32 actor_hasMarkerCollision(Actor*);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
s32 gcbound_findPointInRegion(f32 *, s32, s32);
s32 main_getFrameCountBits(s32);
void actor_updateMarkerTransform(Actor*);
u32 actor_setMarkerCollision(Actor*, s32);
s32 actor_disableCollision(Actor*);
s32 flag_setValueTrue(s32);

s32 subaddieDll_findSurfaceRegion(Actor *arg0, f32 *arg1);
void subaddieDll_offsetVerticalBounds(f32 *arg0, s32 arg1);

void subaddieDll_updateMarkerTransform(void **arg0) {
    s32 sp1C;
    void *temp_v1;

    if (!((*(s32 *)((s8 *)(*arg0) + 0x10)) & 1)) {
        sp1C = actor_hasMarkerCollision(arg0);
        temp_v1 = *arg0;
        ((BF_b13_0 *)(temp_v1))->b = 1;
        actor_updateMarkerTransform(arg0);
        actor_setMarkerCollision(arg0, sp1C);
    }
}

void subaddieDll_updateActorSurface(u8 *arg0) {
    subaddieDll_findSurfaceRegion(arg0, arg0 + 4);
}

s32 subaddieDll_findSurfaceRegion(Actor *arg0, f32 *arg1) {
    s32 value;
    s32 state;

    value = func_800CBC3C(arg1) + 1;
    arg0->unk70_25 = value;
    state = arg0->unk70_25;
    if (state == 0) {
        return 0;
    }
    value = gcbound_findPointInRegion(arg1, state - 1, 0) + 1;
    arg0->unk70_4 = value;
    return 1;
}

s32 subaddieDll_updateSurfaceRegion(Actor *arg0) {
    s32 value;

    if (arg0->unk70_25 == 0 || arg0->unk70_4 == 0) {
        return 0;
    }
    value = gcbound_findPointInRegion(arg0->position, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (value != -1) {
        arg0->unk70_4 = value + 1;
        return 1;
    }
    return 0;
}

void subaddieDll_entrypoint_4(Struct_baddie_Dll_arg0 *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk7C = 0U;
        return;
    }
    arg0->unk7C = (u16) (*(u16 *)((s8 *)(actor_getActorData()) + 0x18));
}

s32 subaddieDll_isPlayerTargetingActor(s32 *arg0, Struct_baddie_Dll_arg1 *arg1) {
    u32 temp_t8;
    u32 sp1C;

    if (((u32) arg1->unk24 >> 0x16) != 0) {
        return 0;
    }
    temp_t8 = (u32) arg1->unk1A >> 5;
    sp1C = temp_t8;
    if (character_getActionForTarget(temp_t8, *arg0, arg1) != 0xB) {
        return 0;
    }
    if (character_getFloorMarker(sp1C) != *arg0) {
        return 0;
    }
    return 1;
}

void subaddieDll_offsetVerticalBounds(f32 *arg0, s32 arg1) {
    s32 value;
    f32 delta;

    if (main_getFrameCountBits(1) != 0) {
        value = arg1;
    } else {
        value = -arg1;
    }
    delta = (f32)value;
    arg0[1] += delta;
    arg0[3] += delta;
}

s32 subaddieDll_offsetBoundsIfNotTargeted(s32 *arg0, s32 arg1) {
    if (character_getActionForTarget(character_getActiveIndex(), *arg0) != 0xB) {
        return 1;
    }
    subaddieDll_offsetVerticalBounds(arg0, arg1);
    return 0;
}

void subaddieDll_offsetActorVerticalBounds(f32 *arg0, s32 arg1)
{
    subaddieDll_offsetVerticalBounds(arg0, arg1);
}

s32 subaddieDll_disableCollision(s32 arg0) {
    s32 temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    actor_disableCollision(temp_v0);
    return temp_v0;
}

void subaddieDll_setFlagAndDisableCollision(s32 arg0, s32 arg1) {
    flag_setValueTrue(arg1);
    subaddieDll_disableCollision(arg0);
}

void subaddieDll_getPropBounds(s32 arg0, s16 *bounds) {
    s32 ids[2];
    s32 i;
    Prop *found[2];
    s32 a;
    s32 b;
    s32 pad[1];

    ids[0] = arg0;
    ids[1] = -1;
    _gccubesearch_findPropsByIds(ids, found, 2);
    for (i = 0; i < 2; i++) {
        a = ((s16 *)found[0])[i * 2];
        b = ((s16 *)found[1])[i * 2];
        bounds[i] = (a < b) ? a : b;
        bounds[i + 2] = (a > b) ? a : b;
    }
}

s32 subaddieDll_isPositionWithinBounds(Actor *arg0, s32 arg1, s32 arg2) {
    f32 position[3];
    s32 result;

    if (arg0->unk70_25 == 0) {
        return 1;
    }
    ml_vec3f_copy(position, arg0->position);
    ml_translateAngleDist(position, (f32)arg1, (f32)arg2);
    result = gcbound_findPointInRegion(position, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (result == -1) {
        return 0;
    }
    return 1;
}

void subaddieDll_setRandomBounds(Struct_baddie_Dll_arg0 *arg0, Struct_baddie_Dll_arg1 *arg1) {
    arg1->unk0 = rand_iBounded(arg0->unk0, arg0->unk4, arg0);
    arg1->unk2 = rand_iBounded(arg0->unk2, arg0->unk6, arg0);
}
