#include "common.h"

typedef struct {
    s32 start[2];
    s32 end[2];
    f32 unk10;
    f32 unk14;
    s16 firstVtx;
    s16 vtxCount;
    s32 points[1][2];
} Struct_dbshift_Strip;

typedef struct {
    f32 x;
    f32 y;
} Struct_dbshift_Coord;

Vtx *vtxList_getVertices(s32);
f32 dbshift_cross2D(s32 *, s32 *);
s32 vector_subtract2D(s32 *, s32, s32);

void dbshift_getCoords(s32 arg0, s32 *arg1, s32 arg2, s32 *arg3, u8 *arg4);

void dbshift_getCoords(s32 arg0, s32 *arg1, s32 arg2, s32 *arg3, u8 *arg4)
{
  f32 sp24;
  s32 *new_var;
  s32 sp1C;
  sp24 = dbshift_cross2D(arg1, arg3);
  new_var = &sp1C;
  vector_subtract2D(new_var, arg2, arg0);
  *((f32 *) (((s8 *) arg4) + 0)) = (f32) (dbshift_cross2D(&sp1C, arg3) / sp24);
  *((f32 *) (((s8 *) arg4) + 4)) = (f32) (dbshift_cross2D(&sp1C, arg1) / sp24);
}

s32 dbshift_entrypoint_0(s32 *arg0) {
    return *arg0;
}

void dbshift_updateTextureCoords(s32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Struct_dbshift_Strip *strip;
    Vtx *vtx;
    s32 i;
    s32 (*point)[2];
    Struct_dbshift_Coord coord;

    if (arg2 < 0 || arg2 >= arg0[0]) {
        return;
    }
    strip = (Struct_dbshift_Strip *)(arg0 + 1);
    for (i = 0; i < arg2; i++) {
        strip = (Struct_dbshift_Strip *)((u8 *)strip + strip->vtxCount * 8 + 0x1C);
    }
    vtx = vtxList_getVertices(arg1) + strip->firstVtx;
    point = strip->points;
    for (i = 0; i < strip->vtxCount; i++) {
        dbshift_getCoords((s32)point, strip->start, arg3, strip->end, (u8 *)&coord);
        vtx->v.tc[0] = (strip->unk10 * -coord.x - 0.5f) * 64.0f;
        vtx->v.tc[1] = (strip->unk14 * coord.y - 0.5f) * 64.0f;
        point++;
        vtx++;
    }
}
