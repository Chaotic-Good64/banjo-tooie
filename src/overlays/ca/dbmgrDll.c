#include "common.h"

typedef struct {
    u8 unk0;
    u8 unk1;
} Struct_cadbmgrDll_Entry;

typedef struct {
    s32 unk0[8];
    s16 unk20[8];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    Struct_cadbmgrDll_Entry unk3C[1];
} Struct_cadbmgrDll;

typedef struct {
    f32 position[3];
} Struct_cadbmgrDll_Position;

s32 _cadbfunc_setFlag(s32, s32);
void _cadbfunc_setPosition(f32 *);
void _cadbfunc_setRotation(f32 *);
void _cadbfunc_setFocusTarget(f32 *);
void _cadbfunc_setSpringStrength(f32, f32);
void _cadbfunc_entrypoint_9(f32, f32);
void _cadbfunc_setSpeed(f32);
void _cadbfunc_setFov(f32);
void _cadbfunc_setZoom(f32);
void _cadbfunc_setNextNode(s16);
void _cadbfunc_setMinDistance(f32);
void _cadbfunc_setMaxDistance(f32);
void _cadbfunc_entrypoint_23(s32);
void _cadbfunc_entrypoint_25(s32);
void _cadbfunc_entrypoint_27(s32);
void _cadbfunc_setFlags(s32);
void _cadbfunc_entrypoint_33(f32);
s32 _cadbfunc_setCameraDistance(s32);
void *heap_alloc(s32);
void cadbmgr_resetNodes(void);
s32 cadbmgr_getNodeType(s32);
s32 cadbmgr_setCurrentNode(s32);
void camera_getCoords(f32[3]);
void coords_setTargetRotation(f32 *);
s32 cadbmgr_getNodeSize(s32);
s16 heap_allocHandle(s32, s32);
void* heap_reallocHandle(s16, s32);
void heap_freeHandle(s16);
s32 heap_getHandlePointer(s16);
s32 rare_memcpy(s32, s32, s32);

void cadbmgrDll_setNodeDefaults(s32 arg0);
s32 cadbmgrDll_resizeTypeArray(Struct_cadbmgrDll *arg0, s32 arg1, s32 arg2);
s32 cadbmgrDll_findInsertSlot(s32 *arg0, s32 arg1, s32 arg2);
void cadbmgrDll_shiftNodesUp(s32 arg0, s32 arg1, s32 arg2);
s32 cadbmgrDll_copyNode(s32 arg0, s32 arg1, s32 arg2, s32 arg3);

Struct_cadbmgrDll_Position D_80800630_cadbmgrDll = { { 0.0f, 0.0f, 0.0f } };

void cadbmgrDll_init(Struct_cadbmgrDll **arg0, s32 arg1) {
    s32 i;

    *arg0 = heap_alloc(arg1 * 2 + 0x40);
    for (i = 1; i < 9; i++) {
        (*arg0)->unk20[i - 1] = 0;
        (*arg0)->unk0[i - 1] = 0;
    }
    (*arg0)->unk38 = arg1;
    cadbmgr_resetNodes();
}

void cadbmgrDll_free(s32 *arg0) {
    cadbmgr_resetNodes();
    heap_free(*arg0);
    *arg0 = 0;
}

void cadbmgrDll_setNodeDefaults(s32 arg0) {
    Struct_cadbmgrDll_Position position = D_80800630_cadbmgrDll;
    s32 mode;

    mode = cadbmgr_getNodeType(arg0);
    cadbmgr_setCurrentNode(arg0);
    switch (mode) {
        case 1:
        case 2:
        case 3:
        case 5:
            camera_getCoords(position.position);
            _cadbfunc_setPosition(position.position);
            coords_setTargetRotation(position.position);
            _cadbfunc_setRotation(position.position);
            break;
        default:
            _cadbfunc_setPosition(position.position);
            _cadbfunc_setRotation(position.position);
            break;
    }
    _cadbfunc_setFocusTarget(position.position);
    _cadbfunc_setSpringStrength(1.75f, 3.75f);
    _cadbfunc_entrypoint_9(2.75f, 12.0f);
    _cadbfunc_setSpeed(150.0f);
    _cadbfunc_setFov(40.0f);
    _cadbfunc_setZoom(1.0f);
    _cadbfunc_setNextNode(-1);
    _cadbfunc_setMinDistance(1000.0f);
    _cadbfunc_setMaxDistance(1000.0f);
    _cadbfunc_entrypoint_25(0);
    _cadbfunc_entrypoint_27(0);
    _cadbfunc_entrypoint_23(0);
    _cadbfunc_setFlags(0);
    _cadbfunc_entrypoint_33(0.0f);
    _cadbfunc_setCameraDistance(0);
    switch (mode) {
        case 4:
            _cadbfunc_entrypoint_27(0);
            _cadbfunc_entrypoint_23(10);
            break;
        case 1:
            _cadbfunc_setFlag(2, 1);
            break;
        case 7:
            _cadbfunc_entrypoint_25(1);
            break;
    }
}

s32 cadbmgrDll_addNode(Struct_cadbmgrDll *arg0, s32 arg1, s32 arg2) {
    s32 slot;
    s32 i;

    if (arg0->unk3C[arg2].unk0 != 0) {
        return 0;
    }
    slot = cadbmgrDll_findInsertSlot((s32 *)arg0, arg1, arg2);
    for (i = 0; i < arg0->unk38; i++) {
        if (arg0->unk3C[i].unk0 == arg1 && arg0->unk3C[i].unk1 >= slot) {
            arg0->unk3C[i].unk1++;
        }
    }
    arg0->unk3C[arg2].unk0 = arg1;
    arg0->unk3C[arg2].unk1 = slot;
    cadbmgrDll_resizeTypeArray(arg0, arg1, arg0->unk0[arg1 - 1] + 1);
    if (slot < arg0->unk0[arg1 - 1] - 1) {
        cadbmgrDll_shiftNodesUp((s32)arg0, arg1, slot);
    }
    cadbmgrDll_setNodeDefaults(arg2);
    return 1;
}

s32 cadbmgrDll_resizeTypeArray(Struct_cadbmgrDll *arg0, s32 arg1, s32 arg2) {
    if (arg2 != 0) {
        if (arg0->unk0[arg1 - 1] != 0) {
            heap_reallocHandle(arg0->unk20[arg1 - 1], cadbmgr_getNodeSize(arg1) * arg2);
        } else {
            arg0->unk20[arg1 - 1] = heap_allocHandle(0, cadbmgr_getNodeSize(arg1));
        }
    } else {
        if (arg0->unk0[arg1 - 1] != 0) {
            heap_freeHandle(arg0->unk20[arg1 - 1]);
            arg0->unk20[arg1 - 1] = 0;
        }
    }
    arg0->unk0[arg1 - 1] = arg2;
    arg0->unk30 = -1;
    arg0->unk34 = 0;
    return 1;
}

s32 cadbmgrDll_findInsertSlot(s32 *arg0, s32 arg1, s32 arg2) {
    s32 i = arg0[14] - 1;
    s32 best = arg0[arg1 - 1];
    for (; i >= 0; i--) {
        u8 *entry = (u8 *)arg0 + i * 2;
        if (*(u8 *)(entry + 0x3C) == arg1 && arg2 < i && best >= *(u8 *)(entry + 0x3D)) best = *(u8 *)(entry + 0x3D);
    }
    return best;
}

void cadbmgrDll_shiftNodesUp(s32 arg0, s32 arg1, s32 arg2)
{
  s32 temp_s1;
  s32 var_s0;
  var_s0 = (*((s32 *) (((s8 *) ((arg0 ^ 0) + ((arg1 * 2) * 2))) + (-4)))) - 1;
  if (arg2 < var_s0)
  {
    do
    {
      temp_s1 = var_s0 - (1 & 0xFFFFFFFFFFFFFFFFu);
      cadbmgrDll_copyNode(arg0, arg1, temp_s1, var_s0);
      var_s0 = temp_s1;
    }
    while (arg2 < temp_s1);
  }
}

s32 cadbmgrDll_copyNode(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u32 sp1C;
    s32 temp_v0;
    sp1C = cadbmgr_getNodeSize(arg1);
    temp_v0 = heap_getHandlePointer(*(s16 *)((s8 *)(arg0 + ((arg1 * 2) & 0xFFFFFFFFu)) + 0x1E));
    return rare_memcpy(temp_v0 + arg3 * sp1C, temp_v0 + arg2 * sp1C, sp1C);
}
