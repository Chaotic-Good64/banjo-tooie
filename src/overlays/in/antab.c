#include "common.h"

typedef struct {
    s16 animId;
    s16 stepsId; // 0 ends the list
} Struct_inantab_AnimSteps;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 *unk10;
    u8 unk14;
    u8 unk15;
} Struct_inantab_Sound;

void _anSeq_PushStep_2Arg(s16 *, f32, void *, s32, s32);
void _anseq_pushStep3Args(s16 *, f32, void *, s32, s32, s32);
void _anseq_pushStep4Args(s16 *, f32, void *, s32, s32, s32, s32);
void _chanim_addSetStep(s16 *, f32, s32, s32, s32);
void _chanim_addRandomStep(s16 *, f32, s32, s32, s32);
void sky_setAppendageVisibility(s32, s32);
void _inantab_entrypoint_0(void);
void _inantab_setRandomDuration(s32, s32, s32, s32);
void _inantab_entrypoint_2(s32, s32);
void _inantab_startCameraShake(s32, s32, s32);
void _indrv_audio_playEvent(s32, s32, s32);
void _indrv_fx_play(s32, s32, s32);
void _indrv_lights_applyCommand(s32, s32, s32);
s32 inantab_addCommonSteps(s32 stepsId, s16 *seq, s32 marker);
s32 inantab_addAnimationSteps(s32 stepsId, s16 *seq, s32 marker);
void event_sendToActorByMarker(s32, s32, s32);
void mapModel_setAppendageVisibility(void);
void camShake_setStrength(s32, f32);
void camShake_rampStrength(s32, f32, f32);
void camShake_setDecay(s32, f32);
s32 camShake_new(s32);
s32 camShake_playCurve(s32, f32, f32, f32 *, void *, s16);
s32 actor_setAnimDuration(s32, f32);
s32 actorList_getFromMarker();
f32 rand_fBounded(f32, f32);

// Adds the same step at every time in the table (times are fractions of the animation)
#define EACH_TIME(times, step)                                          \
    {                                                                   \
        s32 i;                                                          \
        for (i = 0; i < (s32) (sizeof(times) / sizeof(times[0])); i++) {\
            step;                                                       \
        }                                                               \
    }

Struct_inantab_AnimSteps D_80806A90_inantab[6] = {
    { 0x4DD, 76 },
    { 0x4EC, 77 },
    { 0x4ED, 80 },
    { 0x4EE, 78 },
    { 0x4EF, 79 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806AA8_inantab[2] = {
    { 0x388, 4 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806AB0_inantab[2] = {
    { 0x388, 2 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806AB8_inantab[2] = {
    { 0x388, 2 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806AC0_inantab[2] = {
    { 0x388, 3 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806AC8_inantab[2] = {
    { 0x388, 1 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806AD0_inantab[2] = {
    { 0x388, 5 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806AD8_inantab[18] = {
    { 0x388, 6 },
    { 0x419, 43 },
    { 0xB4, 44 },
    { 0x44B, 45 },
    { 0x461, 46 },
    { 0x462, 47 },
    { 0x467, 48 },
    { 0x465, 49 },
    { 0x468, 50 },
    { 0x46A, 51 },
    { 0x51F, 90 },
    { 0x4F5, 91 },
    { 0x4F6, 91 },
    { 0x50F, 91 },
    { 0x514, 91 },
    { 0x473, 91 },
    { 0xB5, 91 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806B20_inantab[2] = {
    { 0x388, 7 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806B28_inantab[2] = {
    { 0x3A5, 8 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806B30_inantab[4] = {
    { 0x388, 9 },
    { 0x38F, 15 },
    { 0x408, 23 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806B40_inantab[2] = {
    { 0x408, 10 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806B48_inantab[18] = {
    { 0xC, 54 },
    { 0x409, 11 },
    { 0x472, 52 },
    { 0x471, 53 },
    { 0x490, 54 },
    { 0x48E, 56 },
    { 0x6F, 54 },
    { 0xAE, 54 },
    { 0xA4, 106 },
    { 0x52D, 54 },
    { 0x52E, 54 },
    { 0x52F, 54 },
    { 0x530, 54 },
    { 0x520, 54 },
    { 0x521, 54 },
    { 0x522, 54 },
    { 0x536, 98 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806B90_inantab[31] = {
    { 0x40B, 12 },
    { 0x46B, 12 },
    { 0x46C, 12 },
    { 0x46D, 12 },
    { 0x46E, 12 },
    { 0x46F, 12 },
    { 0x45F, 29 },
    { 0x460, 30 },
    { 0x510, 86 },
    { 0x517, 92 },
    { 0x518, 92 },
    { 0x519, 93 },
    { 0x51A, 89 },
    { 0x51D, 92 },
    { 0x511, 86 },
    { 0x512, 86 },
    { 0x513, 100 },
    { 0x515, 87 },
    { 0x516, 87 },
    { 0x2C8, 74 },
    { 0x51E, 74 },
    { 0x524, 74 },
    { 0x525, 74 },
    { 0x526, 74 },
    { 0x527, 74 },
    { 0x537, 74 },
    { 0x538, 75 },
    { 0x50A, 83 },
    { 0x50B, 83 },
    { 0x50C, 83 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C0C_inantab[2] = {
    { 0x3AB, 13 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C14_inantab[4] = {
    { 0x388, 14 },
    { 0x4F, 96 },
    { 0x475, 99 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C24_inantab[5] = {
    { 0x40F, 16 },
    { 0x411, 17 },
    { 0x412, 18 },
    { 0x448, 26 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C38_inantab[9] = {
    { 0x415, 19 },
    { 0x414, 20 },
    { 0x417, 21 },
    { 0x4F0, 81 },
    { 0x4F1, 82 },
    { 0x45A, 19 },
    { 0x45E, 19 },
    { 0x50E, 81 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C5C_inantab[3] = {
    { 0x422, 22 },
    { 0x474, 57 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C68_inantab[2] = {
    { 0x413, 24 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C70_inantab[2] = {
    { 0x388, 25 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806C78_inantab[16] = {
    { 0x388, 27 },
    { 0x38F, 40 },
    { 0x390, 41 },
    { 0x40C, 42 },
    { 0x8F, 58 },
    { 0x39B, 59 },
    { 0x39C, 60 },
    { 0x3A2, 61 },
    { 0x3A5, 62 },
    { 0x53, 68 },
    { 0x417, 69 },
    { 0x418, 70 },
    { 0x419, 88 },
    { 0x3AA, 95 },
    { 0x452, 94 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806CB8_inantab[2] = {
    { 0x388, 28 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806CC0_inantab[9] = {
    { 0x446, 31 },
    { 0x449, 32 },
    { 0x44A, 33 },
    { 0x451, 34 },
    { 0x44F, 35 },
    { 0x450, 36 },
    { 0x492, 55 },
    { 0x454, 38 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806CE4_inantab[3] = {
    { 0x452, 37 },
    { 0x541, 103 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806CF0_inantab[2] = {
    { 0x388, 39 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806CF8_inantab[6] = {
    { 0x388, 63 },
    { 0x38F, 64 },
    { 0x390, 65 },
    { 0x25C, 66 },
    { 0x264, 67 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806D10_inantab[4] = {
    { 0x388, 71 },
    { 0x38F, 72 },
    { 0x390, 73 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806D20_inantab[6] = {
    { 0x4FD, 84 },
    { 0x502, 85 },
    { 0x509, 84 },
    { 0x535, 97 },
    { 0x533, 97 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806D38_inantab[2] = {
    { 0x4F4, 101 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806D40_inantab[2] = {
    { 0x540, 102 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806D48_inantab[2] = {
    { 0x388, 104 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806D50_inantab[2] = {
    { 0x388, 105 },
    { 0, 0 },
};

Struct_inantab_AnimSteps D_80806D58_inantab[2] = {
    { 0x6F, 107 },
    { 0, 0 },
};

Struct_inantab_AnimSteps *D_80806D60_inantab[34] = {
    D_80806AB8_inantab,
    D_80806AC0_inantab,
    D_80806AC8_inantab,
    D_80806AB0_inantab,
    D_80806AA8_inantab,
    D_80806AD0_inantab,
    D_80806AD8_inantab,
    D_80806B20_inantab,
    D_80806B28_inantab,
    D_80806B30_inantab,
    D_80806B40_inantab,
    D_80806B48_inantab,
    D_80806B90_inantab,
    D_80806C0C_inantab,
    D_80806C14_inantab,
    D_80806C24_inantab,
    D_80806C38_inantab,
    D_80806C5C_inantab,
    D_80806C68_inantab,
    D_80806C70_inantab,
    D_80806C78_inantab,
    D_80806CB8_inantab,
    D_80806CC0_inantab,
    D_80806CE4_inantab,
    D_80806CF0_inantab,
    D_80806CF8_inantab,
    D_80806D10_inantab,
    D_80806A90_inantab,
    D_80806D20_inantab,
    D_80806D38_inantab,
    D_80806D40_inantab,
    D_80806D48_inantab,
    D_80806D50_inantab,
    D_80806D58_inantab,
};

f32 D_80806DE8_inantab[3][2] = {
    { 0.0f, 0.0f },
    { 0.7f, 1.0f },
    { 1.0f, 1.0f },
};

f32 D_80806E00_inantab[3][2] = {
    { 0.0f, 0.0f },
    { 0.7f, 1.0f },
    { 1.0f, 1.0f },
};

f32 D_80806E18_inantab[3][2] = {
    { 0.0f, 1.0f },
    { 0.5f, 1.0f },
    { 1.0f, 1.0f },
};

Struct_inantab_Sound D_80806E30_inantab[14] = {
    { 3.5f, 0.02f, 20.0f, 0.001f, NULL, 0, 0 },
    { 0.9f, 0.001f, 40.0f, 0.001f, NULL, 0, 0 },
    { 2.2f, 0.001f, 17.7f, 0.9f, NULL, 0, 0 },
    { 1.8f, 0.001f, 0.28f, 0.8f, NULL, 0, 0 },
    { 4.8f, 0.001f, 0.28f, 0.8f, NULL, 0, 0 },
    { 24.8f, 0.001f, 0.75f, 0.7f, NULL, 0, 2 },
    { 0.8f, 0.0f, 20.0f, 0.0f, D_80806E00_inantab, 3, 0 },
    { 0.2f, 0.0f, 4.0f, 0.0f, D_80806E00_inantab, 3, 0 },
    { 2.2f, 0.0f, 16.0f, 0.0f, D_80806DE8_inantab, 3, 0 },
    { 70.8f, 0.001f, 0.35f, 0.5f, NULL, 0, 2 },
    { 5.5f, 0.0f, 9.0f, 0.0f, D_80806E18_inantab, 3, 0 },
    { 8.6f, 0.0f, 9.0f, 0.0f, D_80806E18_inantab, 3, 0 },
    { 5.5f, 0.0f, 30.0f, 0.0f, D_80806E18_inantab, 3, 0 },
    { 1.5f, 0.0f, 8.0f, 0.0f, D_80806E18_inantab, 3, 0 },
};

f32 D_80806F80_inantab[3] = { 0.2f, 0.24f, 0.26f };
f32 D_80806F8C_inantab[3] = { 0.22f, 0.25f, 0.27f };
f32 D_80806F98_inantab[3] = { 0.3f, 0.33f, 0.35f };
f32 D_80806FA4_inantab[3] = { 0.31f, 0.34f, 0.36f };

f32 D_80806FB0_inantab[10] = {
    0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f,
    0.91f, 0.93f,
};

f32 D_80806FD8_inantab[2] = { 0.265f, 0.865f };

f32 D_80806FE0_inantab[22] = {
    0.2f, 0.24f, 0.26f, 0.22f, 0.25f, 0.27f, 0.3f, 0.33f,
    0.35f, 0.31f, 0.34f, 0.36f, 0.8f, 0.83f, 0.85f, 0.81f,
    0.84f, 0.86f, 0.9f, 0.93f, 0.91f, 0.93f,
};

f32 D_80807038_inantab[2] = { 0.265f, 0.865f };
f32 D_80807040_inantab[3] = { 0.2f, 0.24f, 0.26f };
f32 D_8080704C_inantab[3] = { 0.22f, 0.25f, 0.27f };
f32 D_80807058_inantab[3] = { 0.3f, 0.33f, 0.35f };
f32 D_80807064_inantab[3] = { 0.31f, 0.34f, 0.36f };
f32 D_80807070_inantab[3] = { 0.2f, 0.24f, 0.26f };
f32 D_8080707C_inantab[3] = { 0.22f, 0.25f, 0.27f };
f32 D_80807088_inantab[3] = { 0.3f, 0.33f, 0.35f };
f32 D_80807094_inantab[3] = { 0.31f, 0.34f, 0.36f };

f32 D_808070A0_inantab[10] = {
    0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f,
    0.91f, 0.93f,
};

f32 D_808070C8_inantab[2] = { 0.265f, 0.865f };
f32 D_808070D0_inantab[1] = { 0.33f };

f32 D_808070D4_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_808070F8_inantab[10] = {
    0.05f, 0.15f, 0.25f, 0.35f, 0.45f, 0.55f, 0.65f, 0.75f,
    0.85f, 0.95f,
};

f32 D_80807120_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_80807144_inantab[10] = {
    0.05f, 0.15f, 0.25f, 0.35f, 0.45f, 0.55f, 0.65f, 0.75f,
    0.85f, 0.95f,
};

f32 D_8080716C_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_80807190_inantab[10] = {
    0.05f, 0.15f, 0.25f, 0.35f, 0.45f, 0.55f, 0.65f, 0.75f,
    0.85f, 0.95f,
};

f32 D_808071B8_inantab[2] = { 0.25f, 0.75f };
f32 D_808071C0_inantab[2] = { 0.25f, 0.75f };

f32 D_808071C8_inantab[28] = {
    0.33f, 0.34f, 0.35f, 0.36f, 0.37f, 0.38f, 0.39f, 0.4f,
    0.41f, 0.42f, 0.43f, 0.44f, 0.45f, 0.46f, 0.47f, 0.48f,
    0.49f, 0.5f, 0.51f, 0.52f, 0.53f, 0.54f, 0.55f, 0.56f,
    0.57f, 0.58f, 0.59f, 0.6f,
};

f32 D_80807238_inantab[4] = { 0.2805f, 0.2937f, 0.3076f, 0.3336f };
f32 D_80807248_inantab[2] = { 0.1247f, 0.1561f };
f32 D_80807250_inantab[4] = { 0.2551f, 0.2702f, 0.2877f, 0.3055f };
f32 D_80807260_inantab[3] = { 0.375f, 0.3806f, 0.4063f };
f32 D_8080726C_inantab[2] = { 0.2145f, 0.2459f };
f32 D_80807274_inantab[3] = { 0.3536f, 0.373f, 0.393f };
f32 D_80807280_inantab[3] = { 0.2f, 0.24f, 0.26f };
f32 D_8080728C_inantab[3] = { 0.22f, 0.25f, 0.27f };
f32 D_80807298_inantab[3] = { 0.3f, 0.33f, 0.35f };
f32 D_808072A4_inantab[3] = { 0.31f, 0.34f, 0.36f };

f32 D_808072B0_inantab[10] = {
    0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f,
    0.91f, 0.93f,
};

f32 D_808072D8_inantab[2] = { 0.265f, 0.865f };

f32 D_808072E0_inantab[11] = {
    0.01f, 0.01f, 0.03f, 0.05f, 0.07f, 0.09f, 0.11f, 0.13f,
    0.15f, 0.17f, 0.19f,
};

f32 D_8080730C_inantab[18] = {
    0.01f, 0.19f, 0.21f, 0.23f, 0.25f, 0.27f, 0.29f, 0.31f,
    0.33f, 0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f, 0.47f,
    0.49f, 0.51f,
};

f32 D_80807354_inantab[21] = {
    0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f, 0.47f, 0.49f,
    0.51f, 0.53f, 0.55f, 0.57f, 0.59f, 0.61f, 0.63f, 0.65f,
    0.67f, 0.69f, 0.71f, 0.73f, 0.75f,
};

f32 D_808073A8_inantab[44] = {
    0.01f, 0.01f, 0.03f, 0.05f, 0.07f, 0.09f, 0.11f, 0.13f,
    0.15f, 0.17f, 0.19f, 0.21f, 0.23f, 0.25f, 0.27f, 0.29f,
    0.31f, 0.33f, 0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f,
    0.47f, 0.49f, 0.51f, 0.53f, 0.55f, 0.57f, 0.59f, 0.61f,
    0.63f, 0.65f, 0.67f, 0.69f, 0.71f, 0.73f, 0.75f, 0.77f,
    0.79f, 0.81f, 0.83f, 0.85f,
};

f32 D_80807458_inantab[21] = {
    0.35f, 0.37f, 0.39f, 0.41f, 0.43f, 0.45f, 0.47f, 0.49f,
    0.51f, 0.53f, 0.55f, 0.57f, 0.59f, 0.61f, 0.63f, 0.65f,
    0.67f, 0.69f, 0.71f, 0.73f, 0.75f,
};

f32 D_808074AC_inantab[12] = {
    0.77f, 0.79f, 0.81f, 0.83f, 0.85f, 0.87f, 0.89f, 0.91f,
    0.93f, 0.95f, 0.97f, 0.99f,
};

f32 D_808074DC_inantab[3] = { 0.3f, 0.6f, 0.9f };

f32 D_808074E8_inantab[19] = {
    0.05f, 0.1f, 0.15f, 0.2f, 0.25f, 0.3f, 0.35f, 0.4f,
    0.45f, 0.5f, 0.55f, 0.6f, 0.65f, 0.7f, 0.75f, 0.8f,
    0.85f, 0.9f, 0.95f,
};

f32 D_80807534_inantab[10] = {
    0.3f, 0.35f, 0.4f, 0.45f, 0.5f, 0.55f, 0.6f, 0.65f,
    0.7f, 0.75f,
};

f32 D_8080755C_inantab[1] = { 0.8f };
f32 D_80807560_inantab[3] = { 0.2f, 0.24f, 0.26f };
f32 D_8080756C_inantab[3] = { 0.22f, 0.25f, 0.27f };
f32 D_80807578_inantab[3] = { 0.3f, 0.33f, 0.35f };
f32 D_80807584_inantab[3] = { 0.31f, 0.34f, 0.36f };

f32 D_80807590_inantab[10] = {
    0.8f, 0.83f, 0.85f, 0.81f, 0.84f, 0.86f, 0.9f, 0.93f,
    0.91f, 0.93f,
};

f32 D_808075B8_inantab[2] = { 0.265f, 0.865f };
f32 D_808075C0_inantab[3] = { 0.3f, 0.6f, 0.9f };

f32 D_808075CC_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_808075F0_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_80807614_inantab[1] = { 0.01f };
f32 D_80807618_inantab[1] = { 0.01f };

f32 D_8080761C_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_80807640_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_80807664_inantab[8] = { 0.68f, 0.69f, 0.7f, 0.71f, 0.72f, 0.73f, 0.74f, 0.75f };

f32 D_80807684_inantab[21] = {
    0.24f, 0.26f, 0.28f, 0.3f, 0.32f, 0.34f, 0.36f, 0.38f,
    0.4f, 0.42f, 0.44f, 0.46f, 0.48f, 0.5f, 0.52f, 0.54f,
    0.56f, 0.58f, 0.6f, 0.62f, 0.64f,
};

f32 D_808076D8_inantab[17] = {
    0.66f, 0.68f, 0.7f, 0.72f, 0.74f, 0.76f, 0.78f, 0.8f,
    0.82f, 0.84f, 0.86f, 0.88f, 0.9f, 0.92f, 0.94f, 0.96f,
    0.98f,
};

f32 D_8080771C_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_80807740_inantab[9] = {
    0.1f, 0.2f, 0.3f, 0.4f, 0.5f, 0.6f, 0.7f, 0.8f,
    0.9f,
};

f32 D_80807764_inantab[1] = { 0.1f };
f32 D_80807768_inantab[1] = { 0.1f };
f32 D_8080776C_inantab[1] = { 0.15f };
f32 D_80807770_inantab[3] = { 0.7f, 0.7025f, 0.705f };
f32 D_8080777C_inantab[1] = { 0.1f };

void inantab_entrypoint_0(void) {
    mapModel_setAppendageVisibility();
}

// Queues the steps (model parts, sounds, effects, lights) of one intro cutscene animation; returns 0 if the id is not in here
s32 inantab_addCommonSteps(s32 stepsId, s16 *seq, s32 marker) {
    if (&marker) {} // needed to match: keeps marker on the stack
    switch (stepsId) {
        case 1:
            EACH_TIME(D_80806F80_inantab, _anSeq_PushStep_2Arg(seq, D_80806F80_inantab[i], sky_setAppendageVisibility, 1, 1));
            EACH_TIME(D_80806F8C_inantab, _anSeq_PushStep_2Arg(seq, D_80806F8C_inantab[i], sky_setAppendageVisibility, 1, 0));
            EACH_TIME(D_80806F80_inantab, _anSeq_PushStep_2Arg(seq, D_80806F80_inantab[i], sky_setAppendageVisibility, 2, 1));
            EACH_TIME(D_80806F8C_inantab, _anSeq_PushStep_2Arg(seq, D_80806F8C_inantab[i], sky_setAppendageVisibility, 2, 0));
            EACH_TIME(D_80806F80_inantab, _anSeq_PushStep_2Arg(seq, D_80806F80_inantab[i], sky_setAppendageVisibility, 3, 1));
            EACH_TIME(D_80806F8C_inantab, _anSeq_PushStep_2Arg(seq, D_80806F8C_inantab[i], sky_setAppendageVisibility, 3, 0));
            EACH_TIME(D_80806F98_inantab, _anSeq_PushStep_2Arg(seq, D_80806F98_inantab[i], sky_setAppendageVisibility, 4, 1));
            EACH_TIME(D_80806FA4_inantab, _anSeq_PushStep_2Arg(seq, D_80806FA4_inantab[i], sky_setAppendageVisibility, 4, 0));
            EACH_TIME(D_80806F98_inantab, _anSeq_PushStep_2Arg(seq, D_80806F98_inantab[i], sky_setAppendageVisibility, 5, 1));
            EACH_TIME(D_80806FA4_inantab, _anSeq_PushStep_2Arg(seq, D_80806FA4_inantab[i], sky_setAppendageVisibility, 5, 0));
            EACH_TIME(D_80806F98_inantab, _anSeq_PushStep_2Arg(seq, D_80806F98_inantab[i], sky_setAppendageVisibility, 6, 1));
            EACH_TIME(D_80806FA4_inantab, _anSeq_PushStep_2Arg(seq, D_80806FA4_inantab[i], sky_setAppendageVisibility, 6, 0));
            EACH_TIME(D_80806F80_inantab, _anseq_pushStep3Args(seq, D_80806F80_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806F8C_inantab, _anseq_pushStep3Args(seq, D_80806F8C_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x6D87FF00, 25));
            EACH_TIME(D_80806F98_inantab, _anseq_pushStep3Args(seq, D_80806F98_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806FA4_inantab, _anseq_pushStep3Args(seq, D_80806FA4_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x6D87FF00, 25));
            EACH_TIME(D_80806F80_inantab, _anseq_pushStep3Args(seq, D_80806F80_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806F8C_inantab, _anseq_pushStep3Args(seq, D_80806F8C_inantab[i], _indrv_lights_applyCommand, 0x20000, 0, 25));
            EACH_TIME(D_80806F98_inantab, _anseq_pushStep3Args(seq, D_80806F98_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806FA4_inantab, _anseq_pushStep3Args(seq, D_80806FA4_inantab[i], _indrv_lights_applyCommand, 0x20000, 0, 25));
            EACH_TIME(D_80806F80_inantab, _anseq_pushStep3Args(seq, D_80806F80_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806F8C_inantab, _anseq_pushStep3Args(seq, D_80806F8C_inantab[i], _indrv_lights_applyCommand, 0x30000, 0, 25));
            EACH_TIME(D_80806F98_inantab, _anseq_pushStep3Args(seq, D_80806F98_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806FA4_inantab, _anseq_pushStep3Args(seq, D_80806FA4_inantab[i], _indrv_lights_applyCommand, 0x30000, 0, 25));
            EACH_TIME(D_80806F80_inantab, _anseq_pushStep3Args(seq, D_80806F80_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806F8C_inantab, _anseq_pushStep3Args(seq, D_80806F8C_inantab[i], _indrv_lights_applyCommand, 0x40000, 0, 25));
            EACH_TIME(D_80806F98_inantab, _anseq_pushStep3Args(seq, D_80806F98_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806FA4_inantab, _anseq_pushStep3Args(seq, D_80806FA4_inantab[i], _indrv_lights_applyCommand, 0x40000, 0, 25));
            EACH_TIME(D_80806F80_inantab, _anseq_pushStep3Args(seq, D_80806F80_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806F8C_inantab, _anseq_pushStep3Args(seq, D_80806F8C_inantab[i], _indrv_lights_applyCommand, 0x70000, 0, 25));
            EACH_TIME(D_80806F98_inantab, _anseq_pushStep3Args(seq, D_80806F98_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x7CCBFF00, 0));
            EACH_TIME(D_80806FA4_inantab, _anseq_pushStep3Args(seq, D_80806FA4_inantab[i], _indrv_lights_applyCommand, 0x70000, 0, 25));
            EACH_TIME(D_80806FD8_inantab, _anseq_pushStep3Args(seq, D_80806FD8_inantab[i], _indrv_audio_playEvent, marker, 1, -2));
            break;
        case 43:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 0);
            break;
        case 44:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 0);
            break;
        case 45:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 0);
            break;
        case 46:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 0);
            break;
        case 47:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 0);
            break;
        case 48:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 1);
            break;
        case 49:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 1);
            break;
        case 50:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 1);
            break;
        case 51:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 1);
            break;
        case 90:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 9, 1);
            _chanim_addSetStep(seq, 0.98f, marker, 9, 0);
            break;
        case 91:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 9, 0);
            break;
        case 7:
            EACH_TIME(D_80807038_inantab, _anseq_pushStep3Args(seq, D_80807038_inantab[i], _indrv_audio_playEvent, marker, 2, -2));
            break;
        case 8:
            EACH_TIME(D_80807040_inantab, _chanim_addSetStep(seq, D_80807040_inantab[i], marker, 1, 1));
            EACH_TIME(D_8080704C_inantab, _chanim_addSetStep(seq, D_8080704C_inantab[i], marker, 1, 0));
            EACH_TIME(D_80807058_inantab, _chanim_addSetStep(seq, D_80807058_inantab[i], marker, 1, 1));
            EACH_TIME(D_80807064_inantab, _chanim_addSetStep(seq, D_80807064_inantab[i], marker, 1, 0));
            break;
        case 9:
            EACH_TIME(D_80807070_inantab, _anSeq_PushStep_2Arg(seq, D_80807070_inantab[i], sky_setAppendageVisibility, 1, 1));
            EACH_TIME(D_8080707C_inantab, _anSeq_PushStep_2Arg(seq, D_8080707C_inantab[i], sky_setAppendageVisibility, 1, 0));
            EACH_TIME(D_80807070_inantab, _anSeq_PushStep_2Arg(seq, D_80807070_inantab[i], sky_setAppendageVisibility, 2, 1));
            EACH_TIME(D_8080707C_inantab, _anSeq_PushStep_2Arg(seq, D_8080707C_inantab[i], sky_setAppendageVisibility, 2, 0));
            EACH_TIME(D_80807070_inantab, _anSeq_PushStep_2Arg(seq, D_80807070_inantab[i], sky_setAppendageVisibility, 3, 1));
            EACH_TIME(D_8080707C_inantab, _anSeq_PushStep_2Arg(seq, D_8080707C_inantab[i], sky_setAppendageVisibility, 3, 0));
            EACH_TIME(D_80807070_inantab, _anSeq_PushStep_2Arg(seq, D_80807070_inantab[i], sky_setAppendageVisibility, 4, 1));
            EACH_TIME(D_8080707C_inantab, _anSeq_PushStep_2Arg(seq, D_8080707C_inantab[i], sky_setAppendageVisibility, 4, 0));
            EACH_TIME(D_80807070_inantab, _anSeq_PushStep_2Arg(seq, D_80807070_inantab[i], sky_setAppendageVisibility, 5, 1));
            EACH_TIME(D_8080707C_inantab, _anSeq_PushStep_2Arg(seq, D_8080707C_inantab[i], sky_setAppendageVisibility, 5, 0));
            EACH_TIME(D_80807070_inantab, _anSeq_PushStep_2Arg(seq, D_80807070_inantab[i], sky_setAppendageVisibility, 6, 1));
            EACH_TIME(D_8080707C_inantab, _anSeq_PushStep_2Arg(seq, D_8080707C_inantab[i], sky_setAppendageVisibility, 6, 0));
            EACH_TIME(D_80807088_inantab, _anSeq_PushStep_2Arg(seq, D_80807088_inantab[i], sky_setAppendageVisibility, 1, 1));
            EACH_TIME(D_80807094_inantab, _anSeq_PushStep_2Arg(seq, D_80807094_inantab[i], sky_setAppendageVisibility, 1, 0));
            EACH_TIME(D_80807088_inantab, _anSeq_PushStep_2Arg(seq, D_80807088_inantab[i], sky_setAppendageVisibility, 2, 1));
            EACH_TIME(D_80807094_inantab, _anSeq_PushStep_2Arg(seq, D_80807094_inantab[i], sky_setAppendageVisibility, 2, 0));
            EACH_TIME(D_80807088_inantab, _anSeq_PushStep_2Arg(seq, D_80807088_inantab[i], sky_setAppendageVisibility, 3, 1));
            EACH_TIME(D_80807094_inantab, _anSeq_PushStep_2Arg(seq, D_80807094_inantab[i], sky_setAppendageVisibility, 3, 0));
            EACH_TIME(D_80807088_inantab, _anSeq_PushStep_2Arg(seq, D_80807088_inantab[i], sky_setAppendageVisibility, 4, 1));
            EACH_TIME(D_80807094_inantab, _anSeq_PushStep_2Arg(seq, D_80807094_inantab[i], sky_setAppendageVisibility, 4, 0));
            EACH_TIME(D_80807088_inantab, _anSeq_PushStep_2Arg(seq, D_80807088_inantab[i], sky_setAppendageVisibility, 5, 1));
            EACH_TIME(D_80807094_inantab, _anSeq_PushStep_2Arg(seq, D_80807094_inantab[i], sky_setAppendageVisibility, 5, 0));
            EACH_TIME(D_80807088_inantab, _anSeq_PushStep_2Arg(seq, D_80807088_inantab[i], sky_setAppendageVisibility, 6, 1));
            EACH_TIME(D_80807094_inantab, _anSeq_PushStep_2Arg(seq, D_80807094_inantab[i], sky_setAppendageVisibility, 6, 0));
            EACH_TIME(D_80807070_inantab, _anseq_pushStep3Args(seq, D_80807070_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x95AFFF00, 0));
            EACH_TIME(D_8080707C_inantab, _anseq_pushStep3Args(seq, D_8080707C_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x6D87FF00, 25));
            EACH_TIME(D_80807088_inantab, _anseq_pushStep3Args(seq, D_80807088_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x95AFFF00, 0));
            EACH_TIME(D_80807094_inantab, _anseq_pushStep3Args(seq, D_80807094_inantab[i], _indrv_lights_applyCommand, 0x10000, 0x6D87FF00, 25));
            EACH_TIME(D_80807070_inantab, _anseq_pushStep3Args(seq, D_80807070_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x95AFFF00, 0));
            EACH_TIME(D_8080707C_inantab, _anseq_pushStep3Args(seq, D_8080707C_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x6D87FF00, 25));
            EACH_TIME(D_80807088_inantab, _anseq_pushStep3Args(seq, D_80807088_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x95AFFF00, 0));
            EACH_TIME(D_80807094_inantab, _anseq_pushStep3Args(seq, D_80807094_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x6D87FF00, 25));
            EACH_TIME(D_80807070_inantab, _anseq_pushStep3Args(seq, D_80807070_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x95AFFF00, 0));
            EACH_TIME(D_8080707C_inantab, _anseq_pushStep3Args(seq, D_8080707C_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x6D87FF00, 25));
            EACH_TIME(D_80807088_inantab, _anseq_pushStep3Args(seq, D_80807088_inantab[i], _indrv_lights_applyCommand, 0x30000, 0xAECBFF00, 0));
            EACH_TIME(D_80807094_inantab, _anseq_pushStep3Args(seq, D_80807094_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x6D87FF00, 25));
            EACH_TIME(D_80807070_inantab, _anseq_pushStep3Args(seq, D_80807070_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x95AFFF00, 0));
            EACH_TIME(D_8080707C_inantab, _anseq_pushStep3Args(seq, D_8080707C_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x6D87FF00, 25));
            EACH_TIME(D_80807088_inantab, _anseq_pushStep3Args(seq, D_80807088_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x7CCBFF00, 0));
            EACH_TIME(D_80807094_inantab, _anseq_pushStep3Args(seq, D_80807094_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x6D87FF00, 25));
            EACH_TIME(D_80807070_inantab, _anseq_pushStep3Args(seq, D_80807070_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x95AFFF00, 0));
            EACH_TIME(D_8080707C_inantab, _anseq_pushStep3Args(seq, D_8080707C_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x6D87FF00, 25));
            EACH_TIME(D_80807088_inantab, _anseq_pushStep3Args(seq, D_80807088_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x7CCBFF00, 0));
            EACH_TIME(D_80807094_inantab, _anseq_pushStep3Args(seq, D_80807094_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x6D87FF00, 25));
            EACH_TIME(D_80807070_inantab, _anseq_pushStep3Args(seq, D_80807070_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x95AFFF00, 0));
            EACH_TIME(D_8080707C_inantab, _anseq_pushStep3Args(seq, D_8080707C_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x6D87FF00, 25));
            EACH_TIME(D_80807088_inantab, _anseq_pushStep3Args(seq, D_80807088_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x95AFFF00, 0));
            EACH_TIME(D_80807094_inantab, _anseq_pushStep3Args(seq, D_80807094_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x6D87FF00, 25));
            EACH_TIME(D_80807070_inantab, _anseq_pushStep3Args(seq, D_80807070_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x95AFFF00, 0));
            EACH_TIME(D_8080707C_inantab, _anseq_pushStep3Args(seq, D_8080707C_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x6D87FF00, 25));
            EACH_TIME(D_80807088_inantab, _anseq_pushStep3Args(seq, D_80807088_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x95AFFF00, 0));
            EACH_TIME(D_80807094_inantab, _anseq_pushStep3Args(seq, D_80807094_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x6D87FF00, 25));
            EACH_TIME(D_808070C8_inantab, _anseq_pushStep3Args(seq, D_808070C8_inantab[i], _indrv_audio_playEvent, marker, 1, -2));
            break;
        case 10:
            EACH_TIME(D_808070D0_inantab, _anseq_pushStep3Args(seq, D_808070D0_inantab[i], _indrv_lights_applyCommand, 0x60000, 0xFF0000, 256));
            break;
        case 25:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 6, -1);
            break;
        case 11:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 9, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 10, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 11, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 0);
            break;
        case 52:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 9, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 10, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 11, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 0);
            break;
        case 53:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 9, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 10, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 11, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 0);
            break;
        case 56:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 9, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 10, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 11, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 0);
            break;
        case 54:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 9, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 10, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 11, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 0);
            break;
        case 98:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 9, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 10, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 11, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 6, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 1);
            break;
        case 106:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 50, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 51, 1);
            break;
        case 107:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 9, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 10, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 11, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 0);
            break;
        case 12:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            break;
        case 92:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            break;
        case 93:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            EACH_TIME(D_808070D4_inantab, _anseq_pushStep3Args(seq, D_808070D4_inantab[i], _indrv_fx_play, marker, 23, 6));
            EACH_TIME(D_808070F8_inantab, _anseq_pushStep3Args(seq, D_808070F8_inantab[i], _indrv_fx_play, marker, 23, 6));
            _anseq_pushStep3Args(seq, 0.9152f, _inantab_startCameraShake, marker, 3, -1);
            break;
        case 29:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            EACH_TIME(D_80807120_inantab, _anseq_pushStep3Args(seq, D_80807120_inantab[i], _indrv_fx_play, marker, 13, 5));
            EACH_TIME(D_80807120_inantab, _anseq_pushStep3Args(seq, D_80807120_inantab[i], _indrv_fx_play, marker, 13, 6));
            EACH_TIME(D_80807144_inantab, _anseq_pushStep3Args(seq, D_80807144_inantab[i], _indrv_fx_play, marker, 13, 5));
            EACH_TIME(D_80807144_inantab, _anseq_pushStep3Args(seq, D_80807144_inantab[i], _indrv_fx_play, marker, 13, 6));
            break;
        case 30:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            EACH_TIME(D_8080716C_inantab, _anseq_pushStep3Args(seq, D_8080716C_inantab[i], _indrv_fx_play, marker, 13, 5));
            EACH_TIME(D_8080716C_inantab, _anseq_pushStep3Args(seq, D_8080716C_inantab[i], _indrv_fx_play, marker, 13, 6));
            EACH_TIME(D_80807190_inantab, _anseq_pushStep3Args(seq, D_80807190_inantab[i], _indrv_fx_play, marker, 13, 5));
            EACH_TIME(D_80807190_inantab, _anseq_pushStep3Args(seq, D_80807190_inantab[i], _indrv_fx_play, marker, 13, 6));
            break;
        case 86:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 2);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            break;
        case 89:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 0);
            _chanim_addSetStep(seq, 0.08f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.97f, marker, 3, 0);
            break;
        case 87:
            _chanim_addSetStep(seq, 0.0f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 6, 1);
            break;
        case 100:
            _chanim_addSetStep(seq, 0.0f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 6, 1);
            EACH_TIME(D_808071B8_inantab, _anseq_pushStep3Args(seq, D_808071B8_inantab[i], _indrv_fx_play, marker, 25, 4));
            break;
        case 74:
            _chanim_addSetStep(seq, 0.01f, marker, 1, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 2, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 6, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 8, 0);
            break;
        case 75:
            _chanim_addSetStep(seq, 0.0f, marker, 1, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 2, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 6, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 7, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 8, 1);
            break;
        case 83:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 2);
            break;
        case 101:
            EACH_TIME(D_808071C0_inantab, _anseq_pushStep3Args(seq, D_808071C0_inantab[i], _indrv_fx_play, marker, 25, 4));
            break;
        case 102:
            _anSeq_PushStep_2Arg(seq, 0.66f, _inantab_entrypoint_0, 4, 1);
            _anSeq_PushStep_2Arg(seq, 0.66f, _inantab_entrypoint_0, 3, 0);
            break;
        case 13:
            EACH_TIME(D_808071C8_inantab, _anseq_pushStep3Args(seq, D_808071C8_inantab[i], _indrv_fx_play, marker, 1, 4));
            EACH_TIME(D_808071C8_inantab, _anseq_pushStep3Args(seq, D_808071C8_inantab[i], _indrv_fx_play, marker, 1, 13));
            EACH_TIME(D_808071C8_inantab, _anseq_pushStep3Args(seq, D_808071C8_inantab[i], _indrv_fx_play, marker, 3, 5));
            EACH_TIME(D_80807238_inantab, _anseq_pushStep3Args(seq, D_80807238_inantab[i], _indrv_fx_play, marker, 2, 7));
            EACH_TIME(D_80807248_inantab, _anseq_pushStep3Args(seq, D_80807248_inantab[i], _indrv_fx_play, marker, 2, 8));
            EACH_TIME(D_80807250_inantab, _anseq_pushStep3Args(seq, D_80807250_inantab[i], _indrv_fx_play, marker, 2, 9));
            EACH_TIME(D_80807260_inantab, _anseq_pushStep3Args(seq, D_80807260_inantab[i], _indrv_fx_play, marker, 2, 10));
            EACH_TIME(D_8080726C_inantab, _anseq_pushStep3Args(seq, D_8080726C_inantab[i], _indrv_fx_play, marker, 2, 11));
            EACH_TIME(D_80807274_inantab, _anseq_pushStep3Args(seq, D_80807274_inantab[i], _indrv_fx_play, marker, 2, 12));
            break;
        case 14:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 1);
            break;
        case 96:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            break;
        case 99:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            _anseq_pushStep3Args(seq, 0.001f, _inantab_startCameraShake, marker, 1, -1);
            break;
        case 15:
            EACH_TIME(D_80807280_inantab, _anSeq_PushStep_2Arg(seq, D_80807280_inantab[i], sky_setAppendageVisibility, 1, 1));
            EACH_TIME(D_8080728C_inantab, _anSeq_PushStep_2Arg(seq, D_8080728C_inantab[i], sky_setAppendageVisibility, 1, 0));
            EACH_TIME(D_80807280_inantab, _anSeq_PushStep_2Arg(seq, D_80807280_inantab[i], sky_setAppendageVisibility, 2, 1));
            EACH_TIME(D_8080728C_inantab, _anSeq_PushStep_2Arg(seq, D_8080728C_inantab[i], sky_setAppendageVisibility, 2, 0));
            EACH_TIME(D_80807280_inantab, _anSeq_PushStep_2Arg(seq, D_80807280_inantab[i], sky_setAppendageVisibility, 3, 1));
            EACH_TIME(D_8080728C_inantab, _anSeq_PushStep_2Arg(seq, D_8080728C_inantab[i], sky_setAppendageVisibility, 3, 0));
            EACH_TIME(D_80807280_inantab, _anSeq_PushStep_2Arg(seq, D_80807280_inantab[i], sky_setAppendageVisibility, 4, 1));
            EACH_TIME(D_8080728C_inantab, _anSeq_PushStep_2Arg(seq, D_8080728C_inantab[i], sky_setAppendageVisibility, 4, 0));
            EACH_TIME(D_80807280_inantab, _anSeq_PushStep_2Arg(seq, D_80807280_inantab[i], sky_setAppendageVisibility, 5, 1));
            EACH_TIME(D_8080728C_inantab, _anSeq_PushStep_2Arg(seq, D_8080728C_inantab[i], sky_setAppendageVisibility, 5, 0));
            EACH_TIME(D_80807280_inantab, _anSeq_PushStep_2Arg(seq, D_80807280_inantab[i], sky_setAppendageVisibility, 6, 1));
            EACH_TIME(D_8080728C_inantab, _anSeq_PushStep_2Arg(seq, D_8080728C_inantab[i], sky_setAppendageVisibility, 6, 0));
            EACH_TIME(D_80807298_inantab, _anSeq_PushStep_2Arg(seq, D_80807298_inantab[i], sky_setAppendageVisibility, 1, 1));
            EACH_TIME(D_808072A4_inantab, _anSeq_PushStep_2Arg(seq, D_808072A4_inantab[i], sky_setAppendageVisibility, 1, 0));
            EACH_TIME(D_80807298_inantab, _anSeq_PushStep_2Arg(seq, D_80807298_inantab[i], sky_setAppendageVisibility, 2, 1));
            EACH_TIME(D_808072A4_inantab, _anSeq_PushStep_2Arg(seq, D_808072A4_inantab[i], sky_setAppendageVisibility, 2, 0));
            EACH_TIME(D_80807298_inantab, _anSeq_PushStep_2Arg(seq, D_80807298_inantab[i], sky_setAppendageVisibility, 3, 1));
            EACH_TIME(D_808072A4_inantab, _anSeq_PushStep_2Arg(seq, D_808072A4_inantab[i], sky_setAppendageVisibility, 3, 0));
            EACH_TIME(D_80807298_inantab, _anSeq_PushStep_2Arg(seq, D_80807298_inantab[i], sky_setAppendageVisibility, 4, 1));
            EACH_TIME(D_808072A4_inantab, _anSeq_PushStep_2Arg(seq, D_808072A4_inantab[i], sky_setAppendageVisibility, 4, 0));
            EACH_TIME(D_80807298_inantab, _anSeq_PushStep_2Arg(seq, D_80807298_inantab[i], sky_setAppendageVisibility, 5, 1));
            EACH_TIME(D_808072A4_inantab, _anSeq_PushStep_2Arg(seq, D_808072A4_inantab[i], sky_setAppendageVisibility, 5, 0));
            EACH_TIME(D_80807298_inantab, _anSeq_PushStep_2Arg(seq, D_80807298_inantab[i], sky_setAppendageVisibility, 6, 1));
            EACH_TIME(D_808072A4_inantab, _anSeq_PushStep_2Arg(seq, D_808072A4_inantab[i], sky_setAppendageVisibility, 6, 0));
            EACH_TIME(D_80807280_inantab, _anseq_pushStep3Args(seq, D_80807280_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x95AFFF00, 0));
            EACH_TIME(D_8080728C_inantab, _anseq_pushStep3Args(seq, D_8080728C_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x6D87FF00, 25));
            EACH_TIME(D_80807298_inantab, _anseq_pushStep3Args(seq, D_80807298_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x95AFFF00, 0));
            EACH_TIME(D_808072A4_inantab, _anseq_pushStep3Args(seq, D_808072A4_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x6D87FF00, 25));
            EACH_TIME(D_80807280_inantab, _anseq_pushStep3Args(seq, D_80807280_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x95AFFF00, 0));
            EACH_TIME(D_8080728C_inantab, _anseq_pushStep3Args(seq, D_8080728C_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x6D87FF00, 25));
            EACH_TIME(D_80807298_inantab, _anseq_pushStep3Args(seq, D_80807298_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x7CCBFF00, 0));
            EACH_TIME(D_808072A4_inantab, _anseq_pushStep3Args(seq, D_808072A4_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x6D87FF00, 25));
            EACH_TIME(D_80807280_inantab, _anseq_pushStep3Args(seq, D_80807280_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x95AFFF00, 0));
            EACH_TIME(D_8080728C_inantab, _anseq_pushStep3Args(seq, D_8080728C_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x6D87FF00, 25));
            EACH_TIME(D_80807298_inantab, _anseq_pushStep3Args(seq, D_80807298_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x7CCBFF00, 0));
            EACH_TIME(D_808072A4_inantab, _anseq_pushStep3Args(seq, D_808072A4_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x6D87FF00, 25));
            EACH_TIME(D_80807280_inantab, _anseq_pushStep3Args(seq, D_80807280_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x95AFFF00, 0));
            EACH_TIME(D_8080728C_inantab, _anseq_pushStep3Args(seq, D_8080728C_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x6D87FF00, 25));
            EACH_TIME(D_80807298_inantab, _anseq_pushStep3Args(seq, D_80807298_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x95AFFF00, 0));
            EACH_TIME(D_808072A4_inantab, _anseq_pushStep3Args(seq, D_808072A4_inantab[i], _indrv_lights_applyCommand, 0x70000, 0x6D87FF00, 25));
            EACH_TIME(D_80807280_inantab, _anseq_pushStep3Args(seq, D_80807280_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x95AFFF00, 0));
            EACH_TIME(D_8080728C_inantab, _anseq_pushStep3Args(seq, D_8080728C_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x6D87FF00, 25));
            EACH_TIME(D_80807298_inantab, _anseq_pushStep3Args(seq, D_80807298_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x95AFFF00, 0));
            EACH_TIME(D_808072A4_inantab, _anseq_pushStep3Args(seq, D_808072A4_inantab[i], _indrv_lights_applyCommand, 0x80000, 0x6D87FF00, 25));
            EACH_TIME(D_808072D8_inantab, _anseq_pushStep3Args(seq, D_808072D8_inantab[i], _indrv_audio_playEvent, marker, 1, -2));
            break;
        case 16:
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            _anseq_pushStep3Args(seq, 0.001f, _inantab_startCameraShake, marker, 2, -1);
            EACH_TIME(D_808072E0_inantab, _anseq_pushStep3Args(seq, D_808072E0_inantab[i], _indrv_fx_play, marker, 4, 4));
            EACH_TIME(D_8080730C_inantab, _anseq_pushStep3Args(seq, D_8080730C_inantab[i], _indrv_fx_play, marker, 4, 5));
            EACH_TIME(D_80807354_inantab, _anseq_pushStep3Args(seq, D_80807354_inantab[i], _indrv_fx_play, marker, 4, 6));
            EACH_TIME(D_808073A8_inantab, _anseq_pushStep3Args(seq, D_808073A8_inantab[i], _indrv_fx_play, marker, 5, 7));
            break;
        case 17:
            _anseq_pushStep3Args(seq, 0.697f, _inantab_startCameraShake, marker, 3, -1);
            _anseq_pushStep3Args(seq, 0.99f, _inantab_startCameraShake, marker, 3, -1);
            EACH_TIME(D_80807458_inantab, _anseq_pushStep3Args(seq, D_80807458_inantab[i], _indrv_fx_play, marker, 5, 8));
            EACH_TIME(D_808074AC_inantab, _anseq_pushStep3Args(seq, D_808074AC_inantab[i], _indrv_fx_play, marker, 5, 8));
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            break;
        case 18:
            EACH_TIME(D_808074DC_inantab, _anseq_pushStep3Args(seq, D_808074DC_inantab[i], _indrv_fx_play, marker, 5, 8));
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            break;
        case 26:
            EACH_TIME(D_808074E8_inantab, _anseq_pushStep3Args(seq, D_808074E8_inantab[i], _indrv_fx_play, marker, 10, 10));
            EACH_TIME(D_808074E8_inantab, _anseq_pushStep3Args(seq, D_808074E8_inantab[i], _indrv_fx_play, marker, 10, 11));
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            break;
        case 19:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 1);
            break;
        case 20:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 1);
            break;
        case 21:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 1);
            _anseq_pushStep3Args(seq, 0.44f, _inantab_startCameraShake, marker, 4, -1);
            break;
        case 81:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            break;
        case 82:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            break;
        case 22:
            EACH_TIME(D_80807534_inantab, _anseq_pushStep3Args(seq, D_80807534_inantab[i], _indrv_fx_play, marker, 21, 4));
            _anseq_pushStep3Args(seq, 0.8f, _inantab_startCameraShake, marker, 5, -1);
            EACH_TIME(D_8080755C_inantab, _anseq_pushStep3Args(seq, D_8080755C_inantab[i], _indrv_fx_play, marker, 8, 4));
            EACH_TIME(D_8080755C_inantab, _anseq_pushStep3Args(seq, D_8080755C_inantab[i], _indrv_fx_play, marker, 8, 4));
            break;
        case 23:
            EACH_TIME(D_80807560_inantab, _anSeq_PushStep_2Arg(seq, D_80807560_inantab[i], sky_setAppendageVisibility, 1, 1));
            EACH_TIME(D_8080756C_inantab, _anSeq_PushStep_2Arg(seq, D_8080756C_inantab[i], sky_setAppendageVisibility, 1, 0));
            EACH_TIME(D_80807560_inantab, _anSeq_PushStep_2Arg(seq, D_80807560_inantab[i], sky_setAppendageVisibility, 2, 1));
            EACH_TIME(D_8080756C_inantab, _anSeq_PushStep_2Arg(seq, D_8080756C_inantab[i], sky_setAppendageVisibility, 2, 0));
            EACH_TIME(D_80807560_inantab, _anSeq_PushStep_2Arg(seq, D_80807560_inantab[i], sky_setAppendageVisibility, 3, 1));
            EACH_TIME(D_8080756C_inantab, _anSeq_PushStep_2Arg(seq, D_8080756C_inantab[i], sky_setAppendageVisibility, 3, 0));
            EACH_TIME(D_80807560_inantab, _anSeq_PushStep_2Arg(seq, D_80807560_inantab[i], sky_setAppendageVisibility, 4, 1));
            EACH_TIME(D_8080756C_inantab, _anSeq_PushStep_2Arg(seq, D_8080756C_inantab[i], sky_setAppendageVisibility, 4, 0));
            EACH_TIME(D_80807560_inantab, _anSeq_PushStep_2Arg(seq, D_80807560_inantab[i], sky_setAppendageVisibility, 5, 1));
            EACH_TIME(D_8080756C_inantab, _anSeq_PushStep_2Arg(seq, D_8080756C_inantab[i], sky_setAppendageVisibility, 5, 0));
            EACH_TIME(D_80807560_inantab, _anSeq_PushStep_2Arg(seq, D_80807560_inantab[i], sky_setAppendageVisibility, 6, 1));
            EACH_TIME(D_8080756C_inantab, _anSeq_PushStep_2Arg(seq, D_8080756C_inantab[i], sky_setAppendageVisibility, 6, 0));
            EACH_TIME(D_80807578_inantab, _anSeq_PushStep_2Arg(seq, D_80807578_inantab[i], sky_setAppendageVisibility, 1, 1));
            EACH_TIME(D_80807584_inantab, _anSeq_PushStep_2Arg(seq, D_80807584_inantab[i], sky_setAppendageVisibility, 1, 0));
            EACH_TIME(D_80807578_inantab, _anSeq_PushStep_2Arg(seq, D_80807578_inantab[i], sky_setAppendageVisibility, 2, 1));
            EACH_TIME(D_80807584_inantab, _anSeq_PushStep_2Arg(seq, D_80807584_inantab[i], sky_setAppendageVisibility, 2, 0));
            EACH_TIME(D_80807578_inantab, _anSeq_PushStep_2Arg(seq, D_80807578_inantab[i], sky_setAppendageVisibility, 3, 1));
            EACH_TIME(D_80807584_inantab, _anSeq_PushStep_2Arg(seq, D_80807584_inantab[i], sky_setAppendageVisibility, 3, 0));
            EACH_TIME(D_80807578_inantab, _anSeq_PushStep_2Arg(seq, D_80807578_inantab[i], sky_setAppendageVisibility, 4, 1));
            EACH_TIME(D_80807584_inantab, _anSeq_PushStep_2Arg(seq, D_80807584_inantab[i], sky_setAppendageVisibility, 4, 0));
            EACH_TIME(D_80807578_inantab, _anSeq_PushStep_2Arg(seq, D_80807578_inantab[i], sky_setAppendageVisibility, 5, 1));
            EACH_TIME(D_80807584_inantab, _anSeq_PushStep_2Arg(seq, D_80807584_inantab[i], sky_setAppendageVisibility, 5, 0));
            EACH_TIME(D_80807578_inantab, _anSeq_PushStep_2Arg(seq, D_80807578_inantab[i], sky_setAppendageVisibility, 6, 1));
            EACH_TIME(D_80807584_inantab, _anSeq_PushStep_2Arg(seq, D_80807584_inantab[i], sky_setAppendageVisibility, 6, 0));
            EACH_TIME(D_80807560_inantab, _anseq_pushStep3Args(seq, D_80807560_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x95AFFF00, 0));
            EACH_TIME(D_8080756C_inantab, _anseq_pushStep3Args(seq, D_8080756C_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x6D87FF00, 25));
            EACH_TIME(D_80807578_inantab, _anseq_pushStep3Args(seq, D_80807578_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x7CCBFF00, 0));
            EACH_TIME(D_80807584_inantab, _anseq_pushStep3Args(seq, D_80807584_inantab[i], _indrv_lights_applyCommand, 0x20000, 0x6D87FF00, 25));
            EACH_TIME(D_80807560_inantab, _anseq_pushStep3Args(seq, D_80807560_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x95AFFF00, 0));
            EACH_TIME(D_8080756C_inantab, _anseq_pushStep3Args(seq, D_8080756C_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x6D87FF00, 25));
            EACH_TIME(D_80807578_inantab, _anseq_pushStep3Args(seq, D_80807578_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x95AFFF00, 0));
            EACH_TIME(D_80807584_inantab, _anseq_pushStep3Args(seq, D_80807584_inantab[i], _indrv_lights_applyCommand, 0x30000, 0x6D87FF00, 25));
            EACH_TIME(D_80807560_inantab, _anseq_pushStep3Args(seq, D_80807560_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x95AFFF00, 0));
            EACH_TIME(D_8080756C_inantab, _anseq_pushStep3Args(seq, D_8080756C_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x6D87FF00, 25));
            EACH_TIME(D_80807578_inantab, _anseq_pushStep3Args(seq, D_80807578_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x95AFFF00, 0));
            EACH_TIME(D_80807584_inantab, _anseq_pushStep3Args(seq, D_80807584_inantab[i], _indrv_lights_applyCommand, 0x40000, 0x6D87FF00, 25));
            EACH_TIME(D_80807560_inantab, _anseq_pushStep3Args(seq, D_80807560_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x95AFFF00, 0));
            EACH_TIME(D_8080756C_inantab, _anseq_pushStep3Args(seq, D_8080756C_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x6D87FF00, 25));
            EACH_TIME(D_80807578_inantab, _anseq_pushStep3Args(seq, D_80807578_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x95AFFF00, 0));
            EACH_TIME(D_80807584_inantab, _anseq_pushStep3Args(seq, D_80807584_inantab[i], _indrv_lights_applyCommand, 0x50000, 0x6D87FF00, 25));
            EACH_TIME(D_80807560_inantab, _anseq_pushStep3Args(seq, D_80807560_inantab[i], _indrv_lights_applyCommand, 0x60000, 0x95AFFF00, 0));
            EACH_TIME(D_8080756C_inantab, _anseq_pushStep3Args(seq, D_8080756C_inantab[i], _indrv_lights_applyCommand, 0x60000, 0x6D87FF00, 25));
            EACH_TIME(D_80807578_inantab, _anseq_pushStep3Args(seq, D_80807578_inantab[i], _indrv_lights_applyCommand, 0x60000, 0x95AFFF00, 0));
            EACH_TIME(D_80807584_inantab, _anseq_pushStep3Args(seq, D_80807584_inantab[i], _indrv_lights_applyCommand, 0x60000, 0x6D87FF00, 25));
            EACH_TIME(D_808075B8_inantab, _anseq_pushStep3Args(seq, D_808075B8_inantab[i], _indrv_audio_playEvent, marker, 1, -2));
            break;
        case 24:
            EACH_TIME(D_808075C0_inantab, _anseq_pushStep3Args(seq, D_808075C0_inantab[i], _indrv_fx_play, marker, 9, 4));
            break;
        case 27:
            EACH_TIME(D_808075CC_inantab, _anseq_pushStep3Args(seq, D_808075CC_inantab[i], _indrv_fx_play, marker, 11, 4));
            break;
        case 40:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 7, -1);
            break;
        case 41:
            EACH_TIME(D_808075F0_inantab, _anseq_pushStep3Args(seq, D_808075F0_inantab[i], _indrv_fx_play, marker, 16, 4));
            break;
        case 42:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 3, -1);
            break;
        case 58:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 8, -1);
            break;
        case 59:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 9, -1);
            break;
        case 60:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 10, -1);
            break;
        case 61:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 11, -1);
            break;
        case 62:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 12, -1);
            break;
        case 68:
            _anseq_pushStep3Args(seq, 0.01f, _inantab_startCameraShake, marker, 13, -1);
            break;
        case 69:
            EACH_TIME(D_80807614_inantab, _anseq_pushStep3Args(seq, D_80807614_inantab[i], _indrv_fx_play, marker, 17, 4));
            break;
        case 70:
            EACH_TIME(D_80807618_inantab, _anseq_pushStep3Args(seq, D_80807618_inantab[i], _indrv_fx_play, marker, 18, 4));
            break;
        case 28:
            EACH_TIME(D_8080761C_inantab, _anseq_pushStep3Args(seq, D_8080761C_inantab[i], _indrv_fx_play, marker, 12, 4));
            break;
        case 88:
            EACH_TIME(D_80807640_inantab, _anseq_pushStep3Args(seq, D_80807640_inantab[i], _indrv_fx_play, marker, 22, 4));
            break;
        case 94:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 2);
            break;
        case 95:
            _chanim_addSetStep(seq, 0.0f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 3, 1);
            break;
        case 31:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _anseq_pushStep3Args(seq, 0.33f, _inantab_startCameraShake, marker, 3, -1);
            _anseq_pushStep3Args(seq, 0.669f, _inantab_startCameraShake, marker, 3, -1);
            break;
        case 32:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            break;
        case 33:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            break;
        case 34:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.03f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.426f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.934f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.934f, marker, 4, 0);
            break;
        case 35:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            break;
        case 36:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            EACH_TIME(D_80807664_inantab, _anseq_pushStep3Args(seq, D_80807664_inantab[i], _indrv_fx_play, marker, 14, 4));
            EACH_TIME(D_80807664_inantab, _anseq_pushStep3Args(seq, D_80807664_inantab[i], _indrv_fx_play, marker, 14, 5));
            break;
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 57:
            break;
        default:
            return 0;
    }
    return 1;
}

// The rest of the ids
s32 inantab_addAnimationSteps(s32 stepsId, s16 *seq, s32 marker) {
    if (&marker) {} // needed to match: keeps marker on the stack
    switch (stepsId) {
        case 38:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            EACH_TIME(D_80807684_inantab, _anseq_pushStep3Args(seq, D_80807684_inantab[i], _indrv_fx_play, marker, 14, 4));
            EACH_TIME(D_80807684_inantab, _anseq_pushStep3Args(seq, D_80807684_inantab[i], _indrv_fx_play, marker, 14, 5));
            EACH_TIME(D_808076D8_inantab, _anseq_pushStep3Args(seq, D_808076D8_inantab[i], _indrv_fx_play, marker, 14, 4));
            EACH_TIME(D_808076D8_inantab, _anseq_pushStep3Args(seq, D_808076D8_inantab[i], _indrv_fx_play, marker, 14, 5));
            break;
        case 55:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 0);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.03f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.426f, marker, 4, 1);
            _chanim_addSetStep(seq, 0.934f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.934f, marker, 4, 0);
            break;
        case 37:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.0348f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.418f, marker, 3, 0);
            break;
        case 103:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.0312f, marker, 3, 1);
            break;
        case 39:
            EACH_TIME(D_8080771C_inantab, _anseq_pushStep3Args(seq, D_8080771C_inantab[i], _indrv_fx_play, marker, 15, 4));
            _anseq_pushStep3Args(seq, 0.1f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.15f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.2f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.25f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.3f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.35f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.4f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.45f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.5f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.55f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.6f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.65f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.7f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.75f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.8f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.85f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.9f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.95f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            _anseq_pushStep3Args(seq, 0.99f, _indrv_lights_applyCommand, 0x70006, marker, 4);
            break;
        case 63:
            _chanim_addSetStep(seq, 0.01f, marker, 2, 3);
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.01f, marker, 4, 1);
            break;
        case 64:
            _chanim_addSetStep(seq, 0.01f, marker, 2, 1);
            break;
        case 65:
            _chanim_addSetStep(seq, 0.01f, marker, 4, 2);
            break;
        case 66:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 2);
            break;
        case 67:
            _chanim_addSetStep(seq, 0.01f, marker, 2, 2);
            break;
        case 71:
            _anseq_pushStep4Args(seq, 0.0f, _inantab_setRandomDuration, marker, 0, 256, 512);
            _anseq_pushStep4Args(seq, 0.5f, _inantab_setRandomDuration, marker, 0, 256, 512);
            _chanim_addSetStep(seq, 0.0f, marker, 1, 0);
            _chanim_addSetStep(seq, 0.5f, marker, 1, 1);
            _chanim_addRandomStep(seq, -1.0f, marker, 2, 4);
            break;
        case 72:
            EACH_TIME(D_80807740_inantab, _anseq_pushStep3Args(seq, D_80807740_inantab[i], _indrv_fx_play, marker, 19, -1));
            break;
        case 73:
            EACH_TIME(D_80807764_inantab, _anseq_pushStep3Args(seq, D_80807764_inantab[i], _indrv_fx_play, marker, 20, -1));
            EACH_TIME(D_80807768_inantab, _anseq_pushStep3Args(seq, D_80807768_inantab[i], _indrv_lights_applyCommand, 0x30000, -256, 0));
            EACH_TIME(D_8080776C_inantab, _anseq_pushStep3Args(seq, D_8080776C_inantab[i], _indrv_lights_applyCommand, 0x30000, 0, 76));
            break;
        case 76:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            break;
        case 77:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            break;
        case 78:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            break;
        case 79:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 0);
            break;
        case 80:
            _chanim_addSetStep(seq, 0.01f, marker, 3, 1);
            EACH_TIME(D_80807770_inantab, _anseq_pushStep3Args(seq, D_80807770_inantab[i], _indrv_fx_play, marker, 24, 4));
            break;
        case 84:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            break;
        case 85:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 1);
            _chanim_addSetStep(seq, 0.0f, marker, 5, 0);
            break;
        case 97:
            _chanim_addSetStep(seq, 0.0f, marker, 3, 0);
            _chanim_addSetStep(seq, 0.0f, marker, 5, 1);
            break;
        case 104:
            _anseq_pushStep3Args(seq, 0.1f, _indrv_fx_play, marker, 26, 4);
            _anseq_pushStep3Args(seq, 0.2f, _indrv_fx_play, marker, 27, 5);
            _anseq_pushStep3Args(seq, 0.3f, _indrv_fx_play, marker, 28, 6);
            _anseq_pushStep3Args(seq, 0.4f, _indrv_fx_play, marker, 29, 7);
            _anseq_pushStep3Args(seq, 0.5f, _indrv_fx_play, marker, 30, 8);
            _anseq_pushStep3Args(seq, 0.15f, _indrv_fx_play, marker, 26, 6);
            _anseq_pushStep3Args(seq, 0.25f, _indrv_fx_play, marker, 27, 9);
            _anseq_pushStep3Args(seq, 0.35f, _indrv_fx_play, marker, 28, 10);
            _anseq_pushStep3Args(seq, 0.6f, _indrv_fx_play, marker, 29, 11);
            _anseq_pushStep3Args(seq, 0.7f, _indrv_fx_play, marker, 30, 12);
            EACH_TIME(D_8080777C_inantab, _anseq_pushStep3Args(seq, D_8080777C_inantab[i], _indrv_audio_playEvent, marker, 181, -2));
            break;
        default:
            return 0;
    }
    return 1;
}

void inantab_addSteps(s32 stepsId, s16 *seq, s32 marker) {
    if (inantab_addCommonSteps(stepsId, seq, marker) == 0) {
        inantab_addAnimationSteps(stepsId, seq, marker);
    }
}

void inantab_setRandomDuration(s32 marker, s32 arg1, s32 arg2, s32 arg3) {
    s32 temp_v0;

    temp_v0 = actorList_getFromMarker(marker);
    if (arg1 == 0) {
        actor_setAnimDuration(temp_v0, rand_fBounded((f32) arg2 * 0.00390625f, (f32) arg3 * 0.00390625f));
    }
}

void inantab_entrypoint_2(s32 marker, s32 arg1) {
    event_sendToActorByMarker(marker, 0x5A, arg1);
}

void inantab_startCameraShake(s32 arg0, s32 arg1, s32 arg2) {
    s32 temp = D_80806E30_inantab[arg1].unk15;
    s32 handle;

    if (D_80806E30_inantab[arg1].unk10 != NULL) {
        camShake_playCurve(D_80806E30_inantab[arg1].unk15, D_80806E30_inantab[arg1].unk0, D_80806E30_inantab[arg1].unk8, NULL, D_80806E30_inantab[arg1].unk10, D_80806E30_inantab[arg1].unk14);
    } else {
        handle = camShake_new(temp);
        if (D_80806E30_inantab[arg1].unk0 != -1.0f) {
            camShake_setStrength(handle, D_80806E30_inantab[arg1].unk0);
        }
        if (D_80806E30_inantab[arg1].unk4 != -1.0f) {
            camShake_rampStrength(handle, D_80806E30_inantab[arg1].unk4, D_80806E30_inantab[arg1].unk8);
        }
        if (D_80806E30_inantab[arg1].unkC != -1.0f) {
            camShake_setDecay(handle, D_80806E30_inantab[arg1].unkC);
        }
    }
}

void inantab_addConfiguredAnimationSteps(s32 arg0, s32 marker, s16 *seq, s16 animId) {
    Struct_inantab_AnimSteps *p = D_80806D60_inantab[arg0 - 1];
    s32 id;

    for (id = p->stepsId; id != 0; id = p->stepsId) {
        if (animId == p->animId) {
            inantab_addSteps(id, seq, marker);
            return;
        }
        p++;
    }
}
