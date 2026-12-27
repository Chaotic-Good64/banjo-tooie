#include "common.h"

// Object behind D_80119540 (fields used so far).
typedef struct {
    u8 pad0[0x30];
    s32 unk30; // current index into unk3C
    s32 unk34;
    s32 unk38;
    struct { u8 unk0; u8 unk1; } unk3C[1];
} Struct_80119540;
extern Struct_80119540 *D_80119540;
extern s32 D_8011951C[];


typedef struct {
    u8 pad0[0x1A];
    u16 unk1A;
} Struct_1E7EE40_arg1;

void cadbmgr_stopCharacterSpline(s32 arg0, Struct_1E7EE40_arg1 *arg1) {
    _ncbaspline_stop(camera_getPlayerCamera(gcbound_getCamera((u32) arg1->unk1A >> 5)), arg0, arg1);
}


void func_800A5598(s32 arg0, Struct_1E7EE40_arg1 *arg1) {
    _ncbaspline_startFromTrigger(camera_getPlayerCamera(gcbound_getCamera((u32) arg1->unk1A >> 5)), arg0, arg1);
}


void cadbmgr_init(void) {
    _cadbmgrDll_init(&D_80119540, 0x7D);
}


void cadbmgr_initWithCount(s32 arg0) {
    _cadbmgrDll_init(&D_80119540, arg0);
}

void cadbmgr_free()
{
    _cadbmgrDll_free(&D_80119540);
}

void cadbmgr_reset(void)
{
  Struct_80119540 *new_var;
  if (D_80119540 != NULL)
  {
    new_var = defrag(D_80119540);
    D_80119540 = new_var;
    ;
    D_80119540->unk30 = -1;
    D_80119540->unk34 = 0;
  }
}

// The first 0x30 bytes of the object behind D_80119540.
typedef struct {
    s32 unk0[8];
    s16 unk20[8];
} Struct_80119540_head;

void heap_freeHandle(s16);

void cadbmgr_resetNodes(void) {
    s32 i;
    s32 j;

    if (D_80119540 != NULL) {
        for (i = 1; i != 9; i++) {
            if (((Struct_80119540_head *)D_80119540)->unk20[i - 1] != 0) {
                heap_freeHandle(((Struct_80119540_head *)D_80119540)->unk20[i - 1]);
                ((Struct_80119540_head *)D_80119540)->unk20[i - 1] = 0;
                ((Struct_80119540_head *)D_80119540)->unk0[i - 1] = 0;
            }
        }
        for (j = 0; j <= D_80119540->unk38; j++) {
            D_80119540->unk3C[j].unk0 = 0;
            D_80119540->unk3C[j].unk1 = 0xFF;
        }
        D_80119540->unk30 = -1;
        D_80119540->unk34 = 0;
    }
}

void* heap_getHandlePointer(s16);

s32 cadbmgr_getNodeData(s32 arg0, s32 arg1) {
    int ret = arg1 * D_8011951C[arg0] + (s32)heap_getHandlePointer(((s16 *)D_80119540)[arg0 + 0xF]);

    return ret;
}

s32 cadbmgr_getNodeSize(s32 i) {
    return D_8011951C[i];
}


s32 cadbmgr_setCurrentNode(s32 arg0) {
    D_80119540->unk30 = arg0;
    D_80119540->unk34 = cadbmgr_getNodeData(D_80119540->unk3C[arg0].unk0, D_80119540->unk3C[arg0].unk1);
    return D_80119540->unk34;
}

s32 cadbmgr_getNodeType(s32 i) {
    return D_80119540->unk3C[i].unk0;
}

s32 cadbmgr_getCurrentNodeData(void) {
    return D_80119540->unk34;
}

u8 cadbmgr_getCurrentNodeType(void) {
    return D_80119540->unk3C[D_80119540->unk30].unk0;
}

s32 cadbmgr_getCurrentNodeIndex(void) {
    return D_80119540->unk30;
}

void cadbmgr_addNode(s32 arg0, s32 arg1) {
    if ((arg1 != D_80119540->unk3C[arg0].unk0) && (arg1 != 0)) {
        _cadbmgrDll_addNode(D_80119540, arg1, arg0);
    }
}

s32 cadbmgr_getNodeCount(void) {
    return D_80119540->unk38 + 1;
}

s32 cadbmgr_hasNode(s32 arg0) {
    return cadbmgr_getNodeType(arg0) != 0;
}
