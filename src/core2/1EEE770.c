#include "common.h"

typedef struct { u8 pad0[0xC]; u8 unkC; } Struct_801150F0;

typedef struct {
    u8 unk0;
    u8 unk1[3];
    u8 unk4;
} Struct_1EEE770_color;

typedef struct {
    u8 pad0[4];
    s32 unk4;
    f32 unk8;
    u8 unkC;
    u8 unkD;
    u8 unkE;
} Struct_80114FA4;

extern Struct_1EEE770_color D_80124A50[];

s32 camera_getMapColorIndex(s32 map) {
    Struct_1EEE770_color *entry;
    for (entry = D_80124A50; entry->unk0; entry++) {
        if (map == entry->unk0) { return entry - D_80124A50; }
    }
    return entry - D_80124A50;
}

f32 func_80013970(f32);
s32 gcbound_getViewport(s32);
s32 camera_addViewOffset(s32, f32, f32);
s32 map_hasSectionFlag(s32);
s32 camera_getPlayerCamera(s32);
s32 func_80110840(s32);

void camera_updateFloorEffect(u8 *arg0, s32 arg1)
{
  f32 new_var;
  f32 sp28;
  f32 sp24;
  sp24 = (new_var = func_80013970(*((f32 *) (((s8 *) arg0) + 0x10)))) * 1.5f;
  sp28 = func_80013970((*((f32 *) (((s8 *) arg0) + 0x10))) * 1.5f) * 1.5f;
  if (map_hasSectionFlag(0x20) == 0)
  {
    camera_addViewOffset(gcbound_getViewport(func_80110840(camera_getPlayerCamera(*((s32 *) (0 + ((s8 *) arg0)))))), sp24, sp28);
    *((s8 *) (((s8 *) arg0) + 0xD)) = 1;
    *((f32 *) (((s8 *) arg0) + 0x10)) = (f32) ((*((f32 *) (((s8 *) arg0) + 0x10))) + 2.0f);
  }
}

void graphics_drawViewportColorOverlay(GraphicsBuffers *, s32, s32[3]);

void camera_drawFloorEffect(GraphicsBuffers *arg0, Struct_80114FA4 *arg1) {
    f32 scale;
    f32 tint;
    s32 i;
    s32 color[3];
    f32 alpha;

    if (arg1->unkC && arg1->unkE) {
        scale = arg1->unk8 > 3000.0f ? 1.0f : arg1->unk8 * 0.0003333333298f;
        tint = scale * 0.4f;
        for (i = 0; i < 3; i++) {
            color[i] = (u32)D_80124A50[arg1->unk4].unk1[i] + -D_80124A50[arg1->unk4].unk1[i] * tint;
        }
        alpha = (u32)D_80124A50[arg1->unk4].unk4;
        graphics_drawViewportColorOverlay(arg0, alpha * scale + alpha, color);
    }
}

u8 camera_getFloorFogIndex(Struct_801150F0 *arg0) {
    return arg0->unkC;
}

void camera_freeFloorState(void* arg0) 
{
    heap_free(arg0);
}
extern s16 D_80124A58[];

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[4];
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 padF;
    f32 unk10;
} Struct_80115118_obj;

Struct_80115118_obj *camera_newFloorState(s32 arg0)
{
    Struct_80115118_obj *result = heap_alloc(0x14);
    s16 map;
    s16 *sentinel;
    s16 *entry;

    result->unk0 = arg0;
    result->unk4 = camera_getMapColorIndex(map_getCurrent());
    result->unkC = 0;
    result->unkD = 0;
    result->unkE = 1;
    result->unk10 = 0.0f;
    map = map_getCurrent();
    sentinel = D_80124A58;
    entry = D_80124A58;
    if (*sentinel != 0) {
        do {
            if (map == *entry) {
                result->unkE = 0;
                break;
            }
            entry++;
        } while (*entry != 0);
    }
    return result;
}

typedef struct {
    s32 *unk0;
    u8 pad4[4];
    f32 unk8;
    u8 unkC;
} Struct_801151C4;

typedef struct {
    u8 pad0[8];
    u32 unk8;
} Struct_801151C4_floor;

s32 camera_getPointer(s32 *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_copy_reversed(f32[3], f32[3]);
s32 mapModel_checkCollision(f32[3], f32 *);
s32 mapModel_checkFloorCollision(f32[3], f32[3], f32[3], s32);

void camera_updateFloorState(Struct_801151C4 *arg0) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;
    Struct_801151C4_floor *floor;
    f32 *sp28;
    s32 on_floor;

    sp28 = (f32 *)camera_getPointer(arg0->unk0);
    ml_vec3f_copy_reversed(sp28, sp40);
    if (!mapModel_checkCollision(sp40, &sp30)) {
        ml_vec3f_assign_value(sp34, sp40[0], sp40[1] + 10000.0f, sp40[2]);
        floor = (Struct_801151C4_floor *)mapModel_checkFloorCollision(sp40, sp34, sp4C, 0x1F00);
        if (floor) {
            on_floor = (floor->unk8 & 0x20000) ? TRUE : FALSE;
            arg0->unkC = on_floor;
        } else {
            arg0->unkC = FALSE;
        }
    } else {
        sp34[0] = sp40[0];
        sp34[2] = sp40[2];
        sp34[1] = sp40[1] + 1000.0f;
        floor = (Struct_801151C4_floor *)mapModel_checkFloorCollision(sp40, sp34, sp4C, 0x1F00);
        if (!floor || !(floor->unk8 & 0x20000)) {
            sp34[1] = sp30;
        }
        if (sp40[1] <= sp34[1]) {
            arg0->unkC = TRUE;
        } else {
            arg0->unkC = FALSE;
        }
    }
    if (arg0->unkC) {
        arg0->unk8 = sp34[1] - sp40[1];
        camera_updateFloorEffect(arg0, sp28);
    }
}


void camera_defragFloorState(s32 *arg0, s32 arg1) {
    *arg0 = arg1;
    defrag();
}
