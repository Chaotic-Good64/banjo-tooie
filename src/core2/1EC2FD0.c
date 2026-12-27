#include "core2/1EC2FD0.h"

typedef struct {
    s16 position[3];
    u16 kind : 9;
    u16 subtype : 6;
    u16 flag : 1;
    u16 id;
    u8 unkA;
    u8 unkB;
    u32 rotation;
    u8 pad10[2];
    u8 pad12 : 6;
    u8 flag12_1 : 1;
    u8 flag12_0 : 1;
    u8 flag13_7 : 1;
    u8 flag13_6 : 1;
    u8 flag13_5 : 1;
    u8 flag13_4 : 1;
    u8 flag13_2 : 2;
    u8 flag13_0 : 2;
} PropState;


extern s32 D_80132DB0;
extern s32 D_80132DB4;
typedef struct {
    u8 pad0[0xB];
    u8 unkB_7 : 1;
    u8 unkB_6 : 1;
    u8 unkB_5 : 1;
    u8 unkB_4 : 1;
    u8 unkB_3 : 1;
    u8 unkB_2 : 1;
    u8 unkB_1 : 1;
    u8 unkB_0 : 1;
} Struct_800E9804;
Struct_800E9804 *func_800E9804();
s32 fla_new(s32, s32);
void fla_freePool(s32);
void func_800EA390();
void actor_initDrawLists();
void func_800EA398();
void actor_freeDrawLists();
void fla_reset();
void cube_removeNodeProp(s32, s32);
void *fla_alloc(s32 *, s32);

void cube_clearPlatformRiders()
{
    map_clearPlatformRiders();
    func_800EBB6C();
}

void func_800E9708()
{
    func_800EA370();
}

void cube_initPropPools(void) {
    func_800EA390();
    actor_initDrawLists();
    D_80132DB0 = fla_new(0x14, 0xA);
    D_80132DB4 = fla_new(0xC, 0xA);
}

void map_freeWorldResources(void) {
    func_800EA398();
    actor_freeDrawLists();
    fla_freePool(D_80132DB0);
    D_80132DB0 = 0;
    fla_freePool(D_80132DB4);
    D_80132DB4 = 0;
}

void map_updatePlatformRiders(void)
{
	if (map_getUpdateState() != 1)
	{
		map_savePlatformRiderOffsets();
		func_800A5CFC();
		map_moveRidersWithPlatforms();
	}
}

void cube_relinkProps(void);
void cube_relinkActorProps(void *);

Struct_800E9804 *func_800E9804(arg0) u8 *arg0; {
    Struct_800E9804 *sp24;
    s32 sp20;
    s32 sp1C;

    sp20 = D_80132DB4;
    sp1C = *(s16 *)(arg0 + 4);
    sp24 = (Struct_800E9804 *) fla_alloc(&D_80132DB4, (s32)(arg0 + 4));
    sp24->unkB_0 = FALSE;
    if (sp20 != D_80132DB4) {
        cube_relinkProps();
    } else if (sp1C != *(s16 *)(arg0 + 4)) {
        cube_relinkActorProps(arg0);
    }
    return sp24;
}

void *cube_allocNodeProp(s32 arg0) {
    return fla_alloc(&D_80132DB0, arg0);
}

typedef struct {
    u8 pad0[3];
    u8 pad3_7 : 6;
    u8 isMirrored : 1;
    u8 pad3_0 : 1;
    u8 pad4[6];
    u16 frame : 5;
    u16 unk8_10 : 5;
    u16 unk8_5 : 1;
    u16 isNotFeatherEggOrNote : 1;
    u16 unk8_3 : 1;
    u16 isCollisionResolved : 1;
    u16 isModelProp : 1;
    u16 isActorProp : 1;
} SpriteProp_800E98C0;

SpriteProp_800E98C0 *cube_addSpriteProp(void) {
    SpriteProp_800E98C0 *sp1C;

    sp1C = (SpriteProp_800E98C0 *) func_800E9804();
    sp1C->isActorProp = FALSE;
    sp1C->isModelProp = FALSE;
    sp1C->frame = 0;
    sp1C->isMirrored = FALSE;
    sp1C->unk8_10 = rand_f() * 32.0f;
    sp1C->unk8_3 = FALSE;
    sp1C->isCollisionResolved = FALSE;
    sp1C->isNotFeatherEggOrNote = TRUE;
    return sp1C;
}

void cube_initActorMarkerFlags(void) {
    Struct_800E9804 *e = func_800E9804();

    e->unkB_0 = TRUE;
    e->unkB_3 = FALSE;
    e->unkB_2 = FALSE;
    e->unkB_4 = TRUE;
}

void cube_addNodeProp(s32 arg0) {
    PropState *prop = cube_allocNodeProp(arg0);
    prop->unkB = 0;
    prop->unkA = 0;
    prop->id = 0;
    prop->rotation = 0;
    prop->kind = 50;
    prop->subtype = 0;
    prop->flag = 0;
    prop->flag12_1 = 0;
    prop->flag12_0 = 1;
    prop->flag13_7 = 0;
    prop->flag13_6 = 0;
    prop->flag13_5 = 0;
    prop->flag13_4 = 0;
    prop->flag13_2 = 0;
    prop->flag13_0 = 0;
}

typedef struct {
    u8 pad0[8];
    u32 pad8 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Struct_800E9AC0;
s32 cube_getProps(s32);
void fla_remove(s32 *, s32, s32);

s32 cube_removeProp(s32 arg0, ActorMarker_2 *arg1) {
    s32 sp24;
    s32 idx;
    s32 sp1C;
    s32 sp18;

    sp24 = ((Struct_800E9AC0 *)arg1)->unk8_1;
    idx = ((s32)arg1 - cube_getProps(arg0)) / 12;
    sp1C = D_80132DB4;
    sp18 = *(s16 *)((u8 *)arg0 + 4);
    fla_remove(&D_80132DB4, arg0 + 4, idx);
    if (sp1C != D_80132DB4) {
        cube_relinkProps();
    } else if (sp18 + 1 != *(s16 *)((u8 *)arg0 + 4)) {
        cube_relinkActorProps((void *)arg0);
    }
    return sp24;
}

u8 *cube_getId();
u8 func_800E9DD4();

void cube_removeNodeProp(s32 arg0, s32 arg1) {
    s32 idx;

    idx = (arg1 - (s32) cube_getNodeProps((s16 *) arg0)) / 20;
    if (idx < func_800E9DD4(arg0)) {
        (*cube_getId(arg0))--;
    }
    fla_remove(&D_80132DB0, arg0, idx);
}

Prop *cube_getNodeProp(s16 *list, s32 i) {
    if (i < 0 || i >= list[1]) {
        return NULL;
    }
    return (Prop *)((u8 *)cube_getNodeProps(list) + i * 0x14);
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Struct_800E9C44;
u8 *cube_getId();
void fla_free(s32 *, s32);
Struct_800E9C44 *cube_getPropsEnd(s32);

void cube_clearProps(s32 arg0) {
    Struct_800E9C44 *p;
    Struct_800E9C44 *end;

    if (cube_getProps(arg0) != 0) {
        p = (Struct_800E9C44 *) cube_getProps(arg0);
        end = cube_getPropsEnd(arg0);
        for (; p < end; p++) {
            if (p->unk8 & 1) {
                actorMarker_free((ActorMarker *) p->unk0);
            }
        }
        fla_free(&D_80132DB4, arg0 + 4);
    }
    fla_free(&D_80132DB0, arg0);
    *cube_getId(arg0) = 0;
}

void cube_relinkActorProps(void *arg0) {
    Struct_800E9C44 *p;
    Struct_800E9C44 *end;

    if (*(s16 *)((u8 *)arg0 + 6) != 0) {
        p = (Struct_800E9C44 *) cube_getProps((s32) arg0);
        end = cube_getPropsEnd((s32) arg0);
        for (; p < end; p++) {
            if ((p->unk8 & 1) == 1) {
                *(Struct_800E9C44 **) p->unk0 = p;
            }
        }
    }
}


Prop *cube_getNodeProps(s16 *arg0) {
    return fla_getAllocation(D_80132DB0, arg0);
}

u32 cube_getNodePropsEnd(s16 *list) {
    return list[1] * 0x14 + (u32)cube_getNodeProps(list);
}

s32 cube_getNodePropCount(s16 *arg0) {
    return arg0[1];
}

s16 cube_getPropCount(s16 *arg0) {
    return arg0[3];
}

u8 *cube_getId();                                /* extern */

u8 func_800E9DD4(void) {
    return *cube_getId();
}

void cube_defragPropPools(void) {
    s32 temp_v0;

    D_80132DB0 = defrag(D_80132DB0);
    temp_v0 = defrag(D_80132DB4);
    if (temp_v0 != D_80132DB4) {
        D_80132DB4 = temp_v0;
        cube_relinkProps();
    }
}

void cube_reset(s32 arg0, s32 arg1) {
    fla_reset(arg0 + 4);
    fla_reset(arg0);
    *cube_getId(arg0) = 0;
}

s32 cube_getProps(s32 arg0) {
    return fla_getAllocation(D_80132DB4, arg0 + 4, arg0);
}

Struct_800E9C44 *cube_getPropsEnd(s32 arg0) {
    return *(s16 *)(arg0 + 6) + (Struct_800E9C44 *) cube_getProps(arg0);
}

void cube_removeNodePropById(s32 arg0) {
    s32 temp_v0;
    s32 sp18;

    temp_v0 = _gccubesearch_findPropAndCubeByActorId(arg0, &sp18);
    if (temp_v0 != 0) {
        cube_removeNodeProp(sp18, temp_v0);
    }
}
