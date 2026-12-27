#include "common.h"

typedef struct {
    s16 cmd;
    u8 *str;
} Struct_gcdialogDll_String;

typedef struct {
    u8 unk0_6 : 2;
    u8 unk0_4 : 2;
    u8 pad0_0 : 4;
} Struct_gcdialogDll_11C;

typedef struct {
    s16 unk0;
    u16 unk2;
    f32 unk4[3];
    ActorMarker *unk10;
    s16 unk14;
    s32 unk18;
    s32 (*unk1C)(ActorMarker *, s32, s32);
    s32 (*unk20)(ActorMarker *, s32, s32);
    s32 (*unk24)(ActorMarker *, s32, s32);
    s32 unk28;
} Struct_gcdialogDll_Entry;

typedef struct {
    char unk0[0x100];
    u8 *unk100;
    Struct_gcdialogDll_String *unk104[2];
    u8 *unk10C[2];
    u8 unk114[2];
    u8 unk116[2];
    s16 unk118[2];
    Struct_gcdialogDll_11C unk11C[2];
    s32 unk120[2];
    s16 unk128[2];
    s32 unk12C;
    char unk130[0x28];
    s8 unk158;
    u8 unk159;
    u16 unk15A;
    u32 unk15C_24 : 8;
    u32 unk15C_16 : 8;
    u32 unk15C_15 : 1;
    u32 unk15C_14 : 1;
    u32 unk15C_13 : 1;
    u32 unk15C_12 : 1;
    u32 unk15C_11 : 1;
    u32 unk15C_10 : 1;
    u32 unk15C_8 : 2;
    u32 unk15C_6 : 2;
    u32 unk15C_4 : 2;
    u32 unk15C_2 : 2;
    u32 unk15C_0 : 2;
    s32 unk160_24 : 8;
    u32 unk160_20 : 4;
    u32 unk160_16 : 4;
    s16 unk162;
    s16 unk164;
    s8 unk166;
    u8 unk167;
    ActorMarker *unk168;
    s32 unk16C;
    s32 (*unk170)(ActorMarker *, s32, s32);
    s32 (*unk174)(ActorMarker *, s32, s32);
    s32 (*unk178)(ActorMarker *, s32, s32);
    s32 unk17C;
    u8 unk180;
    Struct_gcdialogDll_Entry unk184[4];
} Struct_gcdialogDll;

void ml_vec3f_clear(f32 vec[3]);

void gcdialogDll_init(Struct_gcdialogDll *arg0) {
    s32 i;

    arg0->unk100 = NULL;
    for (i = 0; i < 2; i++) {
        arg0->unk104[i] = NULL;
        arg0->unk114[i] = 0;
        arg0->unk120[i] = 0;
        arg0->unk116[i] = 0;
        arg0->unk118[i] = -1;
        arg0->unk10C[i] = NULL;
        arg0->unk11C[i].unk0_6 = 0;
        arg0->unk11C[i].unk0_4 = 0;
    }
    for (i = 0; i < 4; i++) {
        arg0->unk184[i].unk0 = -1;
        arg0->unk184[i].unk2 = 0;
        arg0->unk184[i].unk10 = NULL;
        arg0->unk184[i].unk14 = 0;
        arg0->unk184[i].unk18 = 0;
        arg0->unk184[i].unk1C = NULL;
        arg0->unk184[i].unk20 = NULL;
        arg0->unk184[i].unk24 = NULL;
        ml_vec3f_clear(arg0->unk184[i].unk4);
    }
    arg0->unk15C_24 = 0;
    arg0->unk15A = arg0->unk15C_13 = 0;
    arg0->unk15C_6 = arg0->unk15C_4 = arg0->unk15C_2 = (u8)(arg0->unk15C_0 = 0);
    arg0->unk15C_16 = arg0->unk15C_15 = 0;
    arg0->unk15C_14 = 1;
    arg0->unk160_24 = -1;
    arg0->unk160_20 = arg0->unk160_16 = 0;
    arg0->unk162 = -1;
    arg0->unk164 = -1;
    arg0->unk168 = NULL;
    arg0->unk170 = NULL;
    arg0->unk174 = NULL;
    arg0->unk178 = NULL;
    arg0->unk166 = 0xC;
    arg0->unk159 = 0;
    arg0->unk158 = -1;
    arg0->unk15C_11 = 1;
    arg0->unk180 = 1;
}
