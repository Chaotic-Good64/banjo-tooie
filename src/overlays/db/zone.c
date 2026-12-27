#include "common.h"

typedef struct {
    u8 pad0[0xC];
    u8 in_bounds;
    u8 padD;
} DbCameraArea;
typedef struct {
    s16 count;
    DbCameraArea data[1];
} DbCameraAreaList;

s32 cameraAreaList_searchForEntryInBounds(DbCameraAreaList *this, u8 *id, u32 count) {
    DbCameraArea *data_ptr = this->data;

    while (count != 0) {
        if (data_ptr[*id].in_bounds) {
            return TRUE;
        }
        count--;
        id++;
    }

    return FALSE;
}

int dbzone_isPointInside(s16 *arg0, s16 *arg1) {
    return arg1[0] >= arg0[0] && arg1[0] <= arg0[3] && arg1[1] >= arg0[1] && arg1[1] <= arg0[4] && arg1[2] >= arg0[2] && arg1[2] <= arg0[5];
}

typedef struct {
    s16 min[3];
    s16 max[3];
    u8 inBounds;
} Struct_dbzone_1;
void dbzone_updateBounds(u8 *arg0, f32 *position, f32 scale, f32 *origin) {
    s32 i;
    Struct_dbzone_1 *zone;
    Struct_dbzone_1 *end;
    s32 pad;
    s16 point[3];

    scale = 1.0f / scale;
    for (i = 0; i < 3; i++) {
        point[i] = (position[i] - origin[i]) * scale;
    }
    end = (Struct_dbzone_1 *)(arg0 + 2) + arg0[0];
    for (zone = (Struct_dbzone_1 *)(arg0 + 2); zone < end; zone++) {
        zone->inBounds = dbzone_isPointInside(zone, point);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2[3];
    u8 pad8[6];
} Struct_dbzone_entry;

void dbzone_isFloatPointInsideEntry(Struct_dbzone_entry *arg0, f32 *arg1, s32 arg2) {
    s32 pad;
    s16 sp1C[3];

    ml_vec3f_to_vec3s(sp1C, arg1);
    dbzone_isPointInside(arg0[arg2].unk2, sp1C);
}

s32 dbzone_findContaining(u8 *arg0, f32 *arg1) {
    Struct_dbzone_entry *end = (Struct_dbzone_entry *)(arg0 + 2) + arg0[0];
    Struct_dbzone_entry *base;
    Struct_dbzone_entry *p;
    s16 sp2C[3];

    ml_vec3f_to_vec3s(sp2C, arg1);
    if (arg0) {}
    for (p = base = (Struct_dbzone_entry *)(arg0 + 2); p < end; p++) {
        if (dbzone_isPointInside(p, sp2C)) {
            return p - base;
        }
    }
    return -1;
}

typedef struct {
    u8 pad0[0xE];
} Struct_dbzone_4;

s32 dbzone_findAllContaining(u8 *arg0, f32 *arg1, u8 *arg2) {
    s32 pad;
    Struct_dbzone_4 *end;
    Struct_dbzone_4 *base;
    s16 sp44[3];
    Struct_dbzone_4 *p;
    s32 n = 0;
    end = ((Struct_dbzone_4 *)(arg0 + 2)) + arg0[0];
    ml_vec3f_to_vec3s(sp44, arg1);
    base = (Struct_dbzone_4 *)(arg0 + 2);
    for (p = base; p < end; p++) {
        if (dbzone_isPointInside(p, sp44)) {
            arg2[n++] = p - base;
        }
    }
    return n;
}
