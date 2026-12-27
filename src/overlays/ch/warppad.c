#include "ch/warppad.h"

#define WARPPAD_DATA(arg0) ((WarppadActorData*)(arg0->actorData))

extern u8 D_8012762C;

extern ActorData D_808012FC_chwarppad;
extern f32 D_8080134C_chwarppad[3];
extern u8 D_80801080_chwarppad[0x20];
extern D_808010A0 D_808010A0_chwarppad[4];
extern D_808010B0 D_808010B0_chwarppad[31];
extern u32 D_80801344_chwarppad;

ActorData* chwarppad_getActorData(void) {
    return &D_808012FC_chwarppad;
}

void chwarppad_draw(Actor* arg0, GraphicsBuffers* arg1)
{
    OptionState* temp_v0;

    if (actor_getDrawListIndex() == 3)
    {
        temp_v0 = (OptionState*)actor_getAdditionalMem(arg0, 0U);
        if (temp_v0 != NULL)
        {
            _gcnewoption_draw(temp_v0, arg1);
        }
    }
    else
    {
        func_80101870(arg0, arg1);
    }
}

//Is the warppad at index available
s32 chwarppad_isPadUnlocked(Actor* arg0, s32 warppadIndex)
{
    if ((arg0->unk74_7 == (warppadIndex + 0x32)))
    {
        return 0;
    }
    return flag_getValue((WARPPAD_DATA(arg0)->unk14 * 5) + warppadIndex + 0x3AB);
}
//Get the number of warppads unlocked in the level
s32 chwarppad_getUnlockedCount(Actor* arg0)
{
    s32 i;
    s32 numPads;

    numPads = 0;
    for (i = 1; i <= WARPPAD_DATA(arg0)->unk4; i++)
    {
        if (chwarppad_isPadUnlocked(arg0, i) != 0)
        {
            numPads += 1;
        }
    }
    return numPads;
}

void chwarppad_updateOptionLabels(Actor* arg0, OptionState* arg1)
{
    s32 i;
    s32 var_s1;

    var_s1 = 0;
    _gcnewoption_setTitleTextId(arg1, 0x6F);

    for (i = 1; i <= WARPPAD_DATA(arg0)->unk4; i++)
    {
        if (chwarppad_isPadUnlocked(arg0, i) != 0)
        {
            _gcnewoption_setOptionTextId(arg1, var_s1, (s16)(&D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk10])[i].unk5);
            var_s1 += 1;
        }
    }
}

void chwarppad_updateOptions(Actor* arg0, OptionState* arg1)
{
    s32 var_s0;
    u32 var_s1 = 0;

    for (var_s0 = 1; WARPPAD_DATA(arg0)->unk4 >= var_s0; var_s0++)
    {
        if (chwarppad_isPadUnlocked(arg0, var_s0) != 0)
        {
            _gcnewoption_setOptionText(arg1, var_s1, (var_s0 + 9));
            if (activePlayer_includedInTransformMask(D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk10 + var_s0].unk8) != 0)
            {
                _gcnewoption_setOptionUnavailable(arg1, var_s1);
                _gcnewoption_setOptionColor(arg1, var_s1, &D_80801344_chwarppad);
            }
            var_s1++;
        }
    }
}

s32 chwarppad_getPadIndex(Actor* arg0, s32 arg1)
{
    s32 var_s0;
    s32 var_s1;

    var_s1 = 0;
    var_s0 = 1;
    for (var_s0 = 1; WARPPAD_DATA(arg0)->unk4 >= var_s0; var_s0++)
    {
        if (chwarppad_isPadUnlocked(arg0, var_s0) != 0)
        {
            if (var_s1 == arg1)
            {
                return var_s0;
            }
            var_s1 += 1;
        }
    }
    return -1;
}

//Is this warp pad active
s32 chwarppad_isCurrentPadActive(Actor* arg0)
{
    return flag_getValue(WARPPAD_DATA(arg0)->unk14 * 5 + (arg0->unk74_7) + 0x379);
}

//Enable warppad
void chwarppad_unlockPad(Actor* arg0)
{
    flag_setValueTrue(WARPPAD_DATA(arg0)->unk14 * 5 + (arg0->unk74_7) + 0x379);
    _subaddiefade_setFadeInMode(arg0);
    _chappearfx_queueSpawn(arg0, 2, 3, 0.8f);
}

void chwarppad_setState(Actor* arg0, u32 arg1)
{
    s32 temp_v0;
    OptionState* sp28;
    //If we want to change the warp pad state
    if (arg1 != arg0->unk70_10)
    {
        switch (arg0->unk70_10) //Check previous state
        {
        case 2: //We Just activated a warp pad
            if (flag_getValue(FLAG_3EE_FTT_FIRST_WARP_AVAILABLE) == 0)
            {
                //Enable Movement
                func_80090708(0);
            }
            if (chwarppad_getUnlockedCount(arg0) > 0)
            {
                flag_setValueTrue(FLAG_3EE_FTT_FIRST_WARP_AVAILABLE);
            }
            break;
        case 3: //Close the option menu
            _gcnewoption_freeActor((OptionState*)arg0, 0U);
            //Enable Movement
            func_80090708(0);
            actor_setDrawListMask(arg0, 2);
            break;
        }
        arg0->unk70_10 = arg1;
        switch (arg1)
        {
        case 2: //This warp pad was disabled and someone walked near it
            if (flag_getValue(FLAG_3EE_FTT_FIRST_WARP_AVAILABLE) == 0)
            {
                //Disable Movement
                func_80090708(1);
                return;
            }
            chwarppad_unlockPad(arg0);
            return;
        case 3:
            //Open the options menu
            temp_v0 = chwarppad_getUnlockedCount(arg0);
            _gcnewoption_initActor(arg0, 0, &_gcnewoption_setNoTitle, 0, WARPPAD_DATA(arg0)->unk14 + 0x185A);
            sp28 = actor_getAdditionalMem(arg0, 0U);
            comusic_updateModeFade(1U);
            //If the number of warppads exceeds 4 only show up to 4 at a time
            _gcnewoption_setOptionCount(sp28, temp_v0 >= 5 ? 4 : temp_v0);
            _gcnewoption_setTotalOptionCount(sp28, temp_v0);
            _gcnewoption_setMode(sp28, 0U);
            chwarppad_updateOptionLabels(arg0, sp28);
            _gcnewoption_setTitleScroll(sp28, 0, 0, 0, 0.0f);
            _gcnewoption_setLayout(sp28, 0x41, 0x22, 0x20U, 0.8f, 1.0f);
            _gcnewoption_setTransitionDelay(sp28, 0.1f);
            _gcnewoption_start(sp28);
            func_80090708(2);
            chwarppad_updateCamera(arg0, 5, 1);
            actor_setDrawListMask(arg0, 0xA);
            return;
        case 4: //Actually Warp
            flag_setValueTrue(FLAG3_9FE_WARPING_VIA_WARPPAD);
            _gcgoto_warpToMap(chwarppad_getMapId(D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk18 + WARPPAD_DATA(arg0)->unk10].unk0), D_808010B0_chwarppad[WARPPAD_DATA(arg0)->unk18 + WARPPAD_DATA(arg0)->unk10].unk4);
            break;
        }
    }
}

s16 chwarppad_getDestinationText(s32 arg0)
{
    TransformationId temp_v0;
    u32 temp_a2;
    s32 var_a1;

    temp_a2 = D_8012762C;
    //Get Transformation
    temp_v0 = activePlayer_getTransformation();
    for (var_a1 = 0; D_808010A0_chwarppad[var_a1].unk2 != 0; var_a1++)
    {
        if ((temp_a2 == D_808010A0_chwarppad[var_a1].unk2) && (temp_v0 == D_808010A0_chwarppad[var_a1].unk3))
        {
            return D_808010A0_chwarppad[var_a1].unk0;
        }
    }
    return D_808010A0_chwarppad[var_a1].unk0;
}

void chwarppad_update(Actor* arg0)
{

    s32 numUnlockedWarppads;
    s32 controlledCharacter;
    s32 sp34;

    flag_setValueFalse(FLAG3_9FE_WARPING_VIA_WARPPAD);
    switch (arg0->unk70_10)
    {
    case 1: //If we are standing near the warppad
        if (player_isPointInTargetCylinder(arg0->position, 0xFA, 0xC8, -0x32) != 0)
        {
            numUnlockedWarppads = chwarppad_getUnlockedCount(arg0);
            controlledCharacter = character_getActiveIndex();
            if (chwarppad_isCurrentPadActive(arg0) == 0)
            {
                //Activate Warp Pad
                chwarppad_setState(arg0, 2U);
            }
            else if ((numUnlockedWarppads > 0) && (character_includedInTransformMask(controlledCharacter, *(s32*)&(D_80801080_chwarppad - 0x220)[(WARPPAD_DATA(arg0)->unk10 * 0xC) + ((arg0->unk74_7) * 0xC)]) == 0) && (_subaddiedialog_isPlayerPressingButton(arg0->position, 0x64, 4) != 0))
            {
                //Open the Options Menu
                chwarppad_setState(arg0, 3U);
            }
            //Handles when you press the B button while standing near the warppad
            else if ((controller_getButtonFrames(0, 1) == 1) && (character_isControlsLocked(controlledCharacter) == 0) && (character_canStartAction(controlledCharacter, -1, 4) != 0))
            {
                if (numUnlockedWarppads > 0)
                {
                    if (character_includedInTransformMask(controlledCharacter, *(s32*)&(D_80801080_chwarppad - 0x220)[(WARPPAD_DATA(arg0)->unk10) * 0xC + ((arg0->unk74_7)) * 0xC]) != 0) 
                    {
                        sp34 = chwarppad_getDestinationText((s32)arg0);
                    }
                    else
                    {
                        sp34 = 0xCF0;
                    }
                }
                else
                {
                    sp34 = 0xCEF;
                }
                chwarppad_updateCamera(arg0, 5, 1);
                _subaddiedialog_show(arg0->marker, sp34, 0xF, NULL, 0);
            }
        }
        break;
    case 2:
        if ((flag_getValue(FLAG_3EE_FTT_FIRST_WARP_AVAILABLE) == 0) && !(arg0->unk74_30))
        {
            if (_subaddiedialog_show(arg0->marker, chwarppad_getUnlockedCount(arg0) == 0 ? 0xCED : 0xCEE, 0xA, arg0->position, 0) != 0)
            {
                arg0->unk74_30 = 1;
                chwarppad_unlockPad(arg0);
                if (character_includedInTransformMask(character_getActiveIndex(), ALLOW_TREXLARGE | ALLOW_GOLDENGOLIATH) == 0)
                {
                    chwarppad_updateCamera(arg0, 4, 1);
                }
            }
        }
        if (_subaddiefade_getAlpha(arg0) == 0xFF)
        {
            chwarppad_setState(arg0, 1U);
        }
        break;
    case 3:
        _gcnewoption_update(actor_getAdditionalMem(arg0, 0U));
        break;
    }
    if (arg0->unk64_19)
    {
        arg0->unk64_19 = 0;
    }
}

s32 chwarppad_eventHandler(Actor* arg0, u32 arg1, s32 arg2)
{
    switch (arg1)
    {
        case EVENT_91_ACTOR_STOOD_ON:
            arg0->unk64_19 = 1;
        case EVENT_95_ACTOR_SPAWNED:
            break;
        case EVENT_2E_ACTOR_DIALOG_ENDED:
            chwarppad_stopDialogCamera(arg0, *(s16*)&arg2, *((s16*)&arg2 + 1));
            break;
        case 0x20:
            chwarppad_updateMenuEvent(arg0, (OptionState*)event_getPointerArg(), *(s16*)&arg2, *((s16*)&arg2 + 1));
            break;
        default:
            return 0;
    }
    return 1;
}

void chwarppad_stopDialogCamera(Actor* arg0, s32 arg1, s32 arg2)
{
    chwarppad_stopCamera(arg0);
}

u8 chwarppad_getTransformationIcon(s32 arg0)
{
    s32 temp_v0;
    u8 var_a0;
    u32 var_v1 = 0;
    //Get Transformation
    temp_v0 = activePlayer_getTransformation();
    var_a0 = D_80801080_chwarppad[0];
    for (var_v1 = 0; D_80801080_chwarppad[var_v1] != 0; var_v1 += 2)
    {
        if (temp_v0 == D_80801080_chwarppad[var_v1])
        {
            return D_80801080_chwarppad[var_v1 + 1];
        }
    }
    return 0;
}

void chwarppad_updateMenuEvent(Actor* arg0, OptionState* arg1, s32 arg2, s32 arg3)
{
    u32 sp24;
    u32 temp_v0;
    switch (arg3)
    {
    case 3:
        sp24 = chwarppad_getPadIndex(arg0, arg2);
        if (_gcnewoption_isOptionUnavailable(arg1, arg2) != 0)
        {
            temp_v0 = chwarppad_getTransformationIcon((s32)arg0);
            if (temp_v0 != 0)
            {
                _gcnewoption_setTitleText(arg1, temp_v0);
            }
        }
        else
        {
            WARPPAD_DATA(arg0)->unk18 = sp24;
            chwarppad_setState(arg0, 4);
        }

        break;
    case 0:
        chwarppad_updateOptions(arg0, arg1);
        break;
    case 2:
        comusic_updateModeFade(0);
        chwarppad_setState(arg0, 1);
        chwarppad_stopCamera(arg0);
        break;
    }
}

void chwarppad_init(Actor* arg0)
{
    s32 var_a2;
    u32 levelIndex;
    s32 sp3C;
    f32 sp30[3];

    levelIndex = D_8012762C;
    //Get Character in control
    sp3C = character_getActiveIndex();
    var_a2 = 0;
    while (D_808010B0_chwarppad[var_a2].unk0 != -2)
    {
        if (D_808010B0_chwarppad[var_a2].unk0 == -1)
        {
            if (levelIndex == D_808010B0_chwarppad[var_a2].unk4)
            {
                break;
            }
            WARPPAD_DATA(arg0)->unk14 += 1;
        }
        var_a2++;
    }
    WARPPAD_DATA(arg0)->unk8 = _subaddiesect_findSection(arg0);
    WARPPAD_DATA(arg0)->unk10 = var_a2++;
    while (D_808010B0_chwarppad[var_a2].unk0 != -2) 
    {
        if (D_808010B0_chwarppad[var_a2].unk0 == -1)
        {
            break;
        }
        var_a2++;
    }

    WARPPAD_DATA(arg0)->unk4 = ((var_a2 - WARPPAD_DATA(arg0)->unk10) - 1);
    chwarppad_setState(arg0, 1U);
    _subaddiefade_setAlphaClamped(arg0, chwarppad_isCurrentPadActive(arg0) != 0 ? 0xFF : 0x87);
    if (WARPPAD_DATA(arg0)->unk8 != -1U)
    {
        _subaddiesect_snapToSection(arg0, WARPPAD_DATA(arg0)->unk8, 1);
    }
    actor_setDrawListMask(arg0, 2);
    if ((flag_getValue(FLAG3_9FE_WARPING_VIA_WARPPAD) != 0) && (map_getReturnMap() == (D_80801080_chwarppad - 0x224)[(WARPPAD_DATA(arg0)->unk10) * 0xC + arg0->unk74_7 * 0xC]))
    {
        ml_vec3f_copy(sp30, arg0->position);
        sp30[1] += 15.0f * arg0->scale;
        character_applySwapControlState(sp3C, 1);
        character_warpToPosition(sp3C, sp30);
        character_resetDrone(sp3C);
        comusic_updateModeFade(0U);
        flag_setValueFalse(FLAG3_9FE_WARPING_VIA_WARPPAD);
    }
}

s32 chwarppad_getMapId(s32 arg0)
{
    u32 sp2C;
    u32 temp_a2;
    u32 temp_t6;

    temp_a2 = (arg0 & 0xFFFF) + 0xB0000000;
    temp_t6 = ((arg0 & 0xFFFF0000) >> 0x10);
    if (temp_a2 & 2) 
    {
        temp_a2 = (temp_a2 >> 2) << 2;
        rom_read_word(temp_a2, &sp2C);
        arg0 = (sp2C & 0xFFFF0000) >> 0x10;
    }
    else 
    {
        rom_read_word(temp_a2, &sp2C);
        arg0 = sp2C & 0xFFFF;
    }

    if (temp_t6 != 0) 
    {
        temp_t6 += 0xB0000000;
        if (temp_t6 & 2) 
        {
            temp_t6 = (temp_t6 >> 2) << 2;
            rom_read_word(temp_t6, &sp2C);
            arg0 += (sp2C & 0xFFFF0000) >> 0x10;
        }
        else 
        {
            rom_read_word(temp_t6, &sp2C);
            arg0 += sp2C & 0xFFFF;
        }
    }
    return arg0 + 0xA0;
}

void chwarppad_closeMenu(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0) != 0)
    {
        _gcnewoption_freeActor(arg0, 0);
    }
    chwarppad_stopCamera(arg0);
}

void chwarppad_updateCamera(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    f32* var_a1;

    if (!(arg0->unk64_20))
    {
        ml_vec3f_assign_value(sp2C, 0.0f, func_8010CD28(arg0), 0.0f);
        _capod_entrypoint_2(arg0->marker, 0x1AU, 0);
        _capod_entrypoint_8(1);
        _capod_entrypoint_9(0, &D_8080134C_chwarppad);
        _capod_entrypoint_10(0, arg0->position);

        if (arg1 == 4)
        {
            var_a1 = sp2C;
        }
        else
        {
            var_a1 = arg0->rotation;
        }
        _capod_entrypoint_11(0, var_a1);
        _gcdialogcamera_updatePlayerCamera();
        arg0->unk64_20 = 1;
        _subaddieDll_entrypoint_4(arg0, 1);
    }
    _capod_entrypoint_7(arg1, arg2);
}

void chwarppad_stopCamera(Actor* arg0)
{
    if (arg0->unk64_20)
    {
        _capod_entrypoint_3(0);
        arg0->unk64_20 = 0;
        _subaddieDll_entrypoint_4(arg0, 0U);
    }
}
