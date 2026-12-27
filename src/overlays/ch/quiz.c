#define MERGE_OWN__settings_isWideScreenEnabled
#include "common.h"
#include "gameflags.h"
#include "actorevents.h"
#include "ca/pod.h"
#include "ch/introtext.h"
#include "ch/bad/shad.h"
#include "core1/1E2F380.h"
#include "core1/heap.h"
#include "core2/1E78170.h"
#include "core2/1E80A70.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EABAC0.h"
#include "core2/1EAD060.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EB5E70.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDFED0.h"
#include "core2/1EE1510.h"
#include "core2/1EE4020.h"
#include "core2/1EE5DF0.h"
#include "core2/1EE92B0.h"
#include "gc/newoption.h"
#include "gc/statusDll.h"
#include "gl/dbstring.h"
#include "nc/pod.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"
#include "su/baddiefind.h"
#include "su/baddieskeleton.h"
#include "su/expression.h"

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    u8 pad18[4];
    f32 unk1C[3];
    f32 unk28[3];
    u8 pad34[4];
    f32 unk38[3];
    f32 unk44[3];
    s16 unk50;
    f32 unk54;
    f32 unk58;
    u8 unk5C;
    u8 pad5D[3];
    s8 unk60[3];
    s32 unk64[7];
    s32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    u8 unk90;
    OptionState *unk94;
    u8 unk98;
    u8 unk99;
    u8 pad9A[2];
    u8 unk9C[30];
    u8 unkBA[17];
    s32 unkCC;
    s32 unkD0;
} Struct_chquiz_mem;

typedef struct {
    s16 unk0[2];
} Struct_chquiz_blink;

typedef struct {
    u8 pad0[0x24];
    s32 light;
    s32 lights[2];
} Struct_chquiz_2004;

typedef struct {
    f32 duration;
    u16 animId;
    u16 unk6;
} Struct_chquiz_anim;

// One entry per contestant: idle model and size of the contestant, then of its podium.
typedef struct {
    s32 modelId;
    f32 scale;
    s32 podiumModelId;
    f32 podiumScale;
    Struct_chquiz_anim *anims;
    f32 pressTime;
} Struct_chquiz_contestant;

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    f32 unk4;
} Struct_chquiz_70E4;

typedef struct {
    f32 unk0[4];
} Struct_chquiz_7570;

typedef struct {
    f32 unk0[6];
} Struct_chquiz_7580;

void ml_vec3f_lerpAngles(f32 *, f32 *, f32 *, f32);
s32 controller_getSideButtonFrames(s32, s32);
u32 gcbound_findCharacterForViewport(s32);
void jiggyscore_setPlayerScore(s32, s32);
u8 game_getStartingLevel(void);
s16 _chblink_spawn(s32);
void _chblink_update(s16);
void _chblink_free(s16);
void _chblink_updateVisibility(s16);
void _gcnewoption_setDisplayUpdatesEnabled(OptionState *, s32);
void _gcnewoption_entrypoint_26(OptionState *, s32);
s32 _gcnewoption_highlightOption(OptionState *, s32, s32);
void _gcnewoption_setDescriptionVisible(OptionState *, s32);
s32 _gcnewoption_isSelectionActive(OptionState *);
s32 _gcstatusDll_getTimeLimitMinutes(void);
s32 _gcstatusDll_getTargetScore(void);
void _suquiz_free(void);
s32 _settings_isWideScreenEnabled(void);
s32 _suquiz_getQuizState(void);
s32 _suquiz_getQuizProgress(void);
s32 _suquiz_isPlayerSelected(void);
s32 _suquiz_getSelectedPlayer(void);
f32 _suquiz_getTimerValue(s32);
s8 _suquiz_getPlayerController(s32);
s32 _suquiz_isPlayerEligible(s32);
s32 _suquiz_shouldUseQuestionVariant(void);
s32 _suquiz_isComputerAnswerCorrect(s32);
void _suquiz_setQuizState(u32);
void _suquiz_chooseQuestion(s32);
void _suquiz_setPlayerOut(s32);
void _suquiz_setPlayerController(s32, s32);
void _suquiz_setPositionRotation(f32 *, f32 *);
void _suquiz_startTimer(void);
void _suquiz_startCutscene(s32, s32);
void _suquiz_playSound(s32, s32, f32 *);
void chquiz_setQuizState(Actor *, s32);
s8 chquiz_getAnswerIndex(Struct_chquiz_mem *arg0, s32 arg1);
s32 chquiz_getQuestionId(Actor *arg0);
s32 chquiz_getSelectedAnswer(Actor *arg0);
int chquiz_isFinalRound(Actor *arg0);
s32 chquiz_getCorrectAnswer(Struct_chquiz_mem *this);
void chquiz_updateWrongAnswer(Actor *arg0);
void chquiz_updateCorrectAnswer(Actor *arg0);
void chquiz_setSelectedAnswer(Actor *arg0, s32 arg1);
void chquiz_startTimer(Struct_chquiz_mem *arg0);
void chquiz_freeOptions(Actor *arg0);
s32 chquiz_getQuestionType(s32 arg0);
void chquiz_randomizeAnswers(Actor *arg0, Struct_chquiz_mem *arg1);
void chquiz_resetQuestionHistory(Actor *arg0);
s32 chquiz_updateCamera(Actor *arg0, Struct_chquiz_mem *arg1);
void chquiz_setCameraTarget(Actor *arg0, Struct_chquiz_mem *arg1, f32 arg2, s8 arg3, s8 arg4, s8 arg5);
s32 chquiz_getScore(Struct_chquiz_mem *arg0, s32 arg1);
void chquiz_setPodiumLight(s32 arg0, s32 arg1);
void chquiz_startPodiumSequence(s32 arg0, ActorMarker *arg1);

typedef struct {
    s32 v[3];
} Struct_chquiz_728;

void chquiz_actor52C_update(Actor *actor);
void chquiz_actor529_update(Actor *actor);
void chquiz_actor529_free(Actor *actor);
void chquiz_actor529_init(Actor *this);
s32 chquiz_actor529_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chquiz_actor52B_update(Actor *this);
void chquiz_actor52B_free(Actor *arg0);
s32 chquiz_actor52B_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chquiz_actor52E_update(Actor *actor);
s32 chquiz_actor52E_eventHandler(Actor *actor, s32 arg1, s32 arg2);
void chquiz_actor528_update(Actor *actor);
void chquiz_actor528_draw(Actor *arg0, GraphicsBuffers *arg1);
void chquiz_actor528_free(Actor *arg0);
void chquiz_actor528_init(Actor *arg0);
s32 chquiz_actor528_eventHandler(Actor *actor, s32 arg1, s32 arg2);

Struct_chquiz_anim D_80806D00_chquiz[16] = {
    { 0.0f, 0, 0 },
    { 6.0f, 951, 9 },
    { 1.0f, 952, 74 },
    { 6.0f, 951, 9 },
    { 6.0f, 951, 9 },
    { 0.9f, 949, 74 },
    { 6.0f, 951, 9 },
    { 6.0f, 951, 9 },
    { 6.0f, 951, 9 },
    { 1.3f, 953, 74 },
    { 6.0f, 951, 9 },
    { 1.0f, 952, 74 },
    { 0.5f, 954, 74 },
    { 0.1f, 955, 73 },
    { 1.0f, 952, 74 },
    { 6.0f, 951, 9 },
};

Struct_chquiz_anim D_80806D80_chquiz[16] = {
    { 0.0f, 0, 0 },
    { 7.29f, 0x4BA, 9 },
    { 1.67f, 0x4BC, 74 },
    { 7.29f, 0x4BA, 9 },
    { 7.29f, 0x4BA, 9 },
    { 0.95f, 0x4BB, 74 },
    { 7.29f, 0x4BA, 9 },
    { 7.29f, 0x4BA, 9 },
    { 7.29f, 0x4BA, 9 },
    { 3.52f, 0x4BD, 74 },
    { 7.29f, 0x4BA, 9 },
    { 1.67f, 0x4BC, 74 },
    { 2.48f, 0x4BE, 74 },
    { 0.5f, 0x4BF, 73 },
    { 1.67f, 0x4BC, 74 },
    { 7.29f, 0x4BA, 9 },
};

Struct_chquiz_anim D_80806E00_chquiz[16] = {
    { 0.0f, 0, 0 },
    { 9.0f, 944, 9 },
    { 1.1f, 945, 74 },
    { 9.0f, 944, 9 },
    { 9.0f, 944, 9 },
    { 1.0f, 942, 74 },
    { 9.0f, 944, 9 },
    { 9.0f, 944, 9 },
    { 9.0f, 944, 9 },
    { 1.4f, 946, 74 },
    { 9.0f, 944, 9 },
    { 1.1f, 945, 74 },
    { 0.4f, 947, 74 },
    { 0.1f, 948, 73 },
    { 1.1f, 945, 74 },
    { 9.0f, 944, 9 },
};

Struct_chquiz_anim D_80806E80_chquiz[16] = {
    { 0.0f, 0, 0 },
    { 8.0f, 958, 9 },
    { 1.0f, 959, 74 },
    { 8.0f, 958, 9 },
    { 8.0f, 958, 9 },
    { 0.9f, 956, 74 },
    { 8.0f, 958, 9 },
    { 8.0f, 958, 9 },
    { 8.0f, 958, 9 },
    { 1.3f, 960, 74 },
    { 8.0f, 958, 9 },
    { 1.0f, 959, 74 },
    { 0.4f, 961, 74 },
    { 0.1f, 962, 73 },
    { 1.0f, 959, 74 },
    { 8.0f, 958, 9 },
};

Struct_chquiz_anim D_80806F00_chquiz[16] = {
    { 0.0f, 0, 0 },
    { 8.0f, 963, 9 },
    { 1.0f, 966, 74 },
    { 8.0f, 963, 9 },
    { 8.0f, 963, 9 },
    { 0.9f, 964, 74 },
    { 8.0f, 963, 9 },
    { 8.0f, 963, 9 },
    { 8.0f, 963, 9 },
    { 1.3f, 965, 74 },
    { 8.0f, 963, 9 },
    { 1.0f, 966, 74 },
    { 0.4f, 967, 74 },
    { 0.1f, 968, 73 },
    { 1.0f, 966, 74 },
    { 8.0f, 963, 9 },
};

Struct_chquiz_anim D_80806F80_chquiz[16] = {
    { 0.0f, 0, 0 },
    { 8.0f, 525, 9 },
    { 1.0f, 528, 74 },
    { 8.0f, 525, 9 },
    { 8.0f, 525, 9 },
    { 0.9f, 526, 74 },
    { 8.0f, 525, 9 },
    { 8.0f, 525, 9 },
    { 8.0f, 525, 9 },
    { 1.3f, 527, 74 },
    { 8.0f, 525, 9 },
    { 1.0f, 528, 74 },
    { 0.4f, 529, 74 },
    { 0.1f, 533, 73 },
    { 1.0f, 528, 74 },
    { 8.0f, 525, 9 },
};

Struct_chquiz_contestant D_80807000_chquiz[7] = {
    { 0x8BB, 0.3f, 0x91B, 0.31f, D_80806D80_chquiz, 0.3f },
    { 0x8BD, 1.0f, 0x91D, 1.2f, D_80806D00_chquiz, 0.3f },
    { 0x62A, 1.0f, 0x91D, 1.0f, D_80806E00_chquiz, 0.3f },
    { 0x665, 0.5f, 0x933, 0.5f, D_80806F00_chquiz, 0.3f },
    { 0x7D6, 0.575f, 0x91E, 1.15f, D_80806E80_chquiz, 0.3f },
    { 0x62B, 1.0f, 0x91D, 1.0f, D_80806E00_chquiz, 0.3f },
    { 0x675, 0.08f, 0x934, 0.08f, D_80806F80_chquiz, 0.3f },
};

s32 D_808070A8_chquiz[2] = { 0x009D009F, 0x004DFFFF };
u32 D_808070B0_chquiz[2] = { 0x003C003C, 0x003C0000 };
Struct_chquiz_728 D_808070B8_chquiz = { { 0, 0, 0 } };

s8 D_808070C4_chquiz[3][10] = {
    { 7, 8, 6, 5, 6, 7, 8, 3, 0, 4 },
    { 7, 8, 5, 5, 6, 7, 8, 3, 1, 4 },
    { 7, 8, 5, 5, 6, 7, 8, 32, 2, 4 },
};

Struct_chquiz_70E4 D_808070E4_chquiz[38] = {
    { 0, 1, 0, 2.0f },
    { 1, 2, 0, 2.0f },
    { 2, 0, 0, 1.0f },
    { 8, 0, 1, 1.0f },
    { 8, 0, 1, 1.0f },
    { 8, 1, 0, 1.0f },
    { 8, 0, 1, 1.0f },
    { 9, 1, 1, 1.5f },
    { 7, 1, 1, 1.5f },
    { 9, 0, 2, 1.0f },
    { 9, 0, 2, 1.0f },
    { 9, 1, 2, 3.0f },
    { 9, 1, 2, 1.0f },
    { 8, 0, 1, 1.0f },
    { 8, 0, 1, 1.0f },
    { 8, 0, 0, 1.0f },
    { 8, 0, 0, 1.0f },
    { 8, 1, 1, 1.0f },
    { 8, 0, 1, 2.0f },
    { 9, 1, 2, 2.0f },
    { 8, 1, 1, 2.0f },
    { 2, 0, 1, 1.0f },
    { 8, 0, 1, 1.0f },
    { 2, 0, 1, 1.0f },
    { 8, 0, 1, 1.0f },
    { 8, 1, 2, 1.5f },
    { 8, 0, 1, 1.0f },
    { 8, 0, 1, 1.0f },
    { 3, 1, 0, 1.5f },
    { 4, 1, 0, 1.5f },
    { 5, 1, 0, 1.5f },
    { 6, 1, 0, 1.5f },
    { 8, 1, 1, 1.5f },
    { 8, 0, 1, 1.5f },
    { 8, 0, 1, 1.5f },
    { 8, 0, 1, 1.5f },
    { 8, 0, 1, 1.5f },
    { 8, 0, 1, 1.5f },
};

s8 D_80807214_chquiz[8] = { -2, -1, 2, 1, -2, -1, 0, 0 };

Struct_chquiz_anim D_8080721C_chquiz[4] = {
    { 0.0f, 0, 0 },
    { 2.0f, 0x596, 9 },
    { 0.8f, 0x597, 74 },
    { 0.8f, 0x597, 132 },
};

s32 D_8080723C_chquiz[14] = {
    0x001D09DD, 0x002B02CC, 0x03660015, 0x00000099, 0x00220180, 0x02000480, 0x06000019, 0x00000007,
    0x002D0032, 0x00640020, 0xA7A7A7C0, 0x000B0096, 0x00960005, 0xFFFB0000,
};

s32 D_80807274_chquiz[18] = {
    0x001D0679, 0x001BFCE0, 0xFD44002E, 0x00000000, 0x02BC003C, 0x01670320, 0x000B0064, 0x00C80005,
    0xFFFB0016, 0x04000027, 0x012C012C, 0x02580258, 0x00220080, 0x00800080, 0x00800015, 0x000000E6,
    0x002B0200, 0x03000000,
};

u32 D_808072BC_chquiz[4] = { 0x00130685, 0x000A0119, 0x00167D00, 0x00000000 };

ActorData D_808072CC_chquiz = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x52C,
    /*0x4*/ 0x99A,
    /*0x6*/ 1,
    /*0x8*/ D_8080721C_chquiz,
    /*0xC*/ chquiz_actor52C_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2080,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x4482,
    /*0x40*/ NULL,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80807314_chquiz[2] = { 120.0f, 200.0f };
u32 D_8080731C_chquiz[3] = { 255, 255, 255 };
f32 D_80807328_chquiz[3] = { 1320.0f, 113.0f, 88.0f };

ActorData D_80807334_chquiz = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x529,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chquiz_actor529_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x168,
    /*0x28*/ chquiz_actor529_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0x4,
    /*0x32*/ 0,
    /*0x34*/ chquiz_actor529_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8004,
    /*0x3E*/ 0x402,
    /*0x40*/ chquiz_actor529_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chquiz_anim D_8080737C_chquiz[5] = {
    { 0.0f, 0, 0 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 74 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 68 },
};

Struct_chquiz_anim D_808073A4_chquiz[5] = {
    { 0.0f, 0, 0 },
    { 0.95f, 0x4C0, 68 },
    { 0.95f, 0x4C0, 74 },
    { 0.95f, 0x4C0, 68 },
    { 0.95f, 0x4C0, 68 },
};

Struct_chquiz_anim D_808073CC_chquiz[5] = {
    { 0.0f, 0, 0 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 74 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 68 },
};

Struct_chquiz_anim D_808073F4_chquiz[5] = {
    { 0.0f, 0, 0 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 74 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 68 },
};

Struct_chquiz_anim D_8080741C_chquiz[5] = {
    { 0.0f, 0, 0 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 74 },
    { 0.95f, 943, 68 },
    { 0.95f, 943, 68 },
};

Struct_chquiz_anim D_80807444_chquiz[5] = {
    { 0.0f, 0, 0 },
    { 0.95f, 534, 68 },
    { 0.95f, 534, 74 },
    { 0.95f, 534, 68 },
    { 0.95f, 534, 68 },
};

f32 D_8080746C_chquiz[2] = { 100.0f, 250.0f };
u32 D_80807474_chquiz[3] = { 255, 200, 0 };

ActorData D_80807480_chquiz = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x52B,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chquiz_actor52B_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2080,
    /*0x26*/ 0x40,
    /*0x28*/ chquiz_actor52B_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8004,
    /*0x3E*/ 0x402,
    /*0x40*/ chquiz_actor52B_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_808074C8_chquiz[2] = { 120.0f, 250.0f };
u32 D_808074D0_chquiz[3] = { 255, 200, 150 };

ActorData D_808074DC_chquiz = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x52E,
    /*0x4*/ 0x9A2,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chquiz_actor52E_update,
    /*0x10*/ func_80105834,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chquiz_actor52E_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chquiz_anim D_80807524_chquiz[7] = {
    { 0.0f, 0, 0 },
    { 8.0f, 0x4C2, 9 },
    { 1.6f, 0x4C4, 74 },
    { 1.6f, 0x4C3, 74 },
    { 9.5f, 0x4C5, 74 },
    { 1.3f, 0x4C6, 9 },
    { 6.5f, 0x4C7, 10 },
};

f32 D_8080755C_chquiz[2] = { 500.0f, 750.0f };
u32 D_80807564_chquiz[3] = { 255, 200, 0 };
Struct_chquiz_7570 D_80807570_chquiz = { { 0.43f, 0.49f, 0.58f, -1.0f } };
Struct_chquiz_7580 D_80807580_chquiz = { { 0.58f, 0.68f, 0.78f, 0.84f, 0.88f, -1.0f } };
Struct_chquiz_7580 D_80807598_chquiz = { { 0.56f, 0.66f, 0.76f, 0.82f, 0.86f, -1.0f } };
u32 D_808075B0_chquiz[4] = { 0x00130564, 0x000A0100, 0x00167FFF, 0x00000000 };

s32 D_808075C0_chquiz[11] = {
    0x001D09DD, 0x00190000, 0x000E001B, 0x00C8012C, 0x9D020022, 0x00330033, 0x02000400, 0x00150000,
    0x004C002B, 0x01800280, 0x00000000,
};

s32 D_808075EC_chquiz[14] = {
    0x001D09CE, 0x00180000, 0x00000C00, 0x0F00000B, 0x000A001E, 0xFFECFFE2, 0x00210000, 0x000000B4,
    0x00220100, 0x01000199, 0x01CC0015, 0x004C00C0, 0x002B0019, 0x00330000,
};

u32 D_80807624_chquiz[7] = { 0x001304DC, 0x000C0000, 0x030000CC, 0x01330016, 0x7FFF0015, 0x01000380, 0x01800000 };
u32 D_80807640_chquiz[7] = { 0x001304A9, 0x000C0000, 0x030000B3, 0x01190016, 0x7FFF0015, 0x01000400, 0x01000000 };
u32 D_8080765C_chquiz[7] = { 0x00130606, 0x000C0000, 0x030000B3, 0x01330016, 0x7FFF0015, 0x00800100, 0x00800000 };
f32 D_80807678_chquiz[3] = { -1220.0f, 0.0f, 0.0f };

ActorData D_80807684_chquiz = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x528,
    /*0x4*/ 0x936,
    /*0x6*/ 1,
    /*0x8*/ D_80807524_chquiz,
    /*0xC*/ chquiz_actor528_update,
    /*0x10*/ func_80105834,
    /*0x14*/ chquiz_actor528_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0x441,
    /*0x22*/ 0,
    /*0x24*/ 0x2000,
    /*0x26*/ 0x528,
    /*0x28*/ chquiz_actor528_free,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0xD4,
    /*0x32*/ 0,
    /*0x34*/ chquiz_actor528_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x402,
    /*0x40*/ chquiz_actor528_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s32 chquiz_getModelId(s32 arg0) {
    if (arg0 == 2) {
        return bs_getDragonKazooieState() ? 0x838 : D_80807000_chquiz[arg0].modelId;
    }
    return D_80807000_chquiz[arg0].modelId;
}

f32 chquiz_getScale(s32 arg0) {
    return D_80807000_chquiz[arg0].scale;
}

s32 chquiz_getPodiumModelId(s32 arg0) {
    return D_80807000_chquiz[arg0].podiumModelId;
}

f32 chquiz_getPodiumScale(s32 arg0) {
    return D_80807000_chquiz[arg0].podiumScale;
}

Struct_chquiz_anim *chquiz_getAnimations(s32 arg0) {
    return D_80807000_chquiz[arg0].anims;
}

f32 chquiz_getPressTime(s32 arg0) {
    return D_80807000_chquiz[arg0].pressTime;
}

OptionState *chquiz_initOptions(Actor *this, s32 textId) {
    OptionState *option;

    option = heap_alloc(_gcnewoption_getSize());
    bzero(option, _gcnewoption_getSize());
    _gcnewoption_init(option, _gcnewoption_setNoTitle, 0, textId, this->marker);
    ((Struct_chquiz_mem *)actor_getAdditionalMem(this, 0))->unk94 = option;
    _gcnewoption_setLayout(option, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_setOptionCount(option, 3);
    _gcnewoption_setTotalOptionCount(option, 3);
    _gcnewoption_setMode(option, 2);
    _gcnewoption_setTitleTextId(option, 0x4D);
    _gcnewoption_setTitleScroll(option, 0, 0, 0, 0.0f);
    _gcnewoption_setAnimationSpeed(option);
    _gcnewoption_setDisplayUpdatesEnabled(option, 0);
    _gcnewoption_entrypoint_26(option, 0);
    _gcnewoption_start(option);
    return option;
}

void chquiz_updateQuestionOptions(OptionState *arg0, Struct_chquiz_mem *arg1) {
    s32 i;

    _gcnewoption_randomizeOptionTexts(arg0, D_808070A8_chquiz);
    for (i = 0; i < 3; i++) {
        _gcnewoption_setOptionText(arg0, i, chquiz_getAnswerIndex(arg1, i) + 0xA);
    }
}

void chquiz_updateOptions(Actor *arg0) {
    OptionState *option;

    option = ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (option != NULL && ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99) {
        _gcnewoption_update(option);
    }
}

void chquiz_drawMenu(Actor *arg0, GraphicsBuffers *arg1) {
    OptionState *option;

    option = ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (option != NULL && ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99) {
        _gcnewoption_draw(option, arg1);
    }
}

void chquiz_updateOptionState(Actor *arg0, s32 arg1) {
    OptionState *option;

    option = ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk98 == 0) {
        if (arg1 == 0) {
            return;
        }
        option = chquiz_initOptions(arg0, chquiz_getQuestionId(arg0));
    }
    switch (arg1) {
        case 0:
            if (option != NULL) {
                _gcnewoption_enterSelectionState(((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94, 1);
            }
            ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99 = FALSE;
            break;
        case 1:
            ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99 = TRUE;
            _gcnewoption_setController(option, -1);
            break;
        case 2:
            _gcnewoption_setDisplayUpdatesEnabled(option, 1);
            _gcnewoption_entrypoint_26(option, 1);
            _gcnewoption_setSelectedHighlightOnly(option, 1);
            _gcnewoption_setController(option, _suquiz_getPlayerController(_suquiz_getSelectedPlayer()));
            _gcnewoption_setDescriptionVisible(option, 1);
            _gcnewoption_setSelection(option, 0);
            ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99 = TRUE;
            break;
        case 3:
            _gcnewoption_setDisplayUpdatesEnabled(option, 1);
            _gcnewoption_entrypoint_26(option, 0);
            _gcnewoption_setSelectedHighlightOnly(option, 0);
            _gcnewoption_setController(option, -1);
            _gcnewoption_setDescriptionVisible(option, 0);
            if (chquiz_getSelectedAnswer(arg0) != -1) {
                _gcnewoption_highlightOption(option, chquiz_getSelectedAnswer(arg0), 0);
                _gcnewoption_setOptionColor(option, chquiz_getSelectedAnswer(arg0), D_808070B0_chquiz);
            }
            ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99 = TRUE;
            break;
        case 4:
            _gcnewoption_entrypoint_26(option, 1);
            _gcnewoption_setSelectedHighlightOnly(option, 1);
            _gcnewoption_setSelection(option, (chquiz_getSelectedAnswer(arg0) == 0) ? 1 : 0);
            _gcnewoption_setController(option, _suquiz_getPlayerController(_suquiz_getSelectedPlayer()));
            ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99 = TRUE;
            break;
    }
    ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk98 = arg1;
}

void chquiz_selectAnswer(Actor *arg0, s32 arg1, s32 arg2) {
    OptionState *option;

    option = ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94;
    switch (arg2) {
        case 4:
            if (chquiz_isFinalRound(arg0)) {
                if (chquiz_getSelectedAnswer(arg0) == arg1) {
                    gcsfx_playWithPitch(0x42B, 1.0f, 32000);
                } else if (chquiz_getCorrectAnswer(actor_getAdditionalMem(arg0, 0)) == arg1) {
                    chquiz_updateWrongAnswer(arg0);
                } else {
                    chquiz_updateCorrectAnswer(arg0);
                    chquiz_setSelectedAnswer(arg0, arg1);
                }
            }
            break;
        case 0:
            chquiz_updateQuestionOptions(option, actor_getAdditionalMem(arg0, 0));
            break;
        case 9:
            chquiz_startTimer(actor_getAdditionalMem(arg0, 0));
            if (_suquiz_getQuizProgress() != 2) {
                _gcnewoption_setDisplayUpdatesEnabled(option, 1);
                if (((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk98 == 1) {
                    _suquiz_chooseQuestion(3);
                }
            }
            break;
        case 2:
        case 3:
            chquiz_freeOptions(arg0);
            break;
    }
}

void chquiz_setCorrectOption(Actor *this, s32 arg1) {
    OptionState *option;
    s32 correct;
    Struct_chquiz_728 avail;
    s32 pick;

    option = ((Struct_chquiz_mem *)actor_getAdditionalMem(this, 0))->unk94;
    correct = chquiz_getCorrectAnswer(actor_getAdditionalMem(this, 0));
    avail = D_808070B8_chquiz;
    if (!_suquiz_isComputerAnswerCorrect(arg1)) {
        pick = rand_iBounded(0, 3);
        avail.v[correct] = -1;
        if (chquiz_getSelectedAnswer(this) != -1) {
            avail.v[chquiz_getSelectedAnswer(this)] = -1;
        }
        while (avail.v[pick] != 0) {
            pick = rand_iBounded(0, 3);
        }
        _gcnewoption_setSelection(option, pick);
    } else {
        _gcnewoption_setSelection(option, correct);
    }
    _gcnewoption_entrypoint_26(option, 1);
}

void chquiz_updateSelectedAnswer(Actor *arg0) {
    if (((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk98 != 0) {
        chquiz_selectAnswer(arg0, _gcnewoption_getSelection(((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94), 4);
    }
}

void chquiz_hideOptions(Actor *arg0) {
    ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99 = 0;
}

void chquiz_freeOptions(Actor *arg0) {
    OptionState *option;

    option = ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (option != NULL) {
        _gcnewoption_free(option);
        heap_free(option);
        ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk94 = NULL;
        ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk98 = 0;
        ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unk99 = FALSE;
    }
}

s32 chquiz_hasQuestionBeenAsked(Actor *arg0, s32 arg1) {
    Struct_chquiz_mem *mem;
    s32 index;
    u8 bits;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (chquiz_getQuestionType(arg1)) {
        case 0:
            index = arg1 - 0x1910;
            bits = mem->unk9C[index >> 3];
            return (1 << (index & 7)) & bits;
        case 1:
            index = arg1 - 0x1A00;
            bits = mem->unkBA[index >> 3];
            return (1 << (index & 7)) & bits;
    }
    return 0;
}

void chquiz_markQuestionAsked(Actor *arg0, s32 arg1) {
    Struct_chquiz_mem *mem;
    s32 index;
    u8 *p;
    s32 bits;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (chquiz_getQuestionType(arg1)) {
        case 0:
            index = arg1 - 0x1910;
            p = &mem->unk9C[index >> 3];
            bits = *p;
            bits = (1 << (index & 7)) | bits;
            *p = bits;
            break;
        case 1:
            index = arg1 - 0x1A00;
            p = &mem->unkBA[index >> 3];
            bits = *p;
            bits = (1 << (index & 7)) | bits;
            *p = bits;
            break;
    }
}

s32 chquiz_getRandomQuestion(Actor *arg0) {
    Struct_chquiz_mem *mem;
    s32 first;
    s32 last;
    s32 count;
    s32 textId;

    mem = actor_getAdditionalMem(arg0, 0);
    chquiz_randomizeAnswers(arg0, mem);
    if (_suquiz_shouldUseQuestionVariant()) {
        first = 0x1A00;
        last = 0x1A88;
    } else {
        first = 0x1910;
        last = 0x19FF;
    }
    count = last - first;
    while (chquiz_hasQuestionBeenAsked(arg0, (textId = rand_iBounded(first, last + 1)))) {
        count--;
        if (count == 0) {
            chquiz_resetQuestionHistory(arg0);
        }
    }
    chquiz_markQuestionAsked(arg0, textId);
    chquiz_setSelectedAnswer(arg0, -1);
    mem->unkCC = textId;
    return textId;
}

s32 chquiz_getQuestionId(Actor *arg0) {
    return ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unkCC;
}

s32 chquiz_getQuestionType(s32 arg0) {
    if ((arg0 >= 0x1910) && (arg0 < 0x1A00)) {
        return 0;
    }
    if ((arg0 >= 0x1A00) && (arg0 < 0x1A89)) {
        return 1;
    }
    return 2;
}

void chquiz_setSelectedAnswer(Actor *arg0, s32 arg1) {
    ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unkD0 = arg1;
}

s32 chquiz_getSelectedAnswer(Actor *arg0) {
    return ((Struct_chquiz_mem *)actor_getAdditionalMem(arg0, 0))->unkD0;
}

void chquiz_resetQuestionHistory(Actor *arg0) {
    Struct_chquiz_mem *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 30; i++) {
        mem->unk9C[i] = 0;
    }
    for (i = 0; i < 17; i++) {
        mem->unkBA[i] = 0;
    }
}

s16 chquiz_parseNumber(u8 *arg0, s32 *arg1) {
    s32 value = 0;

    do {
        value = value * 10 + (arg0[(*arg1)++] - '0');
    } while (arg0[*arg1] != ',' && arg0[*arg1]);
    return value;
}

void chquiz_getQuestionNumbers(Actor *arg0, s32 *arg1, s32 *arg2) {
    u8 *str;
    s32 pos;
    s32 textId;

    textId = chquiz_getQuestionId(arg0);
    str = (u8 *)_gldbstring_load(NULL, textId);
    pos = 3;
    while (str[pos] != 0x8E) {
        pos += str[pos + 1] + 2;
    }
    pos += 3;
    *arg1 = chquiz_parseNumber(str, &pos);
    pos++;
    *arg2 = chquiz_parseNumber(str, &pos);
    _gldbstring_free(textId);
}

void chquiz_randomizeAnswers(Actor *arg0, Struct_chquiz_mem *arg1) {
    s32 i;
    s32 j;
    s32 temp;

    for (i = 0; i < 3; i++) {
        arg1->unk60[i] = i;
    }
    for (i = 0; i < 3; i++) {
        j = rand_iBounded(0, 3);
        temp = arg1->unk60[i];
        arg1->unk60[i] = arg1->unk60[j];
        arg1->unk60[j] = temp;
    }
}

s8 chquiz_getAnswerIndex(Struct_chquiz_mem *arg0, s32 arg1) {
    return arg0->unk60[arg1];
}

s32 chquiz_getCorrectAnswer(Struct_chquiz_mem *this)
{
  u8 *s = (u8 *) _gldbstring_load(NULL, this->unkCC);
  s32 i = 3;
  s32 v;
  while (s[i] != 0x8D)
  {
    i += s[i + 1] + 2;
  }

  v = s[i + 2] - '1';
  _gldbstring_free(this->unkCC);
  if ((NULL && NULL) && NULL)
  {
  }
  for (i = 0; i < 3; i++)
  {
    if (v == this->unk60[i])
    {
      return i;
    }
  }

  return i;
}

void chquiz_getCameraNodeTransform(s16 arg0, f32 *arg1, f32 *arg2) {
    cadbmgr_setCurrentNode(arg0);
    _cadbfunc_getPosition(arg1);
    _cadbfunc_getRotation(arg2);
}

void chquiz_startCamera(Actor *arg0, Struct_chquiz_mem *arg1) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = character_getCameraIndex(gcbound_findCharacterForViewport(map_getActiveViewport()));
    sp1C = temp_v0;
    arg1->unk5C = 3;
    arg1->unk50 = 0;
    _ncpod_entrypoint_16(temp_v0, arg0->marker, 0x2C, 0x804);
    _ncpod_entrypoint_12(camera_getPod(sp1C), 0);
    chquiz_updateCamera(arg0, arg1);
    func_8010FD88(sp1C);
}

void chquiz_stopPod(Actor *arg0) {
    s32 sp1C;
    s32 temp_v0;

    temp_v0 = character_getCameraIndex(gcbound_findCharacterForViewport(map_getActiveViewport()));
    sp1C = temp_v0;
    if (_ncpod_entrypoint_18(temp_v0) == 0x2C) {
        _ncpod_entrypoint_17(sp1C, 0);
    }
}

void func_8080100C_chquiz(arg0, arg1, arg2)
    s32 arg0;
    s32 arg1;
    u8 arg2;
{
    Struct_chquiz_70E4 *entry = &D_808070E4_chquiz[arg2];

    chquiz_setCameraTarget(arg0, arg1, entry->unk4, entry->unk2, entry->unk0, entry->unk1);
}

void chquiz_setCameraTarget(Actor *arg0, Struct_chquiz_mem *arg1, f32 arg2, s8 arg3, s8 arg4, s8 arg5) {
    s16 sp46;
    s32 sp40;
    UNKPODSTRUCT *pod;

    sp46 = D_808070C4_chquiz[arg3][arg4];
    sp40 = character_getCameraIndex(gcbound_findCharacterForViewport(map_getActiveViewport()));
    pod = camera_getPod(sp40);
    if (_ncpod_entrypoint_13(pod)) {
        camera_getPositionRotation(sp40, (s32)arg1->unk38, (s32)arg1->unk44);
        _ncpod_entrypoint_12(pod, 0);
    }
    if (sp46 != arg1->unk50) {
        chquiz_getCameraNodeTransform(sp46, arg1->unk1C, arg1->unk28);
        ml_vec3f_copy(arg1->unk0, arg1->unk38);
        ml_vec3f_copy(arg1->unkC, arg1->unk44);
        arg1->unk54 = arg1->unk58 = (arg5 == 0) ? 0.0f : arg2;
        arg1->unk5C = arg5;
        arg1->unk50 = sp46;
    }
}

s32 chquiz_updateCamera(Actor *arg0, Struct_chquiz_mem *arg1) {
    f32 sp5C[3];
    f32 sp50[3];
    s32 expired;
    f32 progress;
    f32 zoom;
    UNKPODSTRUCT *pod;

    expired = timer_reachedZero_dupe(&arg1->unk54);
    progress = ml_mapEaseInOut_f(arg1->unk54, arg1->unk58, 0.0f, 0.0f, 1.0f);
    pod = (UNKPODSTRUCT *)character_getCameraIndex(gcbound_findCharacterForViewport(map_getActiveViewport()));
    pod = camera_getPod((s32)pod);
    if (arg1->unk5C != 4) {
        zoom = _ncpod_entrypoint_10(pod);
        if (zoom != 40.0f) {
            _ncpod_entrypoint_9(pod, ml_moveTowards_f(zoom, 40.0f, 0.5f));
        }
    }
    switch (arg1->unk5C) {
        case 0:
            ml_vec3f_copy(arg1->unk38, arg1->unk1C);
            ml_vec3f_copy(arg1->unk44, arg1->unk28);
            _ncpod_entrypoint_8(pod, arg1->unk1C, arg1->unk28);
            break;
        case 1:
            ml_vec3f_interpolate(sp5C, arg1->unk0, arg1->unk1C, progress);
            ml_vec3f_lerpAngles(sp50, arg1->unkC, arg1->unk28, progress);
            ml_vec3f_copy(arg1->unk38, sp5C);
            ml_vec3f_copy(arg1->unk44, sp50);
            _ncpod_entrypoint_8(pod, sp5C, sp50);
            break;
        case 2:
            ml_vec3f_interpolate(sp5C, arg1->unk0, arg1->unk1C, 0.5f);
            ml_getdiff_vec3f(sp50, arg1->unk0, sp5C);
            ml_vec3f_rotate_yaw(sp50, sp50, 180.0f * progress);
            ml_vec3f_add(sp5C, sp50);
            sp5C[1] = ml_mapNormal_f(progress, arg1->unk0[1], arg1->unk1C[1]);
            ml_vec3f_lerpAngles(sp50, arg1->unkC, arg1->unk28, progress);
            ml_vec3f_copy(arg1->unk38, sp5C);
            ml_vec3f_copy(arg1->unk44, sp50);
            _ncpod_entrypoint_8(pod, sp5C, sp50);
            break;
        case 3:
        case 4:
            break;
    }
    if (expired) {
        if (arg1->unk5C != 3 && arg1->unk5C != 4) {
            arg1->unk5C = 3;
            ml_vec3f_copy(arg1->unk0, arg1->unk1C);
            ml_vec3f_copy(arg1->unkC, arg1->unk28);
        }
    }
    return expired;
}

int chquiz_isCameraSettled(Actor *arg0, Struct_chquiz_mem *arg1) {
    return arg1->unk5C == 3 || arg1->unk5C == 4;
}

void chquiz_switchCamera(Actor *arg0, Struct_chquiz_mem *arg1, s32 arg2, s32 arg3) {
    _ncpod_entrypoint_20(character_getCameraIndex(gcbound_findCharacterForViewport(map_getActiveViewport())), arg0->marker, arg2, arg3 | 0x20);
    arg1->unk5C = 4;
}

void chquiz_resetCamera(Actor *arg0, Struct_chquiz_mem *arg1) {
    if (arg1->unk5C == 4) {
        camera_getPositionRotation(character_getCameraIndex(character_getActiveIndex()), (s32)arg1->unk38, (s32)arg1->unk44);
        arg1->unk5C = 3;
        _ncpod_entrypoint_12(camera_getPod(character_getCameraIndex(gcbound_findCharacterForViewport(map_getActiveViewport()))), 0);
    }
}

void chquiz_setCameraMode(s32 arg0, s32 arg1) {
    _ncpod_setLetterbox(camera_getPod(character_getCameraIndex(gcbound_findCharacterForViewport(map_getActiveViewport()))), arg0, arg1);
}

s32 func_80801544_chquiz(s32 arg0) {
    return arg0;
}

s32 chquiz_isPassingScore(Struct_chquiz_mem *arg0) {
    s32 target;
    s32 result;
    s32 i;

    if (game_isMultiplayer()) {
        if (_gcstatusDll_getTimeLimitMinutes()) {
            return _suquiz_isTimeExpired();
        }
        target = _gcstatusDll_getTargetScore();
        result = 0;
        for (i = 3; i < 7; i++) {
            result |= chquiz_getScore(arg0, i) >= target;
        }
        return result;
    }
    return _suquiz_isTimeExpired();
}

s32 chquiz_updateTimer(Struct_chquiz_mem *arg0) {
    s32 expired;

    if (arg0->unk90) {
        arg0->unk88 = arg0->unk84;
        arg0->unk84 -= time_getUnclampedDelta();
        expired = (arg0->unk84 <= 0.0f);
        if (!expired) {
            if (ml_remainder_f(arg0->unk88, 1.0f) < ml_remainder_f(arg0->unk84, 1.0f)) {
                gcsfx_playWithPitch(0x3E9, 1.2f, 32000);
            }
        } else {
            gcsfx_playWithPitch(0x4D5, 1.0f, 10000);
        }
        hud_setItemValue(0x116, (s32)arg0->unk84, 0);
        return expired;
    }
    return 0;
}

void chquiz_initTimer(Struct_chquiz_mem *arg0, s32 arg1, f32 arg2) {
    arg0->unk90 = arg1;
    arg0->unk8C = arg2;
    arg0->unk88 = arg2;
    arg0->unk84 = arg2;
}

void chquiz_startTimer(Struct_chquiz_mem *arg0) {
    arg0->unk90 = TRUE;
}

u8 chquiz_isTimerRunning(Struct_chquiz_mem *arg0) {
    return arg0->unk90;
}

void chquiz_resetScores(Struct_chquiz_mem *arg0) {
    s32 i;

    for (i = 0; i < 7; i++) {
        arg0->unk64[i] = 0;
    }
    arg0->unk80 = -1;
}

void func_80801758_chquiz(Struct_chquiz_mem *arg0, s32 arg1) {
    arg0->unk80 = arg1;
}

void chquiz_addScore(Struct_chquiz_mem *arg0, s32 arg1, s32 arg2) {
    arg0->unk64[arg2] += D_80807214_chquiz[arg1 - 0x63];
}

s32 chquiz_getScore(Struct_chquiz_mem *arg0, s32 arg1) {
    return arg0->unk64[arg1];
}

void chquiz_updateScoreHud(Struct_chquiz_mem *arg0) {
    s32 temp_t7;

    if (game_isMultiplayer() != 0) {
        temp_t7 = arg0->unk80 >= 0;
        switch (temp_t7) {                          /* irregular */
        case 3:
            hud_triggerItemAnimation(0x112);
            break;
        case 4:
            hud_triggerItemAnimation(0x114);
            break;
        case 5:
            hud_triggerItemAnimation(0x115);
            break;
        case 6:
            hud_triggerItemAnimation(0x113);
            break;
        }
        hud_setItemValue(0x112, chquiz_getScore(arg0, 3), 0);
        hud_setItemValue(0x114, chquiz_getScore(arg0, 4), 0);
        hud_setItemValue(0x115, chquiz_getScore(arg0, 5), 0);
        hud_setItemValue(0x113, chquiz_getScore(arg0, 6), 0);
        return;
    }
    if (flag_getValue(FLAG_582_UNK) == 0) {
        hud_setItemValue(0x10F, chquiz_getScore(arg0, 1), 0);
    }
    if (flag_getValue(FLAG_583_UNK) == 0) {
        hud_setItemValue(0x110, chquiz_getScore(arg0, 0), 0);
    }
    hud_setItemValue(0x111, chquiz_getScore(arg0, 2), 0);
    if (_suquiz_getQuizProgress() == 2) {
        hud_setItemValue(0x118, 0xF, 0);
    }
}

s32 chquiz_getLowestScores(Struct_chquiz_mem *arg0, s32 *out) {
    s32 count;
    s32 best;
    s32 i;
    s32 score;

    best = 100000;
    count = 1;
    out[0] = out[1] = out[2] = -1;
    for (i = 0; i < 3; i++) {
        if (!_suquiz_isPlayerOut(i)) {
            score = chquiz_getScore(arg0, i);
            if (score < best) {
                best = score;
                out[0] = i;
            }
        }
    }
    for (i = out[0] + 1; i < 3; i++) {
        if (!_suquiz_isPlayerOut(i) && (chquiz_getScore(arg0, i) == best) && (i != out[0]) && (i != out[1]) && (i != out[2])) {
            out[count++] = i;
        }
    }
    return count;
}

s32 chquiz_getHighestScores(Struct_chquiz_mem *arg0, s32 *picks) {
    s32 best;
    s32 count;
    s32 i;
    s32 j;
    s32 score;

    best = -100000;
    count = 1;
    picks[0] = picks[1] = picks[2] = picks[3] = -1;
    for (i = 3; i < 7; i++) {
        score = chquiz_getScore(arg0, i);
        if (best < score) {
            best = score;
            picks[0] = i;
        }
    }
    for (i = 3; i != 7; i++) {
        if (chquiz_getScore(arg0, i) == best && i != picks[0] && i != picks[1] && i != picks[2]) {
            for (j = 1; picks[j] != -1; j++) {
            }
            picks[j] = i;
            count++;
        }
    }
    return count;
}

s32 chquiz_getLowestScore(Struct_chquiz_mem *arg0) {
    s32 temp_v0;
    s32 var_s0;
    s32 var_s2;

    var_s2 = 0x186A0;
    var_s0 = 0;
    do {
        temp_v0 = chquiz_getScore(arg0, var_s0);
        if ((temp_v0 < var_s2) && (_suquiz_isPlayerOut(var_s0) == 0)) {
            var_s2 = temp_v0;
        }
        var_s0 += 1;
    } while (var_s0 != 3);
    return var_s2;
}

s32 chquiz_findScoreTarget(Struct_chquiz_mem *arg0, s32 arg1) {
    s32 var_s0;

    var_s0 = 3;
loop_1:
    if (chquiz_getScore(arg0, var_s0) >= arg1) {
        return var_s0;
    }
    var_s0 += 1;
    if (var_s0 == 7) {
        return -1;
    }
    goto loop_1;
}

ActorMarker *chquiz_startPodiumActor(s32 arg0) {
    Actor *temp_v0;

    temp_v0 = _subaddiefind_findActorByVariant(0x52C, arg0);
    func_80102424(temp_v0, 2);
    temp_v0->unk64_16 = 1;
    return temp_v0->marker;
}

void chquiz_actor52C_update(Actor *actor) {
    f32 sp54[3];
    f32 scale;
    f32 timer;
    f32 sp40[3];
    f32 y;

    timer = actor_getAnimTimer(actor);
    ml_vec3f_copy(sp54, &actor->actorDataf[4]);
    switch (D_8080721C_chquiz[actor->unk70_10].animId) {
        case 0x596:
            ml_vec3f_getVecFromYaw(sp40, actor->rotation[1] - 90.0f, func_800138D0(ml_map_f(timer, 0.0f, 1.0f, 0.0f, 360.0f)) * 30.0f);
            ml_vec3f_add(sp54, sp40);
            scale = 2.0f;
            ml_vec3f_assign_value(actor->position, actor->actorDataf[4], actor->actorDataf[5] + -80.0f, actor->actorDataf[6]);
            break;
        case 0x597:
            if (timer < 0.65f) {
                scale = ml_map_f(timer, 0.0f, 0.65f, 2.0f, 3.0f);
                y = ml_map_f(timer, 0.0f, 0.65f, 0.0f, 0.0f);
            } else {
                scale = 3.0f;
                y = 0.0f;
            }
            ml_vec3f_assign_value(actor->position, actor->actorDataf[4], actor->actorDataf[5] + y + -80.0f, actor->actorDataf[6]);
            break;
    }
    _chbadshad_updateShadow(actor, sp54, scale);
    switch (actor->unk70_10) {
        case 1:
            break;
        case 2:
            if (actor_isAnimAt(actor, 0.1f)) {
                event_sendToActorsOfType(0x528, 0x6C, 0);
            } else if (actor_isAnimAt(actor, 0.65f)) {
                particleEmitter_spawnFromCommands(&actor->actorDataf[4], &actor->actorDataf[4], 1.0f, 4, D_8080723C_chquiz);
                particleEmitter_spawnFromCommands(&actor->actorDataf[4], &actor->actorDataf[4], 1.0f, 0x14, D_80807274_chquiz);
                gcsfx_playPacked(0x7FFB5E84);
                rumble_play(0, 1.0f, 0.2f, 0.3f);
                actor->actorData[3] = camShake_play(0, 10.0f, 0.6f);
                _subaddieaudioloop_freeActorSource(actor);
            } else if (actor_isAnimStopped(actor)) {
                event_sendToAllActors(0x88, 0);
                func_80102424(actor, 3);
                if (actor->actorData[3] != 0) {
                    camShake_stop(actor->actorData[3] - 1);
                }
            }
            if (actor_getAnimTimer(actor) < 0.65f) {
                _subaddieaudioloop_update(actor, actor->position, 1, D_808072BC_chquiz);
            }
            break;
        case 3:
            player_pushOutOfActorBody(actor, actor->position);
            break;
    }
}

ActorData* chquiz_actor52C_getActorData()
{
    return &D_808072CC_chquiz;
}

void chquiz_initLights(Actor *this) {
    f32 sp54[3];
    f32 sp48[3];
    s32 i;

    ml_vec3f_copy(sp54, this->position);
    ml_vec3f_getVecFromYaw(sp48, this->rotation[1], 50.0f);
    ml_vec3f_add(sp54, sp48);
    for (i = 0; i < 2; i++) {
        ((Struct_chquiz_2004 *)this)->lights[i] = light_createNew();
        light_setFlags(((Struct_chquiz_2004 *)this)->lights[i], 0xF);
        light_setColors(((Struct_chquiz_2004 *)this)->lights[i], D_8080731C_chquiz);
        light_setRange(((Struct_chquiz_2004 *)this)->lights[i], D_80807314_chquiz);
        light_setPosition(((Struct_chquiz_2004 *)this)->lights[i], sp54);
        light_setEnabled(((Struct_chquiz_2004 *)this)->lights[i], 1);
        sp54[1] += actor_getModelHeight(this);
    }
}

void chquiz_setLightsEnabled(Actor *actor, s32 arg1) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (((Struct_chquiz_2004 *)actor)->lights[i] != 0) {
            light_setEnabled(((Struct_chquiz_2004 *)actor)->lights[i], arg1);
        }
    }
}

void chquiz_freeLights(Actor *actor) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (((Struct_chquiz_2004 *)actor)->lights[i] != 0) {
            light_free(((Struct_chquiz_2004 *)actor)->lights[i]);
            ((Struct_chquiz_2004 *)actor)->lights[i] = 0;
        }
    }
}

void chquiz_warpCharacter(Actor *actor, s32 arg1, f32 *arg2) {
    f32 rotation[3];

    if (arg1 < _gcstatusDll_getPlayerCount()) {
        if (func_800F6438(arg1)) {
            character_warpToPosition(arg1, arg2);
            ml_vec3f_assign_value(rotation, 0.0f, actor->rotation[1], 0.0f);
            character_setRotation(arg1, rotation);
            character_pushControlFlags(arg1, 0);
        }
    }
}

void chquiz_initCharacter(Actor *actor) {
    Struct_chquiz_blink *blink;

    blink = actor_getAdditionalMem(actor, 0);
    if (_suquiz_isPlayerOut(actor->unk74_7)) {
        actor_mark_delete(actor);
        return;
    }
    switch (actor->unk74_7) {
        case 2:
            if (flag_getValue(FLAG_441_UNK)) {
                actor_mark_delete(actor);
                return;
            }
            blink->unk0[0] = _chblink_spawn(0);
            blink->unk0[1] = _chblink_spawn(1);
            chquiz_warpCharacter(actor, 0, D_80807328_chquiz);
            break;
        case 1:
            blink->unk0[0] = _chblink_spawn(2);
            blink->unk0[1] = 0;
            actor->unk64_24 = TRUE;
            break;
        case 0:
            actor->unk64_24 = TRUE;
            break;
        case 3:
            chquiz_warpCharacter(actor, 0, actor->position);
            break;
        case 4:
            chquiz_warpCharacter(actor, 1, actor->position);
            break;
        case 5:
            blink->unk0[0] = _chblink_spawn(3);
            blink->unk0[1] = _chblink_spawn(1);
            chquiz_warpCharacter(actor, 2, actor->position);
            break;
        case 6:
            chquiz_warpCharacter(actor, 3, actor->position);
            break;
        default:
            blink->unk0[0] = 0;
            blink->unk0[1] = 0;
            break;
    }
    func_80103140(actor, (u16)chquiz_getModelId(actor->unk74_7), actor->marker->unk16);
    actor_setScale(actor, chquiz_getScale(actor->unk74_7));
    chquiz_initLights(actor);
    func_80102424(actor, actor->unk70_10);
}

void chquiz_setState(Actor *actor, s32 arg1) {
    switch (arg1) {
        case 1:
            chquiz_setLightsEnabled(actor, 1);
            break;
        case 3:
            chquiz_setLightsEnabled(actor, 1);
            break;
        case 4:
            chquiz_setLightsEnabled(actor, 1);
            break;
        case 5:
            chquiz_setPodiumLight(actor->unk74_7, 1);
            break;
        case 7:
            chquiz_setLightsEnabled(actor, 0);
            break;
        case 8:
            chquiz_setLightsEnabled(actor, 1);
            break;
        case 11:
            chquiz_setLightsEnabled(actor, 1);
            break;
        case 10:
            chquiz_setLightsEnabled(actor, 0);
            break;
        case 12:
            chquiz_freeLights(actor);
            break;
        case 13:
            actor->unk3C = chquiz_startPodiumActor(actor->unk74_7);
            chquiz_startPodiumSequence(actor->unk74_7, actor->unk3C);
            break;
        case 14:
            chquiz_setLightsEnabled(actor, 1);
            break;
        case 15:
            actor_mark_delete(_subaddiefind_findActorByVariant(0x52B, actor->unk74_7));
            actor_mark_delete(actor);
            if (actor->unk74_7 == 2 && !game_isReplayMinigame()) {
                character_popControlFlags(character_getActiveIndex());
                character_pushControlFlags(character_getActiveIndex(), 0x20);
                character_checkInterrupt(character_getActiveIndex(), 0x91);
            }
            break;
        case 16:
            character_popControlFlags(character_getActiveIndex());
            actor_mark_delete(actor);
            break;
    }
    func_80102424(actor, arg1);
}

void chquiz_actor529_init(Actor *this) {
    this->unk74_7 = (s32)this->unk74_7 - 50;
    func_80108B04(this, 0);
}

void chquiz_actor529_update(Actor *actor) {
    SUEXPRESSION_STRUCT_2 *expression;

    switch (actor->unk70_10) {
        case 1:
            break;
        case 3:
        case 4:
            if ((s32)actor->unk74_7 == _suquiz_getSelectedPlayer()) {
                chquiz_setState(actor, 5);
            }
            break;
        case 5:
            if (actor_isAnimAt(actor, chquiz_getPressTime(actor->unk74_7))) {
                event_sendToActorsOfType(0x529, 0x83, actor->unk74_7);
                if (event_sendToActorsOfType(0x528, 0x83, actor->unk74_7)) {
                    chquiz_setState(actor, 8);
                } else {
                    chquiz_setState(actor, 7);
                }
            } else if (actor_isAnimStopped(actor)) {
                chquiz_setState(actor, 6);
            }
            break;
        case 2:
        case 14:
            if (actor_isAnimStopped(actor)) {
                chquiz_setState(actor, 1);
            } else if (actor_isAnimAt(actor, 0.3f)) {
                _suquiz_playSound(1, actor->unk74_7, actor->position);
            }
            break;
        case 11:
            if (actor_isAnimStopped(actor)) {
                chquiz_setState(actor, 1);
            } else if (actor_isAnimAt(actor, 0.3f)) {
                _suquiz_playSound(1, actor->unk74_7, actor->position);
            }
            break;
        case 9:
            if (actor_isAnimStopped(actor)) {
                chquiz_setState(actor, 10);
            } else if (actor_isAnimAt(actor, 0.3f)) {
                _suquiz_playSound(2, actor->unk74_7, actor->position);
            }
            break;
        case 12:
            if (actor_isAnimStopped(actor)) {
                chquiz_setState(actor, 13);
            }
            break;
        case 13:
            if (actor_isAnimAt(actorList_getFromMarker(actor->unk3C), 0.85f)) {
                _suquiz_playSound(3, actor->unk74_7, actor->position);
                _suquiz_playSound(3, actor->unk74_7, actor->position);
            } else if (actor_isAnimAt(actorList_getFromMarker(actor->unk3C), 0.9f)) {
                if (actor->unk74_7 == 1) {
                    gcsfx_playPacked(0x7FFFFE70);
                }
            }
            break;
    }
    if (actor->unk74_7 == 3 || actor->unk74_7 == 4 || actor->unk74_7 == 5 || actor->unk74_7 == 6) {
        marker_loadModel(actor->marker);
    }
    expression = actor_getAdditionalMem(actor, 1);
    if (actor->unk70_3) {
        if (expression != NULL) {
            _suexpression_update(expression, actor->marker, 0);
        }
    }
}

void chquiz_actor529_free(Actor *actor) {
    Struct_chquiz_blink *blink;
    s32 i;

    blink = actor_getAdditionalMem(actor, 0);
    for (i = 0; i < 2; i++) {
        if (blink->unk0[i] != 0) {
            _chblink_free(blink->unk0[i]);
        }
    }
    if (actor_getAdditionalMem(actor, 1) != NULL) {
        _suexpression_free(actor, 1);
    }
    chquiz_freeLights(actor);
}

s32 chquiz_actor529_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x3D: {
            Actor *other;
            s32 isOut;

            other = _subaddiefind_findActorByVariant(0x52C, actor->unk74_7);
            if (other == NULL) {
                other = func_80108528(0x52C, actor->position, actor->rotation[1], &actor);
                ml_vec3f_assign_value(&other->actorDataf[4], actor->position[0], actor->position[1], actor->position[2]);
                ml_vec3f_assign_value(other->position, actor->position[0], actor->position[1] + -80.0f, actor->position[2]);
                actor_setDrawListBit(other, 1);
                other->unk74_7 = actor->unk74_7;
            }
            if (game_isMultiplayer()) {
                isOut = FALSE;
            } else if (!game_isReplayMinigame() && flag_getValue(FLAG_441_UNK)) {
                isOut = TRUE;
            } else {
                isOut = _suquiz_isPlayerOut(actor->unk74_7);
            }
            if (isOut) {
                func_80102424(other, 3);
                actor_mark_delete(actor);
                return 1;
            }
            func_80108528(0x52B, actor->position, actor->rotation[1], &actor)->unk74_7 = actor->unk74_7;
            return 1;
        }
        case 0x99:
            event_setPointerArg(chquiz_getAnimations(actor->unk74_7));
            return 1;
        case 0x95:
            chquiz_initCharacter(actor);
            return 1;
        case 0x82:
            chquiz_setState(actor, 3);
            return 1;
        case 0x83:
            if (arg2 != actor->unk74_7) {
                chquiz_setState(actor, 7);
            }
            return 1;
        case 0x84:
            if (arg2 == actor->unk74_7) {
                chquiz_setState(actor, 11);
            }
            return 1;
        case 0x85:
            if (arg2 == actor->unk74_7) {
                chquiz_setState(actor, 9);
            }
            return 1;
        case 0x86:
            if (actor->unk70_10 != 10 && actor->unk70_10 != 9) {
                chquiz_setState(actor, 4);
            }
            return 1;
        case 0x87:
            if (game_isMultiplayer()) {
                if (arg2 == actor->unk74_7) {
                    chquiz_setState(actor, 14);
                    return 1;
                }
                chquiz_setState(actor, 12);
                return 1;
            }
            if (arg2 == actor->unk74_7) {
                chquiz_setState(actor, 12);
                return 1;
            }
            chquiz_setState(actor, 14);
            return 1;
        case 0x88:
            if (actor->unk70_10 == 13) {
                chquiz_setState(actor, 15);
            }
            return 1;
        case 0x89:
            if (_suquiz_getSelectedPlayer() == actor->unk74_7) {
                chquiz_setState(actor, 6);
                chquiz_setPodiumLight(actor->unk74_7, 0);
                return 1;
            }
            chquiz_setState(actor, 7);
            return 1;
        case 0x8A:
            if (arg2 == actor->unk74_7) {
                chquiz_setState(actor, 16);
            }
            return 1;
        case 0x8B:
            if (arg2 == actor->unk74_7) {
                chquiz_setState(actor, 2);
            }
            return 1;
        case 0x3B:
            chquiz_setState(actor, 1);
            return 1;
        case 1:
            if (_suquiz_isPlayerEligible(actor->unk74_7)) {
                return 0;
            }
            _suquiz_setPlayerController(actor->unk74_7, 1);
            return 1;
        case 2:
            if ((s32)actor->unk74_7 != 2) {
                _suquiz_setPlayerController(actor->unk74_7, -1);
            }
            return 1;
        case 0x97: {
            f32 offset[3];

            ml_vec3f_assign_value(offset, 0.0f, 1.0f / actor->scale * 400.0f, 0.0f);
            event_setVector(offset);
            return 1;
        }
        case 0x1F: {
            Struct_chquiz_blink *blink;
            s32 i;
            Actor *spell;
            f32 timer;

            blink = actor_getAdditionalMem(actor, 0);
            actor_preDraw(actor);
            switch (actor->unk74_7) {
                case 2:
                    modelRender_setAppendageVisibility(3, 1);
                    modelRender_setAppendageVisibility(4, 1);
                    modelRender_setAppendageVisibility(9, 1);
                    modelRender_setAppendageVisibility(15, 1);
                    break;
                case 0:
                    modelRender_setAppendageVisibility(3, 0);
                    break;
                case 3:
                    modelRender_setAppendageVisibility(4, 0);
                    modelRender_setAppendageVisibility(5, 0);
                    break;
                case 4:
                    modelRender_setAppendageVisibility(3, 0);
                    modelRender_setAppendageVisibility(4, 0);
                    modelRender_setAppendageVisibility(5, 1);
                    modelRender_setAppendageVisibility(6, 1);
                    modelRender_setAppendageVisibility(7, 0);
                    modelRender_setAppendageVisibility(8, 0);
                    break;
                case 5:
                    modelRender_setAppendageVisibility(7, 1);
                    modelRender_setAppendageVisibility(15, 1);
                    modelRender_setAppendageVisibility(18, 1);
                    break;
                case 6:
                    modelRender_setAppendageVisibility(3, 0);
                    modelRender_setAppendageVisibility(5, 0);
                    break;
            }
            for (i = 0; i < 2; i++) {
                if (blink->unk0[i] != 0) {
                    _chblink_update(blink->unk0[i]);
                    _chblink_updateVisibility(blink->unk0[i]);
                }
            }
            if (actor->unk70_10 == 13) {
                spell = actorList_getFromMarker(actor->unk3C);
                if (spell != NULL) {
                    timer = actor_getAnimTimer(spell);
                } else {
                    return 1;
                }
                if (timer > 0.5f) {
                    if (timer < 0.65f) {
                        timer = ml_map_f(timer, 0.5f, 0.65f, 1.0f, 0.01f);
                    } else {
                        timer = 0.01f;
                    }
                    modelRender_setAxisScale(1.0f, timer, 1.0f);
                }
            }
            return 1;
        }
        case 0x29:
            switch (actor->unk74_7) {
                case 0:
                    _suexpression_initActorData(actor, 1, 0x7D);
                    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;
                case 1:
                    _suexpression_initActorData(actor, 1, 0x7E);
                    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;
                case 3:
                    _suexpression_initActorData(actor, 1, 0x10);
                    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;
                case 4:
                    _suexpression_initActorData(actor, 1, 0x6F);
                    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;
                case 6:
                    _suexpression_initActorData(actor, 1, 0x40);
                    _suexpression_setGazeAngleLimits(actor_getAdditionalMem(actor, 1), 60.0f, 15.0f);
                    return 1;
            }
            return 0;
        case 0x2A:
            switch (actor->unk74_7) {
                case 0:
                case 1:
                case 3:
                case 4:
                case 6:
                    _suexpression_free(actor, 1);
                    return 1;
            }
            return 0;
    }
    return 0;
}

ActorData* chquiz_actor529_getActorData()
{
    return &D_80807334_chquiz;
}

void chquiz_startPodiumSequence(s32 arg0, ActorMarker *arg1) {
    Actor *sp1C;
    Actor *temp_v0;

    temp_v0 = _subaddiefind_findActorByVariant(0x52B, arg0);
    sp1C = temp_v0;
    func_80102424(temp_v0, 4);
    sp1C->unk3C = arg1;
}

void chquiz_setPodiumLight(s32 arg0, s32 arg1) {
    Actor *a;
    f32 sp28[3];

    a = _subaddiefind_findActorByVariant(0x52B, arg0);
    if (arg1) {
        a->unk64_20 = TRUE;
    } else {
        a->unk64_20 = FALSE;
    }
    func_80102424(a, 2);
    if (!_subaddieskeleton_tryGetReferencePosition(a->marker, 4, sp28)) {
        ml_vec3f_assign_value(sp28, a->position[0], a->position[1] + actor_getModelHeight(a) * 0.5f, a->position[2]);
    }
    ((Struct_chquiz_2004 *)a)->light = light_createNew();
    light_setFlags(((Struct_chquiz_2004 *)a)->light, 0xF);
    light_setColors(((Struct_chquiz_2004 *)a)->light, D_80807474_chquiz);
    light_setRange(((Struct_chquiz_2004 *)a)->light, D_8080746C_chquiz);
    light_setPosition(((Struct_chquiz_2004 *)a)->light, sp28);
    light_setEnabled(((Struct_chquiz_2004 *)a)->light, 0);
}

void chquiz_actor52B_update(Actor *this) {
    switch (this->unk70_10) {
        case 1:
            break;
        case 2:
            if (actor_isAnimStopped(this)) {
                this->unk58 = 1.0f;
                func_80102424(this, 3);
            } else if (actor_isAnimAt(this, chquiz_getPressTime(this->unk74_7))) {
                if (this->unk64_20) {
                    _suquiz_playSound(0, this->unk74_7, this->position);
                }
                if (((Struct_chquiz_2004 *)this)->light != 0) {
                    light_setEnabled(((Struct_chquiz_2004 *)this)->light, 1);
                }
            }
            break;
        case 3:
            if (timer_reachedZero_dupe(&this->unk58)) {
                if (((Struct_chquiz_2004 *)this)->light != 0) {
                    light_free(((Struct_chquiz_2004 *)this)->light);
                    ((Struct_chquiz_2004 *)this)->light = 0;
                }
                func_80102424(this, 1);
            }
            break;
    }
}

s32 chquiz_actor52B_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Actor *other;
    f32 timer;

    switch (arg1) {
        case 0x95:
            func_80103140(actor, (u16)chquiz_getPodiumModelId(actor->unk74_7), actor->marker->unk16);
            actor_setScale(actor, chquiz_getPodiumScale(actor->unk74_7));
            func_80102424(actor, actor->unk70_10);
            return 1;
        case 0x99:
            switch (actor->unk74_7) {
                case 1:
                    event_setPointerArg(D_8080737C_chquiz);
                    return 1;
                case 0:
                    event_setPointerArg(D_808073A4_chquiz);
                    return 1;
                case 2:
                    event_setPointerArg(D_808073CC_chquiz);
                    return 1;
                case 3:
                    event_setPointerArg(D_808073CC_chquiz);
                    return 1;
                case 4:
                    event_setPointerArg(D_8080741C_chquiz);
                    return 1;
                case 5:
                    event_setPointerArg(D_808073CC_chquiz);
                    return 1;
                case 6:
                    event_setPointerArg(D_80807444_chquiz);
                    return 1;
            }
            return 0;
        case 0x1F:
            actor_preDraw(actor);
            switch (actor->unk74_7) {
                case 1:
                    modelRender_setAppendageVisibility(1, 2);
                    break;
                case 0:
                    modelRender_setAppendageVisibility(1, 1);
                    break;
                case 2:
                    modelRender_setAppendageVisibility(1, 3);
                    break;
                case 3:
                    modelRender_setAppendageVisibility(1, 1);
                    break;
                case 4:
                    modelRender_setAppendageVisibility(1, 2);
                    break;
                case 5:
                    modelRender_setAppendageVisibility(1, 3);
                    break;
                case 6:
                    modelRender_setAppendageVisibility(1, 4);
                    break;
            }
            switch (actor->unk70_10) {
                case 1:
                    modelRender_setAppendageVisibility(2, 1);
                    break;
                case 2:
                    modelRender_setAppendageVisibility(2, (actor_getAnimTimer(actor) > chquiz_getPressTime(actor->unk74_7)) ? 2 : 1);
                    break;
                case 3:
                    modelRender_setAppendageVisibility(2, 2);
                    break;
                case 4:
                    other = actorList_getFromMarker(actor->unk3C);
                    modelRender_setAppendageVisibility(2, 1);
                    if (other != NULL) {
                        timer = actor_getAnimTimer(other);
                    } else {
                        return 1;
                    }
                    if (timer > 0.5f) {
                        if (timer < 0.65f) {
                            timer = ml_map_f(timer, 0.5f, 0.65f, 1.0f, 0.01f);
                        } else {
                            timer = 0.01f;
                        }
                        modelRender_setAxisScale(1.0f, timer, 1.0f);
                    }
                    return 1;
            }
            return 1;
    }
    return 0;
}

void chquiz_actor52B_free(Actor *arg0) {
    if (((Struct_chquiz_2004 *)arg0)->light != 0) {
        light_free(((Struct_chquiz_2004 *)arg0)->light);
        ((Struct_chquiz_2004 *)arg0)->light = 0;
    }
}

ActorData* chquiz_actor52B_getActorData()
{
    return &D_80807480_chquiz;
}

void chquiz_actor52E_update(Actor *actor) {
    switch (actor->unk70_10) {
        case 1:
            func_80103110(actor, 0);
            break;
        case 2:
            if (timer_reachedZero_dupe(&actor->unk58)) {
                light_free(actor->actorData[7]);
                actor->actorData[7] = 0;
                func_80101FDC(actor, 1);
            }
            break;
    }
}

s32 chquiz_actor52E_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    f32 sp24[3];

    switch (arg1) {
    case 0x8C:
        if (arg2 != 2) {
            ml_vec3f_copy(sp24, actor->position);
            ml_translateAngleDist(sp24, actor->rotation[1], 10.0f);
            actor->actorData[7] = light_createNew();
            light_setFlags(actor->actorData[7], 0xF);
            light_setColors(actor->actorData[7], D_808074D0_chquiz);
            light_setRange(actor->actorData[7], D_808074C8_chquiz);
            light_setPosition(actor->actorData[7], sp24);
            light_setEnabled(actor->actorData[7], 1);
            if (actor->unk74_7 == 0x33) {
                gcsfx_playPacked(0x7FFFFD3B);
            }
            actor->unk58 = 1.5f;
            func_80103110(actor, 1);
            func_80101FDC(actor, 2);
        } else {
            gcsfx_playPacked(0x7FFFFD3A);
        }
        return 1;
    case 0x1F:
        if (actor_preDraw(actor)) {}
        switch (actor->unk70_10) {
        case 1:
            modelRender_setAppendageVisibility(1, 1);
            modelRender_setAppendageVisibility(2, 0);
            break;
        case 2:
            modelRender_setAppendageVisibility(1, 0);
            modelRender_setAppendageVisibility(2, 1);
            break;
        }
        return 1;
    }
    return 0;
}

ActorData* chquiz_actor52E_getActorData()
{
    return &D_808074DC_chquiz;
}
void chquiz_startDialogue(Actor *arg0, s32 arg1, s32 arg2) {
    _subaddiedialog_show(arg0->marker, arg1, arg2, arg0->position, 0x4D);
}

void chquiz_spawnLight(f32 *arg0) {
    s32 temp_v0;

    temp_v0 = light_createNew();
    light_setPosition(temp_v0, arg0);
    light_setFlags(temp_v0, 0xF);
    light_setRange(temp_v0, D_8080755C_chquiz);
    light_setColors(temp_v0, D_80807564_chquiz);
    _chlightfader_updateLight(temp_v0, 2.0f, 1);
}

void chquiz_updateAnimationEffects(Actor *actor) {
    Struct_chquiz_7570 sp90;
    Struct_chquiz_7580 sp78;
    Struct_chquiz_7580 sp60;
    f32 sp54[3];
    f32 timer;
    s32 i;
    s32 count;
    f32 sp3C[3];

    if (actor->unk64_16) {
        switch (D_80807524_chquiz[actor->unk70_10].animId) {
            case 0x4C2:
            case 0x4C3:
            case 0x4C6:
                break;
            case 0x4C4:
                if (actor_isAnimStopped(actor)) {
                    func_80102424(actor, 1);
                }
                break;
            case 0x4C5:
                sp90 = D_80807570_chquiz;
                _subaddieaudioquick_playAtAnimTimes(actor, actor->position, D_808075B0_chquiz, (u32 *)&sp90);
                if (actor_isAnimStopped(actor)) {
                    func_80102424(actor, 5);
                }
                break;
            case 0x4C7:
                sp78 = D_80807580_chquiz;
                sp60 = D_80807598_chquiz;
                timer = actor_getAnimTimer(actor);
                _subaddieskeleton_getBonePosition(actor, 0x44, sp54);
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80807640_chquiz, 0.33f);
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_8080765C_chquiz, 0.88f);
                _subaddieaudioquick_playAtAnimTime(actor, actor->position, D_80807624_chquiz, 0.09f);
                if (actor_isAnimAt(actor, 0.09f)) {
                    gcsfx_playPacked(0x7FFFFE87);
                } else if (actor_isAnimAt(actor, 0.2f)) {
                    gcsfx_playPacked(0x7FFFFE88);
                } else if (actor_isAnimAt(actor, 0.33f)) {
                    gcsfx_playPacked(0x7FFFFE89);
                }
                if (timer > 0.09f && rand_percentChance(ml_mapNormal_f(timer, 0.5f, 1.0f))) {
                    count = 0;
                    if (timer < 0.33f) {
                        count = rand_percentChance(0.75f);
                    } else if (timer < 0.58f) {
                        count = 2;
                    } else if (timer < 0.88f) {
                        count = 3;
                    }
                    for (i = 0; i < count; i++) {
                        ml_vec3f_getVecFromYaw(sp3C, rand_f() * 360.0f, actor_getModelRadius(actor) * 0.7f);
                        ml_vec3f_add(sp3C, sp54);
                        particleEmitter_spawnFromCommands(sp3C, sp3C, 1.0f, 1, D_808075C0_chquiz);
                    }
                }
                if ((timer > 0.575f && timer < 0.62f) || (timer > 0.69f && timer < 0.79f) || (timer > 0.82f && timer < 0.86f) || (timer > 0.9f && timer < 0.99f)) {
                    particleEmitter_spawnFromCommands(sp54, sp54, 2.5f, 8, D_808075EC_chquiz);
                }
                if (actor_findReachedAnimTime(actor, sp78.unk0)) {
                    chquiz_spawnLight(sp54);
                }
                if (actor_isAnimStopped(actor)) {
                    if (game_isReplayMinigame()) {
                        chquiz_setQuizState(actor, 0x2C);
                    } else {
                        chquiz_setQuizState(actor, 0x21);
                    }
                    func_80102424(actor, 1);
                }
                break;
        }
    }
}

void chquiz_updateWrongAnswer(Actor *arg0) {
    chquiz_setQuizState(arg0, (arg0->actorData[7] == 0xF) ? 0x17 : 0x18);
}

void chquiz_updateCorrectAnswer(Actor *arg0) {
    chquiz_setQuizState(arg0, (arg0->actorData[7] == 0xF) ? 0x11 : 0x12);
}

int chquiz_isFinalRound(Actor *arg0) {
    return arg0->actorData[7] == 0xF || arg0->actorData[7] == 0x10;
}

void chquiz_setQuizState(Actor *actor, s32 state) {
    Struct_chquiz_mem *mem;

    mem = actor_getAdditionalMem(actor, 0);
    switch (state) {
        case 1:
            chquiz_switchCamera(actor, mem, 9, 0);
            func_80102424(actor, 1);
            chquiz_setCameraMode(1, 1);
            break;
        case 2:
            chquiz_startDialogue(actor, 0x1460, 0x4);
            break;
        case 3:
            chquiz_startDialogue(actor, 0x1461, 0x4);
            break;
        case 4:
            chquiz_startDialogue(actor, 0x1463, 0x4);
            func_8080100C_chquiz(actor, mem, 0);
            break;
        case 5:
            chquiz_startDialogue(actor, 0x1465, 0x4);
            func_8080100C_chquiz(actor, mem, 1);
            break;
        case 6:
            chquiz_startDialogue(actor, 0x1464, 0x4);
            func_8080100C_chquiz(actor, mem, 2);
            break;
        case 7:
            if (flag_getValue(FLAG_584_UNK)) {
                chquiz_startDialogue(actor, 0x146A, 0x46);
            } else {
                flag_setValueTrue(FLAG_584_UNK);
                chquiz_startDialogue(actor, 0x1466, 0x4);
            }
            chquiz_resetScores(mem);
            func_8080100C_chquiz(actor, mem, 3);
            func_80102424(actor, 1);
            _suquiz_setQuizState(1);
            _chintrotext_queueText(0x1A89, 0, 0, 2);
            break;
        case 8:
            if (flag_getValue(FLAG_585_UNK)) {
                chquiz_startDialogue(actor, 0x146B, 0x46);
            } else {
                flag_setValueTrue(FLAG_585_UNK);
                chquiz_startDialogue(actor, 0x1467, 0x4);
            }
            chquiz_resetScores(mem);
            func_80102424(actor, 1);
            func_8080100C_chquiz(actor, mem, 4);
            _suquiz_setQuizState(2);
            _chintrotext_queueText(0x1A89, 1, 0, 2);
            break;
        case 9:
            func_80102424(actor, 1);
            chquiz_startDialogue(actor, 0x1462, 0x4);
            func_8080100C_chquiz(actor, mem, 6);
            _suquiz_setQuizState(3);
            break;
        case 10:
            if (flag_getValue(FLAG_586_UNK)) {
                chquiz_startDialogue(actor, 0x146C, 0x46);
            } else {
                flag_setValueTrue(FLAG_586_UNK);
                chquiz_startDialogue(actor, 0x1468, 0x4);
            }
            chquiz_resetScores(mem);
            func_80102424(actor, 1);
            func_8080100C_chquiz(actor, mem, (u8)((actor->actorData[7] == 9) ? 5 : 6));
            _suquiz_setQuizState(3);
            _chintrotext_queueText(0x1A89, 2, 0, 2);
            break;
        case 11:
            if (chquiz_isPassingScore(mem)) {
                if (game_isMultiplayer()) {
                    chquiz_setQuizState(actor, 53);
                    return;
                }
                chquiz_setQuizState(actor, 26);
                return;
            }
            chquiz_freeOptions(actor);
            chquiz_getRandomQuestion(actor);
            func_80102424(actor, 1);
            switch (chquiz_getQuestionType(chquiz_getQuestionId(actor))) {
                case 0:
                    chquiz_setQuizState(actor, 13);
                    return;
                case 1:
                    func_8080100C_chquiz(actor, mem, 8);
                    chquiz_startDialogue(actor, rand_iBounded(0x14A1, 0x14A4), 0x46);
                    break;
            }
            break;
        case 13: {
            s32 timerId;

            if (actor->unk70_10 != 12) {
                timerId = 2;
            } else {
                timerId = 1;
            }
            func_8080100C_chquiz(actor, mem, 9);
            chquiz_updateOptionState(actor, 1);
            _suquiz_chooseQuestion(timerId);
            chquiz_initTimer(mem, 0, _suquiz_getTimerValue(timerId));
            event_sendToActorsOfType(0x529, 0x82, 0);
            break;
        }
        case 15: {
            s32 player;

            player = _suquiz_getSelectedPlayer();
            chquiz_updateOptionState(actor, 2);
            chquiz_setCameraTarget(actor, mem, 0.5f, 0, func_80801544_chquiz(player), 1);
            if (!_suquiz_isPlayerEligible(player)) {
                actor->actorDataf[0] = rand_fBounded(1.0f, 2.0f);
                actor->unk64_20 = FALSE;
                actor->actorDataf[1] = 1.0f;
            }
            _suquiz_chooseQuestion(3);
            chquiz_initTimer(mem, 1, _suquiz_getTimerValue(3));
            break;
        }
        case 17:
            func_80102424(actor, 2);
            soundEffect_play(15);
            func_8080100C_chquiz(actor, mem, 13);
            if (_suquiz_getQuizProgress() == 2) {
                chquiz_startDialogue(actor, rand_iBounded(0x1485, 0x148B), 0x46);
                chquiz_updateOptionState(actor, 0);
            } else {
                chquiz_startDialogue(actor, rand_iBounded(0x1479, 0x147F), 0x46);
            }
            chquiz_hideOptions(actor);
            chquiz_addScore(mem, 0x63, _suquiz_getSelectedPlayer());
            break;
        case 19:
            func_8080100C_chquiz(actor, mem, 11);
            if (_suquiz_getQuizProgress() == 2) {
                chquiz_startDialogue(actor, rand_iBounded(0x14B0, 0x14B6), 0x46);
            } else {
                chquiz_startDialogue(actor, rand_iBounded(0x14AA, 0x14B0), 0x46);
            }
            chquiz_hideOptions(actor);
            chquiz_addScore(mem, 0x67, _suquiz_getSelectedPlayer());
            break;
        case 14:
            func_8080100C_chquiz(actor, mem, 10);
            event_sendToActorsOfType(0x529, 0x85, _suquiz_getSelectedPlayer());
            _suquiz_chooseQuestion(4);
            event_sendToActorsOfType(0x529, 0x86, 0);
            chquiz_updateOptionState(actor, 3);
            chquiz_initTimer(mem, _gcnewoption_isSelectionActive(((Struct_chquiz_mem *)actor_getAdditionalMem(actor, 0))->unk94), _suquiz_getTimerValue(4));
            break;
        case 16: {
            s32 player;

            player = _suquiz_getSelectedPlayer();
            chquiz_updateOptionState(actor, 4);
            chquiz_setCameraTarget(actor, mem, 0.5f, 0, func_80801544_chquiz(player), 1);
            if (!_suquiz_isPlayerEligible(player)) {
                actor->actorDataf[0] = rand_fBounded(1.0f, 2.0f);
                actor->unk64_20 = FALSE;
                actor->actorDataf[1] = 2.0f;
            }
            _suquiz_chooseQuestion(5);
            chquiz_initTimer(mem, 1, _suquiz_getTimerValue(5));
            break;
        }
        case 18:
            func_80102424(actor, 2);
            func_8080100C_chquiz(actor, mem, 10);
            soundEffect_play(15);
            if (_suquiz_getQuizProgress() == 2) {
                chquiz_startDialogue(actor, rand_iBounded(0x14B6, 0x14BC), 0x46);
            } else {
                chquiz_startDialogue(actor, rand_iBounded(0x147F, 0x1485), 0x46);
            }
            chquiz_hideOptions(actor);
            chquiz_updateOptionState(actor, 0);
            chquiz_addScore(mem, 0x64, _suquiz_getSelectedPlayer());
            break;
        case 20:
            func_8080100C_chquiz(actor, mem, 11);
            chquiz_startDialogue(actor, rand_iBounded(0x14DA, 0x14E0), 0x46);
            chquiz_hideOptions(actor);
            chquiz_addScore(mem, 0x68, _suquiz_getSelectedPlayer());
            chquiz_updateOptionState(actor, 0);
            break;
        case 22:
            func_8080100C_chquiz(actor, mem, 12);
            if (_suquiz_getQuizProgress() == 2) {
                chquiz_startDialogue(actor, rand_iBounded(0x14BC, 0x14C2), 0x46);
            } else {
                chquiz_startDialogue(actor, rand_iBounded(0x146D, 0x1473), 0x46);
            }
            chquiz_updateOptionState(actor, 0);
            break;
        case 21:
            func_8080100C_chquiz(actor, mem, 17);
            chquiz_startDialogue(actor, rand_iBounded(0x149A, 0x14A0), 0x46);
            chquiz_updateOptionState(actor, 0);
            break;
        case 23:
            func_80102424(actor, 3);
            soundEffect_play(14);
            chquiz_hideOptions(actor);
            func_8080100C_chquiz(actor, mem, 15);
            chquiz_startDialogue(actor, rand_iBounded(0x1473, 0x1479), 0x46);
            chquiz_updateOptionState(actor, 0);
            chquiz_addScore(mem, 0x65, _suquiz_getSelectedPlayer());
            break;
        case 24:
            func_80102424(actor, 3);
            soundEffect_play(14);
            chquiz_hideOptions(actor);
            func_8080100C_chquiz(actor, mem, 16);
            chquiz_startDialogue(actor, rand_iBounded(0x14A4, 0x14AA), 0x46);
            chquiz_updateOptionState(actor, 0);
            chquiz_addScore(mem, 0x66, _suquiz_getSelectedPlayer());
            break;
        case 25:
            func_80102424(actor, 1);
            event_sendToActorsOfType(0x529, 0x84, _suquiz_getSelectedPlayer());
            event_sendToActorsOfType(0x52E, 0x8C, _suquiz_getSelectedPlayer());
            chquiz_setCameraTarget(actor, mem, 1.0f, 0, func_80801544_chquiz(_suquiz_getSelectedPlayer()), 0);
            actor->actorDataf[0] = 2.0f;
            break;
        case 26: {
            s32 textId;
            s32 losers[3];
            s32 count;

            textId = 0;
            event_sendToActorsOfType(0x529, 0x3B, 0);
            func_8080100C_chquiz(actor, mem, 18);
            if (_suquiz_getQuizProgress() == 2) {
                chquiz_setQuizState(actor, 31);
                if (chquiz_getScore(mem, 2) < 15) {
                    textId = 0x1491;
                } else {
                    chquiz_setCameraMode(1, 1);
                    textId = 0x1492;
                }
                chquiz_startDialogue(actor, textId, 0x4E);
                actor->unk6C_0 = 2;
                return;
            }
            count = chquiz_getLowestScores(mem, losers);
            if (count == 1) {
                actor->unk6C_0 = losers[0];
                switch (actor->unk6C_0) {
                    case 1:
                        if (_suquiz_getQuizProgress() == 0) {
                            textId = 0x148D;
                        } else {
                            textId = 0x1490;
                        }
                        break;
                    case 0:
                        if (_suquiz_getQuizProgress() == 0) {
                            textId = 0x148B;
                        } else {
                            textId = 0x148E;
                        }
                        break;
                    case 2:
                        if (_suquiz_getQuizProgress() == 0) {
                            textId = 0x148C;
                        } else {
                            textId = 0x148F;
                        }
                        break;
                }
            } else {
                if (_suquiz_getQuizProgress() == 0) {
                    textId = 0x14C7;
                } else {
                    textId = 0x14C8;
                }
                actor->unk6C_0 = losers[rand_iBounded(0, count)];
            }
            chquiz_startDialogue(actor, textId, 0x46);
            break;
        }
        case 27:
            func_8080100C_chquiz(actor, mem, 19);
            break;
        case 28:
            event_sendToActorsOfType(0x529, 0x87, actor->unk6C_0);
            _suquiz_setPlayerOut(actor->unk6C_0);
            break;
        case 29:
            actor->actorDataf[0] = 2.0f;
            break;
        case 30:
            func_8080100C_chquiz(actor, mem, 20);
            func_80102424(actor, 4);
            break;
        case 32:
            func_80102424(actor, 6);
            func_8080100C_chquiz(actor, mem, 25);
            break;
        case 33:
            _suquiz_setQuizState(4);
            _suquiz_free();
            event_sendToActorsOfType(0x4CD, 0x7, 0);
            chquiz_switchCamera(actor, actor_getAdditionalMem(actor, 0), 0x13, 0x10);
            actor->unk64_16 = FALSE;
            break;
        case 34:
            event_sendToActorsOfType(0x529, 0x8A, 2);
            chquiz_setCameraTarget(actor, mem, 1.5f, 0, 9, 1);
            _subaddiedialog_show(actor->marker, 0x14A0, 0xC, actor->position, 0xC);
            break;
        case 35:
            activePlayer_resetDrone();
            func_8008F8D8(1);
            activePlayer_droneToPositionAtSpeed(D_80807678_chquiz, 500.0f);
            activePlayer_setDroneCallback(func_8010D5DC, actor->marker);
            chquiz_switchCamera(actor, mem, 0x15, 0x40);
            actor->actorDataf[0] = 0.3f;
            break;
        case 36:
            chquiz_setCameraTarget(actor, mem, 2.5f, _settings_isWideScreenEnabled() ? 2 : 0, 7, 1);
            chquiz_setCameraMode(0, 1);
            break;
        case 37:
            _gcgoto_warpToMapWithStyle(0x19C, 0, 0);
            break;
        case 38:
            _suquiz_setQuizState(1);
            func_8080100C_chquiz(actor, mem, 33);
            chquiz_startDialogue(actor, 0x14CC, 0x46);
            break;
        case 39:
            _suquiz_setQuizState(2);
            func_8080100C_chquiz(actor, mem, 34);
            chquiz_startDialogue(actor, 0x14CD, 0x46);
            break;
        case 40:
            _suquiz_setQuizState(3);
            func_8080100C_chquiz(actor, mem, 35);
            chquiz_startDialogue(actor, 0x14CE, 0x46);
            break;
        case 41:
            chquiz_resetScores(mem);
            func_8080100C_chquiz(actor, mem, 3);
            chquiz_startDialogue(actor, 0x14D3, 0x46);
            break;
        case 42:
            chquiz_resetScores(mem);
            func_8080100C_chquiz(actor, mem, 3);
            chquiz_startDialogue(actor, 0x14D4, 0x46);
            break;
        case 43:
            chquiz_resetScores(mem);
            func_8080100C_chquiz(actor, mem, 3);
            chquiz_startDialogue(actor, 0x14D5, 0x46);
            break;
        case 44:
            func_8080100C_chquiz(actor, mem, 36);
            chquiz_startDialogue(actor, 0x14CF, 0x46);
            break;
        case 45:
            func_8080100C_chquiz(actor, mem, 37);
            chquiz_startDialogue(actor, 0x14D0, 0x46);
            break;
        case 46:
            func_8080100C_chquiz(actor, mem, 26);
            chquiz_startDialogue(actor, 0x1469, 0x46);
            break;
        case 47:
            func_8080100C_chquiz(actor, mem, 27);
            chquiz_startDialogue(actor, 0x14D6, 0x46);
            break;
        case 48:
            func_8080100C_chquiz(actor, mem, 28);
            chquiz_startDialogue(actor, 0x14C2, 0x46);
            break;
        case 49:
            func_8080100C_chquiz(actor, mem, 29);
            chquiz_startDialogue(actor, 0x14C3, 0x46);
            break;
        case 50:
            func_8080100C_chquiz(actor, mem, 30);
            chquiz_startDialogue(actor, 0x14C4, 0x46);
            break;
        case 51:
            func_8080100C_chquiz(actor, mem, 31);
            chquiz_startDialogue(actor, 0x14C5, 0x46);
            break;
        case 52:
            func_8080100C_chquiz(actor, mem, 27);
            chquiz_startDialogue(actor, (_gcstatusDll_getTimeLimitMinutes() == 0.0f) ? 0x14C6 : 0x14D9, 0x46);
            break;
        case 53: {
            s32 textId;
            s32 winners[4];
            s32 count;

            func_8080100C_chquiz(actor, mem, 26);
            if (_gcstatusDll_getTimeLimitMinutes() != 0.0f) {
                count = chquiz_getHighestScores(mem, winners);
                if (count == 1) {
                    actor->unk6C_0 = winners[0];
                    textId = 0x1493;
                } else {
                    textId = 0x1495;
                    actor->unk6C_0 = winners[rand_iBounded(0, count)];
                }
            } else {
                actor->unk6C_0 = chquiz_findScoreTarget(mem, _gcstatusDll_getTargetScore());
                textId = 0x1494;
            }
            func_80801758_chquiz(mem, actor->unk6C_0);
            chquiz_startDialogue(actor, textId, 0x46);
            soundEffect_play(16);
            break;
        }
        case 54:
            func_8080100C_chquiz(actor, mem, 19);
            break;
        case 55:
            event_sendToActorsOfType(0x529, 0x87, actor->unk6C_0);
            break;
    }
    actor->actorData[7] = state;
}

void chquiz_actor528_init(Actor *arg0) {
    Struct_chquiz_mem *sp1C;

    sp1C = actor_getAdditionalMem(arg0, 0);
    actor_setDrawListMask(arg0, 9);
    sp1C->unk98 = 0;
    _suquiz_initPlayerControllers();
    chquiz_resetQuestionHistory(arg0);
}

void chquiz_actor528_update(Actor *actor) {
    Struct_chquiz_mem *mem;
    s32 sp28;
    s32 sp24;

    mem = actor_getAdditionalMem(actor, 0);
    switch (actor->actorData[7]) {
        case 1:
            if (_capod_hasUcamPassedTime(0.095f)) {
                chquiz_setQuizState(actor, 2);
            }
            break;
        case 11:
            chquiz_updateScoreHud(mem);
            break;
        case 12:
            if (chquiz_isCameraSettled(actor, mem)) {
                chquiz_getQuestionNumbers(actor, &sp24, &sp28);
                _suquiz_chooseQuestion(0);
                _suquiz_setPositionRotation(mem->unk38, mem->unk44);
                _suquiz_startCutscene(sp24, sp28);
            }
            chquiz_updateScoreHud(mem);
            break;
        case 13:
            if (_suquiz_getQuizProgress() == 2 && controller_getSideButtonFrames(0, 0) && chquiz_isTimerRunning(mem)) {
                chquiz_setQuizState(actor, 0x15);
            }
            if (chquiz_updateTimer(mem)) {
                chquiz_setQuizState(actor, 0x16);
            }
            chquiz_updateScoreHud(mem);
            break;
        case 14:
            if (chquiz_updateTimer(mem)) {
                chquiz_setQuizState(actor, 0x16);
            }
            chquiz_updateScoreHud(mem);
            break;
        case 15:
        case 16:
            if (_suquiz_getQuizProgress() == 2) {
                if (controller_getSideButtonFrames(0, 0)) {
                    chquiz_setQuizState(actor, 0x15);
                }
            } else if (!_suquiz_isPlayerEligible(_suquiz_getSelectedPlayer()) && timer_reachedZero_dupe(&actor->actorDataf[0])) {
                if (!actor->unk64_20) {
                    chquiz_setCorrectOption(actor, _suquiz_getSelectedPlayer());
                    actor->unk64_20 = TRUE;
                } else if (timer_reachedZero_dupe(&actor->actorDataf[1])) {
                    chquiz_updateSelectedAnswer(actor);
                }
            }
            if (chquiz_updateTimer(mem)) {
                chquiz_setQuizState(actor, (actor->actorData[7] == 0x10) ? 0x14 : 0x13);
            }
            chquiz_updateScoreHud(mem);
            break;
        case 17:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            chquiz_updateScoreHud(mem);
            break;
        case 23:
        case 24:
            if (actor_isAnimStopped(actor)) {
                chquiz_setQuizState(actor, 0x19);
            }
            chquiz_updateScoreHud(mem);
            break;
        case 25:
            chquiz_updateScoreHud(mem);
            break;
        case 26:
            chquiz_updateScoreHud(mem);
            break;
        case 27:
            if (chquiz_isCameraSettled(actor, mem)) {
                chquiz_setQuizState(actor, 0x1C);
                chquiz_updateScoreHud(mem);
            }
            break;
        case 29:
            if (actor->unk6C_0 != 2 && timer_reachedZero_dupe(&actor->actorDataf[0])) {
                if (game_isReplayMinigame()) {
                    chquiz_setQuizState(actor, 0x2C);
                } else {
                    switch (_suquiz_getQuizProgress()) {
                        case 0:
                            chquiz_setQuizState(actor, 8);
                            break;
                        case 1:
                            chquiz_setQuizState(actor, flag_getValue(FLAG_586_UNK) ? 0xA : 9);
                            break;
                        case 2:
                            break;
                    }
                }
            }
            break;
        case 30:
            if (actor_isAnimStopped(actor)) {
                chquiz_setQuizState(actor, 0x1F);
            }
            break;
        case 35:
            if (timer_reachedZero_dupe(&actor->actorDataf[0])) {
                chquiz_startPodiumActor(2);
                actor->actorDataf[0] = 10000.0f;
            }
            break;
        case 36:
            if (chquiz_isCameraSettled(actor, mem)) {
                chquiz_setQuizState(actor, 0x25);
            }
            break;
        case 54:
            if (chquiz_isCameraSettled(actor, mem)) {
                chquiz_setQuizState(actor, 0x37);
            }
            break;
        case 55:
            break;
    }
    if (game_isMultiplayer()) {
        marker_loadModel(actor->marker);
    }
    _suquiz_update();
    chquiz_updateCamera(actor, mem);
    chquiz_updateOptions(actor);
    chquiz_updateAnimationEffects(actor);
    if (actor->unk70_3) {
        _suexpression_update(actor_getAdditionalMem(actor, 1), actor->marker, 0);
    }
}

void chquiz_actor528_free(Actor *arg0) {
    if (arg0->unk74_21) {
        chquiz_stopPod(arg0);
        chquiz_freeOptions(arg0);
        if (actor_getAdditionalMem(arg0, 1) != 0) {
            _suexpression_free(arg0, 1);
        }
        if (_suquiz_isCutsceneActive() == 0) {
            _suquiz_free();
        }
    }
}

s32 chquiz_actor528_eventHandler(Actor *actor, s32 arg1, s32 arg2) {
    Struct_chquiz_mem *mem;
    s32 textId;
    s32 i;

    mem = actor_getAdditionalMem(actor, 0);
    switch (arg1) {
        case 0x95:
            chquiz_startCamera(actor, mem);
            switch (_suquiz_getQuizState()) {
                case 5:
                    if (_suquiz_isPlayerSelected()) {
                        if (_suquiz_getSelectedPlayer() == 8) {
                            chquiz_setQuizState(actor, 21);
                            return 1;
                        }
                        event_sendToActorsOfType(0x529, 0x89, 0);
                        chquiz_initTimer(mem, 1, _suquiz_getTimerValue(1));
                        chquiz_setQuizState(actor, 15);
                        return 1;
                    }
                    chquiz_setQuizState(actor, 13);
                    _suquiz_chooseQuestion(1);
                    return 1;
                case 0:
                    if (game_isReplayMinigame()) {
                        switch (game_getStartingLevel()) {
                            case 0x74:
                                chquiz_setQuizState(actor, 38);
                                return 1;
                            case 0x75:
                                chquiz_setQuizState(actor, 39);
                                return 1;
                            case 0x76:
                                chquiz_setQuizState(actor, 40);
                                break;
                        }
                        return 1;
                    }
                    if (game_isMultiplayer()) {
                        chquiz_setQuizState(actor, 46);
                        return 1;
                    }
                    chquiz_setQuizState(actor, 1);
                    return 1;
                case 1:
                    chquiz_setQuizState(actor, 7);
                    return 1;
                case 2:
                    chquiz_setQuizState(actor, 8);
                    return 1;
                case 3:
                    chquiz_setQuizState(actor, 10);
                    break;
            }
            return 1;
        case 48:
            switch (((s16 *)&arg2)[0]) {
                case 0x148B:
                case 0x148C:
                case 0x148D:
                    return chquiz_getLowestScore(mem);
                case 0x14C6:
                    return _gcstatusDll_getTargetScore();
                case 0x14D9:
                    return _gcstatusDll_getTimeLimitMinutes();
                case 0x1493:
                    if (((s16 *)&arg2)[1] != 0) {
                        return chquiz_getScore(mem, actor->unk6C_0);
                    }
                    return _gcstatusDll_getTimeLimitMinutes();
                case 0x1494:
                    return _gcstatusDll_getTargetScore();
            }
            return 0;
        case 0x2F:
            switch (((s16 *)&arg2)[1]) {
                case 1:
                    chquiz_setQuizState(actor, 30);
                    return 1;
                case 2:
                    func_8080100C_chquiz(actor, mem, 21);
                    return 1;
                case 3:
                    func_8080100C_chquiz(actor, mem, 22);
                    return 1;
                case 4:
                    func_8080100C_chquiz(actor, mem, 23);
                    return 1;
                case 5:
                    func_8080100C_chquiz(actor, mem, 24);
                    return 1;
                case 6:
                    chquiz_setQuizState(actor, 32);
                    return 1;
                case 7:
                    event_sendToActorsOfType(0x52E, 0x8C, 1);
                    event_sendToActorsOfType(0x529, 0x8B, 0);
                    return 1;
                case 8:
                    event_sendToActorsOfType(0x52E, 0x8C, 2);
                    event_sendToActorsOfType(0x529, 0x8B, 2);
                    return 1;
                case 9:
                    event_sendToActorsOfType(0x52E, 0x8C, 1);
                    event_sendToActorsOfType(0x529, 0x8B, 1);
                    return 1;
                case 10:
                    event_sendToActorsOfType(0x52E, 0x8C, 3);
                    event_sendToActorsOfType(0x529, 0x8B, 3);
                    return 1;
                case 11:
                    event_sendToActorsOfType(0x52E, 0x8C, 4);
                    event_sendToActorsOfType(0x529, 0x8B, 4);
                    return 1;
                case 12:
                    event_sendToActorsOfType(0x52E, 0x8C, 5);
                    event_sendToActorsOfType(0x529, 0x8B, 5);
                    return 1;
                case 13:
                    event_sendToActorsOfType(0x52E, 0x8C, 6);
                    event_sendToActorsOfType(0x529, 0x8B, 6);
                    return 1;
            }
            return 0;
        case 0x2E:
            switch (((s16 *)&arg2)[0]) {
                case 0x1461:
                    chquiz_resetCamera(actor, mem);
                case 0x1460:
                case 0x1463:
                case 0x1465:
                    chquiz_setQuizState(actor, actor->actorData[7] + 1);
                    return 1;
                case 0x1464:
                    chquiz_setCameraMode(0, 1);
                    chquiz_setQuizState(actor, 7);
                    return 1;
                case 0x1466:
                case 0x146A:
                    _suquiz_startTimer();
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x1467:
                case 0x146B:
                    _suquiz_startTimer();
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x1468:
                case 0x146C:
                    _suquiz_startTimer();
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x1479:
                case 0x147A:
                case 0x147B:
                case 0x147C:
                case 0x147D:
                case 0x147E:
                    chquiz_setQuizState(actor, 14);
                    return 1;
                case 0x147F:
                case 0x1480:
                case 0x1481:
                case 0x1482:
                case 0x1483:
                case 0x1484:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x1473:
                case 0x1474:
                case 0x1475:
                case 0x1476:
                case 0x1477:
                case 0x1478:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x14A4:
                case 0x14A5:
                case 0x14A6:
                case 0x14A7:
                case 0x14A8:
                case 0x14A9:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x146D:
                case 0x146E:
                case 0x146F:
                case 0x1470:
                case 0x1471:
                case 0x1472:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x14BC:
                case 0x14BD:
                case 0x14BE:
                case 0x14BF:
                case 0x14C0:
                case 0x14C1:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x14A1:
                case 0x14A2:
                case 0x14A3:
                    chquiz_setQuizState(actor, 12);
                    return 1;
                case 0x14AA:
                case 0x14AB:
                case 0x14AC:
                case 0x14AD:
                case 0x14AE:
                case 0x14AF:
                    chquiz_setQuizState(actor, 14);
                    return 1;
                case 0x14DA:
                case 0x14DB:
                case 0x14DC:
                case 0x14DD:
                case 0x14DE:
                case 0x14DF:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x14B0:
                case 0x14B1:
                case 0x14B2:
                case 0x14B3:
                case 0x14B4:
                case 0x14B5:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x148B:
                case 0x148C:
                case 0x148D:
                case 0x148E:
                case 0x148F:
                case 0x1490:
                case 0x1491:
                    chquiz_setQuizState(actor, 27);
                    return 1;
                case 0x1462:
                    chquiz_setQuizState(actor, 10);
                    return 1;
                case 0x149A:
                case 0x149B:
                case 0x149C:
                case 0x149D:
                case 0x149E:
                case 0x149F:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x1485:
                case 0x1486:
                case 0x1487:
                case 0x1488:
                case 0x1489:
                case 0x148A:
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x14C7:
                case 0x14C8:
                    switch (actor->unk6C_0) {
                        case 0:
                            chquiz_startDialogue(actor, 0x14C9, 0x46);
                            return 1;
                        case 1:
                            chquiz_startDialogue(actor, 0x14CA, 0x46);
                            return 1;
                        case 2:
                            chquiz_startDialogue(actor, 0x14CB, 0x46);
                            break;
                    }
                    return 1;
                case 0x14C9:
                case 0x14CA:
                case 0x14CB:
                    chquiz_setQuizState(actor, 27);
                    return 1;
                case 0x14CC:
                    if (((s16 *)&arg2)[1] != 0) {
                        chquiz_setQuizState(actor, 3);
                        return 1;
                    }
                    chquiz_setQuizState(actor, 41);
                    return 1;
                case 0x14CD:
                    if (((s16 *)&arg2)[1] != 0) {
                        chquiz_startDialogue(actor, 0x14D1, 0x46);
                        return 1;
                    }
                    chquiz_setQuizState(actor, 42);
                    return 1;
                case 0x14CE:
                    if (((s16 *)&arg2)[1] != 0) {
                        chquiz_startDialogue(actor, 0x14D2, 0x46);
                        return 1;
                    }
                    chquiz_setQuizState(actor, 43);
                    return 1;
                case 0x14D1:
                    chquiz_setQuizState(actor, 42);
                    return 1;
                case 0x14D2:
                    chquiz_setQuizState(actor, 43);
                    return 1;
                case 0x14D3:
                case 0x14D4:
                case 0x14D5:
                    _suquiz_startTimer();
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x14CF:
                case 0x14D0:
                    if (((s16 *)&arg2)[1] != 0) {
                        _gcfrontend_resetAction();
                        return 1;
                    }
                    _gcfrontend_resetCurrentAction();
                    return 1;
                case 0x1469:
                    if (((s16 *)&arg2)[1] != 0) {
                        chquiz_setQuizState(actor, 47);
                        return 1;
                    }
                    chquiz_setQuizState(actor, 52);
                    return 1;
                case 0x14C2:
                case 0x14C3:
                case 0x14C4:
                case 0x14C5:
                case 0x14D6:
                    chquiz_setQuizState(actor, actor->actorData[7] + 1);
                    return 1;
                case 0x14C6:
                case 0x14D9:
                    _suquiz_startTimer();
                    chquiz_setQuizState(actor, 11);
                    return 1;
                case 0x1496:
                case 0x1497:
                case 0x1498:
                case 0x1499:
                    chquiz_setQuizState(actor, 54);
                    return 1;
                case 0x1493:
                case 0x1494:
                case 0x1495:
                    switch (actor->unk6C_0) {
                        case 3:
                            textId = 0x1498;
                            break;
                        case 4:
                            textId = 0x1497;
                            break;
                        case 5:
                            textId = 0x1496;
                            break;
                        case 6:
                            textId = 0x1499;
                            break;
                    }
                    chquiz_startDialogue(actor, textId, 0x46);
                    return 1;
                case 0x14A0:
                    chquiz_setQuizState(actor, 35);
                    return 1;
            }
            return 1;
        case 11:
            chquiz_resetCamera(actor, mem);
            if (arg2 == 0x13) {
                chquiz_setQuizState(actor, 34);
                return 4;
            }
            if (arg2 == 0x15) {
                chquiz_setQuizState(actor, 36);
            }
            return 4;
        case 32:
            chquiz_selectAnswer(actor, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x83:
            if (actor->actorData[7] == 13 || actor->actorData[7] == 14) {
                chquiz_setQuizState(actor, (actor->actorData[7] == 13) ? 15 : 16);
                return 1;
            }
            return 0;
        case 0x88:
            if (game_isReplayMinigame() && actor->unk6C_0 == 2) {
                chquiz_setQuizState(actor, 45);
                return 1;
            }
            if (game_isMultiplayer()) {
                if (actor->actorData[7] != 56) {
                    for (i = 3; i < 7; i++) {
                        jiggyscore_setPlayerScore(i - 3, chquiz_getScore(mem, i));
                    }
                    _gcfrontend_resetCurrentAction();
                    actor->actorData[7] = 56;
                    return 1;
                }
            } else {
                chquiz_setQuizState(actor, 29);
            }
            return 1;
        case 0x6C:
            if (!game_isMultiplayer() && flag_getValue(FLAG2_6B6_UNK)) {
                chquiz_setCameraTarget(actor, mem, 0.5f, 0, func_80801544_chquiz(actor->unk6C_0), 1);
            }
            return 1;
        case 31:
            actor_preDraw(actor);
            switch (D_80807524_chquiz[actor->unk70_10].animId) {
                case 0x4C2:
                case 0x4C3:
                case 0x4C4:
                    modelRender_setAppendageVisibility(3, 1);
                    return 1;
                case 0x4C5:
                case 0x4C6:
                case 0x4C7:
                    modelRender_setAppendageVisibility(3, 0);
                    break;
            }
            return 1;
        case 41:
            _suexpression_initActorData(actor, 1, 0x4D);
            return 1;
        case 42:
            _suexpression_free(actor, 1);
            return 1;
        case 50:
            character_setControlState(character_getActiveIndex(), 2);
            return 1;
    }
    return 0;
}

void chquiz_actor528_draw(Actor *arg0, GraphicsBuffers *arg1) {
    if (actor_getDrawListIndex() == 0) {
        actor_drawWithOnscreenEvent(arg0, arg1);
        return;
    }
    chquiz_drawMenu(arg0, arg1);
}

ActorData* chquiz_actor528_getActorData()
{
    return &D_80807684_chquiz;
}
