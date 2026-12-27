#include "common.h"

// Each boundary table holds 0x18-byte elements; these helpers return the start of one.
typedef struct { u8 pad[0x18]; } Elem18;

extern s32 D_8012AE80;

// One 0x1C-byte boundary entry (fields used so far).
typedef struct {
    u32 unk0_9 : 23;
    u32 unk0_8 : 1;
    u32 unk0_0 : 8;
    f32 pos[3];
    f32 unk10; // radius squared
    s32 unk14;
    u8 pad18[4];
} BoundEntry;
typedef struct {
    u8 pad0[0x14];
    u16 unk14;
} Struct_800CC63C;
extern BoundEntry *D_8012AE84;
extern BoundEntry *D_8012AE8C;
extern BoundEntry *D_8012AE94;
extern s8 D_8012AE98[];
extern s32 D_8012AF60;
void *fla_getAllocation(s32, s32, s32);
Struct_800CC63C *func_800CC63C();
Elem18 *func_800CB910();
Elem18 *func_800CB8BC();

Elem18 *func_800CB890(arg0)
    s32 arg0;
{
    return fla_getAllocation(D_8012AF60, arg0 + 0x18, arg0);
}

typedef struct { u8 pad[0x1A]; s16 unk1A; } Arg_800CB8BC;
Elem18 *func_800CB8BC(arg0)
    Arg_800CB8BC *arg0;
{
    return func_800CB890(arg0) + arg0->unk1A;
}

Elem18 *func_800CB8F0()
{
    return func_800CB890();
}

Elem18 *func_800CB910(arg0)
    u32 *arg0;
{
    return (*arg0 >> 9) + func_800CB8F0(arg0);
}

Elem18 *func_800CB948()
{
    return func_800CB910();
}

Elem18 *func_800CB968()
{
    return func_800CB8BC();
}

void gcbound_initTables()
{
    _gcboundDll_init(&D_8012AE80);
}

void func_800CB9AC(void) {
}

void gcbound_initPool()
{
    _gcboundDll_initPool(&D_8012AE80);
}

void gcbound_freeTables()
{
    _gcboundDll_free(&D_8012AE80);
}

void gcbound_updateTables()
{
    _gcboundDll_update(&D_8012AE80);
}

void gcbound_mergeBounds()
{
    _gcboundDll_mergeBounds(&D_8012AE80);
}

void gcbound_updateAllBounds()
{
    _gcboundDll_updateAllBounds(&D_8012AE80);
}

void _gcboundDll_addBoundPoint(s32 *, s32, s32, s32, s32, s32, s32, s32);

void gcbound_addBoundPoint(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    _gcboundDll_addBoundPoint(&D_8012AE80, arg0, arg1, arg2, arg3, arg4, arg5, arg6);
}

void gcbound_addRadiusBoundPoint(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    _gcboundDll_addRadiusBoundPoint(&D_8012AE80, arg0, arg1, arg2, arg3, arg4);
}

void _gcboundDll_addSpecialBoundPoint(s32 *, s32, s32, s32, s32, s32, s32);

void gcbound_addSpecialBoundPoint(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    _gcboundDll_addSpecialBoundPoint(&D_8012AE80, arg0, arg1, arg2, arg3, arg4, arg5);
}

void func_800CBB70(s32 i, s32 arg1) {
    D_8012AE98[i] = arg1;
}

typedef struct { u8 pad0[2]; u8 unk2_7 : 7; u8 unk2_0 : 1; } Flags_800CBB80;
void func_800CBB80(s32 arg0, s32 arg1) {
    Flags_800CBB80 *temp_v0 = (Flags_800CBB80 *)&D_8012AE8C[arg0];
    if (arg1 != 0) {
        temp_v0->unk2_0 = 1;
        return;
    }
    temp_v0->unk2_0 = 0;
}

s32 func_800CBBC0(s32 i) {
    BoundEntry *e = &D_8012AE8C[i];
    return e->unk14;
}

s32 gcbound_getAmbientTrack(s32 i) {
    BoundEntry *e = &D_8012AE94[i];
    return e->unk14;
}

s32 func_800CBC00(s32 arg0) {
    return ((Struct_800CC63C *)func_800CB8F0(&D_8012AE94[arg0]))->unk14 & 1;
}

typedef struct {
    s32 count;
    BoundEntry *entries;
    s32 unk8;
    BoundEntry *unkC;
    s32 unk10;
    BoundEntry *unk14;
    u8 unk18[1];
} Struct_8012AE80;

typedef struct {
    f32 pos[3];
    s16 unkC;
    s16 unkE; // half height
    f32 unk10; // radius squared
    u32 pad14_20 : 12;
    u32 unk14_17 : 3; // shape: 0 no height check, 1 both ends, 2 bottom only, 3 top only
    u32 pad14_0 : 17;
} Struct_800CBC3C;

f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);

s32 func_800CBC3C(pos)
    f32 *pos;
{
    BoundEntry *e;
    Struct_800CBC3C *p;
    Struct_800CBC3C *end;

    for (e = ((Struct_8012AE80 *)&D_8012AE80)->entries; e < ((Struct_8012AE80 *)&D_8012AE80)->count + ((Struct_8012AE80 *)&D_8012AE80)->entries; e++) {
        end = (Struct_800CBC3C *)func_800CB910(e);
        for (p = (Struct_800CBC3C *)func_800CB8F0(e); p < end; p++) {
            if ((p->pos[1] - p->unkE < pos[1]) && (pos[1] < p->pos[1] + p->unkE)
                && (ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10)) {
                return e - ((Struct_8012AE80 *)&D_8012AE80)->entries;
            }
        }
    }
    return -1;
}

s32 func_800CBC3C();
s32 gcbound_findPointIndex(s32, s32);
s32 gcbound_findAvailable(s32 arg0) {
    s32 var_a1 = func_800CBC3C();
    if (var_a1 != -1) {
        if (gcbound_findPointIndex(arg0, var_a1) != -1) {
            return -1;
        }
    }
    return var_a1;
}

s32 gcbound_findContainingBound(f32 *pos, s32 height, s32 mask) {
    BoundEntry *e;
    Struct_800CBC3C *p;
    Struct_800CBC3C *end;
    f32 top;
    f32 bottom;

    top = pos[1] + height * 0.5f;
    bottom = pos[1] - height * 0.5f;
    for (e = ((Struct_8012AE80 *)&D_8012AE80)->unkC; e < ((Struct_8012AE80 *)&D_8012AE80)->unk8 + ((Struct_8012AE80 *)&D_8012AE80)->unkC; e++) {
        if (!e->unk0_8) {
            continue;
        }
        if (ml_get_dist_sq_horiz_vec3f(e->pos, pos) < e->unk10) {
            end = (Struct_800CBC3C *)func_800CB910(e);
            if (!((Struct_8012AE80 *)&D_8012AE80)->unk18[e->unk14]) {
                continue;
            }
            if (mask & 1) {
                for (p = (Struct_800CBC3C *)func_800CB8F0(e); p < end; p++) {
                    if ((p->unk14_17 & mask) && p->pos[1] <= top && bottom < p->pos[1]
                        && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                        return e - ((Struct_8012AE80 *)&D_8012AE80)->unkC;
                    }
                }
            } else {
                for (p = (Struct_800CBC3C *)func_800CB8F0(e); p < end; p++) {
                    if ((p->unk14_17 & mask)
                        && ((p->unk14_17 & 2) || (p->pos[1] - p->unkE <= pos[1] && pos[1] < p->pos[1] + p->unkE))
                        && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                        return e - ((Struct_8012AE80 *)&D_8012AE80)->unkC;
                    }
                }
            }
        }
    }
    return -1;
}

s32 gcbound_findContainingRegion(f32 *pos) {
    BoundEntry *e;
    Struct_800CBC3C *p;
    Struct_800CBC3C *end;

    for (e = ((Struct_8012AE80 *)&D_8012AE80)->unk14; e < ((Struct_8012AE80 *)&D_8012AE80)->unk10 + ((Struct_8012AE80 *)&D_8012AE80)->unk14; e++) {
        if (ml_get_dist_sq_horiz_vec3f(e->pos, pos) < e->unk10) {
            end = (Struct_800CBC3C *)func_800CB910(e);
            for (p = (Struct_800CBC3C *)func_800CB8F0(e); p < end; p++) {
                switch (p->unk14_17) {
                    case 0:
                        if (ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                            return e - ((Struct_8012AE80 *)&D_8012AE80)->unk14;
                        }
                        break;
                    case 1:
                        if (p->pos[1] - p->unkE < pos[1] && pos[1] < p->pos[1] + p->unkE && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                            return e - ((Struct_8012AE80 *)&D_8012AE80)->unk14;
                        }
                        break;
                    case 2:
                        if (p->pos[1] - p->unkE < pos[1] && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                            return e - ((Struct_8012AE80 *)&D_8012AE80)->unk14;
                        }
                        break;
                    case 3:
                        if (pos[1] < p->pos[1] + p->unkE && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                            return e - ((Struct_8012AE80 *)&D_8012AE80)->unk14;
                        }
                        break;
                }
            }
        }
    }
    return -1;
}

s32 gcbound_findPointInRegion(f32 *pos, s32 arg1, s32 arg2) {
    BoundEntry *e = &D_8012AE84[arg1];
    Struct_800CBC3C *end;
    Struct_800CBC3C *start;
    Struct_800CBC3C *p;

    if (gcbound_findPointIndex((s32) pos, arg1) != -1) {
        return -1;
    }
    start = (Struct_800CBC3C *) func_800CB8F0(e);
    p = arg2 + start;
    if ((p->pos[1] - p->unkE < pos[1]) && (pos[1] < p->pos[1] + p->unkE)
        && (ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10)) {
        return arg2;
    }
    end = (Struct_800CBC3C *) func_800CB910(e);
    for (p = start; p < end; p++) {
        if ((p->pos[1] - p->unkE < pos[1]) && (pos[1] < p->pos[1] + p->unkE)
            && (ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10)) {
            return p - start;
        }
    }
    return -1;
}

// One 0x18-byte boundary volume: a vertical cylinder.
typedef struct {
    f32 pos[3];
    s16 unkC;
    s16 unkE; // half height
    f32 unk10; // radius squared
    u8 pad14[4];
} Struct_800CC4D4;

f32 ml_get_dist_sq_horiz_vec3f(f32 *, f32 *);

s32 gcbound_findPointIndex(s32 arg0, s32 arg1) {
    f32 *pos = (f32 *)arg0;
    BoundEntry *e = &D_8012AE84[arg1];
    s32 pad;
    Struct_800CC4D4 *start;
    Struct_800CC4D4 *end;
    Struct_800CC4D4 *p;

    if (((u8 *)e)[3] == 0) {
        return -1;
    }
    start = (Struct_800CC4D4 *)func_800CB948(e);
    end = (Struct_800CC4D4 *)func_800CB968(e);
    for (p = start; p < end; p++) {
        if ((p->pos[1] - p->unkE < pos[1]) && (pos[1] < p->pos[1] + p->unkE)
            && (ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10)) {
            return p - start;
        }
    }
    return -1;
}

s32 func_800CC5E8()
{
    return D_8012AE80;
}

u32 gcbound_getRoutePointCount(s32 arg0) {
    return *(u32 *)&D_8012AE84[arg0] >> 9;
}

u8 gcbound_getRouteCount(s32 i) {
    return ((u8 *)&D_8012AE84[i])[3];
}

Struct_800CC63C *func_800CC63C(arg0, arg1)
    s32 arg0; s32 arg1;
{
    return (Struct_800CC63C *)(func_800CB8F0(&D_8012AE84[arg0]) + arg1);
}

Elem18 *gcbound_getRoutePoint(s32 arg0, s32 arg1) {
    return func_800CB948(&D_8012AE84[arg0]) + arg1;
}

s32 gcbound_isRouteEnabled(void) {
    return func_800CC63C()->unk14 & 1;
}

s32 gcbound_findContainingRoutePoint(f32 *pos, s32 arg1, s32 arg2) {
    BoundEntry *e = &D_8012AE94[arg1];
    Struct_800CBC3C *p;
    Struct_800CBC3C *start;
    Struct_800CBC3C *end;

    start = (Struct_800CBC3C *)func_800CB8F0(e);
    p = arg2 + start;
    switch (p->unk14_17) {
        case 0:
            if (ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                return arg2;
            }
            break;
        case 1:
            if (p->pos[1] - p->unkE < pos[1] && pos[1] < p->pos[1] + p->unkE && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                return arg2;
            }
            break;
        case 2:
            if (p->pos[1] - p->unkE < pos[1] && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                return arg2;
            }
            break;
        case 3:
            if (pos[1] < p->pos[1] + p->unkE && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                return arg2;
            }
            break;
    }
    end = (Struct_800CBC3C *)func_800CB910(e);
    for (p = start; p < end; p++) {
        switch (p->unk14_17) {
            case 0:
                if (ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                    return p - start;
                }
                break;
            case 1:
                if (p->pos[1] - p->unkE < pos[1] && pos[1] < p->pos[1] + p->unkE && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                    return p - start;
                }
                break;
            case 2:
                if (p->pos[1] - p->unkE < pos[1] && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                    return p - start;
                }
                break;
            case 3:
                if (pos[1] < p->pos[1] + p->unkE && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                    return p - start;
                }
                break;
        }
    }
    return -1;
}

s32 gcbound_findBoundPoint(f32 *pos, s32 arg1, s32 arg2, s32 height, s32 mask) {
    BoundEntry *e = arg1 + ((Struct_8012AE80 *)&D_8012AE80)->unkC;
    Struct_800CBC3C *p;
    Struct_800CBC3C *start;
    Struct_800CBC3C *end;
    f32 top;
    f32 bottom;

    if (!e->unk0_8) {
        return -1;
    }
    if (!((Struct_8012AE80 *)&D_8012AE80)->unk18[e->unk14]) {
        return -1;
    }
    start = (Struct_800CBC3C *)func_800CB8F0(e);
    p = arg2 + start;
    top = pos[1] + height * 0.5f;
    bottom = pos[1] - height * 0.5f;
    if (mask & 1) {
        if ((p->unk14_17 & mask) && p->pos[1] <= top && bottom < p->pos[1]
            && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
            return arg2;
        }
    } else {
        if ((p->unk14_17 & mask)
            && ((p->unk14_17 & 2) || (p->pos[1] - p->unkE <= pos[1] && pos[1] < p->pos[1] + p->unkE))
            && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
            return arg2;
        }
    }
    end = (Struct_800CBC3C *)func_800CB910(e);
    if (mask & 1) {
        for (p = start; p < end; p++) {
            if ((p->unk14_17 & mask) && p->pos[1] <= top && bottom < p->pos[1]
                && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                return p - start;
            }
        }
    } else {
        for (p = start; p < end; p++) {
            if ((p->unk14_17 & mask)
                && ((p->unk14_17 & 2) || (p->pos[1] - p->unkE <= pos[1] && pos[1] < p->pos[1] + p->unkE))
                && ml_get_dist_sq_horiz_vec3f(p->pos, pos) < p->unk10) {
                return p - start;
            }
        }
    }
    return -1;
}


s32 gcbound_updateContainingBoundPoint(f32 *pos, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4) {
    if (*arg1 == -1) {
        if ((*arg1 = gcbound_findContainingBound(pos, arg3, arg4)) == -1) {
            *arg2 = -1;
            return 0;
        }
    }
    if ((*arg2 = gcbound_findBoundPoint(pos, *arg1, (*arg2 == -1) ? 0 : *arg2, arg3, arg4)) >= 0) {
        return 1;
    }
    if ((*arg1 = gcbound_findContainingBound(pos, arg3, arg4)) == -1) {
        *arg2 = -1;
        return 0;
    }
    if ((*arg2 = gcbound_findBoundPoint(pos, *arg1, 0, arg3, arg4)) >= 0) {
        return 1;
    }
    *arg1 = -1;
    return 0;
}


s32 gcbound_findNextRoutePoint(f32 *pos, s32 *arg1, s32 *arg2, s32 arg3) {
    if (*arg1 == -1) {
        if ((*arg1 = gcbound_findContainingRegion(pos)) == -1) {
            *arg2 = -1;
            return 0;
        }
    }
    if ((*arg2 = gcbound_findContainingRoutePoint(pos, *arg1, (*arg2 == -1) ? 0 : *arg2)) >= 0) {
        return 1;
    }
    if ((*arg1 = gcbound_findContainingRegion(pos)) == -1) {
        *arg2 = -1;
        return 0;
    }
    if ((*arg2 = gcbound_findContainingRoutePoint(pos, *arg1, 0)) >= 0) {
        return 1;
    }
    *arg1 = -1;
    return 0;
}

void gcbound_defragTables(void) {
    if (((void **) &D_8012AE80)[1]) {
        ((void **) &D_8012AE80)[1] = defrag(((void **) &D_8012AE80)[1]);
    }
    if (((void **) &D_8012AE80)[3]) {
        ((void **) &D_8012AE80)[3] = defrag(((void **) &D_8012AE80)[3]);
    }
    if (((void **) &D_8012AE80)[5]) {
        ((void **) &D_8012AE80)[5] = defrag(((void **) &D_8012AE80)[5]);
    }
    if (((void **) &D_8012AE80)[0x38]) {
        ((void **) &D_8012AE80)[0x38] = defrag(((void **) &D_8012AE80)[0x38]);
    }
}

typedef struct {
    f32 position[3];
    s16 unkC;
    s16 unkE;
    u8 pad10[8];
} Struct_1EA5180_CD08C;

s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);

void gcbound_getRandomPoint(s32 arg0, f32 *arg1) {
    BoundEntry *entry;
    Struct_1EA5180_CD08C *elems;
    Struct_1EA5180_CD08C *elem;
    s32 count;
    f32 angle;

    entry = &D_8012AE84[arg0];
    count = entry->unk0_9;
    elems = (Struct_1EA5180_CD08C *)func_800CB8F0(entry);
    do {
        elem = &elems[rand_iBounded(0, count)];
        ml_vec3f_copy(arg1, elem->position);
        angle = rand_fBounded(0.0f, 359.0f);
        ml_translateAngleDist(arg1, angle, rand_fBounded(0.0f, elem->unkC - 5));
        arg1[1] += rand_fBounded(5 - elem->unkE, elem->unkE - 5);
    } while (gcbound_findPointIndex(arg1, arg0) != -1);
}

void gcbound_getRandomPointAbove(s32 arg0, f32 *position, f32 minY) {
    gcbound_getRandomPoint(arg0, position);
    if (position[1] < minY) {
        position[1] = minY;
    }
}
