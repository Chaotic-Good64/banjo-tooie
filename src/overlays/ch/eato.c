#include "ch/cheato.h"
#include "gameflags.h"

extern f32 D_80800E50_chcheato[4];
extern ActorData D_80800E98_chcheato;
extern s32 D_80800EE0_chcheato;
extern s16 D_80800EE6_chcheato;
extern s16 D_80800EF4_chcheato;
extern f32 D_80800EFC_chcheato[2];
extern s16 D_80800F04_chcheato[2];
extern s32 D_80800F08_chcheato;
extern s16 D_80800F20_chcheato[3];
extern s16 D_80800F28_chcheato[3];
extern u32 _gcnewoption_entrypoint_16;
void chcheato_updateDialogue(Actor*);
void chcheato_handleDialogueEvent(Actor*, s32, s32);
void chcheato_playAnimationSounds(Actor*);
void chcheato_updateMusic(Actor*);
s32 chcheato_getCheatDialogId(s32*);
s32 chcheato_getCheatDialogue(void);
void chcheato_updateOptionLayout(OptionState*, s32);
void chcheato_handleOptionEvent(Actor*, OptionState*, s32, s32);
void chcheato_startCheatOptions(Actor*);
s32 chcheato_findNextCheat();
s32 chcheato_countTypedCheats(void);
s32 chcheato_handleCameraEvent(Actor*, s32, s32);
void chcheato_stopCamera(Actor*);
void chcheato_startCamera(Actor*,s32,s32);

ActorData* chcheato_getActorData(void) {
    return &D_80800E98_chcheato;
}

void chcheato_init(Actor* arg0)
{
    _subaddieitem_init(actor_getAdditionalMem(arg0, 1U), 0x4E3U, -1, 3);
    _subaddieitem_setType(actor_getAdditionalMem(arg0, 1U), 5);
    actor_setDrawListMask(arg0, 9U);
}

void chcheato_update(Actor* arg0)
{
    f32 sp34[3];

    _sudeflect_updateSphereCollisions(arg0->position, 150.0f, 150.0f, 0xA);
    chcheato_playAnimationSounds(arg0);
    chcheato_updateMusic(arg0);
    inventory_showValue(0x4A);
    switch (arg0->unk70_10)
    {
    case 1:
        if (!(arg0->unk64_19) && (player_hasTarget() != 0))
        {
            arg0->unk54 = func_8010CD28(arg0);
            actor_turnToIdealYaw(arg0, 4.0f);
            chcheato_updateDialogue(arg0);
            return;
        }
    default:
        return;
    case 3:
        actor_getCenterPosition(arg0, sp34);
        if (_subaddieitem_updateInteraction(arg0, sp34, actor_getAdditionalMem(arg0, 1U)) != 0)
        {
            func_80102424(arg0, 2);
            _subaddiedialog_show(arg0->marker, 0x115DU, 0xEU, arg0->position, 0x37U);
            return;
        }
        break;
    case 4:
        if (func_800C0638() == 0)
        {
            chcheato_startCamera(arg0, 2, 1);
            chcheato_startCheatOptions(arg0);
            return;
        }
        break;
    case 5:
        _gcnewoption_update(actor_getAdditionalMem(arg0, 0U));
        return;
    case 6:
        _gcnewoption_freeActor((OptionState*)arg0, 0U);
        func_80090708(0);
        func_80102424(arg0, 1);
        chcheato_stopCamera(arg0);
        break;
    }
}

s32 chcheato_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        chcheato_handleDialogueEvent(arg0, ((s16*)(&arg2))[0], ((s16*)(&arg2))[1]);
        break;
    case 0x49:
        if (arg2 == 1)
        {
            arg0->unk64_19 = 1;
            _subaddiedialog_show(arg0->marker, 0x1143U, 4U, arg0->position, 0x37U);
            _capod_entrypoint_13(arg0->marker, NULL, 1U, 0x830U);
        }
        break;
    case 0x20:
        chcheato_handleOptionEvent(arg0, event_getPointerArg(), ((s16*)(&arg2))[0], ((s16*)(&arg2))[1]);
        break;
    case 0x52:
        _gcdialogcamera_setScaledView(D_80800E50_chcheato, arg0->scale);
        break;
    case EVENT_95_ACTOR_SPAWNED:
        arg0->unk64_20 = 0;
        break;
    case 0x57:
        return chcheato_handleCameraEvent(arg0, arg2 & 0xFFFF, (s32)((u32)(arg2 & 0xFFFF0000) >> 0x10));
    default:
        return 0;
    }
    return 1;
}

void chcheato_drawOptions(Actor* arg0, void* arg1)
{
    if (actor_getDrawListIndex() == 3)
    {
        if (arg0->unk70_10 == 5)
        {
            _gcnewoption_draw(actor_getAdditionalMem(arg0, 0U), arg1);
        }
    }
    else
    {
        func_80101870(arg0, arg1);
    }
}

void chcheato_updateDialogue(Actor* arg0)
{
    s32 sp1C;
    s32 temp_v0;

    sp1C = 0xE;
    D_80800EE6_chcheato = chcheato_getCheatDialogId(&sp1C);
    D_80800EF4_chcheato = (s16)sp1C;
    temp_v0 = _subaddiedialog_tryStartConfiguredDialog(arg0, arg0->position, &D_80800EE0_chcheato);
    if ((temp_v0 != 0) && (temp_v0 != 0x1208))
    {
        chcheato_startCamera(arg0, 3, 0);
    }
}

void chcheato_handleDialogueEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp2C;

    switch (arg1)
    {
    case 0x1144:
        _subaddieitem_lockControls(actor_getAdditionalMem(arg0, 1U));
        func_80102424(arg0, 3);
        return;
    case 0x115D:
        _subaddiedialog_show(arg0->marker, chcheato_getCheatDialogue(), 0xEU, arg0->position, 0x37U);
        return;
    case 0x1142:
        if (inventory_getValue(0x4A) != 0)
        {
            sp2C = 0xE;
            _subaddiedialog_show(arg0->marker, chcheato_getCheatDialogId(&sp2C), sp2C, arg0->position, 0x37U);
            return;
        }
        func_800C01A8(0x64, 0);
        func_800C0850();
        func_80102424(arg0, 1);
        chcheato_stopCamera(arg0);
        return;
    case 0x1145:
        if (chcheato_countTypedCheats() != 0)
        {
            func_80102424(arg0, 4);
            return;
        }
        func_80102424(arg0, 1);
        chcheato_stopCamera(arg0);
        return;
    case 0x1147:
        func_80102424(arg0, 4);
        return;
    case 0x1148:
        flag_setValueTrue(FLAG_069_FTT_CHEATO_CODE_CHAMBER_CLUE_GIVEN);
        if (chcheato_countTypedCheats() != 0)
        {
            func_80102424(arg0, 4);
            return;
        }
        func_80102424(arg0, 1);
        chcheato_stopCamera(arg0);
        return;
    case 0x114B:
    case 0x114C:
    case 0x114D:
    case 0x114E:
    case 0x114F:
        if ((inventory_getValue(0x4A) >= 5) && (chcheato_findNextCheat() != -1))
        {
            _subaddieitem_lockControls(actor_getAdditionalMem(arg0, 1U));
            func_80102424(arg0, 3);
            return;
        }
        if (flag_getValue(FLAG_069_FTT_CHEATO_CODE_CHAMBER_CLUE_GIVEN) == 0)
        {
            _subaddiedialog_show(arg0->marker, 0x1148U, 0xEU, arg0->position, 0x37U);
            return;
        }
        _subaddiedialog_show(arg0->marker, 0x115EU, 0xEU, arg0->position, 0x37U);
        return;
    case 0x1143:
        _capod_entrypoint_14();
        _glcutDll_finishMapTransition();
        return;
    case 0x115E:
        func_80102424(arg0, 4);
        return;
    default:
        func_80102424(arg0, 1);
        chcheato_stopCamera(arg0);
        return;
    }
}

void chcheato_playAnimationSounds(Actor* arg0)
{
    f32 sp44[2] = D_80800EFC_chcheato;
    //f32* var_s1;
    s16 temp[2] = D_80800F04_chcheato;
    s32 var_s0;

    for (var_s0 = 0; var_s0 < 2; var_s0++)
    {
        if (actor_isAnimAt(arg0, sp44[var_s0]) != 0)
        {
            sfxsource_setSoundId(temp[var_s0]);
            _subaddieaudioquick_playSound(arg0, arg0->position, &D_80800F08_chcheato);
        }
    }
}

void chcheato_updateMusic(Actor* arg0)
{
    s32 temp_v0;

    temp_v0 = player_isCachedWithinRange(arg0->position, 0x2EEU);
    if (!(arg0->unk64_20))
    {
        if (temp_v0 != 0)
        {
            comusic_restartTrack(0x44U, 0U);
            comusic_fadeTrack(0x44U, -1U, 0x1F4U);
            arg0->unk64_20 = 1;
        }
    }
    else if (temp_v0 == 0)
    {
        comusic_fadeTrack(0x44U, 0U, 0x1F4U);
        comusic_stopTrackWhenSilent(0x44U);
        arg0->unk64_20 = 0;
    }
}


s32 chcheato_getCheatDialogId(s32* arg0)
{
    s32 sp1C;
    s32 var_v0;

    sp1C = inventory_getValue(0x4A);
    if (chcheato_findNextCheat() == -1)
    {
        return 0x1147;
    }

    if (sp1C < 5)
    {
        *arg0 |= 1;
        return 0x1145;

    }
    return 0x1144;
}

s32 chcheato_getCheatDialogue(void)
{
    s32 temp_v0;
    temp_v0 = chcheato_findNextCheat();
    cheat_setTypeable(temp_v0);
    return temp_v0 + 0x114A;
}


void chcheato_updateOptionLayout(OptionState* arg0, s32 arg1)
{
    s32 temp;
    if (_gcnewoption_isOptionOff() != 0)
    {
        s16 sp2C[3] = D_80800F20_chcheato;
        _gcnewoption_setOptionColor(arg0, arg1, sp2C);
        _gcnewoption_setOptionText(arg0, arg1, ((arg1 * 2) + 3));
    }
    else if (_gcnewoption_isOptionUnavailable(arg0, (s32)arg1) != 0)
    {
        s16 sp24[3] = D_80800F28_chcheato;
        _gcnewoption_setOptionColor(arg0, arg1, sp24);
        _gcnewoption_setOptionText(arg0, arg1, ((arg1 * 2) + 4));
    }
}

void chcheato_initOptionTitle(s32 arg0, OptionState* arg1)
{
    _gcnewoption_setTitleScroll(arg1, 0U, 1U, 2U, 4.0f);
    _gcnewoption_setLayout(arg1, 0x41, 0x22, 0x20U, 0.8f, 1.0f);
    _gcnewoption_setTitleTextId(arg1, 0x37U);
}

void chcheato_updateOptions(OptionState* arg0)
{
    s32 temp_s1;
    s32 temp_v0;
    s32 var_s0;

    temp_v0 = chcheato_countTypedCheats();
    var_s0 = 0;
    for (var_s0 = 0; var_s0 < temp_v0; var_s0++)
    {
        temp_s1 = var_s0 + 1;
        if (cheat_isAvailable(temp_s1) != 0)
        {
            _gcnewoption_setOptionOff(arg0, var_s0);
        }
        else
        {
            _gcnewoption_setOptionUnavailable(arg0, var_s0);
        }
        chcheato_updateOptionLayout(arg0, var_s0);
        _gcnewoption_setOptionTextId(arg0, (s32)var_s0, cheat_getUnlockFlag(temp_s1));
    }

}

void chcheato_handleOptionEvent(Actor* arg0, OptionState* arg1, s32 arg2, s32 arg3)
{
    switch (arg3)
    {
    case 0:
        chcheato_updateOptions(arg1);
        return;
    case 2:
        func_80102424(arg0, 6);
        return;
    }
}

void chcheato_startCheatOptions(Actor* arg0)
{
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    OptionState* temp_s0;

    sp2C = chcheato_countTypedCheats();
    _gcnewoption_initActor(arg0, 0U, &_gcnewoption_entrypoint_16, (u32)&_gcnewoption_setNoTitle, 0x1849);
    temp_s0 = actor_getAdditionalMem(arg0, 0U);
    _gcnewoption_setOptionCount(temp_s0, ml_min_i(5, sp2C));
    _gcnewoption_setTotalOptionCount(temp_s0, (u32)sp2C);
    _gcnewoption_setMode(temp_s0, 1U);
    chcheato_initOptionTitle((s32)arg0, temp_s0);
    _gcnewoption_start(temp_s0);
    func_80102424(arg0, 5);
    func_80090708(2);
}

s32 chcheato_findNextCheat(void) {
    s32 var_s0;

    for (var_s0 = 1; var_s0 < 6; var_s0++)
    {
        if (cheat_isTypeable(var_s0) == 0)
        {
            return var_s0;
        }
    }
    return -1;
}

s32 chcheato_countTypedCheats(void)
{
    s32 var_s0;
    s32 var_s1;
    var_s1 = 0;
    for (var_s0 = 1; var_s0 < 6; var_s0++)
    {
        if (cheat_isTypeable(var_s0) != 0)
        {
            var_s1 += 1;
        }
    }
    return var_s1;
}

s32 chcheato_handleCameraEvent(Actor* arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_isDialogStateDifferent(arg1, arg2) != 0)
    {
        if ((arg0->unk6C_0) != 2)
        {
            chcheato_startCamera(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void chcheato_stopCamera(Actor* arg0)
{
    if (arg0->unk6C_0)
    {
        _capod_entrypoint_3(0U);
        arg0->unk6C_0 = 0;
    }
}

void chcheato_startCamera(Actor* arg0, s32 arg1, s32 arg2)
{

    switch (arg0->unk6C_0)
    {
    case 0:
        _capod_entrypoint_2(arg0->marker, 0x19U, 0);
    case 1:
        _capod_entrypoint_8(1);
        arg0->unk6C_0 = 2;
        _gcdialogcamera_setScaledView(D_80800E50_chcheato, arg0->scale);
        _gcdialogcamera_setFocusPosition(arg0->position);
        _gcdialogcamera_setFocusRotation(arg0->rotation);
        _gcdialogcamera_updatePlayerCamera();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}
