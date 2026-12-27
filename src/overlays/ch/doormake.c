#include "common.h"
#include "gameflags.h"
int chdoormake_isOpenConditionMet(Actor *);
s32 actor_disableMarkerCollision(Actor *);
s32 actor_enableMarkerCollision(Actor *);
typedef struct {
    u8 pad0[0x65];
    u8 pad65 : 7;
    u8 unk65_0 : 1;
    u8 pad66[0xC];
    u16 unk72_10 : 6;
    u16 unk72_0 : 10;
} Struct_chdoormake_actor;

typedef struct {
    s16 unk0;
    u8 unk2;
    u8 unk3;
    u16 unk4_15 : 1;
    u16 unk4_0 : 15;
    u8 pad6[2];
} Struct_chdoormake_entry;
typedef struct {
    u32 flags;
    s16 openFlag;
    u8 pad6[2];
    u8 unk8_2 : 6;
    u8 unk8_0 : 2;
    u8 pad9;
    u16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[0xE];
    Struct_chdoormake_entry entries[2];
    u8 pad2E[0x1A];
} Struct_chdoormake_mem;
u8 *actor_resizeAdditionalMem(Actor *, u32, u32);
s32 func_80103110(Actor *, u32);

typedef struct { s16 unk0[3]; } Struct_chdoormake_9A0;

typedef struct { s16 unk0[5]; } Struct_chdoormake_A0C;

Struct_chdoormake_9A0 D_808009A0_chdoormake[18] = {
    { { 0, 0, 0 } },
    { { 0, 0, 0 } },
    { { 0x4C0, 0x4650, 256 } },
    { { 0x507, 0x55F0, 256 } },
    { { 0x528, 0x55F0, 192 } },
    { { 0x4AD, 0x55F0, 256 } },
    { { 0x5B0, 0x55F0, 307 } },
    { { 0x4A9, 0x55F0, 128 } },
    { { 0x5B9, 0x7D00, 204 } },
    { { 0x638, 0x3A98, 230 } },
    { { 0x4AD, 0x55F0, 256 } },
    { { 0, 0x55F0, 0 } },
    { { 0x672, 0x55F0, 204 } },
    { { 0x4AD, 0x55F0, 256 } },
    { { 0x695, 0x7D00, 256 } },
    { { 0x695, 0x7D00, 204 } },
    { { 0x5B9, 0x7D00, 256 } },
    { { 0x5B9, 0x7D00, 256 } },
};

Struct_chdoormake_A0C D_80800A0C_chdoormake[18] = {
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4AB, 0x55F0, 230 } },
    { { 1, 1, 0x4C7, 0x4650, 256 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4C7, 0x4650, 256 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4C7, 0x4650, 256 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 0, 0, 0, 0 } },
    { { 1, 0, 0x52B, 0x55F0, 256 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4AF, 0x55F0, 179 } },
    { { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4C7, 0x55F0, 256 } },
    { { 1, 1, 0x4C7, 0x55F0, 256 } },
};

Struct_chdoormake_A0C D_80800AC0_chdoormake[18] = {
    { { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4C7, 0x55F0, 256 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4C7, 0x55F0, 256 } },
    { { 0, 0, 0, 0, 0 } },
    { { 0, 0, 0, 0, 0 } },
    { { 0, 1, 0x4CC, 0x4650, 204 } },
    { { 0, 1, 0x4C7, 0x55F0, 204 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4C7, 0x55F0, 256 } },
    { { 0, 0, 0, 0, 0 } },
    { { 1, 1, 0x4C7, 0x55F0, 256 } },
    { { 1, 1, 0x4CC, 0x4650, 204 } },
    { { 1, 1, 0x696, 0x7D00, 256 } },
    { { 1, 1, 0x4CC, 0x7D00, 204 } },
    { { 1, 1, 0x4C7, 0x55F0, 256 } },
    { { 0, 0, 0, 0, 0 } },
};

Struct_chdoormake_mem *chdoormake_initMotion(Actor *this, s32 kind, s32 flags, s32 openFlag) {
    Struct_chdoormake_mem *mem;
    s32 i;

    mem = (Struct_chdoormake_mem *)actor_resizeAdditionalMem(this, 0, sizeof(Struct_chdoormake_mem));
    mem->unk8_2 = kind;
    mem->flags = flags;
    mem->openFlag = openFlag;
    mem->unkA = 0x200;
    mem->unkC = 0;
    mem->unkE = 0;
    for (i = 0; i < 2; i++) {
        mem->entries[i].unk4_15 = 0;
        mem->entries[i].unk2 = 0;
    }
    if (flags & 4) {
        func_80103110(this, 1);
    }
    return mem;
}

typedef struct { u32 flags; } DoorMakeAdditional;

void chdoormake_updateDoorState(Actor *arg0) {
    DoorMakeAdditional *mem;
    Struct_chdoormake_actor *actor;

    actor = (Struct_chdoormake_actor *)arg0;
    mem = (DoorMakeAdditional *)actor_getAdditionalMem(arg0, 0);
    switch (actor->unk72_10) {
    case 4:
        if (mem->flags & 0x800) {
            actor_disableMarkerCollision(arg0);
        }
        if (mem->flags & 0x2000) {
            actor->unk65_0 = 0;
        }
        break;
    case 1:
        if (mem->flags & 0x800) {
            actor_enableMarkerCollision(arg0);
        }
        if (mem->flags & 0x2000) {
            actor->unk65_0 = 1;
        }
        break;
    }
}

f32 ml_normalizeAngle_f(f32);

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
} Struct_chdoormake_0;

s32 chdoormake_openAlongYaw(Actor *this, f32 arg1, s32 arg2, s32 arg3) {
    Struct_chdoormake_0 *mem;

    mem = (Struct_chdoormake_0 *)chdoormake_initMotion(this, 1, arg2, arg3);
    mem->unk10 = ml_normalizeAngle_f(this->rotation[1] + arg1);
    mem->unk12 = this->rotation[1];
    if (chdoormake_isOpenConditionMet(this) || (((Struct_chdoormake_actor *)this)->unk72_10 == 4)) {
        if (arg2 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        this->rotation[1] = mem->unk10;
        func_80101FDC(this, 4);
        chdoormake_updateDoorState(this);
        return 2;
    }
    chdoormake_updateDoorState(this);
    return 1;
}

s32 chdoormake_openAlongPitch(Actor *this, f32 arg1, s32 arg2, s32 arg3) {
    Struct_chdoormake_0 *mem;

    mem = (Struct_chdoormake_0 *)chdoormake_initMotion(this, 3, arg2, arg3);
    mem->unk10 = ml_normalizeAngle_f(this->rotation[0] + arg1);
    mem->unk12 = this->rotation[0];
    if (chdoormake_isOpenConditionMet(this) || (((Struct_chdoormake_actor *)this)->unk72_10 == 4)) {
        if (arg2 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        this->rotation[0] = mem->unk10;
        func_80101FDC(this, 4);
        chdoormake_updateDoorState(this);
        return 2;
    }
    chdoormake_updateDoorState(this);
    return 1;
}

void ml_vec3f_to_vec3s(s16 dst[3], f32 src[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
f32 actor_getModelRadius(Actor*);
void actor_updateMarkerTransform(Actor*);

typedef struct {
    u8 pad0[0x10];
    s16 unk10[3];
    s16 unk16[3];
    s16 unk1C;
} Struct_chdoormake_2;

s32 chdoormake_moveToOffset(Actor *actor, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    Struct_chdoormake_2 *mem;
    f32 sp28[3];
    f32 distance;

    mem = (Struct_chdoormake_2 *)chdoormake_initMotion(actor, 4, arg4, arg5);
    ml_vec3f_to_vec3s(mem->unk10, actor->position);
    ml_vec3f_copy(sp28, actor->position);
    ml_translateAngleDist_3D(sp28, arg2, arg1, arg3);
    ml_vec3f_to_vec3s(mem->unk16, sp28);
    distance = ml_vec3f_distance(actor->position, sp28);
    mem->unk1C = (distance / (actor_getModelRadius(actor) * 6.2831855f)) * -360.0f * 256.0f;
    if (chdoormake_isOpenConditionMet(actor) || (actor->unk70_10 == 4)) {
        if (arg4 & 1) {
            actor_mark_delete(actor);
            return 0;
        }
        ml_vec3f_copy(actor->position, sp28);
        actor->rotation[2] = mem->unk1C / 256.0f;
        func_80101FDC(actor, 4);
        actor_updateMarkerTransform(actor);
        chdoormake_updateDoorState(actor);
        return 2;
    }
    chdoormake_updateDoorState(actor);
    return 1;
}

void ml_vec3f_to_vec3s(s16 *, f32 *);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void actor_updateMarkerTransform(Actor *);

s32 chdoormake_openToOffset(Actor *this, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    u8 *mem;
    f32 sp28[3];

    mem = (u8 *)chdoormake_initMotion(this, 2, arg4, arg5);
    ml_vec3f_to_vec3s((s16 *)(mem + 0x10), this->position);
    ml_vec3f_copy(sp28, this->position);
    ml_translateAngleDist_3D(sp28, arg2, arg1, arg3);
    ml_vec3f_to_vec3s((s16 *)(mem + 0x16), sp28);
    if (chdoormake_isOpenConditionMet(this) || (((Struct_chdoormake_actor *)this)->unk72_10 == 4)) {
        if (arg4 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        ml_vec3f_copy(this->position, sp28);
        func_80101FDC(this, 4);
        actor_updateMarkerTransform(this);
        chdoormake_updateDoorState(this);
        return 2;
    }
    chdoormake_updateDoorState(this);
    return 1;
}

s32 chdoormake_openByFlag(Actor *this, s32 arg1, s32 arg2) {
    chdoormake_initMotion(this, 5, arg1, arg2);
    if (chdoormake_isOpenConditionMet(this) || (((Struct_chdoormake_actor *)this)->unk72_10 == 4)) {
        if (arg1 & 1) {
            actor_mark_delete(this);
            return 0;
        }
        _subaddiefade_setAlpha(this, 0);
        func_80101FDC(this, 4);
        chdoormake_updateDoorState(this);
        return 2;
    }
    chdoormake_updateDoorState(this);
    return 1;
}

void chdoormake_setMotionSpeed(s32 arg0, f32 arg1) {
    (*(s16 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0xA)) = (s16) (s32) (256.0f * arg1);
}

void chdoormake_entrypoint_6(s32 arg0, f32 arg1) {
    (*(s16 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0xC)) = (s16) (s32) (256.0f * arg1);
}

void chdoormake_entrypoint_7(s32 arg0, f32 arg1) {
    (*(s16 *)((s8 *)(actor_getAdditionalMem(arg0, 0)) + 0xE)) = (s16) (s32) (256.0f * arg1);
}

typedef struct {
    u8 pad0[0x2E];
    Struct_chdoormake_9A0 unk2E;
    Struct_chdoormake_A0C unk34;
    Struct_chdoormake_A0C unk3E;
} Struct_chdoormake_8;

void rare_memcpy(void* dst, void* src, int length);

void chdoormake_setPreset(Actor *actor, s32 arg1) {
    Struct_chdoormake_8 *mem = (Struct_chdoormake_8 *)actor_getAdditionalMem(actor, 0);

    rare_memcpy(&mem->unk2E, &D_808009A0_chdoormake[arg1], sizeof(Struct_chdoormake_9A0));
    rare_memcpy(&mem->unk34, &D_80800A0C_chdoormake[arg1], sizeof(Struct_chdoormake_A0C));
    rare_memcpy(&mem->unk3E, &D_80800AC0_chdoormake[arg1], sizeof(Struct_chdoormake_A0C));
}

void chdoormake_entrypoint_9(Actor *this, s32 index, u16 arg2, s32 arg3) {
    Struct_chdoormake_mem *mem = (Struct_chdoormake_mem *)actor_getAdditionalMem(this, 0);

    mem->entries[index].unk3 = arg2;
    mem->entries[index].unk0 = arg3;
    mem->entries[index].unk4_15 = 1;
    mem->entries[index].unk4_0 = 0;
}

void chdoormake_setEntryValue(Actor *this, s32 arg1, s32 arg2) {
    ((Struct_chdoormake_mem *)actor_getAdditionalMem(this, 0))->entries[arg1].unk4_0 = arg2;
}

void chdoormake_entrypoint_11(s32 arg0, s32 arg1, f32 arg2) {
    (*(s16 *)((s8 *)((actor_getAdditionalMem(arg0, 0) + (arg1 * 8))) + 0x24)) = (s16) (s32) (256.0f * arg2);
}

int chdoormake_isOpenConditionMet(Actor *this) {
    Struct_chdoormake_mem *mem = (Struct_chdoormake_mem *)actor_getAdditionalMem(this, 0);

    if (mem->openFlag == -1) {
        return 0;
    }
    if (mem->flags & 0x10) {
        return !flag_getValue(mem->openFlag);
    }
    return flag_getValue(mem->openFlag) && flag_getValue(FLAG3_9CC_UNK);
}

void chdoormake_entrypoint_12(Actor *arg0, s32 arg1, u16 arg2) {
    (*(s8 *)((s8 *)((actor_getAdditionalMem(arg0, 0) + (arg1 * 8))) + 0x20)) = (s8) arg2;
}
