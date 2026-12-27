#include "gs/propsDll.h"

typedef struct {
    s32 unk0[5];
} Struct_gsprops_524_prop;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_gsprops_524;

typedef struct {
    u8 pad0[4];
    u32 pad4_1 : 31;
    u32 unk4_0 : 1;
    u8 pad8[0xA];
    u8 pad12_1 : 7;
    u8 unk12_0 : 1;
} Struct_gsprops_3;

typedef struct {
    u8 pad0[8];
    u32 pad8_6 : 26;
    u32 unk8_5 : 1;
    u32 unk8_4 : 1;
    u32 pad8_2 : 2;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Struct_gsprops_4;

typedef struct {
    s16 position[3];
    u16 radius : 9;
    u16 type : 6;
    u16 unk6_0 : 1;
    u32 unk8 : 16;
    u32 unkA : 16;
    u32 unkC_23 : 9;
    u32 unkC_0 : 23;
    u32 unk10_21 : 11;
    u32 unk10_10 : 11;
    u32 unk10_9 : 1;
    u32 unk10_7 : 2;
    u32 unk10_6 : 1;
    u32 unk10_5 : 1;
    u32 unk10_2 : 3;
    u32 unk10_0 : 2;
} Struct_gsprops_Prop;


Actor *actor_spawnWithSpline(PropId, s32 *, u32, s32, s32, Prop *);
void gcbound_addBoundPoint(s32, s16 *, s32, s32, s32, s32, s32);
void gcbound_addRadiusBoundPoint(s32, s16 *, s32, s32, s32);
void gcbound_addSpecialBoundPoint(s32, s16 *, s32, s32, s32, s32);
Struct_gsprops_524_prop *cube_getNodeProp(s32, s32);
u8 *cube_getId(s32);
s32 cube_getAtIntegerPosition(s32 *);
Struct_gsprops_3 *cube_addNodeProp(s32);
Struct_gsprops_4 *cube_addSpriteProp(s32);

s32 gspropsDll_isNonRuntimeProp(Struct_gsprops_524_prop *arg0);
void gspropsDll_sortRuntimeProps(s32 arg0);

void gspropsDll_collectActorProps(s16 *arg0, Struct_gsprops_Prop **arg1, s32 *arg2) {
    Struct_gsprops_Prop *prop;
    Struct_gsprops_Prop *end;

    if (arg0 != NULL && arg0[1] != 0) {
        prop = (Struct_gsprops_Prop *) cube_getNodeProps(arg0);
        end = (Struct_gsprops_Prop *) cube_getNodePropsEnd(arg0);
        for (; prop < end; prop++) {
            if (prop->type == 6) {
                arg1[*arg2] = prop;
                (*arg2)++;
            }
        }
    }
}

void gspropsDll_spawnPropActors(Struct_gsprops_Prop **arg0, s32 arg1) {
    s32 i;
    s32 j;
    Struct_gsprops_Prop *prop;
    s32 position[3];
    Actor *actor;

    for (i = 0; i < arg1; i++) {
        for (j = 0; j < i; j++) {
            if (arg0[i]->unk8 < arg0[j]->unk8) {
                Struct_gsprops_Prop *swap = arg0[j];

                arg0[j] = arg0[i];
                arg0[i] = swap;
            }
        }
    }
    for (i = 0; i < arg1; i++) {
        prop = arg0[i];
        position[0] = prop->position[0];
        position[1] = prop->position[1];
        position[2] = prop->position[2];
        actor = actor_spawnWithSpline(prop->unk8, position, prop->unkC_23, prop->unk10_21, prop->unk10_10, (Prop *) prop);
        if (actor != NULL) {
            actor->unk74_7 = prop->radius;
            actor->unk7A_5 = TRUE;
            actor_setScale(actor, _gspropmarker_getScale((s32 *) prop));
        }
    }
}

void gspropsDll_spawnPropEffects(s16 *arg0, s32 arg1) {
    Struct_gsprops_Prop *prop;
    Struct_gsprops_Prop *end;

    if (arg0 != NULL && arg0[1] != 0) {
        prop = (Struct_gsprops_Prop *) cube_getNodeProps(arg0);
        end = (Struct_gsprops_Prop *) cube_getNodePropsEnd(arg0);
        for (; prop < end; prop++) {
            if (prop->type == 7 && (arg1 ? 1 : 0) == (prop->unk10_6 ? 1 : 0)) {
                s32 radius = prop->radius;
                s32 time = prop->unkC_23 * 5;

                if (time == 0) {
                    time = 300;
                }
                if (prop->unk10_5) {
                    radius *= 5;
                }
                gcbound_addBoundPoint(prop->unk8, prop->position, radius, time, prop->unk10_21, prop->unk10_9, prop->unk10_6);
            }
            if (!arg1) {
                if (prop->type == 9) {
                    s32 radius = prop->radius;
                    s32 time = prop->unkC_23 * 5;

                    if (time == 0) {
                        time = 300;
                    }
                    if (prop->unk10_5) {
                        radius *= 5;
                    }
                    gcbound_addRadiusBoundPoint(prop->unk8, prop->position, radius, prop->unk10_0, time);
                } else if (prop->type == 10) {
                } else if (prop->type == 12) {
                    s32 radius = prop->radius;
                    s32 time = prop->unkC_23 * 5;

                    if (time == 0) {
                        time = 300;
                    }
                    if (prop->unk10_5) {
                        radius *= 5;
                    }
                    gcbound_addSpecialBoundPoint(prop->unk8, prop->position, radius, time, prop->unk10_0, prop->unk10_9);
                }
            }
        }
    }
}

s32 gspropsDll_isNonRuntimeProp(Struct_gsprops_524_prop *arg0) {
    switch (((Struct_gsprops_Prop *) arg0)->type) {
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
            return 0;
    }
    return 1;
}

void gspropsDll_sortRuntimeProps(s32 arg0) {
    s32 count = ((Struct_gsprops_524 *) arg0)->unk2;
    s32 var_s5 = 0;
    s32 i;
    s32 j;
    Struct_gsprops_524_prop sp44;

    for (i = 0; i < count; i++) {
        if (gspropsDll_isNonRuntimeProp(cube_getNodeProp(arg0, i))) {
            var_s5++;
            j = i;
            while (j > 0 && gspropsDll_isNonRuntimeProp(cube_getNodeProp(arg0, j)) && !gspropsDll_isNonRuntimeProp(cube_getNodeProp(arg0, j - 1))) {
                aligned4_memcpy(&sp44, cube_getNodeProp(arg0, j), sizeof(Struct_gsprops_524_prop));
                aligned4_memcpy(cube_getNodeProp(arg0, j), cube_getNodeProp(arg0, j - 1), sizeof(Struct_gsprops_524_prop));
                aligned4_memcpy(cube_getNodeProp(arg0, j - 1), &sp44, sizeof(Struct_gsprops_524_prop));
                j--;
            }
        }
    }
    *cube_getId(arg0) = var_s5;
}

void gspropsDll_addNodeProp(s16 *arg0) {
    s32 h;
    s32 pos[3];
    Struct_gsprops_3 *p;

    ml_vec3s_to_vec3i(pos, arg0);
    h = cube_getAtIntegerPosition(pos);
    p = cube_addNodeProp(h);
    aligned4_memcpy(p, arg0, 0x14);
    if (!p->unk4_0) {
        p->unk12_0 = 1;
    }
    gspropsDll_sortRuntimeProps(h);
}

void gspropsDll_addSpriteProp(u8 *arg0) {
    s32 h;
    s32 pos[3];
    Struct_gsprops_4 *p;

    ml_vec3s_to_vec3i(pos, (s16 *)(arg0 + 4));
    h = cube_getAtIntegerPosition(pos);
    p = cube_addSpriteProp(h);
    aligned4_memcpy(p, arg0, 0xC);
    p->unk8_4 = 1;
    if (p->unk8_1) {
        p->unk8_5 = 0;
    }
}
