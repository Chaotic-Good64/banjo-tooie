#include "common.h"

typedef struct {
    f32 position[3];
    f32 rotation[3];
    f32 scale[3];
} Struct_suexpressjoint_pose;
typedef struct {
    u8 boneId;
    u8 flags;
    Struct_suexpressjoint_pose *poses;
} Struct_suexpressjoint_joint;
typedef u8 Struct_suexpressjoint_weights[4];
typedef struct {
    Struct_suexpressjoint_joint *joints;
    Struct_suexpressjoint_weights *weights;
    s16 unk8;
    u8 unkA;
    u8 jointCount;
    u8 poseCount;
} Struct_suexpressjoint_1818;
typedef struct {
    f32 unk0;
    s16 unk4;
    s16 unk6;
    u8 unk8;
    f32 unkC[4];
    f32 unk1C;
    u8 unk20[4];
} Struct_suexpressjoint_2;

s16 ncbaspline_getTextSoundId(void);
u8 ncbaspline_getActiveIndex(void);
u8 ncbaspline_hasTextSoundEvent(void);
f32 time_getDelta(void);
f32 ml_moveTowards_f(f32, f32, f32);
s32 actor_getAnimMtxList(Actor *);
s32 animMtxList_getBoneOverrides(s32);
void boneList_addRotation(s32, u8, f32, f32, f32, f32);
void boneList_addTranslation(s32, u8, f32, f32, f32, f32);
void boneList_addScale(s32, u8, f32, f32, f32, f32);

s32 suexpressjoint_findSet(s32 arg0);

Struct_suexpressjoint_pose D_80800A60_suexpressjoint[3] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 4.47f, 0.99f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 1.94f, 0.53f }, { 0.0f, 0.0f, 0.0f }, { 0.7f, 0.88f, 1.0f } },
};

Struct_suexpressjoint_pose D_80800ACC_suexpressjoint[3] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, -1.23f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.39f, 0.5f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_80800B38_suexpressjoint[3] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.78f }, { 0.0f, 0.0f, 0.0f }, { 0.78f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_80800BA4_suexpressjoint[3] = {
    { 42, 1, D_80800A60_suexpressjoint },
    { 43, 1, D_80800ACC_suexpressjoint },
    { 44, 1, D_80800B38_suexpressjoint },
};

u8 D_80800BBC_suexpressjoint[3][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 0 },
    { 0, 0, 100, 0 },
};

Struct_suexpressjoint_pose D_80800BC8_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -3.75f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -5.78f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_80800C58_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 25.09f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 15.54f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -9.49f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_80800CE8_suexpressjoint[2] = {
    { 18, 1, D_80800BC8_suexpressjoint },
    { 53, 0, D_80800C58_suexpressjoint },
};

u8 D_80800CF8_suexpressjoint[5][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 0 },
    { 0, 0, 100, 0 },
    { 0, 0, 0, 100 },
    { 0, 50, 50, 0 },
};

Struct_suexpressjoint_pose D_80800D0C_suexpressjoint[2] = {
    { { 0.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -14.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_80800D54_suexpressjoint[1] = { { 43, 0, D_80800D0C_suexpressjoint } };

u8 D_80800D5C_suexpressjoint[3][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 0 },
    { 0, 50, 0, 0 },
};

Struct_suexpressjoint_pose D_80800D68_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -15.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_80800DF8_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { -5.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_80800E88_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_80800F18_suexpressjoint[3] = {
    { 42, 1, D_80800D68_suexpressjoint },
    { 74, 1, D_80800DF8_suexpressjoint },
    { 79, 1, D_80800E88_suexpressjoint },
};

u8 D_80800F30_suexpressjoint[6][4] = {
    { 100, 0, 0, 0 },
    { 0, 50, 0, 0 },
    { 0, 100, 0, 0 },
    { 0, 0, 100, 0 },
    { 0, 0, 0, 50 },
    { 0, 0, 0, 100 },
};

Struct_suexpressjoint_pose D_80800F48_suexpressjoint[2] = {
    { { 0.0f, 0.0f, 0.0f }, { 20.0f, 0.0f, 0.0f }, { 3.0f, 3.0f, 3.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -30.0f, 0.0f, 0.0f }, { 4.0f, 4.0f, 4.0f } },
};

Struct_suexpressjoint_joint D_80800F90_suexpressjoint[1] = { { 3, 1, D_80800E88_suexpressjoint } };

u8 D_80800F98_suexpressjoint[2][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 0 },
};

Struct_suexpressjoint_joint D_80800FA0_suexpressjoint[2] = {
    { 42, 1, D_80800D68_suexpressjoint },
    { 74, 1, D_80800DF8_suexpressjoint },
};

u8 D_80800FB0_suexpressjoint[3][4] = {
    { 100, 0, 0, 0 },
    { 0, 50, 0, 0 },
    { 0, 100, 0, 0 },
};

Struct_suexpressjoint_pose D_80800FBC_suexpressjoint[2] = {
    { { 0.0f, 0.0f, 0.0f }, { -24.41f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -9.78f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_80801004_suexpressjoint[2] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { -2.09f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_8080104C_suexpressjoint[2] = {
    { { 0.0f, 0.0f, 0.0f }, { -23.0f, 0.0f, 0.0f }, { 0.6f, 0.6f, 0.6f } },
    { { 0.0f, 0.0f, 0.0f }, { -15.92f, 0.0f, 0.0f }, { 0.6f, 0.6f, 0.6f } },
};

Struct_suexpressjoint_joint D_80801094_suexpressjoint[3] = {
    { 82, 0, D_80800FBC_suexpressjoint },
    { 81, 1, D_80801004_suexpressjoint },
    { 83, 0, D_8080104C_suexpressjoint },
};

u8 D_808010AC_suexpressjoint[2][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 0 },
};

Struct_suexpressjoint_pose D_808010B4_suexpressjoint[1] = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } } };
Struct_suexpressjoint_pose D_808010D8_suexpressjoint[1] = { { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } } };

Struct_suexpressjoint_joint D_808010FC_suexpressjoint[2] = {
    { 18, 0, D_808010B4_suexpressjoint },
    { 42, 0, D_808010D8_suexpressjoint },
};

u8 D_8080110C_suexpressjoint[3][4] = {
    { 100, 0, 0, 0 },
    { 100, 0, 0, 0 },
    { 100, 0, 0, 0 },
};

Struct_suexpressjoint_pose D_80801118_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_808011A8_suexpressjoint[1] = { { 18, 1, D_80801118_suexpressjoint } };

u8 D_808011B0_suexpressjoint[5][4] = {
    { 30, 0, 0, 0 },
    { 0, 100, 0, 40 },
    { 0, 80, 100, 50 },
    { 0, 0, 50, 50 },
    { 0, 50, 0, 30 },
};

Struct_suexpressjoint_pose D_808011C4_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_80801254_suexpressjoint[1] = { { 18, 1, D_808011C4_suexpressjoint } };

u8 D_8080125C_suexpressjoint[3][4] = {
    { 50, 0, 0, 0 },
    { 0, 100, 0, 50 },
    { 0, 0, 100, 50 },
};

Struct_suexpressjoint_pose D_80801268_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_808012F8_suexpressjoint[1] = { { 18, 1, D_80801268_suexpressjoint } };

u8 D_80801300_suexpressjoint[3][4] = {
    { 50, 0, 0, 0 },
    { 0, 100, 0, 50 },
    { 0, 0, 100, 50 },
};

Struct_suexpressjoint_pose D_8080130C_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_8080139C_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_8080142C_suexpressjoint[2] = {
    { 41, 1, D_8080130C_suexpressjoint },
    { 42, 0, D_8080139C_suexpressjoint },
};

u8 D_8080143C_suexpressjoint[3][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 50 },
    { 0, 0, 100, 50 },
};

Struct_suexpressjoint_pose D_80801448_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 10.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 20.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 40.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 30.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_808014D8_suexpressjoint[1] = { { 42, 3, D_80801448_suexpressjoint } };

u8 D_808014E0_suexpressjoint[3][4] = {
    { 50, 0, 0, 0 },
    { 0, 100, 0, 50 },
    { 0, 0, 100, 50 },
};

Struct_suexpressjoint_pose D_808014EC_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 2.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_8080157C_suexpressjoint[1] = { { 18, 1, D_808014EC_suexpressjoint } };

u8 D_80801584_suexpressjoint[3][4] = {
    { 50, 0, 0, 0 },
    { 0, 100, 0, 50 },
    { 0, 0, 100, 50 },
};

Struct_suexpressjoint_pose D_80801590_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 9.0f, 0.0f, 6.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 9.0f, 0.0f, -6.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 10.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_80801620_suexpressjoint[1] = { { 18, 1, D_80801590_suexpressjoint } };

u8 D_80801628_suexpressjoint[3][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 0 },
    { 0, 0, 100, 0 },
};

Struct_suexpressjoint_pose D_80801634_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 9.0f, 0.0f, 6.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 9.0f, 0.0f, -6.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 10.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_808016C4_suexpressjoint[1] = { { 18, 1, D_80801634_suexpressjoint } };

u8 D_808016CC_suexpressjoint[4][4] = {
    { 100, 0, 0, 0 },
    { 0, 50, 0, 0 },
    { 0, 0, 50, 0 },
    { 0, 50, 0, 0 },
};

Struct_suexpressjoint_pose D_808016DC_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 3.0f, 0.0f, -2.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, 3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 4.0f, 0.0f, -3.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 5.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_pose D_8080176C_suexpressjoint[4] = {
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
    { { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f }, { 1.0f, 1.0f, 1.0f } },
};

Struct_suexpressjoint_joint D_808017FC_suexpressjoint[2] = {
    { 18, 1, D_808016DC_suexpressjoint },
    { 42, 0, D_8080176C_suexpressjoint },
};

u8 D_8080180C_suexpressjoint[3][4] = {
    { 100, 0, 0, 0 },
    { 0, 100, 0, 0 },
    { 0, 0, 100, 0 },
};

Struct_suexpressjoint_1818 D_80801818_suexpressjoint[22] = {
    { D_80800F18_suexpressjoint, D_80800F30_suexpressjoint, 12, 0, 3, 4 },
    { D_80800F18_suexpressjoint, D_80800F30_suexpressjoint, 13, 0, 3, 4 },
    { D_80800F18_suexpressjoint, D_80800F30_suexpressjoint, 14, 0, 3, 4 },
    { D_80800CE8_suexpressjoint, D_80800CF8_suexpressjoint, 16, 0, 2, 4 },
    { D_80800CE8_suexpressjoint, D_80800CF8_suexpressjoint, 119, 0, 2, 4 },
    { D_80800D54_suexpressjoint, D_80800D5C_suexpressjoint, 58, 1, 1, 2 },
    { D_80800BA4_suexpressjoint, D_80800BBC_suexpressjoint, 66, 1, 3, 3 },
    { D_80800FA0_suexpressjoint, D_80800FB0_suexpressjoint, 91, 0, 2, 3 },
    { D_80800F90_suexpressjoint, D_80800F98_suexpressjoint, 92, 0, 1, 2 },
    { D_80801094_suexpressjoint, D_808010AC_suexpressjoint, 117, 0, 3, 2 },
    { D_80801094_suexpressjoint, D_808010AC_suexpressjoint, 118, 0, 3, 2 },
    { D_808011A8_suexpressjoint, D_808011B0_suexpressjoint, 121, 0, 1, 4 },
    { D_80801254_suexpressjoint, D_8080125C_suexpressjoint, 122, 0, 1, 4 },
    { D_808012F8_suexpressjoint, D_80801300_suexpressjoint, 126, 0, 1, 4 },
    { D_808010FC_suexpressjoint, D_8080110C_suexpressjoint, 127, 0, 2, 1 },
    { D_8080142C_suexpressjoint, D_8080143C_suexpressjoint, 128, 0, 2, 4 },
    { D_808010FC_suexpressjoint, D_8080110C_suexpressjoint, 171, 0, 2, 1 },
    { D_808014D8_suexpressjoint, D_808014E0_suexpressjoint, 34, 0, 1, 4 },
    { D_8080157C_suexpressjoint, D_80801584_suexpressjoint, 174, 0, 1, 4 },
    { D_80801620_suexpressjoint, D_80801628_suexpressjoint, 64, 0, 1, 4 },
    { D_808016C4_suexpressjoint, D_808016CC_suexpressjoint, 111, 0, 1, 4 },
    { D_808017FC_suexpressjoint, D_8080180C_suexpressjoint, 175, 0, 2, 4 },
};

s32 suexpressjoint_findSet(s32 arg0) {
    s32 i;
    for (i = 0; i < 22; i++) {
        if (arg0 == D_80801818_suexpressjoint[i].unk8) {
            return i;
        }
    }
    return -1;
}

s32 suexpressjoint_getDataSize(s16 id) {
    s32 index;
    s32 value;

    index = suexpressjoint_findSet(id);

    if (index == -1) {
        return 0;
    }
    value = D_80801818_suexpressjoint[index].poseCount;
    return value + 0x20;
}

void suexpressjoint_setId(Struct_suexpressjoint_2 *arg0, s16 arg1) {
    arg0->unk4 = arg1;
    arg0->unk6 = suexpressjoint_findSet(arg0->unk4);
}

void suexpressjoint_resetWeights(Struct_suexpressjoint_2 *arg0, s16 arg1) {
    u8 *dst = arg0->unk20;
    s32 i;

    suexpressjoint_setId(arg0, arg1);
    arg0->unk8 = 0;
    for (i = 0; i < D_80801818_suexpressjoint[arg0->unk6].poseCount; i++) {
        *dst++ = D_80801818_suexpressjoint[arg0->unk6].weights[D_80801818_suexpressjoint[arg0->unk6].unkA][i];
    }
}

void suexpressjoint_updateWeights(ActorMarker *marker, Struct_suexpressjoint_2 *arg1, s32 arg2) {
    f32 targets[4];
    s32 index;
    s32 i;
    u8 *weight;
    f32 speed;

    arg1->unk1C = 0.0f;
    weight = arg1->unk20;
    index = D_80801818_suexpressjoint[arg1->unk6].unkA;
    if (arg2 && ncbaspline_getTextSoundId() == arg1->unk4) {
        index = ncbaspline_getActiveIndex() - 1;
        if (index < 0) {
            index = D_80801818_suexpressjoint[arg1->unk6].unkA;
        }
        if (ncbaspline_hasTextSoundEvent()) {
            arg1->unk0 = 0.05f;
        }
        if (arg1->unk0 > 0.0f) {
            arg1->unk0 -= time_getDelta();
        } else if (arg1->unk0 < 0.0f) {
            index = D_80801818_suexpressjoint[arg1->unk6].unkA;
            arg1->unk0 = 0.0f;
        }
        speed = (100 - arg1->unk8) * 0.2f;
        if (speed < 2.0f) {
            speed = 2.0f;
        }
        arg1->unk8 = ml_moveTowards_f(arg1->unk8, 100.0f, speed);
    } else {
        arg1->unk8 = arg1->unk8 - arg1->unk8 * 0.2f;
    }
    for (i = 0; i < D_80801818_suexpressjoint[arg1->unk6].poseCount; i++) {
        targets[i] = D_80801818_suexpressjoint[arg1->unk6].weights[index][i];
        *weight = (targets[i] - *weight) * 0.15f + *weight;
        arg1->unkC[i] = *weight * 0.01f;
        arg1->unk1C += arg1->unkC[i];
        weight++;
    }
    if (arg1->unk1C != 0.0f) {
        for (i = 0; i < D_80801818_suexpressjoint[arg1->unk6].poseCount; i++) {
            arg1->unkC[i] /= arg1->unk1C;
        }
    }
}

void suexpressjoint_applyPose(Struct_suexpressjoint_2 *arg0, Actor *actor) {
    f32 amount;
    s32 temp_s4;
    s32 i;
    f32 rotation[3];
    f32 position[3];
    f32 scale[3];
    s32 j;
    s32 k;

    amount = arg0->unk8 * 0.01f;
    temp_s4 = animMtxList_getBoneOverrides(actor_getAnimMtxList(actor));
    for (i = 0; i < D_80801818_suexpressjoint[arg0->unk6].jointCount; i++) {
        for (j = 0; j < 3; j++) {
            position[j] = 0.0f;
            rotation[j] = 0.0f;
            scale[j] = 0.0f;
            for (k = 0; k < D_80801818_suexpressjoint[arg0->unk6].poseCount; k++) {
                position[j] += D_80801818_suexpressjoint[arg0->unk6].joints[i].poses[k].position[j] * arg0->unkC[k];
                rotation[j] += D_80801818_suexpressjoint[arg0->unk6].joints[i].poses[k].rotation[j] * arg0->unkC[k];
                scale[j] += D_80801818_suexpressjoint[arg0->unk6].joints[i].poses[k].scale[j] * arg0->unkC[k];
            }
        }
        if (D_80801818_suexpressjoint[arg0->unk6].joints[i].flags & 1) {
            boneList_addRotation(temp_s4, D_80801818_suexpressjoint[arg0->unk6].joints[i].boneId, amount, rotation[0], rotation[1], rotation[2]);
        } else {
            boneList_addRotation(temp_s4, D_80801818_suexpressjoint[arg0->unk6].joints[i].boneId, -amount, rotation[0], rotation[1], rotation[2]);
        }
        if (D_80801818_suexpressjoint[arg0->unk6].joints[i].flags & 2) {
            boneList_addTranslation(temp_s4, D_80801818_suexpressjoint[arg0->unk6].joints[i].boneId, amount, position[0], position[1], position[2]);
        } else {
            boneList_addTranslation(temp_s4, D_80801818_suexpressjoint[arg0->unk6].joints[i].boneId, -amount, position[0], position[1], position[2]);
        }
        if (D_80801818_suexpressjoint[arg0->unk6].joints[i].flags & 4) {
            boneList_addScale(temp_s4, D_80801818_suexpressjoint[arg0->unk6].joints[i].boneId, amount, scale[0], scale[1], scale[2]);
        } else {
            boneList_addScale(temp_s4, D_80801818_suexpressjoint[arg0->unk6].joints[i].boneId, -amount, scale[0], scale[1], scale[2]);
        }
    }
}
