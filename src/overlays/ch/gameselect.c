#define MERGE_OWN__settings_isWideScreenEnabled
#include "ch/gameselect.h"
s32 _settings_isWideScreenEnabled();

extern s32 D_8011A3F0;

void chgameselect_setSelection(Actor*, s32);
void chgameselect_updateSelectionDescription(Actor*, s32);
void chgameselect_closeMenu(Actor*, s32);
void chgameselect_setVisible(Actor*, s32);
void chgameselect_startActorTransition(s32, s32);
s32 chgameselect_isEntryAvailable(s32);
void chgameselect_buildScoreDisplay(Actor*);
extern f32 B_80808578_chgameselect;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}GameSelectActorData;

#define GAMESELECT_DATA(arg0) ((GameSelectActorData*)(arg0->actorData))

typedef struct
{
    u8 unk0[0xD0];
} GameSelectStruct;

void func_80801658_chgameselect(s32, s32);
s32 chgameselect_isSelectable(ActorMarker*);
void chgameselect_moveSelection(Actor*, s32);
void chgameselect_selectItem(Actor*, s32);
s32 chgameselect_moveTowardTarget(Actor*, u8*);
void chgameselect_loadSave();
void chgameselect_setState(Actor*, s32);
void chgameselect_selectMarkerItem();
void chgameselect_writeSave();
void chgameselect_playCancelSound();
s32 chgameselect_findDisconnectedController();


void chgameselect_setOptionOff(OptionState *arg0, u32 arg1, s32 arg2);
void chgameselect_setOptionOn(OptionState *arg0, u32 arg1, s32 arg2);

extern u32 _gcfrontend_applyAction;

extern u32 _gcfrontend_startEntryAction;

extern u32 jiggyscore_finishSelection;

typedef struct { u8 pad[0x64]; u32 hi : 11; u32 b : 1; u32 lo : 20; } BF_w64_20;

s32 _glglobalsettings_setWidescreen(s32);
                /* extern */
s32 _glglobalsettings_setSpeakerMode(s32);

s32 jiggyscore_setCollected(s32);
                                 /* extern */
void jiggyscore_clearCollected();

extern s32 B_80808570_chgameselect;
extern s32 jiggyscore_getPlayerScore;

void* actor_getAdditionalMem(Actor*, u32);
extern s32 B_80808588_chgameselect;
extern s32 jiggyscore_getPlayerTotalScore;

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    u8 pad34[0x8];
    s32 unk3C;
} Struct_ch_gameselect_arg0;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chgameselect_80807DB2;

typedef struct {
    f32 pos[3];
} Struct_chgameselect_11B4_vec;

typedef struct {
    Struct_chgameselect_11B4_vec unk0[8];
    Struct_chgameselect_11B4_vec unk60[8];
    u8 unkC0[8];
    f32 unkC8[3];
    f32 unkD4;
} Struct_chgameselect_11B4;

typedef struct {
    s32 unk0[4];
    void *unk10[4];
    void *unk20;
    s16 unk24;
    s16 unk26;
} Struct_chgameselect_6C54;

// Row of an option list
typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    s8 unk3;
    s16 unk4;
} GameSelectOption;

typedef struct {
    s32 unk0;
    void (*unk4)(void);
} Struct_chgameselect_80808370;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct_chgameselect_808083E8;

typedef struct {
    u8 unk0; // option count
    u8 unk1;
    u8 unk2;
    s8 unk3;
    s16 unk4;
    s16 unk6;
    u8 *unk8;
} Struct_chgameselect_80808424;

typedef struct {
    u8 unk0[4];
    f32 unk4[4];
} Struct_chgameselect_569C;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chgameselect_2A0C;

// Handlers for one state of the save game panels
typedef struct {
    s32 (*unk0)(Actor *);
    void (*unk4)(Actor *);
    s32 (*unk8)(Actor *, s32, s32 *);
    void (*unkC)(Actor *, OptionState *, s32, s32);
    s32 (*unk10)(Actor *, OptionState *, s32);
    s32 (*unk14)(Actor *, OptionState *, s32);
    s32 (*unk18)(Actor *, OptionState *, s32);
    s32 (*unk1C)(Actor *, OptionState *, s32);
    void (*unk20)(Actor *, OptionState *, s32, s32);
    void (*unk24)(Actor *, OptionState *, s32, s32);
    void (*unk28)(Actor *, s32 *);
    void (*unk2C)(void);
    s32 (*unk30)(Actor *, OptionState *, s32);
} Struct_chgameselect_80807DD0;

extern s16 B_80808550_chgameselect[];
extern char *B_80808558_chgameselect[];
extern s32 B_80808560_chgameselect[];
extern s16 B_80808590_chgameselect[];

void ml_vec3f_lerpAngles(f32 *, f32 *, f32 *, f32);
void modelRender_setModelVariant(u8);
void _gczoombox_entrypoint_9();
void _gczoombox_requestTextScroll();
void _gczoombox_entrypoint_16();
void _gczoombox_cancelTextStopRequest();

void chgameselect_setSaveSlot();
void chgameselect_clearSaveSlot();
void chgameselect_setTitle(ActorMarker *arg0, u32 arg1, s32 arg2);
void chgameselect_setColor(ActorMarker *arg0, s32 arg1);
void chgameselect_drawModel(Actor *arg0, ModelBin *arg1);
s32 chgameselect_getSaveSummary(s32 arg0, s32 *arg1, s32 *arg2);
void chgameselect_formatText(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4);
void chgameselect_openZoomBox(Actor* arg0);
void chgameselect_handleOptionInput(Actor *arg0, OptionState *arg1, s32 arg2, s32 arg3);
void chgameselect_handleOptionAction(Actor *arg0, OptionState *arg1, s32 arg2, s32 arg3);
void chgameselect_setOptionEnabled(OptionState *arg0, s32 arg1, s32 arg2);
void chgameselect_setOptionValueAndText(OptionState *arg0, s32 arg1, s32 arg2);
s32 chgameselect_getSetting(s32 arg0);
void chgameselect_buildSaveOptions(Actor *arg0, s32 arg1);
void chgameselect_buildSaveList(Actor *arg0, s32 arg1);
void chgameselect_startFrontendEvent(Actor *arg0);
void chgameselect_initStatusOptions(Actor *arg0);
void chgameselect_setStatusMask(s32 arg0);
s32 chgameselect_getAvailableStatusMask(void);
void chgameselect_resetStatus();
s32 chgameselect_getSelectedStatus(void);
void chgameselect_buildModeList(s32 arg0,s32 arg1);
void chgameselect_buildFrontendOptions(Struct_ch_gameselect_arg0 *arg0, s32 arg1);
void chgameselect_buildFrontendEntries(Struct_ch_gameselect_arg0 *arg0);
void chgameselect_resetFrontendEntries(s32 arg0);
void chgameselect_updateFrontendStatus(Actor *arg0, s32 arg1);
void chgameselect_buildModeOptions(Actor *arg0, s32 arg1, s32 arg2);
void chgameselect_setStatusValue(s32 arg0, s32 arg1);
void chgameselect_setStatusValues(s32 arg0, s32 arg1);
void chgameselect_buildScoreText(Actor *arg0);
void chgameselect_startScoreOptions(Actor *arg0);
void chgameselect_startScoreMenu(Struct_ch_gameselect_arg0 *arg0);
s32 chgameselect_getStatusValue(Struct_ch_gameselect_arg0 *arg0, s32 arg1);
void chgameselect_updateStatusValue(Actor *arg0, s32 arg1, s32 arg2);
void chgameselect_setControllerOption(OptionState *arg0, s32 arg1, s32 arg2);
void chgameselect_setScoreOption(OptionState *arg0, s32 arg1, s32 arg2, s32 arg3);
s32 chgameselect_getStatusMaxIndex();
void chgameselect_setRangeOption(OptionState *arg0, s32 arg1, s32 arg2);
void chgameselect_moveScoreOption(s32 arg0, s32 arg1, s32 arg2);
s32 chgameselect_countFrontendEntries(void);
s32 chgameselect_getStatusMaskLimit(void);
void chgameselect_setActorTransform(Actor *arg0, s32 arg1, s32 arg2);

typedef struct {
    u16 unk0;
    s16 unk2;
} Struct_chgameselect_808080A8;

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chgameselect_79D0;

typedef struct {
    f32 duration;
    s16 animId;
    s16 unk6;
} Struct_chgameselect_Anim;

s32 chgameselect_confirmChoice(Actor *arg0);
s32 chgameselect_cancelChoice(void *arg0);
void chgameselect_updateChoice(Struct_ch_gameselect_arg0 *arg0);
s32 chgameselect_updateSaveSelection(Actor *arg0, s32 arg1, s32 *arg2);
void chgameselect_resetChoice(Actor *arg0, s32 arg1);
s32 chgameselect_backChoice(void *arg0);
void chgameselect_clearChoice(Struct_ch_gameselect_arg0 *arg0);
s32 chgameselect_updateLoadSelection(Struct_ch_gameselect_arg0 *arg0, s32 arg1, s32 *arg2);
void chgameselect_resetChoiceState(Actor *arg0, s32 arg1);
s32 chgameselect_selectStatus(Actor *arg0);
void func_80804F14_chgameselect(ActorMarker **arg0);
void chgameselect_buildStatusOptions(Actor *arg0, OptionState *arg1);
s32 chgameselect_selectStatusOption(Actor *arg0, OptionState *arg1, s32 arg2);
void chgameselect_updateStatusInput(Struct_ch_gameselect_arg0 *arg0, OptionState *arg1, s32 arg2);
void chgameselect_handleSelectionEvent(Actor *arg0, OptionState *arg1, s32 arg2);
void chgameselect_updateSelectionState(Actor *arg0, s32 arg1, s32 arg2);
void chgameselect_updateStatusOptionInput(Actor *arg0, OptionState *arg1);
void chgameselect_updateCollectedScore(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void chgameselect_resetScoreDisplay(Struct_ch_gameselect_arg0 *arg0, s32 arg1);
void chgameselect_nextRangeOption(Actor *arg0, OptionState *arg1, s32 arg2);
void chgameselect_previousRangeOption(Actor *arg0, OptionState *arg1, s32 arg2);
s32 chgameselect_startScoreEntry(Actor *arg0);
void chgameselect_closeSettings(Struct_ch_gameselect_arg0 *arg0);
void chgameselect_initSettings(Actor *arg0, OptionState *arg1);
s32 chgameselect_updateSettingSelection(Struct_ch_gameselect_arg0 *arg0, s32 arg1, s32 arg2);
void chgameselect_setSetting(Actor *arg0, OptionState *arg1, s32 arg2);
void chgameselect_resetSettings(Struct_ch_gameselect_arg0 *arg0, s32 *arg1);
void chgameselect_nextOption(Actor *arg0, OptionState *arg1, s32 arg2);
void chgameselect_previousOption(Actor *arg0, OptionState *arg1, s32 arg2);
s32 chgameselect_startSettings(Struct_ch_gameselect_arg0 *arg0);
void chgameselect_resetSettingsInput(Actor* arg0);
void chgameselect_selectSaveEntry(s32 arg0, s32 arg1, s32 arg2);
void chgameselect_confirmSaveEntry(Actor *arg0, s32 arg1, s32 arg2);
void chgameselect_actor4A7_update(Actor* arg0);
void chgameselect_actor4A7_free(Actor* arg0);
void chgameselect_actor4A7_init(Actor* arg0);
s32 chgameselect_actor4A7_eventHandler(Actor* arg0, s32 arg1, s32 arg2);
void chgameselect_actor4AB_update(Actor* arg0);
void chgameselect_actor4AB_draw(Actor *this, GraphicsBuffers *arg1);
void chgameselect_actor4AB_init(Actor *arg0);
s32 chgameselect_actor4AB_eventHandler(Actor *this, s32 event, s32 index);
void chgameselect_actor4A8_update(Actor *actor);
s32 chgameselect_actor4A8_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chgameselect_actor4A9_update(Actor *arg0);
void chgameselect_drawZoombox(Actor* arg0);
void chgameselect_actor4A9_free(Actor *arg0);
void chgameselect_actor4A9_init(Struct_ch_gameselect_arg0 *arg0);
s32 chgameselect_updateSelectionEvent(Actor *arg0, s32 arg1, s32 arg2);
void chgameselect_actor4AA_update(Struct_ch_gameselect_arg0 *arg0);
void chgameselect_actor4AA_free(Actor *arg0);
void chgameselect_actor4AA_init(Struct_ch_gameselect_arg0 *arg0);
void chgameselect_actor4AC_update(Actor *arg0);
void chgameselect_actor4AC_draw(Actor *arg0, GraphicsBuffers *arg1);
void chgameselect_actor4AC_free(Actor *arg0);
void chgameselect_actor4AC_init(s32 arg0);
s32 chgameselect_actor4AC_eventHandler(Actor *arg0, s32 arg1, Struct_chgameselect_2A0C arg2);
void chgameselect_initSaveStatus(void);
void chgameselect_initLoadStatus(void);
void func_80803A88_chgameselect(void);
void chgameselect_updateWinnerStatus(void);
void chgameselect_resetSlotStates(void);
void chgameselect_actor4B6_update(Actor *arg0);
void chgameselect_actor4B6_draw(Actor *arg0, GraphicsBuffers *arg1);
void chgameselect_actor4B6_free(Actor *arg0);
void chgameselect_actor4B6_init(Actor *actor);
s32 chgameselect_actor4B6_eventHandler(Actor *arg0, s32 arg1, s32 arg2);
void chgameselect_actor4B9_update(Actor *arg0);
void chgameselect_actor4B9_free(s32 arg0);
void chgameselect_actor4B9_init(Actor* arg0);
s32 chgameselect_actor4B9_eventHandler(ActorMarker *arg0, s32 arg1, Struct_chgameselect_79D0 arg2);

Struct_chgameselect_80807DB2 D_80807DB0_chgameselect[8] = {
    { 0x18DE, 2 },
    { 0x18DE, 2 },
    { 0x18DE, 2 },
    { 0x18DF, 3 },
    { 0x18E0, 4 },
    { 0x18E1, 5 },
    { 0x18E2, 6 },
    { 0x18E3, 7 },
};

Struct_chgameselect_80807DD0 D_80807DD0_chgameselect[10] = {
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { chgameselect_confirmChoice, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { chgameselect_cancelChoice, chgameselect_updateChoice, chgameselect_updateSaveSelection, NULL, NULL, NULL, NULL, NULL, NULL, NULL, chgameselect_resetChoice, NULL, NULL },
    { chgameselect_backChoice, chgameselect_clearChoice, chgameselect_updateLoadSelection, NULL, NULL, NULL, NULL, NULL, NULL, NULL, chgameselect_resetChoiceState, NULL, NULL },
    { chgameselect_selectStatus, func_80804F14_chgameselect, NULL, chgameselect_buildStatusOptions, chgameselect_selectStatusOption, chgameselect_updateStatusInput, chgameselect_handleSelectionEvent, chgameselect_updateSelectionState, chgameselect_updateStatusOptionInput, chgameselect_updateCollectedScore, chgameselect_resetScoreDisplay, chgameselect_nextRangeOption, chgameselect_previousRangeOption },
    { chgameselect_startScoreEntry, chgameselect_closeSettings, NULL, chgameselect_initSettings, chgameselect_updateSettingSelection, chgameselect_setSetting, NULL, NULL, NULL, NULL, chgameselect_resetSettings, chgameselect_nextOption, chgameselect_previousOption },
    { chgameselect_startSettings, chgameselect_resetSettingsInput, NULL, NULL, NULL, NULL, chgameselect_selectSaveEntry, chgameselect_confirmSaveEntry, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
    { NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL },
};

ActorData D_80807FD8_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4A7,
    /*0x4*/ 0,
    /*0x6*/ 9,
    /*0x8*/ NULL,
    /*0xC*/ chgameselect_actor4A7_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0,
    /*0x28*/ chgameselect_actor4A7_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgameselect_actor4A7_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2402,
    /*0x40*/ chgameselect_actor4A7_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chgameselect_Anim D_80808020_chgameselect[3] = {
    { 0.0f, 0, 0 },
    { 1.0f, 0x3D0, 9 },
    { 2.6f, 0x3D4, 74 },
};

ActorData D_80808038_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4AB,
    /*0x4*/ 0x862,
    /*0x6*/ 1,
    /*0x8*/ D_80808020_chgameselect,
    /*0xC*/ chgameselect_actor4AB_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chgameselect_actor4AB_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x444,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0xD8,
    /*0x32*/ 0,
    /*0x34*/ chgameselect_actor4AB_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8080,
    /*0x3E*/ 0x12,
    /*0x40*/ chgameselect_actor4AB_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chgameselect_Anim D_80808080_chgameselect[5] = {
    { 0.0f, 0, 0 },
    { 0.0f, 0x35B, 68 },
    { 0.0f, 0, 0 },
    { 3.75f, 0x35B, 9 },
    { 3.75f, 0x35B, 10 },
};

Struct_chgameselect_808080A8 D_808080A8_chgameselect[8] = {
    { 0x80C, 8 },
    { 0x80D, 9 },
    { 0x80E, 10 },
    { 0x80F, 2 },
    { 0x813, 3 },
    { 0x812, 4 },
    { 0x811, 5 },
    { 0x810, 6 },
};

ActorData D_808080C8_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4A8,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ D_80808080_chgameselect,
    /*0xC*/ chgameselect_actor4A8_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ actor_drawWithOnscreenEvent,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x424,
    /*0x28*/ NULL,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ NULL,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8080,
    /*0x3E*/ 0x2002,
    /*0x40*/ chgameselect_actor4A8_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

f32 D_80808110_chgameselect[8][11] = {
    { 0.51f, 0.6f, 0.67f, 0.72f, 0.77f, 0.79f, 0.83f, 0.87f, -1.0f, -1.0f, -1.0f },
    { 0.08f, 0.14f, 0.23f, 0.28f, 0.325f, 0.36f, 0.39f, 0.43f, -1.0f, -1.0f, -1.0f },
    { 0.31f, 0.38f, 0.44f, 0.5f, 0.55f, 0.58f, 0.62f, 0.66f, -1.0f, -1.0f, -1.0f },
    { 0.14f, 0.22f, 0.315f, 0.38f, 0.46f, 0.52f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f },
    { 0.18f, 0.57f, 0.73f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f, -1.0f },
    { 0.26f, 0.312f, 0.363f, 0.42f, 0.484f, 0.535f, 0.59f, 0.65f, 0.66f, -1.0f, -1.0f },
    { 0.28f, 0.37f, 0.46f, 0.52f, 0.62f, 0.66f, 0.85f, -1.0f, -1.0f, -1.0f, -1.0f },
    { 0.19f, 0.21f, 0.23f, 0.255f, 0.28f, 0.3f, 0.41f, 0.45f, 0.61f, 0.65f, -1.0f },
};

u16 D_80808270_chgameselect[8] = { 0x0411, 0x0411, 0x0411, 0x0564, 0x0627, 0x0564, 0x0564, 0x0564 };
u8 D_80808280_chgameselect[8] = { 9, 9, 9, 18, 20, 18, 18, 18 };
f32 D_80808288_chgameselect[4] = { 0.08f, 0.47f, 0.64f, -1.0f };

ActorData D_80808298_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4A9,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chgameselect_actor4A9_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chgameselect_drawZoombox,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x404,
    /*0x28*/ chgameselect_actor4A9_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgameselect_actor4A9_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chgameselect_updateSelectionEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_808082E0_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4AA,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chgameselect_actor4AA_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chgameselect_drawZoombox,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x404,
    /*0x28*/ chgameselect_actor4AA_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgameselect_actor4AA_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chgameselect_updateSelectionEvent,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData D_80808328_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4AC,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chgameselect_actor4AC_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chgameselect_actor4AC_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x404,
    /*0x28*/ chgameselect_actor4AC_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgameselect_actor4AC_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chgameselect_actor4AC_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

Struct_chgameselect_80808370 D_80808370_chgameselect[6] = {
    { 64, chgameselect_initSaveStatus },
    { 66, chgameselect_initSaveStatus },
    { 72, chgameselect_initSaveStatus },
    { 70, chgameselect_initLoadStatus },
    { 76, chgameselect_initLoadStatus },
    { 77, func_80803A88_chgameselect },
};

Struct_chgameselect_80808370 D_808083A0_chgameselect[5] = {
    { 64, chgameselect_updateWinnerStatus },
    { 66, chgameselect_updateWinnerStatus },
    { 72, chgameselect_updateWinnerStatus },
    { 70, chgameselect_resetSlotStates },
    { 76, chgameselect_resetSlotStates },
};

u32 D_808083C8_chgameselect[2] = { 0x000000FF, 0x00FF0000 };
u32 D_808083D0_chgameselect[2] = { 0x00FF00FF, 0x00FF0000 };
u32 D_808083D8_chgameselect[2] = { 0x00FF00FF, 0x00000000 };
s16 D_808083E0_chgameselect[4] = { 175, 71, 163, 0 };

Struct_chgameselect_808083E8 D_808083E8_chgameselect[3] = {
    { 0x18E5, 0, 65 },
    { 0x18E6, 1, 66 },
    { 0x18E8, 2, 34 },
};

u8 D_808083FC_chgameselect[4] = { 16, 111, 34, 0 };
s32 D_80808400_chgameselect[1] = { 0x0C0D1000 };
u8 D_80808404_chgameselect[4] = { 12, 159, 111, 5 };
s32 D_80808408_chgameselect[1] = { 0x366B46AC };
u8 D_8080840C_chgameselect[8] = { 13, 126, 64, 162, 203, 0, 0, 0 };
s32 D_80808414_chgameselect[2] = { 0x05060708, 0x09000000 };
u8 D_8080841C_chgameselect[8] = { 12, 16, 19, 111, 34, 0, 0, 0 };

Struct_chgameselect_80808424 D_80808424_chgameselect[12] = {
    { 0, 0, 0, 0, 0, 0, NULL },
    { 3, 15, 3, -1, 0x18E1, 0, D_80808400_chgameselect },
    { 0, 0, 0, 0, 0, 0, NULL },
    { 0, 0, 0, 0, 0, 0, NULL },
    { 0, 0, 0, 0, 0, 0, NULL },
    { 4, 20, 8, -1, 0x18F5, 0, D_80808408_chgameselect },
    { 0, 0, 0, 0, 0, 0, NULL },
    { 5, 0, 10, 10, 0x18F1, 0x18F1, D_80808414_chgameselect },
    { 0, 0, 0, 0, 0, 0, NULL },
    { 0, 0, 0, 0, 0, 0, NULL },
    { 4, 0, 8, -1, 0x18F5, 0, D_80808408_chgameselect },
    { 4, 10, 8, -1, 0x18F5, 0, D_80808408_chgameselect },
};

ActorData D_808084B4_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4B6,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chgameselect_actor4B6_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ chgameselect_actor4B6_draw,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0x2,
    /*0x26*/ 0x404,
    /*0x28*/ chgameselect_actor4B6_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0x28,
    /*0x32*/ 0,
    /*0x34*/ chgameselect_actor4B6_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chgameselect_actor4B6_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 D_808084FC_chgameselect[4] = { 255, 255, 255, 0 };

ActorData D_80808504_chgameselect = {
    /*0x0*/ 0x158,
    /*0x2*/ 0x4B9,
    /*0x4*/ 0,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chgameselect_actor4B9_update,
    /*0x10*/ func_80102EC0,
    /*0x14*/ func_8010A730,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x4,
    /*0x28*/ chgameselect_actor4B9_free,
    /*0x2C*/ NULL,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chgameselect_actor4B9_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2002,
    /*0x40*/ chgameselect_actor4B9_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

ActorData* chgameselect_actor4A7_getActorData(void)
{
    return &D_80807FD8_chgameselect;
}

void chgameselect_actor4A7_init(Actor* arg0) {
    s32 temp_s0;
    u32 var_s0;

    controller_setChannels(4);
    temp_s0 = game_isReplayMinigame();
    _gcfrontend_completeCategoryEntries();
    if (jiggyscore_isSelectionFinished() != 0)
    {
        arg0->unk79_4 = 5;
        arg0->unk6C_0 = 5;
    }
    else if (temp_s0 != 0)
    {
        arg0->unk79_4 = 7;
        arg0->unk6C_0 = 7;
        jiggyscore_resetSelection();
    }
    else
    {
        arg0->unk79_4 = 0;
        arg0->unk6C_0 = 1;
        jiggyscore_resetSelection();
    }
    chgameselect_loadSave();
    func_80108B04(arg0, 0x4ABU);
    var_s0 = 0;
    do {
        func_80108B04(arg0, var_s0);
        var_s0 += 1;
    } while (var_s0 != 8);
    func_80108B04(arg0, 0x4AAU);
    func_80108B04(arg0, 0x4A9U);
    func_80108B04(arg0, 0x4ACU);
    func_80108B04(arg0, 0x4B9U);
    arg0->actorData[7] = 0;
    arg0->unk58 = 0.1f;
    //I didn't want to mess with the actor data until I saw this happening multiple times
    *(f32**)&arg0->unk50 = (f32*)heap_alloc(0x100);
}

void chgameselect_actor4A7_update(Actor* arg0)
{
    s32 sp1C;

    switch (arg0->unk70_10)
    {
    case 1:
        sp1C = chgameselect_findDisconnectedController();
        if (sp1C != 0)
        {
            if (_gcstatusDll_getConfiguredPlayerCount() != sp1C)
            {
                _gcstatusDll_setConfiguredPlayerCount(sp1C);
                return;
            }
        }
        return;
    case 9:
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            if (D_8011A3F0 != 0)
            {
                chgameselect_playCancelSound();
            }
            chgameselect_selectMarkerItem(arg0->actorData[4], arg0->unk79_4, arg0);
            chgameselect_setState(arg0, arg0->unk6C_0);
        }
        break;
    }
}

s32 chgameselect_actor4A7_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        chgameselect_startActorTransition(0, 0);
        break;

    case 0x3D:
    {
        if (arg2 >= 9)
        {
            temp_v0 = func_80108528(arg2, &B_80808578_chgameselect, 0, &arg0);
            temp_v0->unk79_4 = arg0->unk79_4;
            switch (arg2)
            {
            default:
                arg0->unk3C = temp_v0->marker;
                break;
            case 0x4AB:
                arg0->actorData[4] = (u32)temp_v0->marker;
                temp_v0->scale = arg0->scale;
                break;
            case 0x4AA:
                arg0->actorData[5] = (u32)temp_v0->marker;
                break;
            case 0x4A9:
                arg0->actorData[3] = (u32)temp_v0->marker;
                temp_v0->unk64_20 = 1;
                break;
            case 0x4AC:
                arg0->actorData[6] = (u32)temp_v0->marker;
                break;
            case 0x1E8:
                arg0->actorData[7] = (u32)temp_v0->marker;
                break;
            }
        }
        else
        {
            temp_v0 = func_80108528(0x4A8, &B_80808578_chgameselect, 0, &arg0);
            temp_v0->unk79_4 = arg2;
            chgameselect_setVisible(temp_v0, chgameselect_isEntryAvailable(arg2));
        }
        temp_v0->unk3C = arg0->marker;
        break;
    }
    case 0xA:
        chgameselect_setSelection(arg0, arg2);
        break;
    case 0x7:
        chgameselect_updateSelectionDescription(arg0, arg2);
        break;
    case 0x8:
        chgameselect_closeMenu(arg0, arg2);
        break;
    case 0x23:
    {
        if ((arg0->unk70_10) == 5)
        {
            chgameselect_buildScoreDisplay(arg0);
        }
        break;
    }
    default:
        return 0;
    }

    return 1;
}

void chgameselect_actor4A7_free(Actor* arg0) {
    s32 temp_a0;

    chgameselect_writeSave();
    temp_a0 = *(f32**)&arg0->unk50;
    if (temp_a0 != 0)
    {
        heap_free(temp_a0);
    }
}

s32 chgameselect_isEntryEnabled(s32);
void chgameselect_startSelection(ActorMarker *, s32);
void chgameselect_setDescription(ActorMarker *, u32);
void func_80802780_chgameselect(ActorMarker *, s32);
void chgameselect_sendSelectionEvent(s32, s32);

void chgameselect_setState(Actor *arg0, s32 arg1) {
    s32 sp24;

    sp24 = -1;
    if (arg1 != arg0->unk70_10) {
        if (D_80807DD0_chgameselect[arg0->unk70_10].unk4 != NULL) {
            D_80807DD0_chgameselect[arg0->unk70_10].unk4(arg0);
        }
        func_80101FDC(arg0, arg1);
        arg0->actorData[0] = 0;
        arg0->actorData[2] = -1; ((s32 *)arg0->actorData)[1] = -1;
        if (D_80807DD0_chgameselect[arg0->unk70_10].unk0 != NULL) {
            sp24 = D_80807DD0_chgameselect[arg0->unk70_10].unk0(arg0);
        }
        switch (arg0->unk70_10) {
        case 8:
            func_80802780_chgameselect((ActorMarker *)arg0->actorData[3], 0);
            chgameselect_sendSelectionEvent(arg0->unk79_4, 1);
            func_80801658_chgameselect(arg0->actorData[4], 1);
            chgameselect_startSelection((ActorMarker *)arg0->actorData[4], 0);
            break;
        case 1:
            sp24 = chgameselect_isEntryEnabled(arg0->unk79_4);
            chgameselect_startActorTransition(0, 1);
            break;
        }
        if (sp24 != -1) {
            chgameselect_setDescription((ActorMarker *)arg0->actorData[5], sp24);
        }
    }
}

void func_80101FDC(Actor *, u32);
u32 *actor_resizeAdditionalMem(Actor *, u32, u32);

void chgameselect_setSelection(Actor *arg0, s32 arg1) {
    s32 state;

    arg0->unk79_4 = arg1;
    state = arg0->unk70_10;
    if (state == 1 || state == 9) {
        switch (arg0->unk79_4) {
            case 0:
            case 1:
            case 2:
                chgameselect_setSaveSlot(arg0->unk79_4);
                break;
            default:
                chgameselect_clearSaveSlot(arg0->unk79_4);
                break;
        }
        chgameselect_setTitle(arg0->actorData[5], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 0);
        chgameselect_setDescription(arg0->actorData[5], chgameselect_isEntryEnabled(arg0->unk79_4));
    }
}

s32 chgameselect_isSaveAvailable();
s32 chgameselect_hasAnySave();
void chgameselect_playConfirmSound();

void chgameselect_updateSelectionDescription(Actor *arg0, s32 arg1) {
    s32 sp2C;
    s32 sp28;

    sp2C = -1;
    sp28 = 0;
    if (D_80807DD0_chgameselect[arg0->unk70_10].unk8 != NULL) {
        sp28 = D_80807DD0_chgameselect[arg0->unk70_10].unk8(arg0, arg1, &sp2C);
    }
    if (arg0->unk70_10 == 1) {
        switch (arg1) {
            case 3:
                if (!chgameselect_hasAnySave()) {
                    sp2C = 5;
                } else if (chgameselect_isSaveAvailable(0) && chgameselect_isSaveAvailable(1) && chgameselect_isSaveAvailable(2)) {
                    sp2C = 7;
                }
                break;
            case 4:
                if (!chgameselect_hasAnySave()) {
                    sp2C = 4;
                }
                break;
            case 5:
                if (!chgameselect_isEntryAvailable(arg1)) {
                    sp2C = 0;
                } else if (chgameselect_findDisconnectedController() < 2) {
                    sp2C = 0x23;
                }
                break;
            case 7:
                if (!chgameselect_isEntryAvailable(arg1)) {
                    sp2C = 0;
                }
                break;
        }
        if (sp2C != -1) {
            sp28 = 1;
        } else {
            chgameselect_setState(arg0, D_80807DB0_chgameselect[arg0->unk79_4].unk2);
        }
    }
    if (sp28) {
        chgameselect_playConfirmSound();
    }
    if (sp2C != -1) {
        chgameselect_setDescription(arg0->actorData[5], sp2C);
    }
}

void chgameselect_closeMenu(Actor *arg0, s32 arg1) {
    switch (arg0->unk70_10) {
        case 1:
            chgameselect_startActorTransition(0, 3);
            break;
        case 3:
        case 4:
        default:
            chgameselect_setState(arg0, 1);
            break;
        case 2:
        case 5:
        case 6:
        case 7:
        case 8:
        case 9:
            break;
    }
}

void chgameselect_updateOptionDescription(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 (*fn)(Actor *, OptionState *, s32);
    s32 textIndex;

    textIndex = -1;
    fn = D_80807DD0_chgameselect[arg0->unk70_10].unk10;
    if (fn != NULL) {
        textIndex = fn(arg0, arg1, arg2);
    }
    if (textIndex != -1) {
        chgameselect_setDescription(arg0->actorData[5], textIndex);
    }
}

void func_80800944_chgameselect(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 textIndex = -1;

    if (D_80807DD0_chgameselect[arg0->unk70_10].unk14 != NULL) {
        D_80807DD0_chgameselect[arg0->unk70_10].unk14(arg0, arg1, arg2);
    }
    if (textIndex != -1) {
        chgameselect_setDescription(arg0->actorData[5], textIndex);
    }
}

void func_80800998_chgameselect(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 textIndex = -1;

    if (D_80807DD0_chgameselect[arg0->unk70_10].unk18 != NULL) {
        D_80807DD0_chgameselect[arg0->unk70_10].unk18(arg0, arg1, arg2);
    }
    if (textIndex != -1) {
        chgameselect_setDescription(arg0->actorData[5], textIndex);
    }
}

void chgameselect_confirmSelection(Actor *arg0) {
    void (*fn)();

    fn = D_80807DD0_chgameselect[arg0->unk70_10].unk1C;
    if (fn != NULL) {
        fn();
    } else {
        chgameselect_setState(arg0, 1);
    }
}

void func_80800A4C_chgameselect(Actor* arg0)
{
    void (*temp_v0)();

    temp_v0 = D_80807DD0_chgameselect[arg0->unk70_10].unk2C;
    if (temp_v0 != NULL)
    {
        temp_v0();
    }
}

void func_80800A9C_chgameselect(Actor *arg0) {
    void (*fn)();

    fn = D_80807DD0_chgameselect[arg0->unk70_10].unk30;
    if (fn != NULL) {
        fn();
    }
}

void chgameselect_dispatchOptionEvent(ActorMarker *arg0, OptionState *arg1, s32 arg2, s32 arg3) {
    Actor *temp_a0;

    temp_a0 = actorList_getFromMarker(arg0);
    switch (arg3) {
        case 0:
            D_80807DD0_chgameselect[temp_a0->unk70_10].unkC(temp_a0, arg1, arg2, arg3);
            break;
        case 3:
            func_80800998_chgameselect(temp_a0, arg1, arg2);
            break;
        case 2:
            chgameselect_confirmSelection(temp_a0);
            break;
        case 4:
            chgameselect_updateOptionDescription(temp_a0, arg1, arg2);
            break;
        case 5:
            func_80800944_chgameselect(temp_a0, arg1, arg2);
            break;
        case 6:
            func_80800A9C_chgameselect(temp_a0);
            break;
        case 7:
            func_80800A4C_chgameselect(temp_a0);
            break;
        case 0xFF:
            D_80807DD0_chgameselect[temp_a0->unk70_10].unk20(temp_a0, arg1, arg2, arg3);
            break;
        case 0xFC:
        case 0xFD:
        case 0xFE:
            D_80807DD0_chgameselect[temp_a0->unk70_10].unk24(temp_a0, arg1, arg2, arg3);
            break;
    }
}

void chgameselect_updateMarkerDescription(ActorMarker *arg0) {
    s32 textIndex;
    Actor *actor;

    textIndex = -1;
    actor = actorList_getFromMarker(arg0);
    if (D_80807DD0_chgameselect[actor->unk70_10].unk28 != NULL) {
        D_80807DD0_chgameselect[actor->unk70_10].unk28(actor, &textIndex);
    }
    if (textIndex != -1) {
        chgameselect_setDescription(actor->actorData[5], textIndex);
    }
}

s32 chgameselect_isSelectable(ActorMarker *arg0) {
    return ((u32) (*(u16 *)((s8 *)(actorList_getFromMarker(arg0)) + 0x72)) >> 0xA) != 9;
}

ActorData* chgameselect_actor4AB_getActorData()
{
    return &D_80808038_chgameselect;
}

void chgameselect_actor4AB_init(Actor *arg0) {
    Struct_chgameselect_11B4 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_clear(arg0->position);
    arg0->rotation[0] = 45.0f;
    arg0->rotation[1] = 60.0f;
    arg0->rotation[2] = 45.0f;
    chgameselect_setColor(arg0->marker, 0);
    arg0->unk64_20 = FALSE;
    arg0->actorDataf[7] = 1.0f;
    ml_vec3f_assign_value(mem->unkC8, 0.0f, 0.0f, 1.0f);
    ml_vec3f_normalizeMagnitude(mem->unkC8);
    mem->unkD4 = 200.0f;
}

void chgameselect_actor4AB_update(Actor* arg0)
{
    GameSelectStruct* sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;

    sp34 = (GameSelectStruct*)actor_getAdditionalMem(arg0, 0U);
    sp30 = time_getDelta();
    if (chgameselect_isSelectable(arg0->unk3C) != 0)
    {
        if (arg0->unk58 >= 0.0f)
        {
            arg0->unk58 = arg0->unk58 - sp30;
        }
        if (!(arg0->unk64_19) && (arg0->unk58 <= 0.0f))
        {
            controller_getStick(0U, &sp28);
            if (mlAbsF(sp28) > mlAbsF(sp2C))
            {
                sp2C = 0.0f;
            }
            else
            {
                sp28 = 0.0f;
            }
            if ((sp28 < -0.1f) && (((u8)arg0->unk79_4) & 3))
            {
                chgameselect_moveSelection(arg0, -1);
            }
            else if ((sp28 > 0.1f) && ((((u8)arg0->unk79_4) & 3) != 3))
            {
                chgameselect_moveSelection(arg0, 1);
            }
            if ((sp2C < -0.1f) && ((arg0->unk79_4 & 4) != 4))
            {
                chgameselect_selectItem(arg0, arg0->unk79_4 + 4);
            }
            else if (sp2C > 0.1f)
            {
                if (arg0->unk79_4 & 4)
                {
                    chgameselect_selectItem(arg0, arg0->unk79_4 - 4);
                }
            }
        }
        if (flag_getValue(FLAG2_64A_UNK) != 0)
        {
            if (controller_getButtonFrames(0U, 1U) == 1)
            {
                event_sendToActorByMarker(arg0->unk3C, 8, arg0->unk79_4);
            }
            else if (controller_getButtonFrames(0U, 0U) == 1)
            {
                event_sendToActorByMarker(arg0->unk3C, 7, arg0->unk79_4);
            }
        }
        if (((arg0->unk6C_0) == 1) && (arg0->unk7C_12))
        {
            if ((sp34->unk0[arg0->unk79_4 + 0xC0] != 0) && (chgameselect_moveTowardTarget(arg0, &sp34->unk0[arg0->unk79_4 * 0xC + 0x60])))
            {
                arg0->unk58 = 0.0f;
            }
        }
        if ((arg0->unk64_19) && !(arg0->unk64_20))
        {
            if (GAMESELECT_DATA(arg0)->unk1C > 0.0f)
            {
                GAMESELECT_DATA(arg0)->unk1C -= ((1 * time_getDelta()));
                if (GAMESELECT_DATA(arg0)->unk1C < 0.0f)
                {
                    GAMESELECT_DATA(arg0)->unk1C = 0;
                }
            }
        }
        else if (GAMESELECT_DATA(arg0)->unk1C < 1.0f)
        {
            GAMESELECT_DATA(arg0)->unk1C += ((1 * time_getDelta()));
            if (GAMESELECT_DATA(arg0)->unk1C > 1.0f)
            {
                GAMESELECT_DATA(arg0)->unk1C = 1.0f;
            }
        }
    }
}

void chgameselect_projectPoint(f32 *, f32, f32 *, f32 *);
void event_getVector(f32 *);

s32 chgameselect_actor4AB_eventHandler(Actor *this, s32 event, s32 index) {
    Struct_chgameselect_11B4 *local;
    Struct_chgameselect_11B4 *mem;
    s32 i;

    switch (event) {
        default:
            return 0;
        case 0x23:
            local = (Struct_chgameselect_11B4 *)actor_getAdditionalMem(this, 0);
            for (i = 0; i != 8; i++) {
                if (local->unkC0[i]) {
                    chgameselect_projectPoint(local->unkC8, local->unkD4, local->unk60[i].pos, local->unk0[i].pos);
                }
            }
            this->unk6C_0 = 1;
            break;
        case 0x31:
            if (this->unk74_21) {
                mem = (Struct_chgameselect_11B4 *)actor_getAdditionalMem(this, 0);
                event_getVector(mem->unk0[index].pos);
                mem->unkC0[index] = 1;
                chgameselect_projectPoint(mem->unkC8, mem->unkD4, mem->unk60[index].pos, mem->unk0[index].pos);
                return 1;
            }
            return 0;
    }
    return 1;
}

void chgameselect_actor4AB_draw(Actor *this, GraphicsBuffers *arg1) {
    s32 alpha = *(f32 *)((u8 *)this + 0x34) * 255.0f;

    if (alpha != 0) {
        _subaddiefade_setAlphaClamped(this, alpha);
        func_80101870(this, arg1);
    }
}

void chgameselect_moveSelection(Actor *arg0, s32 arg1) {
    s32 index;
    s32 column;

    index = arg0->unk79_4 + arg1;
    column = arg0->unk79_4 & 3;
    if (arg0->actorData[0] != 0 && index + 1 == arg0->actorData[0]) {
        column = index & 3;
        if (arg1 == 0) {
            arg1 = index == 0 ? 1 : -1;
        }
        index += arg1;
    }
    if (arg1 < 0 && column != 0) {
        chgameselect_selectItem(arg0, index);
    } else if (arg1 > 0 && column != 3) {
        chgameselect_selectItem(arg0, index);
    }
}

void chgameselect_selectItem(Actor *arg0, s32 arg1) {
    if (!arg0->unk64_20 || arg1 < 3) {
        arg0->unk79_4 = arg1;
        event_sendToAllActors(0xA, arg0->unk79_4);
        arg0->unk6C_0 = 1;
        func_80102424(arg0, 1);
        arg0->unk58 = 0.5f;
    }
}

void camera_getCoords(f32 *);
void ml_vec3f_subtract(f32 *, f32 *);
f32 ml_vec3f_dot_product(f32 *, f32 *);
void ml_vec3f_scaled_sum(f32 *, f32 *, f32 *, f32);

void chgameselect_projectPoint(f32 *arg0, f32 arg1, f32 *arg2, f32 *arg3) {
    f32 sp1C[3];
    f32 temp_f0;

    camera_getCoords(sp1C);
    ml_vec3f_subtract(sp1C, arg3);
    temp_f0 = ml_vec3f_dot_product(sp1C, arg0);
    if (temp_f0 != 0.0f) {
        temp_f0 = (arg1 - ml_vec3f_dot_product(arg3, arg0)) / temp_f0;
        ml_vec3f_scaled_sum(arg2, arg3, sp1C, temp_f0);
    }
}

void _subaddieskeleton_getReferencePosition(Actor *, s32, f32 *);
f32 ml_vec3f_magnitude(f32 *);
void ml_getdiff_vec3f(f32[3], f32[3], f32[3]);
void ml_vec3f_translate_scale(f32 *, f32 *, f32);
f32 comusic_stepTowardsDistance(f32, f32 *, f32, f32, f32, f32);

s32 chgameselect_moveTowardTarget(Actor *actor, u8 *target) {
    f32 diff[3];
    f32 bone[3];
    f32 step;
    f32 dist;

    _subaddieskeleton_getReferencePosition(actor, 5, bone);
    ml_getdiff_vec3f(diff, (f32 *)target, bone);
    dist = ml_vec3f_magnitude(diff);
    if (dist != 0.0f) {
        step = comusic_stepTowardsDistance(dist, &actor->actorDataf[3], 4000.0f, -4000.0f, 3000.0f, time_getDelta());
        ml_vec3f_translate_scale(actor->position, diff, step / dist);
    }
    return ((dist == 0.0f) || (actor->actorDataf[3] < 0.01f)) ? 1 : 0;
}

void chgameselect_setColor(ActorMarker *arg0, s32 arg1) {
    Actor *temp_a0;

    temp_a0 = actorList_getFromMarker(arg0);
    switch (arg1) {                                 /* irregular */
    case 1:
        _subaddiefade_setGrayscaleColor(temp_a0, 0xFF, 0, 0);
        return;
    case 2:
        _subaddiefade_setGrayscaleColor(temp_a0, 0, 0xFF, 0);
        return;
    default:
        _subaddiefade_setGrayscaleColor(temp_a0, 0xFF, 0xFF, 0xFF);
        return;
    }
}

void func_80801658_chgameselect(s32 arg0, s32 arg1) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker((ActorMarker *) arg0);
    if (arg1 != 0) {
        ((Actor *)(temp_v0))->unk64_19 = 1;
        return;
    }
    (*(u8 *)((s8 *)(temp_v0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(temp_v0) + 0x65)) & 0xFFF7);
}

void func_808016A0_chgameselect(ActorMarker *arg0, s32 arg1) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    if (arg1 != 0) {
        ((Actor *)(temp_v0))->unk64_20 = 1;
        return;
    }
    (*(u8 *)((s8 *)(temp_v0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(temp_v0) + 0x65)) & 0xFFEF);
}

void chgameselect_selectMarkerItem(ActorMarker *arg0, s32 arg1) {
    chgameselect_selectItem(actorList_getFromMarker(arg0), arg1);
}

void chgameselect_startSelection(ActorMarker *arg0, s32 arg1) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    func_80102424(temp_v0, 2);
    ((Actor *)(temp_v0))->unk64_19 = 1;
    chgameselect_playCancelSound();
}

void chgameselect_setSelectionIndex(ActorMarker *arg0, s32 arg1) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    temp_v0->actorData[0] = arg1 + 1;
    chgameselect_moveSelection(temp_v0, 0);
}

ActorData* chgameselect_actor4A8_getActorData()
{
    return &D_808080C8_chgameselect;
}

void chgameselect_updateSounds(Actor *arg0) {
    switch (arg0->unk79_4) {
        case 4:
            if (actor_findReachedAnimTime(arg0, D_80808288_chgameselect)) {
                gcsfx_playPacked((((u32)(rand_fBounded(0.7f, 0.8f) * 1023.0f) & 0x7FF) << 21) + 0xFA4D5);
            }
            break;
        case 6:
            if (actor_isAnimAt(arg0, 0.77f)) {
                gcsfx_playPacked((((u32)(rand_fBounded(0.9f, 1.1f) * 1023.0f) & 0x7FF) << 21) + 0xDACD5);
            }
            break;
    }
    if (actor_findReachedAnimTime(arg0, D_80808110_chgameselect[arg0->unk79_4])) {
        gcsfx_playPacked(((D_80808270_chgameselect[arg0->unk79_4] & 0x7FF) + ((((D_80808280_chgameselect[arg0->unk79_4] * 1000) >> 5) & 0x3FF) << 11)) + (((u32)(rand_fBounded(0.9f, 1.1f) * 1023.0f) & 0x7FF) << 21));
    }
}

void chgameselect_actor4A8_update(Actor *actor) {
    VertexStore *vtx;
    f32 sp28[3];
    f32 sp24;

    if (!actor->unk64_20) {
        vtx = actor_getCurrentVtxList();
        if (vtx != NULL) {
            vtxList_getBounds(vtx, sp28, &sp24);
            event_setVector(sp28);
            if (event_sendToActorsOfType(0x4AB, 0x31, actor->unk79_4)) {
                actor->unk64_20 = TRUE;
            }
        }
    }
    if (_subaddiefade_getAlpha(actor) < 100) {
        _subaddiefade_setAlpha(actor, 100);
    }
    switch (actor->unk70_10) {
        case 2:
        case 3:
            break;
        case 4:
            if (actor_isAnimStopped(actor)) {
                func_80102424(actor, 2);
            }
            break;
    }
    chgameselect_updateSounds(actor);
}

typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_chgameselect_1BA8;

void chgameselect_setEnabled(Actor *, s32);

s32 chgameselect_actor4A8_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    AnimCtrl *sp24;
    void *sp20;

    switch (arg1) {
        case 0x95:
            actor_setModelKeepAnimCtrl(arg0, D_808080A8_chgameselect[arg0->unk79_4].unk0, 0);
            sp24 = actor_getAnimCtrl(arg0);
            anctrl_updateAnimation(sp24);
            sp20 = modelbin_getSkeleton(marker_loadModel(arg0->marker));
            anim_buildModelMatrices((s16) arg0->marker->unk10, sp20, anctrl_getAnimation(sp24));
            func_80102424(arg0, 2);
            switch (arg0->unk79_4) {
                case 5:
                    if (!_gcfrontend_hasAnyCategoryFlag(3)) {
                        _subaddiefade_setAlpha(arg0, 0x64);
                    }
                    break;
                case 7:
                    if (!_gcfrontend_hasAnyStartupFlag()) {
                        _subaddiefade_setAlpha(arg0, 0x64);
                    }
                    break;
            }
            break;
        case 0xA:
            chgameselect_setEnabled(arg0, (arg2 == arg0->unk79_4) ? 1 : 0);
            if (arg2 == arg0->unk79_4 && D_808080A8_chgameselect[arg2].unk2 >= 0) {
                chgameselect_startActorTransition(D_808080A8_chgameselect[arg2].unk2, 2);
            }
            break;
        case 0x1F:
            chgameselect_drawModel(arg0, arg2);
            break;
        case 0x21:
            if (((Struct_chgameselect_1BA8 *) &arg2)->unk0 == arg0->unk79_4) {
                chgameselect_setVisible(arg0, ((Struct_chgameselect_1BA8 *) &arg2)->unk2);
                break;
            }
        default:
            return 0;
    }
    return 1;
}

void chgameselect_drawModel(Actor *arg0, ModelBin *arg1) {
    AnimCtrl *animCtrl;
    ActorMarker *marker;
    void *sp4C;
    f32 sp40[3];
    f32 sp3C;
    s32 i;
    u8 temp;
    s32 mask;

    actor_lockModelAsset(arg0);
    animCtrl = actor_getAnimCtrl(arg0);
    marker = arg0->marker;
    if (animCtrl != NULL && !arg0->unk7C_12) {
        anctrl_updateAnimation(animCtrl);
    }
    if ((s16)marker->unk10 != 0) {
        sp4C = modelbin_getSkeleton(arg1);
        if (animCtrl != NULL && sp4C != NULL && !arg0->unk7C_12) {
            anim_buildModelMatrices((s16)marker->unk10, sp4C, anctrl_getAnimation(animCtrl));
        }
        modelRender_setAnimMtxList(animMtxList_getFromId(marker->unk10));
    }
    if (_subaddiefade_getAlpha(arg0) < 0xFF) {
        modelRender_setEnvAlpha(_subaddiefade_getAlpha(arg0));
    }
    func_800DF830(arg0->unk7A_14);
    modelRender_setRefPoints(_subaddieskeleton_getReferenceBuffer(arg0));
    if (!arg0->unk7C_12) {
        vtxList_getBounds(modelbin_getVtxList(arg1), sp40, &sp3C);
        marker->unk1E[0] = sp40[0] * arg0->scale;
        marker->unk1E[1] = sp40[1] * arg0->scale;
        marker->unk1E[2] = sp40[2] * arg0->scale;
        marker->unk18_21 = sp3C;
    }
    temp = asset_getModelVariant(arg0->marker->unk14);
    if (temp) {
        modelRender_setModelVariant(temp);
    }
    actor_unlockModelAsset(arg0);
    arg0->unk7C_12 = TRUE;
    switch (arg0->unk79_4) {
        case 0:
        case 1:
        case 2:
            modelRender_setAppendageVisibility(arg0->unk79_4 + 1, arg0->unk64_19 ? 2 : 1);
            break;
        case 5:
            mask = 0;
            for (i = 0; i != 4; i++) {
                if (controller_isConnected(i)) {
                    mask |= 1 << i;
                }
            }
            modelRender_setAppendageBitmask(3, mask);
            break;
    }
}

void chgameselect_setEnabled(Actor *arg0, s32 arg1) {
    if (arg1 != 0) {
        if (((u32) (*(u16 *)((s8 *)(arg0) + 0x72)) >> 0xA) != 3) {
            func_80102424(arg0, 3);
        }
    } else if (((u32) (*(u16 *)((s8 *)(arg0) + 0x72)) >> 0xA) == 3) {
        func_80102424(arg0, 4);
    }
}

typedef struct {
    u8 pad0[0x64];
    u32 pad64_20 : 12;
    u32 unk64_19 : 1;
    u32 pad64_0 : 19;
    u8 pad68[0x11];
    u8 unk79_4 : 4;
    u8 pad79_0 : 4;
} Struct_chgameselect_20CC;

void chgameselect_setVisible(Actor *this, s32 arg1) {
    Struct_chgameselect_20CC *s = (Struct_chgameselect_20CC *)this;

    if (arg1 == s->unk64_19) {
        return;
    }
    if (arg1) {
        switch (s->unk79_4) {
            case 0:
            case 1:
            case 2:
                break;
            default:
                _subaddiefade_setFadeInMode(this);
                break;
        }
    } else {
        switch (s->unk79_4) {
            case 0:
            case 1:
            case 2:
                break;
            default:
                _subaddiefade_startFadeOutAndHold(this);
                break;
        }
    }
    s->unk64_19 = arg1;
}

void chgameselect_sendSelectionEvent(s32 arg0, s32 arg1) {
    s16 sp1C[2];

    sp1C[0] = arg0;
    if (arg1 != 0) {
        sp1C[1] = 1;
    } else {
        sp1C[1] = 0;
    }
    event_sendToActorsOfType(0x4A8, 0x21, *(s32 *)sp1C);
}

ActorData* chgameselect_actor4A9_getActorData()
{
    return &D_80808298_chgameselect;
}
ActorData* chgameselect_actor4AA_getActorData()
{
    return &D_808082E0_chgameselect;
}

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} Struct_ch_gameselect_sp38;

void chgameselect_actor4A9_init(Struct_ch_gameselect_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = _gczoombox_create(0xC8, 0xC, 2, 0, 0);
    arg0->unk28 = temp_v0;
    _gczoombox_entrypoint_19(temp_v0);
    (*(void **)((s8 *)(arg0) + 0x24)) = heap_alloc(0x40);
    (*(void **)((s8 *)(arg0) + 0x34)) = heap_alloc(0x40);
}

void chgameselect_actor4A9_update(Actor *arg0) {
    u32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;

    sp3C = 0;
    if (arg0->unk64_20) {
        switch (arg0->unk79_4) {
            case 0:
            case 1:
            case 2:
                sp3C = arg0->unk79_4 + 1;
                break;
        }
    }
    if (arg0->actorData[0] != 0) {
        _gczoombox_cancelTextStopRequest(arg0->actorData[4]);
        _gczoombox_entrypoint_16(arg0->actorData[4]);
        _gczoombox_entrypoint_9(arg0->actorData[4]);
        _gczoombox_requestTextScroll(arg0->actorData[4]);
    } else if (sp3C != 0) {
        if (sp3C != arg0->actorData[5]) {
            _gczoombox_cancelTextStopRequest(arg0->actorData[4]);
            _gczoombox_entrypoint_16(arg0->actorData[4]);
            _gczoombox_entrypoint_9(arg0->actorData[4]);
            _gczoombox_requestTextScroll(arg0->actorData[4]);
            string_setNull((char *)arg0->actorData[3]);
            string_setNull((char *)arg0->actorData[7]);
            sp30 = arg0->unk79_4 + 1;
            if (chgameselect_getSaveSummary(arg0->unk79_4, &sp38, &sp34)) {
                chgameselect_formatText(arg0->actorData[3], 0x18F3, 1, 1, &sp30);
                time_to_string(arg0->actorData[3], sp38);
                string_concatChar((char *)arg0->actorData[3], ',');
                sp30 = sp34;
                if (sp34 == 1) {
                    chgameselect_formatText(arg0->actorData[7], 0x18F3, 3, 1, &sp30);
                } else {
                    chgameselect_formatText(arg0->actorData[7], 0x18F3, 2, 1, &sp30);
                }
            } else {
                chgameselect_formatText(arg0->actorData[3], 0x18F3, 0, 1, &sp30);
            }
            _gczoombox_close(arg0->actorData[4]);
            if (*(char *)arg0->actorData[7] != 0) {
                B_80808558_chgameselect[0] = (char *)arg0->actorData[3];
                B_80808558_chgameselect[1] = (char *)arg0->actorData[7];
                _gczoombox_setStrings(arg0->actorData[4], 2, B_80808558_chgameselect);
            } else {
                _gczoombox_setString(arg0->actorData[4], arg0->actorData[3]);
            }
        }
    } else {
        _gczoombox_entrypoint_15(arg0->actorData[4]);
        _gczoombox_cancelTextScrollRequest(arg0->actorData[4]);
        _gczoombox_requestTextScrollStop(arg0->actorData[4]);
        _gczoombox_entrypoint_10(arg0->actorData[4]);
    }
    arg0->actorData[5] = sp3C;
    _gczoombox_update(arg0->actorData[4]);
}

void chgameselect_actor4A9_free(Actor *arg0) {
    if (*(void **)&arg0->actorData[3] != NULL) {
        heap_free(*(void **)&arg0->actorData[3]);
    }
    if (*(void **)&arg0->actorData[7] != NULL) {
        heap_free(*(void **)&arg0->actorData[7]);
    }
    chgameselect_openZoomBox(arg0);
}

void chgameselect_actor4AA_init(Struct_ch_gameselect_arg0 *arg0) {
    s32 temp_v0;

    temp_v0 = _gczoombox_create(0x1C, 0xD, 2, 1, 0);
    arg0->unk28 = temp_v0;
    _gczoombox_entrypoint_9(temp_v0);
    _gczoombox_requestTextScroll(arg0->unk28);
    arg0->unk1C = -1;
}

void chgameselect_actor4AA_update(Struct_ch_gameselect_arg0 *arg0) {
    s32 temp_v0;

    _gczoombox_update(arg0->unk28, arg0);
    temp_v0 = _gczoombox_getState(arg0->unk28, arg0);
    if (temp_v0 != arg0->unk20) {
        arg0->unk20 = temp_v0;
        if (temp_v0 == 3) {
            chgameselect_updateMarkerDescription(arg0->unk3C);
        }
    }
}

void chgameselect_actor4AA_free(Actor *arg0) {
    if (arg0->actorData[6] != 0) {
        _gldbstring_free(arg0->actorData[0]);
        arg0->actorData[6] = 0;
    }
    chgameselect_openZoomBox(arg0);
}

void chgameselect_drawZoombox(Actor* arg0)
{
    _gczoombox_draw(arg0->actorData[4]);
}

s32 chgameselect_updateSelectionEvent(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0xA) {
        arg0->unk79_4 = arg2;
    } else {
        return 0;
    }
    return 1;
}

void chgameselect_openZoomBox(Actor* arg0)
{
    _gczoombox_free(arg0->actorData[4]);
}

void chgameselect_setTitle(ActorMarker *arg0, u32 arg1, s32 arg2) {
    Actor *actor;

    actor = actorList_getFromMarker(arg0);
    if (arg1 != actor->actorData[0]) {
        if (actor->actorData[6] != 0) {
            _gldbstring_free(actor->actorData[0]);
            actor->actorData[6] = 0;
        }
        actor->actorData[0] = arg1;
        if (arg1 != 0) {
            actor->actorData[6] = (u32)_gldbstring_load((char *)actor->actorData[6], actor->actorData[0]);
        }
        actor->actorData[1] = -1;
        _gczoombox_close(actor->actorData[4]);
    }
}

void chgameselect_setDescription(ActorMarker *arg0, u32 arg1) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    if (arg1 != temp_v0->actorData[1]) {
        temp_v0->actorData[1] = arg1;
        _gczoombox_close(temp_v0->actorData[4]);
        _gczoombox_setString(temp_v0->actorData[4], _gldbstring_getLine((u32 *) temp_v0->actorData[6], (*(s16 *)((s8 *)(temp_v0) + 0x1E))));
        temp_v0->actorData[2] = -1U;
    }
}

void chgameselect_setDefaultDescription(ActorMarker *arg0, s32 arg1) {
    Actor *sp1C;
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    sp1C = temp_v0;
    temp_v0->actorData[1] = -1U;
    _gczoombox_close(temp_v0->actorData[4]);
    _gczoombox_setString(sp1C->actorData[4], arg1);
    sp1C->actorData[2] = -1U;
}

void func_80802780_chgameselect(ActorMarker *arg0, s32 arg1) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    if (arg1 != 0) {
        ((Actor *)(temp_v0))->unk64_20 = 1;
        return;
    }
    (*(u8 *)((s8 *)(temp_v0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(temp_v0) + 0x65)) & 0xFFEF);
}

ActorData* chgameselect_actor4AC_getActorData()
{
    return &D_80808328_chgameselect;
}
void chgameselect_actor4AC_init(s32 arg0) 
{
}
void chgameselect_dispatchOptionEvent(ActorMarker *, OptionState *, s32, s32);
void chgameselect_setOptionChoice(OptionState *, u32, s32, s32);
void chgameselect_playConfirmSound();
void chgameselect_playBackSound();

void chgameselect_actor4AC_update(Actor *arg0) {
    OptionState *temp_v0;
    s32 var_s0;
    s32 i;
    s32 pad[2];
    GameSelectOption *sp28;

    temp_v0 = actor_getAdditionalMem(arg0, 0);
    if (temp_v0 != NULL) {
        if (arg0->unk64_20 && _gcnewoption_isActive(temp_v0)) {
            chgameselect_dispatchOptionEvent(arg0->unk3C, temp_v0, -1, 0xFF);
        }
        switch (arg0->unk70_10) {
            case 2:
                sp28 = actor_getAdditionalMem(arg0, 1);
                var_s0 = (_gcnewoption_getSelection(temp_v0) + sp28)->unk3;
                if (var_s0 >= 0) {
                    chgameselect_setDescription(actorList_getFromMarker(arg0->unk3C)->actorData[3], var_s0);
                }
                break;
            case 3:
                if (controller_getStartFramesIfReady(0) == 1) {
                    for (i = 0; i < (s32) arg0->actorData[5]; i++) {
                        if (_gcnewoption_isOptionOff(temp_v0, i)) {
                            break;
                        }
                    }
                    if (i < (s32) arg0->actorData[5]) {
                        _gcnewoption_enterSelectionState(temp_v0, 0);
                    } else {
                        chgameselect_playConfirmSound();
                    }
                } else if (controller_getSideButtonFrames(0, 0) == 1) {
                    for (i = 0; i < (s32) arg0->actorData[5]; i++) {
                        chgameselect_setOptionChoice(temp_v0, i, 0, 0);
                    }
                    chgameselect_playBackSound();
                }
                break;
        }
        _gcnewoption_update(temp_v0);
    }
}

void chgameselect_actor4AC_draw(Actor *arg0, GraphicsBuffers *arg1) {
    if (actor_getAdditionalMem(arg0, 0U) != NULL) {
        _gcnewoption_draw(actor_getAdditionalMem(arg0, 0U), arg1);
    }
}

void chgameselect_actor4AC_free(Actor *arg0) {
    if (actor_getAdditionalMem(arg0, 0U) != NULL) {
        _gcnewoption_freeActor((OptionState *) arg0, 0U);
    }
}

s32 chgameselect_actor4AC_eventHandler(Actor *arg0, s32 arg1, Struct_chgameselect_2A0C arg2) {
    if (arg1 == 0x20) {
        switch (arg0->unk70_10) {
            case 2:
                chgameselect_handleOptionInput(arg0, event_getPointerArg(), arg2.unk0, arg2.unk2);
                break;
            case 3:
                chgameselect_handleOptionAction(arg0, event_getPointerArg(), arg2.unk0, arg2.unk2);
                break;
            default:
                chgameselect_dispatchOptionEvent(arg0->unk3C, event_getPointerArg(), arg2.unk0, arg2.unk2);
                break;
        }
    } else {
        return 0;
    }
    return 1;
}

void chgameselect_createOptions(ActorMarker *marker, s32 textId, s32 count, s32 arg3, s32 max)
{
  Actor *actor = actorList_getFromMarker(marker);
  unsigned char new_var;
  OptionState *opt;
  _gcnewoption_initActor(actor, 0, (u32 *) _gcnewoption_setNoTitle, 0, textId);
  opt = actor_getAdditionalMem(actor, 0);
  _gcnewoption_entrypoint_36(opt);
  if (max <= 0)
  {
    max = 5;
  }
  _gcnewoption_setOptionCount(opt, (count < max) ? (count) : (max));
  _gcnewoption_setTotalOptionCount(opt, count);
  new_var = (arg3) ? (2) : (3);
  _gcnewoption_setMode(opt, new_var);
  _gcnewoption_setLayout(opt, 0x41, 0x22, 0x20, 0.8f, 1.0f);
  _gcnewoption_setTransitionDelay(opt, 0.1f);
  _gcnewoption_start(opt);
  func_80101FDC(actor, 1);
}

void chgameselect_freeOptions(ActorMarker* arg0)
{
    chgameselect_actor4AC_free(actorList_getFromMarker(arg0));
}

void chgameselect_startOptions(ActorMarker *arg0) {
    _gcnewoption_enterCloseState(actor_getAdditionalMem(actorList_getFromMarker(arg0), 0U), 1U);
}

void chgameselect_stopOptions(ActorMarker *arg0) {
    _gcnewoption_enterCancelState(actor_getAdditionalMem(actorList_getFromMarker(arg0), 0U));
}

void chgameselect_setOptionInput(ActorMarker *arg0) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    (*(u8 *)((s8 *)(temp_v0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(temp_v0) + 0x65)) & 0xFFEF);
    _gcnewoption_enterSelectionState(actor_getAdditionalMem(temp_v0, 0U), 1U);
}

void chgameselect_setOptionOutput(ActorMarker *arg0) {
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    (*(u8 *)((s8 *)(temp_v0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(temp_v0) + 0x65)) & 0xFFEF);
    _gcnewoption_enterSelectionState(actor_getAdditionalMem(temp_v0, 0U), 0U);
}

typedef struct {
    u8 pad0[0x65];
    u8 unk65_7 : 3;
    u8 unk65_4 : 1;
    u8 unk65_3 : 4;
} Struct_chgameselect_2D04;

void func_80802D04_chgameselect(ActorMarker *arg0, s32 arg1) {
    ((Struct_chgameselect_2D04 *)actorList_getFromMarker(arg0))->unk65_4 = arg1;
}

void chgameselect_setOptionHeader(ActorMarker *arg0, u32 arg1, s32 arg2) {
    Actor *sp1C;
    Actor *temp_v0;
    temp_v0 = actorList_getFromMarker(arg0);
    sp1C = temp_v0;
    temp_v0->actorData[4] = arg1;
    temp_v0->actorData[5] = 0;
    chgameselect_setTitle(actorList_getFromMarker(temp_v0->unk3C)->actorData[3], arg2, 0);
    actor_resizeAdditionalMem(sp1C, 1U, sp1C->actorData[4] * 6);
    func_80101FDC(sp1C, 2U);
}

void chgameselect_setOptionEntry(ActorMarker *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    Actor *actor;
    GameSelectOption *option;

    actor = actorList_getFromMarker(arg0);
    option = (GameSelectOption *)actor_getAdditionalMem(actor, 1) + actor->actorData[5];
    option->unk0 = arg1;
    option->unk1 = arg2;
    option->unk2 = arg3;
    option->unk3 = arg4;
    option->unk4 = arg5;
    actor->actorData[5]++;
}

void chgameselect_initOptionList(ActorMarker *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Actor *actor;
    OptionState *options;
    GameSelectOption *var_s1;
    s32 i;

    actor = actorList_getFromMarker(arg0);
    _gcnewoption_initActor(actor, 0, (u32 *)_gcnewoption_setNoTitle, 0, arg1);
    options = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(options);
    if (arg3 <= 0) {
        arg3 = 5;
    }
    _gcnewoption_setOptionCount(options, ((s32)actor->actorData[5] < arg3) ? actor->actorData[5] : arg3);
    _gcnewoption_setTotalOptionCount(options, actor->actorData[5]);
    _gcnewoption_setMode(options, 0);
    actor->actorData[6] = arg2;
    for (i = 0, var_s1 = actor_getAdditionalMem(actor, 1); i < (s32)actor->actorData[5]; i++) {
        _gcnewoption_setOptionTextId(options, i, var_s1->unk4);
        var_s1++;
    }
    _gcnewoption_setLayout(options, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_setTransitionDelay(options, 0.1f);
    _gcnewoption_start(options);
}

u32 chgameselect_updateOptionInput(ActorMarker *arg0) {
    Actor *sp1C;
    Actor *temp_v0_2;
    u32 temp_v0;

    temp_v0_2 = actorList_getFromMarker(arg0);
    sp1C = temp_v0_2;
    temp_v0 = _gcnewoption_enterSelectionState(actor_getAdditionalMem(temp_v0_2, 0U), 1U);
    if (temp_v0 != 0) {
        (*(u8 *)((s8 *)(sp1C) + 0x65)) = (u8) ((*(u8 *)((s8 *)(sp1C) + 0x65)) & 0xFFEF);
    }
    return temp_v0;
}

void chgameselect_resetOptionList(Actor *arg0) {
    actor_resizeAdditionalMem(arg0, 1U, 0U);
    arg0->actorData[5] = 0;
    arg0->actorData[4] = 0;
    (*(u8 *)((s8 *)(arg0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(arg0) + 0x65)) & 0xFFEF);
    _gcnewoption_freeActor((OptionState *) arg0, 0U);
    chgameselect_setTitle(actorList_getFromMarker(arg0->unk3C)->actorData[3], 0, 0);
}

void chgameselect_updateOptionList(Actor *arg0, OptionState *arg1) {
    GameSelectOption *option;
    s32 i;

    option = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < (s32)arg0->actorData[5]; i++) {
        _gcnewoption_setOptionText(arg1, i, option->unk1);
        if (option->unk2 >= 0) {
            chgameselect_setOptionEnabled(arg1, i, 0);
        }
        option++;
    }
    _gcnewoption_setSelection(arg1, arg0->actorData[6]);
}

void chgameselect_handleOptionInput(Actor *arg0, OptionState *arg1, s32 arg2, s32 arg3) {
    s32 sp2C;
    s32 pad;
    Actor *actor;

    switch (arg3) {
        case 0:
            chgameselect_updateOptionList(arg0, arg1);
            break;
        case 3:
            if (_gcnewoption_isOptionUnavailable(arg1, arg2)) {
                chgameselect_playConfirmSound();
                actor = actorList_getFromMarker(arg0->unk3C);
                chgameselect_setDescription(actor->actorData[5], (arg2 + (GameSelectOption *)actor_getAdditionalMem(arg0, 1))->unk2);
                break;
            }
            /* fallthrough */
        case 2:
            sp2C = (arg2 + (GameSelectOption *)actor_getAdditionalMem(arg0, 1))->unk0;
            chgameselect_resetOptionList(arg0);
            chgameselect_dispatchOptionEvent(arg0->unk3C, NULL, sp2C, arg3);
            break;
    }
}

void chgameselect_setOptionCount(ActorMarker *arg0, u32 arg1) {
    Actor *sp1C;
    Actor *temp_v0;

    temp_v0 = actorList_getFromMarker(arg0);
    sp1C = temp_v0;
    temp_v0->actorData[5] = 0;
    temp_v0->actorData[4] = arg1;
    actor_resizeAdditionalMem(temp_v0, 1U, arg1 * 6);
    func_80101FDC(sp1C, 3U);
}

void chgameselect_setOptionData(ActorMarker *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Actor *actor;
    GameSelectOption *option;

    actor = actorList_getFromMarker(arg0);
    option = (GameSelectOption *)actor_getAdditionalMem(actor, 1) + actor->actorData[5];
    option->unk0 = arg1;
    option->unk1 = arg2;
    option->unk2 = -1;
    option->unk3 = arg3;
    option->unk4 = arg4;
    actor->actorData[5]++;
}

void chgameselect_initOptionEntries(ActorMarker *arg0, s32 arg1, s32 arg2, s32 arg3) {
    Actor *actor;
    OptionState *options;
    GameSelectOption *var_s1;
    s32 i;

    actor = actorList_getFromMarker(arg0);
    _gcnewoption_initActor(actor, 0, (u32 *)_gcnewoption_setNoTitle, 0, arg1);
    options = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(options);
    if (arg3 <= 0) {
        arg3 = 5;
    }
    _gcnewoption_setOptionCount(options, ((s32)actor->actorData[5] < arg3) ? actor->actorData[5] : arg3);
    _gcnewoption_setTotalOptionCount(options, actor->actorData[5]);
    _gcnewoption_setMode(options, 2);
    actor->actorData[6] = arg2;
    for (i = 0, var_s1 = actor_getAdditionalMem(actor, 1); i < (s32)actor->actorData[5]; i++) {
        _gcnewoption_setOptionTextId(options, i, var_s1->unk4);
        var_s1++;
    }
    _gcnewoption_setLayout(options, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_setTransitionDelay(options, 0.1f);
    _gcnewoption_start(options);
}

void chgameselect_updateOptionEntries(Actor *arg0, OptionState *arg1) {
    GameSelectOption *option;
    s32 i;

    option = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < (s32)arg0->actorData[5]; i++) {
        _gcnewoption_setOptionText(arg1, i, option->unk1);
        chgameselect_setOptionChoice(arg1, i, option->unk3, 0);
        option++;
    }
    _gcnewoption_setSelection(arg1, arg0->actorData[6]);
}

void chgameselect_dispatchOptionEvent(ActorMarker *, OptionState *, s32, s32);
void chgameselect_updateOptionEntries(Actor *, OptionState *);
void chgameselect_setOptionChoice(OptionState *, u32, s32, s32);

void chgameselect_handleOptionAction(Actor *arg0, OptionState *arg1, s32 arg2, s32 arg3) {
    s32 i;
    GameSelectOption *sp28;
    GameSelectOption *var_s1;

    switch (arg3) {
    case 0:
        chgameselect_updateOptionEntries(arg0, arg1);
        break;
    case 4:
        chgameselect_setOptionChoice(arg1, arg2, _gcnewoption_getOptionValue(arg1, arg2), 1);
        break;
    case 5:
        _gcnewoption_enterSelectionState(arg1, 1);
        break;
    case 2:
    case 3:
        sp28 = actor_getAdditionalMem(arg0, 1);
        chgameselect_dispatchOptionEvent(arg0->unk3C, arg1, -1, 0xFC);
        for (i = 0, var_s1 = sp28; i < (s32)arg0->actorData[5]; i++) {
            chgameselect_dispatchOptionEvent(arg0->unk3C, arg1, var_s1->unk0, _gcnewoption_isOptionOff(arg1, i) ? 0xFE : 0xFD);
            var_s1++;
        }
        chgameselect_resetOptionList(arg0);
        chgameselect_dispatchOptionEvent(arg0->unk3C, NULL, -1, arg3);
        break;
    case 1:
        break;
    }
}
void chgameselect_setOptionChoice(OptionState *arg0, u32 arg1, s32 arg2, s32 arg3) {
    if (arg2 != 0) {
        chgameselect_setOptionOff(arg0, arg1, arg3);
    } else {
        chgameselect_setOptionOn(arg0, arg1, arg3);
    }
}

void chgameselect_loadSave()
{
    _glsavegame_init();
}

void chgameselect_restoreSave()
{
    _glsavegame_restore();
}

void chgameselect_setSaveSlot()
{
    game_setSaveSlotToLoad();
}

void chgameselect_clearSave()
{
    _glsavegame_copySlot();
}

void chgameselect_clearSaveSlot()
{
    game_clearSaveSlot();
}

void chgameselect_writeSave()
{
    _glsavegame_free();
}

s32 chgameselect_isSaveAvailable()
{
    return _glsavegame_hasSlot();
}

s32 chgameselect_hasAnySave()
{
    return _glsavegame_hasAnySlot();
}

s32 chgameselect_getSaveSummary(s32 arg0, s32 *arg1, s32 *arg2) {
    s32 save;

    if (chgameselect_isSaveAvailable()) {
        save = _glsavegame_getSlot(arg0);
        *arg1 = itemscore_timeScores_getSavedTotal(save);
        *arg2 = collectable_getCountFromSave(save, 1);
        return (*arg1 < 0) ? 0 : 1;
    } else {
        return 0;
    }
    return 0;
}

s32 chgameselect_getSaveDescription(s32 arg0) {
    s32 save;
    s32 sp20;
    s32 sp1C;
    s32 temp;

    if (chgameselect_isSaveAvailable(arg0)) {
        save = _glsavegame_getSlot(arg0);
        sp20 = flag_getFromSaveData(save, 0x441);
        sp1C = collectable_getCollectedFromSave(save, 0x5A, 1);
        temp = flag_getFromSaveData(save, 0x360);
        if (!sp20 && sp1C && !temp) {
            return 0xA4;
        }
        if (sp20 && temp) {
            return 0xA5;
        }
        return itemscore_timeScores_getSaved(save, 0x1A) > 0 ? 0xA3 : 0xA2;
    }
    return 0xA1;
}

void chgameselect_startSaveTransition(Actor *arg0, u32 arg1, u32 arg2) {
    s32 var_a0;

    if (arg2 != 0) {
        var_a0 = 2;
    } else {
        var_a0 = 1;
    }
    controller_setChannels(var_a0);
    timedFunc_set_2(1.5f, &_gcfrontend_applyAction, arg1, arg2);
    chgameselect_setState(arg0, 8);
}

void chgameselect_startEntryAfterDelay(Actor *arg0, u32 arg1, u32 arg2) {
    controller_setChannels(1);
    timedFunc_set_2(1.5f, &_gcfrontend_startEntryAction, arg1, arg2);
    chgameselect_setState(arg0, 8);
}

void chgameselect_resetSaveSlots(void) {
    _gcstatusDll_setPlayerTeam(0, 0);
    _gcstatusDll_setPlayerTeam(1, 1);
    _gcstatusDll_setPlayerTeam(2, 2);
    _gcstatusDll_setPlayerTeam(3, 3);
}

void chgameselect_setSaveSlotStates(void) {
    _gcstatusDll_setPlayerStatus(0, 1);
    _gcstatusDll_setPlayerStatus(1, 1);
    _gcstatusDll_setPlayerStatus(2, 1);
    _gcstatusDll_setPlayerStatus(3, 1);
}

void chgameselect_initSaveStatus(void) {
    _gcstatusDll_entrypoint_4(2);
    _gcstatusDll_setTargetScore(0);
    _gcstatusDll_setTimeLimitMinutes(2);
    _gcstatusDll_entrypoint_9(2);
    chgameselect_resetSaveSlots();
    chgameselect_setSaveSlotStates();
}

void chgameselect_initLoadStatus(void) {
    _gcstatusDll_entrypoint_4(6);
    _gcstatusDll_setTargetScore(0xA);
    _gcstatusDll_setTimeLimitMinutes(2);
    chgameselect_resetSaveSlots();
    chgameselect_setSaveSlotStates();
}

void chgameselect_resetSlotStates(void) {
    _gcstatusDll_entrypoint_4(6);
    chgameselect_resetSaveSlots();
    chgameselect_setSaveSlotStates();
}

void func_80803A88_chgameselect(void) {
    _gcstatusDll_setTargetScore(0);
    _gcstatusDll_setTimeLimitMinutes(3);
}

void chgameselect_updateWinnerStatus(void) {
    s32 i;

    switch (_gcstatusDll_getGameStatus()) {
        case 4:
            break;
        case 5:
            for (i = 0; i != 4; i++) {
                _gcstatusDll_setPlayerTeam(i, _gcstatusDll_getWinner() == i ? 5 : 4);
            }
            break;
        case 6:
            break;
        default:
            chgameselect_resetSaveSlots();
            break;
    }
}

void chgameselect_startFrontendTransition(Actor *arg0) {
    controller_setChannels(_gcstatusDll_getConfiguredPlayerCount());
    timedFunc_set_0(1.5f, &jiggyscore_finishSelection);
    chgameselect_setState(arg0, 8);
}

void chgameselect_startNextScoreEntry(Actor *arg0) {
    s32 temp;
    Struct_chgameselect_80808370 *entry;
    Struct_chgameselect_80808370 *end;

    temp = jiggyscore_getNextFlag();
    entry = D_80808370_chgameselect; end = D_808083A0_chgameselect;
    do {
        if (temp == entry->unk0) {
            entry->unk4();
            break;
        }
        entry++;
    } while (entry != end);
    chgameselect_startFrontendTransition(arg0);
}

void chgameselect_restoreCollectedScore(Actor *arg0) {
    s32 temp;
    Struct_chgameselect_80808370 *entry;
    Struct_chgameselect_80808370 *end;

    jiggyscore_clearCollected();
    jiggyscore_setCollected(arg0->unk54s);
    temp = jiggyscore_getNextFlag();
    entry = D_808083A0_chgameselect; end = (Struct_chgameselect_80808370 *)D_808083C8_chgameselect;
    do {
        if (temp == entry->unk0) {
            entry->unk4();
            break;
        }
        entry++;
    } while (entry != end);
    chgameselect_startFrontendTransition(arg0);
}

void chgameselect_playConfirmSound()
{
    soundEffect_play(0xF);
}

void chgameselect_playCancelSound()
{
    soundEffect_play(0xE);
}

void chgameselect_playSelectSound()
{
    soundEffect_play(0x10);
}

void chgameselect_playMoveSound()
{
    soundEffect_play(0x96);
}

void chgameselect_playBackSound()
{
    soundEffect_play(0x97);
}

void chgameselect_startActorTransition(s32 arg0, s32 arg1) {
    s16 sp34[2];
    f32 sp28[3];
    f32 sp1C[3];

    sp34[0] = arg1;
    sp34[1] = arg0;
    if (!event_sendToActorsOfType(0x4B9, 0x21, *(s32 *)sp34)) {
        cadbmgr_setCurrentNode(arg0);
        _cadbfunc_getPosition((s32 *)sp28);
        _cadbfunc_getRotation((s32 *)sp1C);
        coords_setCameraTransform(sp28, sp1C);
    }
}

s32 chgameselect_isEntryAvailable(s32 arg0) {
    switch (arg0) {
    case 0:
    case 1:
    case 2:
        return chgameselect_isSaveAvailable();
    case 5:
        return _gcfrontend_hasAnyCategoryFlag(3);
    case 7:
        return _gcfrontend_hasAnyStartupFlag();
    default:
        return 1;
    }
}

s32 chgameselect_isEntryEnabled(s32 arg0) {
    switch (arg0) {
    case 5:
        return _gcfrontend_hasAnyCategoryFlag(3) ? 1 : 0;
    case 7:
        return _gcfrontend_hasAnyStartupFlag() ? 1 : 0;
    }
    return 0;
}

s32 chgameselect_findDisconnectedController(void) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (controller_isConnected(i) == 0) {
            return i;
        }
    }
    return i;
}

void chgameselect_formatText(char *arg0, s32 arg1, s32 arg2, s32 arg3, s32 *arg4) {
    char *src;
    char *dst;
    s32 i;

    src = _gldbstring_getLine(_gldbstring_load(NULL, arg1), arg2);
    dst = arg0;
    i = 0;
    while (*src != 0) {
        *dst = 0;
        if (*src == '~') {
            string_IToA(arg0, arg4[i++]);
            dst = arg0;
            while (*dst != 0) {
                dst++;
            }
        } else {
            *dst++ = *src;
        }
        src++;
    }
    *dst = 0;
    _gldbstring_free(arg1);
}

void chgameselect_joinText(char *dst, s32 n, s16 *pairs) {
    s32 i;
    char *s;

    string_setNull(dst);
    for (i = 0; i < n; i++) {
        s = _gldbstring_load(NULL, pairs[i * 2]);
        if (s != NULL) {
            string_concat(dst, _gldbstring_getLine(s, pairs[i * 2 + 1]));
        }
        _gldbstring_free(pairs[i * 2]);
    }
}

void chgameselect_setOptionEnabled(OptionState *arg0, s32 arg1, s32 arg2) {
    if (_gcnewoption_isOptionUnavailable(arg0, arg1) == 0) {
        _gcnewoption_setOptionUnavailable(arg0, (u32) arg1);
        _gcnewoption_setOptionColor(arg0, (u32) arg1, D_808083C8_chgameselect);
        if (arg2 != 0) {
            chgameselect_playBackSound();
        }
    }
}

void chgameselect_setOptionOff(OptionState *arg0, u32 arg1, s32 arg2) {
    if (_gcnewoption_isOptionOff() == 0) {
        _gcnewoption_setOptionOff(arg0, arg1);
        _gcnewoption_setOptionColor(arg0, arg1, D_808083D0_chgameselect);
        if (arg2 != 0) {
            chgameselect_playMoveSound();
        }
    }
}

void chgameselect_setOptionOn(OptionState *arg0, u32 arg1, s32 arg2) {
    if (_gcnewoption_isOptionOn() == 0) {
        _gcnewoption_setOptionOn(arg0, arg1);
        _gcnewoption_setOptionColor(arg0, arg1, D_808083D8_chgameselect);
        if (arg2 != 0) {
            chgameselect_playBackSound();
        }
    }
}

s32 chgameselect_confirmChoice(Actor *arg0) {
    chgameselect_sendSelectionEvent(arg0->unk79_4, 1);
    func_80801658_chgameselect(arg0->actorData[4], 1);
    chgameselect_startActorTransition(arg0->unk79_4 + 8, 1);
    flag_setValue(FLAG5_D69_UNK, chgameselect_hasAnySave());
    chgameselect_startSaveTransition(arg0, chgameselect_getSaveDescription(arg0->unk79_4), 0);
    return -1;
}

s32 chgameselect_cancelChoice(void *arg0) {
    chgameselect_setColor((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 2);
    func_808016A0_chgameselect((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 1);
    chgameselect_selectMarkerItem((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 0);
    chgameselect_startActorTransition(1, 1);
    return 1;
}

void chgameselect_updateChoice(Struct_ch_gameselect_arg0 *arg0) {
    chgameselect_sendSelectionEvent(arg0->unk1C, chgameselect_isEntryAvailable(arg0->unk1C));
    chgameselect_sendSelectionEvent(arg0->unk20, chgameselect_isEntryAvailable(arg0->unk20));
    chgameselect_setSelectionIndex((*(ActorMarker **)((s8 *)(arg0) + 0x28)), -1);
    func_80801658_chgameselect((s32) (*(ActorMarker **)((s8 *)(arg0) + 0x28)), 0);
    chgameselect_setColor((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 0);
    func_808016A0_chgameselect((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 0);
    chgameselect_selectMarkerItem((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 3);
}

s32 chgameselect_updateSaveSelection(Actor *arg0, s32 arg1, s32 *arg2)
{
  s32 sp1C;
  sp1C = 0;
  switch ((s32) arg0->actorData[0])
  {
    case 0:
      if (chgameselect_isSaveAvailable(arg1))
    {
      *arg2 = 2;
      arg0->actorData[0] = 1;
      arg0->actorData[1] = arg1;
      chgameselect_setSelectionIndex(arg0->actorData[4], arg1);
      chgameselect_sendSelectionEvent(arg1, 0);
    }
    else
    {
      *arg2 = 6;
      sp1C = 1;
    }
      break;

    case 1:
      if (chgameselect_isSaveAvailable(arg1))
    {
      *arg2 = 8;
      sp1C = 1;
    }
    else
    {
      *arg2 = 3;
      arg0->actorData[0] = 2;
      arg0->actorData[2] = arg1;
      func_80801658_chgameselect(arg0->actorData[4], 1);
      arg0->unk64_20 = 1;
    }
      break;

    case 2:
      if (!arg0->unk64_20)
    {
      *arg2 = 4;
      arg0->actorData[0] = 3;
      chgameselect_clearSave(arg0->actorData[2], arg0->actorData[1]);
      chgameselect_startSelection(arg0->actorData[4], 1);
    }
      break;

  }

  if (1)
  {
  }
  return sp1C;
}

void chgameselect_resetChoice(Actor *arg0, s32 arg1)
{
  if (((long) arg0->actorData[0]) >= 3)
  {
    chgameselect_setState(arg0, 1);
 do { return; } while (0);
  }
  *((u8 *) (((s8 *) arg0) + 0x65)) = (u8) ((*((u8 *) (((s8 *) arg0) + 0x65))) & 0xFFEF);
}

s32 chgameselect_backChoice(void *arg0) {
    chgameselect_setColor((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 1);
    func_808016A0_chgameselect((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 1);
    chgameselect_selectMarkerItem((*(ActorMarker **)((s8 *)(arg0) + 0x28)), 0);
    chgameselect_startActorTransition(1, 1);
    return 1;
}

void chgameselect_clearChoice(Struct_ch_gameselect_arg0 *arg0) {
    chgameselect_sendSelectionEvent(arg0->unk1C, chgameselect_isEntryAvailable(arg0->unk1C));
    func_80801658_chgameselect(arg0->unk28, 0);
    chgameselect_setColor((ActorMarker *) arg0->unk28, 0);
    func_808016A0_chgameselect(arg0->unk28, 0);
    chgameselect_selectMarkerItem((ActorMarker *) arg0->unk28, 4);
}

s32 chgameselect_updateLoadSelection(Struct_ch_gameselect_arg0 *arg0, s32 arg1, s32 *arg2) {
    s32 sp24;
    s32 temp_v0;

    sp24 = 0;
    temp_v0 = arg0->unk18;
    switch (temp_v0) {                              /* irregular */
    case 0:
        if (chgameselect_isSaveAvailable(arg1) != 0) {
            *arg2 = 2;
            arg0->unk18 = 1;
            arg0->unk1C = arg1;
            func_80801658_chgameselect(arg0->unk28, 1);
            ((Actor *)(arg0))->unk64_20 = 1;
        } else {
            *arg2 = 5;
            sp24 = 1;
        }
        break;
    case 1:
        if (!(((BF_w64_20 *)(arg0))->b)) {
            *arg2 = 3;
            arg0->unk18 = 2;
            chgameselect_restoreSave(arg0->unk1C);
            chgameselect_startSelection(arg0->unk28, 1);
        }
        break;
    }
    return sp24;
}

void chgameselect_resetChoiceState(Actor *arg0, s32 arg1)
{
  if (((long) arg0->actorData[0]) >= 0x2)
  {
    chgameselect_setState(arg0, 1);
 do { return; } while (0);
  }
  *((u8 *) (((s8 *) arg0) + 0x65)) = (u8) ((*((u8 *) (((s8 *) arg0) + 0x65))) & 0xFFEF);
}

s32 chgameselect_startScoreEntry(Actor *arg0) {
    func_80801658_chgameselect(arg0->actorData[4], 1);
    chgameselect_createOptions(arg0->actorData[6], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 3, 1, 0);
    chgameselect_startActorTransition(5, 1);
    return 1;
}

void chgameselect_closeSettings(Struct_ch_gameselect_arg0 *arg0) {
    func_80801658_chgameselect(arg0->unk28, 0);
    chgameselect_freeOptions((*(ActorMarker **)((s8 *)(arg0) + 0x30)));
    _glglobalsettings_save();
}

void chgameselect_initSettings(Actor *arg0, OptionState *arg1) {
    s32 i;

    for (i = 0; i != 3; i++) {
        chgameselect_setOptionValueAndText(arg1, i, chgameselect_getSetting(i));
        _gcnewoption_setOptionTextId(arg1, i, D_808083E0_chgameselect[i]);
    }
}

void chgameselect_setSettingValue(s32 arg0, s32 arg1);
void chgameselect_closeSetting(Struct_ch_gameselect_arg0 *arg0);

s32 chgameselect_updateSettingSelection(Struct_ch_gameselect_arg0 *arg0, s32 arg1, s32 arg2) {
    s32 ret = -1;
    s32 result;

    if (arg0->unk18 == -2) {
        chgameselect_closeSetting(arg0);
    } else if (arg0->unk18 != 0) {
        result = _gcnewoption_getOptionValue(arg1, arg2);
        chgameselect_playCancelSound();
        chgameselect_setSettingValue(arg2, result);
        if (arg2 == 1) {
            ret = result ? 6 : 7;
            arg0->unk18 = -2;
        } else {
            chgameselect_closeSetting(arg0);
        }
    } else if (arg0->unk18 == 0) {
        chgameselect_startOptions((ActorMarker *)arg0->unk30);
        switch (arg2) {
            case 0:
                ret = 2;
                arg0->unk18 = -1;
                func_80108B04(arg0, 0x1E8);
                break;
            case 1:
                ret = 3;
                arg0->unk18 = 2;
                break;
            case 2:
                ret = 4;
                arg0->unk18 = 4;
                break;
        }
    }
    return ret;
}

void chgameselect_setSetting(Actor *arg0, OptionState *arg1, s32 arg2) {
    if (arg0->actorData[0] != 0) {
        chgameselect_closeSetting((Struct_ch_gameselect_arg0 *)arg0);
        if (arg2 == 0) {
            _glglobalsettings_setScreenOffset(0, 0);
        } else {
            chgameselect_setOptionValueAndText(arg1, arg2, chgameselect_getSetting(arg2));
        }
    } else {
        chgameselect_setOptionInput((ActorMarker *)arg0->actorData[6]);
    }
}

void chgameselect_resetSettings(Struct_ch_gameselect_arg0 *arg0, s32 *arg1) {
    if (arg0->unk18 < -1) {
        chgameselect_stopOptions((*(ActorMarker **)((s8 *)(arg0) + 0x30)));
        arg0->unk18 = 0;
        *arg1 = 1;
    }
}

s32 chgameselect_getSetting(s32 arg0) {
    switch (arg0) {                                 /* irregular */
    case 1:
        return _settings_isWideScreenEnabled();
    case 2:
        return _glglobalsettings_getSpeakerMode();
    default:
        return 0;
    }
}
                /* extern */

void chgameselect_setSettingValue(s32 arg0, s32 arg1) {
    switch (arg0) {                                 /* irregular */
    case 1:
        _glglobalsettings_setWidescreen(arg1);
        return;
    case 2:
        _glglobalsettings_setSpeakerMode(arg1);
        return;
    }
}

void chgameselect_setOptionValueAndText(OptionState *arg0, s32 arg1, s32 arg2) {
    _gcnewoption_setOptionValue(arg0, arg1, arg2);
    _gcnewoption_setOptionText(arg0, arg1, arg1 * 5 + arg2 + 10);
}

void chgameselect_closeSetting(Struct_ch_gameselect_arg0 *arg0) {
    ActorMarker *temp_a0;

    chgameselect_stopOptions((*(ActorMarker **)((s8 *)(arg0) + 0x30)));
    chgameselect_setDescription(arg0->unk2C, 1);
    temp_a0 = (*(ActorMarker **)((s8 *)(arg0) + 0x34));
    arg0->unk18 = 0;
    if (temp_a0 != NULL) {
        actorMarker_mark_delete(temp_a0);
        (*(ActorMarker **)((s8 *)(arg0) + 0x34)) = NULL;
    }
}

void chgameselect_nextOption(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 value;

    if ((s32)arg0->actorData[0] > 0) {
        value = _gcnewoption_getOptionValue(arg1, arg2) + 1;
        if (value >= (s32)arg0->actorData[0]) {
            value = 0;
        }
        chgameselect_setOptionValueAndText(arg1, arg2, value);
    }
}

void chgameselect_previousOption(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 value;

    if ((s32)arg0->actorData[0] > 0) {
        value = _gcnewoption_getOptionValue(arg1, arg2) - 1;
        if (value < 0) {
            value = arg0->actorData[0] - 1;
        }
        chgameselect_setOptionValueAndText(arg1, arg2, value);
    }
}

s32 chgameselect_startSettings(Struct_ch_gameselect_arg0 *arg0) {
    func_80801658_chgameselect(arg0->unk28, 1);
    chgameselect_startActorTransition(6, 1);
    chgameselect_buildSaveOptions(arg0, 0);
    return -1;
}

void chgameselect_resetSettingsInput(Actor* arg0)
{
    func_80801658_chgameselect(arg0->actorData[4], 0);
}

void chgameselect_selectSaveEntry(s32 arg0, s32 arg1, s32 arg2) {
    if (arg2 < 3) {
        chgameselect_buildSaveList(arg0, arg2);
        return;
    }
    chgameselect_startEntryAfterDelay(arg0, arg2, 1);
}

void chgameselect_confirmSaveEntry(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg2 < 3) {
        chgameselect_setState(arg0, 1);
        return;
    }
    chgameselect_buildSaveOptions(arg0, arg0->actorData[0]);
}

void chgameselect_buildSaveOptions(Actor *arg0, s32 arg1) {
    s32 i;
    s32 count;
    s32 selected;

    count = 0;
    selected = 0;
    chgameselect_setOptionHeader(arg0->actorData[6], 3, 0);
    for (i = 0; i != 3; i++) {
        if (_gcfrontend_hasAnyCategoryFlag(D_808083E8_chgameselect[i].unk2)) {
            chgameselect_setOptionEntry(arg0->actorData[6], i, i + 0xA, -1, -1, D_808083E8_chgameselect[i].unk4);
            if (arg1 == D_808083E8_chgameselect[i].unk2) {
                selected = count;
            }
            count++;
        }
    }
    chgameselect_initOptionList(arg0->actorData[6], D_80807DB0_chgameselect[arg0->unk79_4].unk0, selected, 0);
    chgameselect_setDescription(arg0->actorData[5], 2);
}

void chgameselect_buildSaveList(Actor *arg0, s32 arg1) {
    s32 count;
    s32 first;
    s32 i;
    s32 id;

    id = D_808083E8_chgameselect[arg1].unk2;
    count = _gcfrontend_getEntryCount(id);
    first = _gcfrontend_getFirstEntry(id);
    chgameselect_setOptionHeader(arg0->actorData[6], count, 0);
    for (i = 0; i < count; i++) {
        if (_gcfrontend_isEntryFlagSet(first + i)) {
            chgameselect_setOptionEntry(arg0->actorData[6], first + i, i, -1, -1, _gcfrontend_getEntryValue(first + i));
        }
    }
    chgameselect_initOptionList(arg0->actorData[6], D_808083E8_chgameselect[arg1].unk0, 0, 0);
    chgameselect_setDescription(arg0->actorData[5], arg1 + 3);
    arg0->actorData[0] = id;
}

s32 chgameselect_selectStatus(Actor *arg0) {
    func_80801658_chgameselect(arg0->actorData[4], 1);
    if (_gcstatusDll_getTargetScore() == 0xA) {
        arg0->actorData[2] = 0;
    } else if (_gcstatusDll_getTargetScore() == 0x14) {
        arg0->actorData[2] = 1;
    } else if (_gcstatusDll_getTimeLimitMinutes() == 5) {
        arg0->actorData[2] = 2;
    } else if (_gcstatusDll_getTimeLimitMinutes() == 0xA) {
        arg0->actorData[2] = 3;
    } else {
        arg0->actorData[2] = 0;
    }
    arg0->unk64_20 = FALSE;
    if (jiggyscore_isSelectionFinished()) {
        chgameselect_startFrontendEvent(arg0);
    } else {
        chgameselect_initStatusOptions(arg0);
        chgameselect_startActorTransition(4, 1);
    }
    return -1;
}

void func_80804F14_chgameselect(ActorMarker **arg0) {
    func_80801658_chgameselect(arg0[10], 0);
}

void chgameselect_handleSelectionEvent(Actor *arg0, OptionState *arg1, s32 arg2) {
    switch (arg0->actorData[0]) {
        case 0:
            chgameselect_freeOptions((ActorMarker *)arg0->actorData[6]);
            _gcstatusDll_setConfiguredPlayerCount(arg2 + 2);
            chgameselect_setStatusMask(chgameselect_getAvailableStatusMask());
            chgameselect_resetStatus(chgameselect_getSelectedStatus());
            if (_gcstatusDll_getConfiguredPlayerCount() < 3 && _gcstatusDll_getGameStatus() == 4) {
                _gcstatusDll_entrypoint_4(1);
            }
            chgameselect_buildModeList(arg0, 0);
            break;
        case 1:
            switch (arg2) {
                case 0:
                    chgameselect_buildFrontendOptions(arg0, 0);
                    break;
                case 1:
                    chgameselect_buildFrontendEntries(arg0);
                    break;
                case 2:
                    chgameselect_resetFrontendEntries(arg0);
                    break;
            }
            break;
        case 2:
            arg0->unk54s = arg2;
            switch (_gcfrontend_getEntryType(arg2)) {
                case 1:
                    chgameselect_updateFrontendStatus(arg0, 0);
                    break;
                case 2:
                    chgameselect_buildModeOptions(arg0, 0xA, 0);
                    break;
                case 3:
                    chgameselect_buildModeOptions(arg0, 0xB, 0);
                    break;
                default:
                    chgameselect_restoreCollectedScore(arg0);
                    break;
            }
            break;
        case 10:
            chgameselect_setStatusValue(arg0, arg2);
            chgameselect_restoreCollectedScore(arg0);
            break;
        case 11:
            chgameselect_setStatusValues(arg0, arg2);
            chgameselect_restoreCollectedScore(arg0);
            break;
        case 8:
            chgameselect_buildScoreText(arg0);
            break;
        case 3:
            switch (arg2) {
                case 0:
                    chgameselect_startScoreOptions(arg0);
                    break;
                case 2:
                    chgameselect_startScoreMenu(arg0);
                    break;
                default:
                    chgameselect_buildModeOptions(arg0, arg2 + 4, chgameselect_getStatusValue(arg0, arg2));
                    break;
            }
            break;
        case 5:
        case 6:
        case 7:
            chgameselect_updateStatusValue(arg0, arg0->actorData[0] - 4, arg2);
            chgameselect_updateSelectionState(arg0, arg1, arg2);
            break;
        default:
            chgameselect_setState(arg0, 1);
            break;
    }
}

void chgameselect_initStatusOptions(Actor *);
void chgameselect_buildModeList(s32, s32);
void chgameselect_restoreCollectedScore(Actor *);
void chgameselect_buildFrontendOptions();
void chgameselect_updateFrontendStatus(Actor *, s32);
void chgameselect_closeOptions();
void chgameselect_updateStatusOptions(Actor *, s32);

void chgameselect_updateSelectionState(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->actorData[0]) {
        case 0:
            chgameselect_freeOptions((ActorMarker *) arg0->actorData[6]);
            chgameselect_setState(arg0, 1);
            break;
        case 1:
            chgameselect_initStatusOptions(arg0);
            break;
        case 2:
            chgameselect_buildModeList((s32) arg0, 0);
            break;
        case 8:
            chgameselect_buildModeList((s32) arg0, 1);
            break;
        case 3:
            if (arg0->unk64_20) {
                chgameselect_restoreCollectedScore(arg0);
            } else {
                chgameselect_buildFrontendOptions(arg0, 0);
            }
            break;
        case 10:
        case 11:
            chgameselect_buildFrontendOptions(arg0, 0);
            break;
        case 5:
            chgameselect_updateFrontendStatus(arg0, 1);
            break;
        case 6:
            chgameselect_closeOptions(arg0, arg1);
            chgameselect_updateFrontendStatus(arg0, 2);
            break;
        case 7:
            chgameselect_updateFrontendStatus(arg0, 3);
            break;
        case 4:
            chgameselect_updateStatusOptions(arg0, arg1);
            chgameselect_updateFrontendStatus(arg0, 0);
            break;
        default:
            chgameselect_setState(arg0, 1);
            break;
    }
}

void chgameselect_initStatusOptions(Actor *arg0) {
    chgameselect_createOptions(arg0->actorData[6], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 3, 1, 0);
    func_80802D04_chgameselect((ActorMarker *)arg0->actorData[6], 1);
    chgameselect_setDescription((ActorMarker *)arg0->actorData[5], 2);
    arg0->actorData[0] = 0;
}

void chgameselect_buildModeOptions(Actor *arg0, s32 arg1, s32 arg2) {
    s32 i;

    chgameselect_setOptionHeader(arg0->actorData[6], D_80808424_chgameselect[arg1].unk0, D_80808424_chgameselect[arg1].unk6);
    for (i = 0; i < D_80808424_chgameselect[arg1].unk0; i++) {
        chgameselect_setOptionEntry(arg0->actorData[6], i, D_80808424_chgameselect[arg1].unk1 + i, -1, D_80808424_chgameselect[arg1].unk3 >= 0 ? D_80808424_chgameselect[arg1].unk3 + i : -1, D_80808424_chgameselect[arg1].unk8 != NULL ? D_80808424_chgameselect[arg1].unk8[i] : 0x9D);
    }
    chgameselect_initOptionList(arg0->actorData[6], D_80808424_chgameselect[arg1].unk4, arg2, 4);
    chgameselect_setDescription((ActorMarker *)arg0->actorData[5], D_80808424_chgameselect[arg1].unk2);
    arg0->actorData[0] = arg1;
}

void chgameselect_buildModeList(s32 arg0,s32 arg1)
{
    chgameselect_buildModeOptions(arg0,0x1,arg1);
}

void chgameselect_buildStatusOptions(Actor *arg0, OptionState *arg1) {
    s32 i;
    s32 count;

    switch (arg0->actorData[0]) {
        case 0:
            for (i = 0; i != 3; i++) {
                _gcnewoption_setOptionText(arg1, i, i + 0xC);
                _gcnewoption_setOptionTextId(arg1, i, D_808083FC_chgameselect[i]);
                chgameselect_setControllerOption(arg1, i, 0);
            }
            _gcnewoption_setSelection(arg1, _gcstatusDll_getConfiguredPlayerCount() >= 2 ? _gcstatusDll_getConfiguredPlayerCount() - 2 : 0);
            break;
        case 4:
            count = _gcstatusDll_getConfiguredPlayerCount();
            for (i = 0; i < count; i++) {
                chgameselect_setScoreOption(arg1, i, chgameselect_getStatusMaxIndex(i), 0);
            }
            break;
        case 6:
            _gcnewoption_setOptionText(arg1, 0, 0);
            _gcnewoption_setOptionText(arg1, 1, 1);
            _gcnewoption_setOptionText(arg1, 2, 2);
            chgameselect_setRangeOption(arg1, 4, chgameselect_getSelectedStatus());
            if (_gcstatusDll_getConfiguredPlayerCount() < 3) {
                _gcnewoption_setOptionText(arg1, 3, 0xC);
                chgameselect_setOptionEnabled(arg1, 3, 0);
            } else {
                chgameselect_setRangeOption(arg1, 3, chgameselect_getAvailableStatusMask());
            }
            for (i = 0; i != 5; i++) {
                _gcnewoption_setOptionTextId(arg1, i, D_8080840C_chgameselect[i]);
            }
            _gcnewoption_setSelection(arg1, chgameselect_getStatusValue(arg0, 2));
            break;
    }
}

void chgameselect_updateStatusOptionInput(Actor *arg0, OptionState *arg1) {
    s32 i;
    s32 count;
    s32 buttons[6];
    f32 stick[2];
    Struct_chgameselect_569C *mem;

    switch (arg0->actorData[0]) {
        case 0:
            for (i = 0; i != 3; i++) {
                chgameselect_setControllerOption(arg1, i, 1);
            }
            break;
        case 4:
            count = _gcstatusDll_getConfiguredPlayerCount();
            mem = actor_getAdditionalMem(arg0, 1);
            for (i = 0; i < count; i++) {
                controller_getStick(i, stick);
                controller_getFaceButtons(i, buttons);
                switch (mem->unk0[i]) {
                    case 1:
                        if (timer_reachedZero(&mem->unk4[i])) {
                            mem->unk0[i] = 0;
                        }
                        break;
                    case 0:
                        if (buttons[0] == 1) {
                            mem->unk0[i] = 2;
                            _gcnewoption_highlightOption(arg1, i, 1);
                            chgameselect_playMoveSound();
                        } else if (stick[0] > 0.8f) {
                            chgameselect_moveScoreOption(arg1, i, 1);
                            mem->unk0[i] = 1;
                            mem->unk4[i] = 0.5f;
                        } else if (stick[0] < -0.8f) {
                            chgameselect_moveScoreOption(arg1, i, -1);
                            mem->unk0[i] = 1;
                            mem->unk4[i] = 0.5f;
                        }
                        break;
                    case 2:
                        if (buttons[1] == 1) {
                            mem->unk0[i] = 0;
                            _gcnewoption_highlightOption(arg1, i, 0);
                            chgameselect_playBackSound();
                        }
                        break;
                }
            }
            for (i = 0; i < count; i++) {
                if (mem->unk0[i] != 2) {
                    break;
                }
            }
            if (i == count) {
                if (chgameselect_updateOptionInput((ActorMarker *)arg0->actorData[6])) {
                    arg0->unk64_20 = TRUE;
                }
            }
            break;
        case 6:
            chgameselect_setDescription((ActorMarker *)arg0->actorData[3], _gcnewoption_getSelection(arg1) + 0x1E);
            break;
        default:
            if (controller_getStartFramesIfReady(0)) {
                if (chgameselect_updateOptionInput((ActorMarker *)arg0->actorData[6])) {
                    arg0->unk64_20 = TRUE;
                }
            }
            break;
    }
}

void chgameselect_startOptions(ActorMarker *);
void chgameselect_setOptionOutput(ActorMarker *);
void chgameselect_setStatusMask(s32);
void chgameselect_resetStatus();

s32 chgameselect_selectStatusOption(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 temp_a0;

    switch (arg0->actorData[0]) {
    default:
        return -1;
    case 0:
        if (_gcnewoption_isOptionUnavailable(arg1, arg2)) {
            chgameselect_playConfirmSound();
            return arg2 + 0x23;
        }
        chgameselect_setOptionOutput((ActorMarker *)arg0->actorData[6]);
        return -1;
    case 6:
        if (arg2 == 3 || arg2 == 4) {
            if (arg0->actorData[1] != -1) {
                temp_a0 = _gcnewoption_getOptionValue(arg1, arg2);
                if (arg2 == 3) {
                    chgameselect_setStatusMask(temp_a0);
                } else {
                    chgameselect_resetStatus(temp_a0);
                }
                arg0->actorData[1] = -1;
            } else {
                if (_gcnewoption_isOptionUnavailable(arg1, arg2)) {
                    chgameselect_playConfirmSound();
                    return 0x1E;
                }
                chgameselect_startOptions((ActorMarker *)arg0->actorData[6]);
                arg0->actorData[1] = arg2;
                return (arg2 == 3) ? 0x1F : 0x20;
            }
        }
        break;
    }
    chgameselect_setOptionOutput((ActorMarker *)arg0->actorData[6]);
    chgameselect_playCancelSound();
    return -1;
}

s32 chgameselect_getAvailableStatusMask(void);
s32 chgameselect_getSelectedStatus(void);
void chgameselect_setRangeOption(OptionState *arg0, s32 arg1, s32 arg2);

void chgameselect_updateStatusInput(Struct_ch_gameselect_arg0 *arg0, OptionState *arg1, s32 arg2) {
    s32 var_a3;

    var_a3 = arg0->unk18;
    switch (var_a3) {
    case 0:
        chgameselect_setOptionInput(arg0->unk30);
        break;
    case 6:
        if ((arg0->unk1C != -1) && (arg2 == arg0->unk1C)) {
            chgameselect_stopOptions(arg0->unk30);
            chgameselect_setDescription(arg0->unk2C, 9);
            arg0->unk1C = -1;
            if (arg2 == 3) {
                var_a3 = chgameselect_getAvailableStatusMask();
            } else {
                var_a3 = chgameselect_getSelectedStatus();
            }
            chgameselect_setRangeOption(arg1, arg2, var_a3);
        } else {
            chgameselect_setOptionInput(arg0->unk30);
        }
        break;
    }
}

void chgameselect_setControllerOption(OptionState *arg0, s32 arg1, s32 arg2) {
    if (chgameselect_findDisconnectedController() >= arg1 + 2) {
        chgameselect_setOptionOff(arg0, arg1, arg2);
    } else {
        chgameselect_setOptionEnabled(arg0, arg1, arg2);
    }
}

void chgameselect_buildFrontendOptions(Struct_ch_gameselect_arg0 *arg0, s32 arg1) {
    s32 pad_top;
    s32 sp30;
    s32 temp_s2;
    s32 var_s0;
    s32 var_s1;

    temp_s2 = _gcfrontend_getEntryCount(3);
    sp30 = _gcfrontend_getFirstEntry(3);
    chgameselect_setOptionHeader(arg0->unk30, temp_s2, 0);
    var_s1 = 0;
    if (temp_s2 > 0) {
        var_s0 = sp30;
        do {
            if (_gcfrontend_isEntryFlagSet(var_s0) != 0) {
                chgameselect_setOptionEntry(arg0->unk30, var_s0, var_s1, -1, -1, _gcfrontend_getEntryValue(var_s0));
            }
            var_s1 += 1;
            var_s0 += 1;
        } while (var_s1 != temp_s2);
    }
    chgameselect_initOptionList(arg0->unk30, 0x18E4, arg1, 0);
    chgameselect_setDescription((*(ActorMarker **)((s8 *)(arg0) + 0x2C)), 4U);
    arg0->unk18 = 2;
}

s32 chgameselect_getStatusValue(Struct_ch_gameselect_arg0 *, s32);
void chgameselect_updateStatusValue(Actor *, s32, s32);

void chgameselect_updateFrontendStatus(Actor *arg0, s32 arg1) {
    s32 sp34;
    s32 temp_v0;
    s32 sp2C;

    sp34 = FALSE;
    chgameselect_updateStatusValue(arg0, 1, arg0->actorData[2]);
    if (_gcstatusDll_getGameStatus() == 6) {
        _gcstatusDll_entrypoint_4(1);
    }
    chgameselect_updateStatusValue(arg0, 2, _gcstatusDll_getGameStatus() - 1);
    temp_v0 = chgameselect_getStatusValue((Struct_ch_gameselect_arg0 *) arg0, 2);
    if (temp_v0 == 2 || temp_v0 == 4) {
        sp34 = TRUE;
    }
    switch (temp_v0) {
        default:
            sp2C = temp_v0 + 5;
            break;
        case 3:
            sp2C = chgameselect_getAvailableStatusMask() + 0xA;
            break;
        case 4:
            sp2C = chgameselect_getSelectedStatus() + 0x14;
            break;
    }
    chgameselect_setOptionHeader(arg0->actorData[6], 4, 0);
    chgameselect_setOptionEntry(arg0->actorData[6], 0, 0, -1, -1, D_80808404_chgameselect[0]);
    chgameselect_setOptionEntry(arg0->actorData[6], 1, chgameselect_getStatusValue((Struct_ch_gameselect_arg0 *) arg0, 1) + 0x23, sp34 ? 0x26 : -1, -1, D_80808404_chgameselect[1]);
    chgameselect_setOptionEntry(arg0->actorData[6], 2, sp2C, -1, -1, D_80808404_chgameselect[2]);
    chgameselect_setOptionEntry(arg0->actorData[6], 3, chgameselect_getStatusValue((Struct_ch_gameselect_arg0 *) arg0, 3) + 0x1B, sp34 ? 0x27 : -1, -1, D_80808404_chgameselect[3]);
    chgameselect_initOptionList(arg0->actorData[6], 0x18F4, arg1, 4);
    chgameselect_setDescription(arg0->actorData[5], 6);
    arg0->actorData[0] = 3;
    func_80802D04_chgameselect(arg0->actorData[6], 1);
}

s32 chgameselect_getStatusValue(Struct_ch_gameselect_arg0 *arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 1:
        return arg0->unk20;
    case 2:
        return _gcstatusDll_getGameStatus() - 1;
    case 3:
        return _gcstatusDll_entrypoint_19() - 2;
    default:
        return 0;
    }
}

void chgameselect_setStatusValue(s32 arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        _gcstatusDll_setTargetScore(0xA);
        _gcstatusDll_setTimeLimitMinutes(0);
        return;
    case 1:
        _gcstatusDll_setTargetScore(0x14);
        _gcstatusDll_setTimeLimitMinutes(0);
        return;
    case 2:
        _gcstatusDll_setTargetScore(0);
        _gcstatusDll_setTimeLimitMinutes(2);
        return;
    case 3:
        _gcstatusDll_setTargetScore(0);
        _gcstatusDll_setTimeLimitMinutes(5);
        return;
    }
}

void chgameselect_setStatusValues(s32 arg0, s32 arg1) {
    switch (arg1) {                                 /* irregular */
    case 0:
        _gcstatusDll_setTargetScore(0xF);
        _gcstatusDll_setTimeLimitMinutes(0);
        return;
    case 1:
        _gcstatusDll_setTargetScore(0x1E);
        _gcstatusDll_setTimeLimitMinutes(0);
        return;
    case 2:
        _gcstatusDll_setTargetScore(0);
        _gcstatusDll_setTimeLimitMinutes(5);
        return;
    case 3:
        _gcstatusDll_setTargetScore(0);
        _gcstatusDll_setTimeLimitMinutes(0xA);
        return;
    }
}

void chgameselect_updateStatusValue(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 1:
            arg0->actorData[2] = arg2;
            switch (arg2) {
                case 0:
                    _gcstatusDll_setTargetScore(0xA);
                    _gcstatusDll_setTimeLimitMinutes(0);
                    break;
                case 1:
                    _gcstatusDll_setTargetScore(0x14);
                    _gcstatusDll_setTimeLimitMinutes(0);
                    break;
                case 2:
                    _gcstatusDll_setTargetScore(0);
                    _gcstatusDll_setTimeLimitMinutes(5);
                    break;
                case 3:
                    _gcstatusDll_setTargetScore(0);
                    _gcstatusDll_setTimeLimitMinutes(0xA);
                    break;
            }
            break;
        case 2:
            _gcstatusDll_entrypoint_4(arg2 + 1);
            switch (arg2) {
                case 2:
                case 4:
                    chgameselect_updateStatusValue(arg0, 1, 2);
                    _gcstatusDll_entrypoint_9(0);
                    break;
                case 3:
                default:
                    if (_gcstatusDll_entrypoint_19() == 0) {
                        _gcstatusDll_entrypoint_9(2);
                    }
                    break;
            }
            break;
        case 3:
            _gcstatusDll_entrypoint_9(arg2 + 2);
            break;
    }
}

void chgameselect_startScoreOptions(Actor *arg0) {
    chgameselect_createOptions(arg0->actorData[6], 0x18EF, _gcstatusDll_getConfiguredPlayerCount(), 0, 0);
    func_80802D04_chgameselect(arg0->actorData[6], 1);
    chgameselect_setDescription(arg0->actorData[5], 7);
    arg0->actorData[0] = 4;
    actor_resizeAdditionalMem(arg0, 1U, 0x14U);
}

void chgameselect_setScoreOption(OptionState *arg0, s32 arg1, s32 arg2, s32 arg3) {
    _gcnewoption_setOptionValue(arg0, arg1, arg2);
    _gcnewoption_setOptionText(arg0, arg1, arg1 * 10 + arg2);
    _gcnewoption_setOptionTextId(arg0, arg1, D_8080841C_chgameselect[arg2]);
    if (arg3 != 0) {
        _gczoomboxdata_playSound(D_8080841C_chgameselect[arg2]);
    }
}

s32 chgameselect_getStatusMaxIndex()
{
    return _gcstatusDll_getPlayerCharacter() - 1;
}

void chgameselect_setStatusCount(s32 arg0, s32 arg1)
{
    _gcstatusDll_setPlayerStatus(arg0, arg1 + 1);
}

void chgameselect_moveScoreOption(s32 arg0, s32 arg1, s32 arg2) {
    s32 idx = _gcnewoption_getOptionValue(arg0, arg1) + arg2;

    if ((idx == 2) && !flag_getValue(0xC0B)) {
        idx += arg2;
    }
    if (idx >= 5) {
        idx = 0;
    } else if (idx < 0) {
        idx = 4;
    }
    chgameselect_setScoreOption(arg0, arg1, idx, 1);
}

void chgameselect_updateStatusOptions(Actor *arg0, s32 arg1) {
    s32 temp_s1;
    s32 temp_v0;
    s32 var_s0;

    temp_v0 = _gcstatusDll_getConfiguredPlayerCount();
    temp_s1 = temp_v0;
    var_s0 = 0;
    (*(u8 *)((s8 *)(arg0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(arg0) + 0x65)) & 0xFFEF);
    if (temp_v0 > 0) {
        do {
            chgameselect_setStatusCount(var_s0, _gcnewoption_getOptionValue(arg1, var_s0));
            var_s0 += 1;
        } while (var_s0 < temp_s1);
    }
    chgameselect_freeOptions(arg0->actorData[6]);
    actor_resizeAdditionalMem(arg0, 1U, 0U);
}

void chgameselect_buildFrontendEntries(Struct_ch_gameselect_arg0 *arg0) {
    s32 temp_s2;
    s32 temp_s2_2;
    s32 var_s0;
    s32 var_s1;
    u32 temp_s3;

    temp_s3 = _gcfrontend_getEntryCount(3);
    temp_s2 = _gcfrontend_getFirstEntry(3);
    chgameselect_setOptionCount((*(ActorMarker **)((s8 *)(arg0) + 0x30)), temp_s3);
    var_s1 = 0;
    if ((s32) temp_s3 > 0) {
        var_s0 = temp_s2;
        do {
            if (_gcfrontend_isEntryFlagSet(var_s0) != 0) {
                temp_s2_2 = func_800AA274(var_s0);
                chgameselect_setOptionData((*(ActorMarker **)((s8 *)(arg0) + 0x30)), var_s0, var_s1, temp_s2_2, _gcfrontend_getEntryValue(var_s0));
            }
            var_s1 += 1;
            var_s0 += 1;
        } while (var_s1 != temp_s3);
    }
    chgameselect_initOptionEntries((*(ActorMarker **)((s8 *)(arg0) + 0x30)), 0x18E4, 0, 0);
    chgameselect_setDescription((*(ActorMarker **)((s8 *)(arg0) + 0x2C)), 5U);
    arg0->unk18 = 8;
}
                                 /* extern */

void chgameselect_updateCollectedScore(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg3 != 0xFC) {
        if ((arg3 != 0xFD) && (arg3 == 0xFE)) {
            jiggyscore_setCollected(arg2);
        }
    } else {
        jiggyscore_clearCollected(arg2);
    }
}

void chgameselect_resetFrontendEntries(s32 arg0) {
    s32 temp_s2;
    s32 temp_v0;
    s32 var_s0;
    s32 var_s1;

    jiggyscore_clearCollected(arg0);
    temp_s2 = _gcfrontend_getEntryCount(3);
    temp_v0 = _gcfrontend_getFirstEntry(3);
    var_s1 = 0;
    if (temp_s2 > 0) {
        var_s0 = temp_v0;
        do {
            if (_gcfrontend_isEntryFlagSet(var_s0) != 0) {
                jiggyscore_setCollected(var_s0);
            }
            var_s1 += 1;
            var_s0 += 1;
        } while (var_s1 != temp_s2);
    }
    chgameselect_buildScoreText(arg0);
}

void chgameselect_startFrontendEvent(Actor *arg0) {
    chgameselect_startActorTransition(7, 1);
    func_80108B04(arg0, 0x4B6U);
}

void chgameselect_buildScoreDisplay(Actor *arg0) {
    s32 total;
    s32 sp18;

    chgameselect_setTitle((ActorMarker *)arg0->actorData[5], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 0);
    if (jiggyscore_hasAlmostAllJiggies()) {
        total = jiggyscore_total();
        if (total == 1) {
            sp18 = 0;
            jiggyscore_clearCollected();
        } else if (chgameselect_countFrontendEntries() == total) {
            sp18 = 2;
            jiggyscore_clearCollected();
        } else {
            sp18 = 1;
        }
        jiggyscore_resetSelection();
        chgameselect_buildModeList(arg0, sp18);
        chgameselect_startActorTransition(4, 1);
    } else {
        chgameselect_buildScoreText(arg0);
    }
}

s32 chgameselect_countFrontendEntries(void) {
    s32 i;
    s32 total;
    s32 first;
    s32 count;

    count = 0;
    total = _gcfrontend_getEntryCount(3);
    first = _gcfrontend_getFirstEntry(3);
    for (i = 0; i < total; i++) {
        if (_gcfrontend_isEntryFlagSet(first + i)) {
            count++;
        }
    }
    return count;
}

void chgameselect_buildScoreText(Actor *arg0) {
    s32 temp;

    temp = jiggyscore_getCurrentIndex() + 1;
    B_80808550_chgameselect[0] = 0x18F2;
    B_80808550_chgameselect[1] = (jiggyscore_total() == temp + 1) ? 0x27 : temp;
    B_80808550_chgameselect[2] = 0x18E4;
    B_80808550_chgameselect[3] = jiggyscore_getNextFlag() - _gcfrontend_getFirstEntry(3);
    chgameselect_joinText(*(char **)&arg0->unk50, 2, B_80808550_chgameselect);
    string_concatChar(*(char **)&arg0->unk50, '!');
    chgameselect_setDefaultDescription((ActorMarker *)arg0->actorData[5], *(s32 *)&arg0->unk50);
    arg0->actorData[0] = 9;
}

void chgameselect_resetScoreDisplay(Struct_ch_gameselect_arg0 *arg0, s32 arg1) {
    if (arg0->unk18 == 9) {
        chgameselect_startNextScoreEntry(arg0);
    }
}

void chgameselect_startScoreMenu(Struct_ch_gameselect_arg0 *arg0) {
    chgameselect_createOptions(arg0->unk30, 0x18F0, 5, 1, 4);
    func_80802D04_chgameselect(arg0->unk30, 1);
    chgameselect_setDescription((*(ActorMarker **)((s8 *)(arg0) + 0x2C)), 9U);
    chgameselect_setTitle(arg0->unk24, 0x18F0, 0);
    arg0->unk18 = 6;
    arg0->unk1C = -1;
}

void chgameselect_closeOptions(Struct_ch_gameselect_arg0 *arg0, s32 arg1) {
    chgameselect_freeOptions((*(ActorMarker **)((s8 *)(arg0) + 0x30)));
    chgameselect_setTitle(arg0->unk24, 0, 0);
}

s32 chgameselect_getAvailableStatusMask(void) {
    s32 i;
    s32 count;
    s32 mask;
    s32 max;
    s32 temp;

    mask = 0;
    count = _gcstatusDll_getConfiguredPlayerCount();
    max = chgameselect_getStatusMaskLimit();
    for (i = 0; i < count; i++) {
        temp = _gcstatusDll_getPlayerTeam(i);
        if (temp < 4) {
            break;
        }
        if (temp == 4) {
            mask |= 1 << i;
        }
    }
    if (i < count) {
        _gcstatusDll_setPlayerTeam(0, 4);
        _gcstatusDll_setPlayerTeam(1, 5);
        _gcstatusDll_setPlayerTeam(2, 5);
        _gcstatusDll_setPlayerTeam(3, 5);
        mask = 1;
    }
    if (mask <= 0) {
        mask = 1;
    } else if (max < mask) {
        mask = max;
    }
    return mask - 1;
}

void chgameselect_setStatusMask(s32 arg0) {
    s32 i;

    for (i = 0; i != 4; i++) {
        _gcstatusDll_setPlayerTeam(i, ((1 << i) & (arg0 + 1)) ? 4 : 5);
    }
}

s32 chgameselect_getSelectedStatus(void) {
    s32 temp;

    temp = _gcstatusDll_getWinner();
    if (temp < 0) {
        temp = 0;
    } else if (temp >= _gcstatusDll_getConfiguredPlayerCount()) {
        temp = _gcstatusDll_getConfiguredPlayerCount() - 1;
    }
    return temp;
}

void chgameselect_resetStatus()
{
    _gcstatusDll_setWinner();
}

s32 chgameselect_getStatusMaskLimit(void) {
    return (1 << (_gcstatusDll_getConfiguredPlayerCount() + 0x1F)) - 1;
}

s32 chgameselect_getStatusCount()
{
    return _gcstatusDll_getConfiguredPlayerCount();
}

void chgameselect_setRangeOption(OptionState *arg0, s32 arg1, s32 arg2) {
    s32 v = (arg1 == 3) ? 5 : 15;

    _gcnewoption_setOptionValue(arg0, arg1, arg2);
    _gcnewoption_setOptionText(arg0, arg1, v + arg2);
}

void chgameselect_nextRangeOption(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 value;
    s32 count;

    value = _gcnewoption_getOptionValue(arg1, arg2) + 1;
    count = (arg2 == 3) ? chgameselect_getStatusMaskLimit() : chgameselect_getStatusCount();
    if (value >= count) {
        value = 0;
    }
    chgameselect_setRangeOption(arg1, arg2, value);
}

void chgameselect_previousRangeOption(Actor *arg0, OptionState *arg1, s32 arg2) {
    s32 value;
    s32 count;

    value = _gcnewoption_getOptionValue(arg1, arg2) - 1;
    count = (arg2 == 3) ? chgameselect_getStatusMaskLimit() : chgameselect_getStatusCount();
    if (value < 0) {
        value = count - 1;
    }
    chgameselect_setRangeOption(arg1, arg2, value);
}

ActorData* chgameselect_actor4B6_getActorData()
{
    return &D_808084B4_chgameselect;
}
void chgameselect_buildJiggyRankText(Actor *);
void timedFunc_sendMarkerEvent(f32, ActorMarker *, s32);
void _gczoombox_setHorizontalLayout(s32, s32, f32, f32, s32);

void chgameselect_actor4B6_init(Actor *actor) {
    Struct_chgameselect_6C54 *local;
    u32 i;

    local = actor_getAdditionalMem(actor, 0U);
    actor->unk6C_0 = _gcstatusDll_getConfiguredPlayerCount();
    for (i = 0; i < actor->unk6C_0; i++) {
        local->unk0[i] = _gczoombox_create(0x42 + (i * 0x26), 0xC, 2, 0, 0);
        _gczoombox_setHorizontalLayout(local->unk0[i], 0x41, 0.8f, 1.0f, 0);
        timedFunc_sendMarkerEvent((s32)i * 0.1f, actor->marker, i);
        local->unk10[i] = heap_alloc(0x100);
    }
    local->unk20 = heap_alloc(0x100);
    local->unk24 = local->unk26 = 0;
    chgameselect_buildJiggyRankText(actor);
}

s32 chgameselect_areEntriesEqual(Actor *arg0, s32 arg1);
void chgameselect_updateScoreColors(Actor *arg0);
void chgameselect_updateScoreDisplayState(Actor *arg0, u32 arg1);

void chgameselect_actor4B6_update(Actor *arg0) {
    u32 i;
    Struct_chgameselect_6C54 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++) {
        _gczoombox_update(mem->unk0[i]);
    }
    switch (arg0->unk70_10) {
        case 1:
            if (chgameselect_areEntriesEqual(arg0, 3)) {
                chgameselect_playSelectSound();
                chgameselect_updateScoreDisplayState(arg0, 2);
            }
            break;
        case 2:
            chgameselect_updateScoreColors(arg0);
            if (timer_reachedZero(&arg0->unk58) || controller_getButtonFrames(0, 0)) {
                chgameselect_updateScoreDisplayState(arg0, jiggyscore_total() >= 2 ? 3 : 6);
            }
            break;
        case 3:
            if (chgameselect_areEntriesEqual(arg0, 4)) {
                chgameselect_updateScoreDisplayState(arg0, 4);
            }
            break;
        case 4:
            if (chgameselect_areEntriesEqual(arg0, 3)) {
                chgameselect_updateScoreDisplayState(arg0, arg0->unk64_20 ? 5 : 2);
            }
            break;
        case 5:
            chgameselect_updateScoreColors(arg0);
            if (timer_reachedZero(&arg0->unk58) || controller_getButtonFrames(0, 0) == 1) {
                chgameselect_updateScoreDisplayState(arg0, 6);
            } else if (controller_getButtonFrames(0, 1) == 1) {
                chgameselect_updateScoreDisplayState(arg0, 3);
            }
            break;
        case 6:
            if (chgameselect_areEntriesEqual(arg0, 6)) {
                event_sendToActorByMarker(arg0->unk3C, 0x23, 0);
                actor_mark_delete(arg0);
            }
            break;
    }
}

void chgameselect_actor4B6_draw(Actor *arg0, GraphicsBuffers *arg1) {
    u32 i;
    Struct_chgameselect_6C54 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++) {
        _gczoombox_draw(mem->unk0[i], arg1);
    }
}

void chgameselect_actor4B6_free(Actor *arg0) {
    s32 i;
    Struct_chgameselect_6C54 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 4; i++) {
        if (mem->unk0[i] != 0) {
            _gczoombox_free(mem->unk0[i]);
        }
        if (mem->unk10[i] != NULL) {
            heap_free(mem->unk10[i]);
        }
    }
    if (mem->unk20 != NULL) {
        heap_free(mem->unk20);
    }
}

s32 chgameselect_actor4B6_eventHandler(Actor *arg0, s32 arg1, s32 arg2) {
    Struct_chgameselect_6C54 *mem;

    if (arg1 == 0x22) {
        mem = actor_getAdditionalMem(arg0, 0);
        _gczoombox_cancelTextStopRequest(mem->unk0[arg2]);
        _gczoombox_entrypoint_16(mem->unk0[arg2]);
        _gczoombox_entrypoint_9(mem->unk0[arg2]);
        _gczoombox_requestTextScroll(mem->unk0[arg2]);
    } else {
        return 0;
    }
    return 1;
}

void chgameselect_buildPlayerRankText(Actor *arg0, s32 (*arg1)(s32), s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 i;
    Struct_chgameselect_6C54 *mem;
    s32 scores[4];
    s32 order[4];

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++) {
        scores[i] = arg1(i);
        order[i] = i + 1;
    }
    if (arg6 != 0 || !jiggyscore_getSelectionState()) {
        _sumultiscore_sortDescending(scores, order, (s32)arg0->unk6C_0);
    } else {
        _sumultiscore_sortAscending(scores, order, arg0->unk6C_0);
    }
    for (i = 0; i < arg0->unk6C_0; i++) {
        B_80808560_chgameselect[0] = order[i];
        B_80808560_chgameselect[1] = scores[i];
        B_80808560_chgameselect[2] = (i > 0 && scores[i] == scores[i - 1]) ? B_80808560_chgameselect[2] : 4 - i;
        if (scores[i] == scores[0]) {
            mem->unk24 = i + 1;
        }
        if (arg5 != 0 && !arg0->unk64_19) {
            jiggyscore_addPlayerScore(order[i] - 1, B_80808560_chgameselect[2]);
        }
        chgameselect_formatText(mem->unk10[i], 0x18F3, (B_80808560_chgameselect[arg2] == 1) ? arg4 : arg3, 3, B_80808560_chgameselect);
        _gczoombox_setString(mem->unk0[i], mem->unk10[i]);
        _gczoombox_setColorComponents(mem->unk0[i], D_808084FC_chgameselect);
    }
    if (arg5 != 0) {
        arg0->unk64_19 = TRUE;
    }
}

void chgameselect_buildJiggyRankText(Actor *arg0) {
    ActorMarker *sp3C;
    Struct_ch_gameselect_sp38 *sp38;
    s32 sp34;

    sp3C = actorList_getFromMarker(arg0->unk3C)->actorData[5];
    sp38 = actor_getAdditionalMem(arg0, 0U);
    if (jiggyscore_total() == 1) {
        chgameselect_buildPlayerRankText(arg0, &jiggyscore_getPlayerScore, 1, 0x1E, 0x1F, 0, 0);
    } else {
        chgameselect_buildPlayerRankText(arg0, &jiggyscore_getPlayerScore, 2, 0x20, 0x21, 1, 0);
    }
    (*(s16 *)((s8 *)(&B_80808570_chgameselect) + 0)) = 0x18E4;
    sp34 = jiggyscore_getCurrentFlag();
    (*(s16 *)((s8 *)(&B_80808570_chgameselect) + 2)) = (s16) (sp34 - _gcfrontend_getFirstEntry(3));
    (*(s16 *)((s8 *)(&B_80808570_chgameselect) + 4)) = 0x18F3;
    (*(s16 *)((s8 *)(&B_80808570_chgameselect) + 6)) = 0x14;
    chgameselect_joinText(sp38->unk20, 2, &B_80808570_chgameselect);
    chgameselect_setDefaultDescription(sp3C, sp38->unk20);
    (*(u8 *)((s8 *)(arg0) + 0x65)) = (u8) ((*(u8 *)((s8 *)(arg0) + 0x65)) & 0xFFEF);
}

void chgameselect_buildScoreRankText(Actor *arg0) {
    ActorMarker *temp_s0;
    Struct_ch_gameselect_sp38 *sp30;

    temp_s0 = actorList_getFromMarker(arg0->unk3C)->actorData[5];
    chgameselect_buildPlayerRankText(arg0, &jiggyscore_getPlayerTotalScore, 1, 0x1E, 0x1F, 0, 1);
    if (jiggyscore_hasAlmostAllJiggies() != 0) {
        chgameselect_setTitle(temp_s0, 0x18F3, 0);
        chgameselect_setDescription(temp_s0, 0x16U);
    } else {
        sp30 = actor_getAdditionalMem(arg0, 0U);
        (*(s32 *)((s8 *)(&B_80808588_chgameselect) + 0)) = (s32) (jiggyscore_getCurrentIndex() + 1);
        (*(s32 *)((s8 *)(&B_80808588_chgameselect) + 4)) = jiggyscore_total();
        chgameselect_formatText(sp30->unk20, 0x18F3, 0x15, 2, &B_80808588_chgameselect);
        chgameselect_setTitle(temp_s0, 0, 0);
        chgameselect_setDefaultDescription(temp_s0, sp30->unk20);
    }
    ((Actor *)(arg0))->unk64_20 = 1;
}

typedef struct {
    s32 unk0[9];
    s16 unk24;
    s16 unk26;
} Struct_chgameselect_75D0;

void chgameselect_updateScoreDisplayState(Actor *arg0, u32 arg1) {
    u32 i;
    Struct_chgameselect_75D0 *temp_v1;

    temp_v1 = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 5:
            if (jiggyscore_hasAlmostAllJiggies() && temp_v1->unk26 == 0) {
                chgameselect_playSelectSound();
                temp_v1->unk26 = 1;
            }
            /* fallthrough */
        case 2:
            arg0->unk58 = 7.5f;
            break;
        case 3:
            for (i = 0; i < arg0->unk6C_0; i++) {
                _gczoombox_cancelTextScrollRequest(temp_v1->unk0[i]);
                _gczoombox_requestTextScrollStop(temp_v1->unk0[i]);
            }
            if (arg0->unk70_10 == 2) {
                chgameselect_buildScoreRankText(arg0);
            } else if (arg0->unk70_10 == 5) {
                chgameselect_buildJiggyRankText(arg0);
            }
            break;
        case 4:
            for (i = 0; i < arg0->unk6C_0; i++) {
                _gczoombox_cancelTextStopRequest(temp_v1->unk0[i]);
                _gczoombox_requestTextScroll(temp_v1->unk0[i]);
            }
            break;
        case 6:
            for (i = 0; i < arg0->unk6C_0; i++) {
                _gczoombox_closeImmediately(temp_v1->unk0[i]);
            }
            break;
    }
    func_80101FDC(arg0, arg1);
}

s32 chgameselect_areEntriesEqual(Actor *arg0, s32 arg1) {
    u32 i;
    Struct_chgameselect_6C54 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++) {
        if (_gczoombox_getState(mem->unk0[i]) != arg1) {
            return 0;
        }
    }
    return 1;
}

void chgameselect_updateScoreColors(Actor *arg0) {
    Struct_chgameselect_6C54 *mem;
    s32 value;
    s32 level;
    s32 raw;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    raw = func_8001211C() << 5;
    value = raw & 0x1FF;
    if (value >= 0x100) {
        value = 0x200 - value;
    }
    level = value / 2 + 0x7F;
    B_80808590_chgameselect[0] = B_80808590_chgameselect[1] = B_80808590_chgameselect[2] = level;
    for (i = 0; i < mem->unk24; i++) {
        _gczoombox_setColorComponents(mem->unk0[i], B_80808590_chgameselect);
    }
}

ActorData* chgameselect_actor4B9_getActorData()
{
    return &D_80808504_chgameselect;
}

void chgameselect_actor4B9_init(Actor* arg0)
{
    arg0->unk6C_0 = 0;
}

void chgameselect_actor4B9_update(Actor *arg0) {
    f32 sp34[3];
    f32 sp28[3];

    if (arg0->unk70_10 == 2) {
        arg0->actorDataf[7] += arg0->actorDataf[3] * time_getDelta();
        if (arg0->actorDataf[7] >= 1.0f) {
            arg0->actorDataf[7] = 1.0f;
            func_80101FDC(arg0, 1);
        }
        ml_vec3f_interpolate(sp34, arg0->position, &arg0->actorDataf[0], arg0->actorDataf[7]);
        ml_vec3f_lerpAngles(sp28, arg0->rotation, &arg0->actorDataf[4], arg0->actorDataf[7]);
        coords_setCameraTransform(sp34, sp28);
        event_sendToActorsOfType(0x4AB, 0x23, 0);
    }
}

void chgameselect_actor4B9_free(s32 arg0) 
{
}

s32 chgameselect_actor4B9_eventHandler(ActorMarker *arg0, s32 arg1, Struct_chgameselect_79D0 arg2) {
    if (arg1 == 0x21) {
        chgameselect_setActorTransform(arg0, arg2.unk2, arg2.unk0);
    } else {
        return 0;
    }
    return 1;
}

void chgameselect_setActorTransform(Actor *arg0, s32 arg1, s32 arg2) {
    f32 distance;
    f32 sp40[3];
    f32 sp34[3];

    coords_setView((s32)arg0->position, (s32)arg0->rotation);
    cadbmgr_setCurrentNode(arg1);
    _cadbfunc_getPosition((s32 *)&arg0->actorDataf[0]);
    _cadbfunc_getRotation((s32 *)&arg0->actorDataf[4]);
    distance = ml_vec3f_distance(arg0->position, &arg0->actorDataf[0]);
    switch (arg2) {
        case 0:
            arg0->actorDataf[7] = 1;
            arg0->unk6C_0 = arg1;
            arg0->unk64_20 = FALSE;
            arg0->actorDataf[3] = 1.0f;
            break;
        case 1:
            arg0->actorDataf[7] = 0.0f;
            arg0->unk6C_0 = arg1;
            arg0->unk64_20 = FALSE;
            arg0->actorDataf[3] = 1.0f;
            break;
        case 2:
            cadbmgr_setCurrentNode(arg0->unk6C_0);
            _cadbfunc_getPosition((s32 *)sp40);
            _cadbfunc_getRotation((s32 *)sp34);
            ml_vec3f_interpolate(&arg0->actorDataf[0], sp40, &arg0->actorDataf[0], 0.3f);
            ml_vec3f_lerpAngles(&arg0->actorDataf[4], sp34, &arg0->actorDataf[4], 0.3f);
            arg0->actorDataf[7] = 0.0f;
            if (arg0->unk64_20) {
                distance = ml_vec3f_distance(arg0->position, &arg0->actorDataf[0]);
                arg0->actorDataf[3] = 320.0f / distance;
            } else {
                arg0->actorDataf[3] = 1.6666666f;
            }
            arg0->unk64_20 = TRUE;
            break;
        case 3:
            arg0->actorDataf[7] = 0.0f;
            arg0->unk6C_0 = arg1;
            arg0->actorDataf[3] = 1.6666666f;
            arg0->unk64_20 = FALSE;
            break;
    }
    if (distance < 0.01f) {
        func_80101FDC(arg0, 1);
    } else {
        func_80101FDC(arg0, 2);
    }
}

