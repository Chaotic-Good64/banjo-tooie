#include "core2/1EA78C0.h"
#include "gameflags.h"

extern u8 D_8012B020[];
void flag_initBitfieldBuffer(void *, s32, s32);

typedef struct {
    u8 pad0[0x10];
    u32 pad10 : 24;
    u32 unk10_7 : 1;
    u32 pad13 : 7;
} Struct_1EA78C0_Prop14;

Struct_1EA78C0_Prop14 *cube_getNodeProps(s32);
s32 *cube_getNearbyPropCubes(s32 *);

s32 func_800E9DD4(s32);
s32 gsPropCtrl_getId(s32);
int gsPropCtrl_isInsideDiamond(s32 *, s32 *, s32);
s32 _gspropctrl_getActorId(Struct_1EA78C0_Prop14 *);
s32 _gspropctrl_getPositionAndRadius(Struct_1EA78C0_Prop14 *, s32 *);
void gsPropCtrl_update(Struct_1EA78C0_Prop14 *, ActorMarker *);
void actorMarker_getRotation(ActorMarker *, s16 *);

void gsPropCtrl_updateForActor(ActorMarker *arg0) {
    s32 temp_v0;
    s32 sp68[3];
    s32 sp5C[3];
    s32 *var_s6;
    s32 radius;
    s16 sp4C[3];
    Struct_1EA78C0_Prop14 *var_s0;
    Struct_1EA78C0_Prop14 *end;
    s32 count;

    temp_v0 = gsPropCtrl_getId(arg0->unk24_22);
    if (temp_v0 != -1 && bitfield_getBit(D_8012B020, temp_v0) == 1) {
        actorMarker_getRotation(arg0, sp4C);
        sp68[0] = sp4C[0];
        sp68[1] = sp4C[1];
        sp68[2] = sp4C[2];
        for (var_s6 = cube_getNearbyPropCubes(sp68); *var_s6 != 0; var_s6++) {
            var_s0 = cube_getNodeProps(*var_s6);
            count = func_800E9DD4(*var_s6);
            end = count + var_s0;
            for (; var_s0 < end; var_s0++) {
                if (_gspropctrl_getActorId(var_s0) == temp_v0) {
                    radius = _gspropctrl_getPositionAndRadius(var_s0, sp5C);
                    if (sp5C[1] - radius < sp68[1] && sp68[1] < sp5C[1] + radius) {
                        if (var_s0->unk10_7) {
                            if (gsPropCtrl_isInsideDiamond(sp68, sp5C, radius)) {
                                gsPropCtrl_update(var_s0, arg0);
                            }
                        } else if (sp5C[0] - radius < sp68[0] && sp68[0] < sp5C[0] + radius &&
                                   sp5C[2] - radius < sp68[2] && sp68[2] < sp5C[2] + radius) {
                            gsPropCtrl_update(var_s0, arg0);
                        }
                    }
                }
            }
        }
    }
}

// Is the point inside the octahedron-like area (|x| + |z| up to radius * sqrt(2)) around the center?
int gsPropCtrl_isInsideDiamond(s32 position[3], s32 center[3], s32 radius) {
    s32 dx;
    s32 dz;
    s32 size;
    s32 sum;
    s32 difference;

    size = radius * 1.4142135f;
    dx = position[0] - center[0] + size;
    dz = position[2] - center[2];
    sum = dx + dz;
    if (sum < 0 || size * 2 < sum) {
        return FALSE;
    }
    difference = dx - dz;
    return difference > 0 && difference < size * 2;
}

typedef struct { u16 id; u16 value; } Struct_800CE21C;
extern Struct_800CE21C D_8011AA10[];
s32 gsPropCtrl_getId(s32 arg0) {
    s32 i;
    for (i = 0; i < 7; i++) {
        if (arg0 == D_8011AA10[i].id) {
            return D_8011AA10[i].value;
        }
    }
    return -1;
}

void gsPropCtrl_init(void) {
    flag_initBitfieldBuffer(D_8012B020, 7, 2);
}

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u8 pad8[2];
    u8 unkA;
    u8 padB[9];
} Struct_1EA78C0_prop;

typedef struct {
    s16 unk0[4];
} Struct_1EA78C0_list;

void gsPropCtrl_load(void) {
    Struct_1EA78C0_list *start;
    Struct_1EA78C0_list *end;
    Struct_1EA78C0_prop *prop;
    Struct_1EA78C0_prop *prop_end;

    bitfield_setAll(D_8012B020, 0);
    cube_getRange((s32 *)&start, (s32 *)&end);
    for (; start < end; start++) {
        if (func_800E9DD4(start->unk0)) {
            prop = (Struct_1EA78C0_prop *)cube_getNodeProps(start->unk0);
            prop_end = (Struct_1EA78C0_prop *)cube_getNodePropsEnd(start->unk0);
            for (; prop < prop_end; prop++) {
                if (!(prop->unk4 & 1)) {
                    bitfield_setBit(D_8012B020, prop->unkA, 1);
                }
            }
        }
    }
}
