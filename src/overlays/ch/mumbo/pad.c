#include "ch/mumbo/pad.h"

// Two asset ids per pad.
typedef struct {
    u16 unk0;
    s16 unk2;
} Struct_chmumbopad_assets;

void chmumbopad_activateMagic(Actor*, s32);
void chmumbopad_checkMumboInput(Actor*, s32);

void chmumbopad_update(Actor* arg0);
void chmumbopad_init(Actor* arg0);
s32 chmumbopad_eventHandler(Actor* arg0, s32 arg1, s32 arg2);

s16 D_80801060_chmumbopad[18] = {
    0x02A5, 0x017E, 0x0163, 0x0154, 0x0154, 0x0154, 0x0297, 0x0292,
    0x028E, 0x028D, 0x03F5, 0x03EE, 0x040E, 0x0346, 0x045A, 0x0457,
    0x04D8, 0x0000,
};

Struct_chmumbopad_assets D_80801084_chmumbopad[17] = {
    { 0x7D8, 0x9D5 },
    { 0x7D8, 0x9D5 },
    { 0x7E0, 0x9DF },
    { 0x7D9, 0x9E0 },
    { 0x7D9, 0x9E0 },
    { 0x7D9, 0x9E0 },
    { 0x7DB, 0x9E2 },
    { 0x7DC, 0x9E5 },
    { 0x7DC, 0x9E5 },
    { 0x7DC, 0x9E5 },
    { 0x7DE, 0x9E3 },
    { 0x7DE, 0x9E3 },
    { 0x7DD, 0x9E4 },
    { 0x7DA, 0x9E9 },
    { 0x7DA, 0x9E9 },
    { 0x7DA, 0x9E9 },
    { 0x7DF, 0x9DE },
};

s16 D_808010C8_chmumbopad[18] = {
    0xFFFF, 0xFFFF, 0x057C, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0x057D, 0x057E, 0x057F, 0x0580, 0xFFFF, 0xFFFF, 0xFFFF,
    0xFFFF, 0x0000,
};

s16 D_808010EC_chmumbopad[18] = {
    0x0095, 0x04FC, 0xFFFF, 0x00EA, 0x00EC, 0x00EB, 0x00E9, 0x015F,
    0x0160, 0xFFFF, 0x01B8, 0x0329, 0xFFFF, 0xFFFF, 0xFFFF, 0x0373,
    0x015E, 0x0000,
};

ActorData D_80801110_chmumbopad = {
    /*0x0*/ 0x210,
    /*0x2*/ 0x2B0,
    /*0x4*/ 0xFFFF,
    /*0x6*/ 1,
    /*0x8*/ NULL,
    /*0xC*/ chmumbopad_update,
    /*0x10*/ func_80105834,
    /*0x14*/ func_80101870,
    /*0x18*/ 0,
    /*0x1A*/ 0,
    /*0x1C*/ 0.0f,
    /*0x20*/ 0,
    /*0x22*/ 0,
    /*0x24*/ 0,
    /*0x26*/ 0x181C,
    /*0x28*/ NULL,
    /*0x2C*/ func_80108ED0,
    /*0x30*/ 0,
    /*0x32*/ 0,
    /*0x34*/ chmumbopad_init,
    /*0x38*/ func_80107C2C,
    /*0x3C*/ 0x8000,
    /*0x3E*/ 0x2C02,
    /*0x40*/ chmumbopad_eventHandler,
    /*0x44*/ 0,
    /*0x46*/ 0,
};

s16 chmumbopad_getMagicEffectAsset(s32 arg0)
{
    return D_80801084_chmumbopad[arg0].unk2;
}

void chmumbopad_snapToNode(s32 arg0, f32* arg1, PropId arg2)
{
    _nodeprop_getPosition(_nodeprop_findByActorIdAndPosition_f32(arg2, arg1), arg1);
}

s32 chmumbopad_isMagicUnlocked(Actor* arg0)
{
    s16 temp_a1;

    temp_a1 = D_808010C8_chmumbopad[arg0->unk6C_0];
    if (temp_a1 != -1)
    {
        return flag_getValue((enum flag_e)temp_a1);
    }
    return 0;
}

int chmumbopad_isProgressComplete(Actor* arg0)
{
    s16 temp_a0;

    switch (arg0->unk6C_0)
    {
    case 12:
        return flag_getValue(FLAG_358_UNK) && flag_getValue(FLAG_359_UNK);
    case 13:
        return flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) != 0;
    default:
        temp_a0 = D_808010EC_chmumbopad[arg0->unk6C_0];
        if (temp_a0 != -1)
        {
            return flag_getValue(temp_a0);
        }
        break;
    }
    return 0;
}

void chmumbopad_init(Actor* arg0)
{
    switch (map_getCurrent())
    {
    case 0xD7:
        arg0->unk6C_0 = 0;
        break;
    case 0xC7:
        arg0->unk6C_0 = 1;
        break;
    case 0xB8:
        arg0->unk6C_0 = 2;
        break;
    case 0xE6:
        arg0->unk6C_0 = 3;
        break;
    case 0xD6:
        if (arg0->unk6C_21 == 0xB4)
        {
            arg0->unk6C_0 = 5;
        }
        else
        {
            arg0->unk6C_0 = 4;
        }
        break;
    case 0x1A7:
        arg0->unk6C_0 = 6;
        break;
    case 0x118:
        arg0->unk6C_0 = 7;
        break;
    case 0x112:
        if (arg0->unk6C_21 == 0x5D)
        {
            arg0->unk6C_0 = 8;
        }
        else
        {
            arg0->unk6C_0 = 9;
        }
        break;
    case 0x107:
        arg0->unk6C_0 = 0xA;
        break;
    case 0x10B:
        arg0->unk6C_0 = 0xB;
        break;
    case 0x136:
        arg0->unk6C_0 = 0xC;
        break;
    case 0x128:
        if (arg0->unk6C_21 == 0x144)
        {
            arg0->unk6C_0 = 0xD;
        }
        else if (flag_getValue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE) != 0)
        {
            arg0->unk6C_0 = 0xF;
        }
        else
        {
            arg0->unk6C_0 = 0xE;
        }
        break;
    case 0x155:
        arg0->unk6C_0 = 0x10;
        break;
    }
    func_80103140(arg0, D_80801084_chmumbopad[arg0->unk6C_0].unk0, arg0->marker->unk16);
    actor_setMarkerCollision(arg0, flag_getValue(FLAG2_64D_UNK));
    if (chmumbopad_isProgressComplete(arg0) != 0)
    {
        if (player_isCachedWithinHorizontalRange(arg0->position, actor_getModelRadius(arg0)) != 0)
        {
            func_80101FDC(arg0, 2);
        }
        else
        {
            actor_mark_delete(arg0);
            return;
        }
    }
    chmumbopad_snapToNode(arg0, arg0->actorDataf, D_80801060_chmumbopad[arg0->unk6C_0]);
    if (character_getTransform(character_getActiveIndex()) != TRANSFORM_D_MUMBO)
    {
        _subaddiefade_setAlpha(arg0, 0x87);
    }
}

void chmumbopad_update(Actor* arg0)
{
    u32 temp_t6;

    switch (arg0->unk70_10)
    {
    case 1:
        if (!(arg0->unk74_29))
        {
            func_80103110(arg0, 0U);
            if (chmumbopad_isProgressComplete(arg0) != 0)
            {
                _subaddiefade_startFadeOut(arg0);
                func_80101FDC(arg0, 3U);
            }
        }
        arg0->unk74_29 = 0;
        return;
    case 2:
        if (!(arg0->unk74_29))
        {
            _subaddiefade_startFadeOut(arg0);
            func_80101FDC(arg0, 3U);
        }
        arg0->unk74_29 = 0;
        return;
    }
}

s32 chmumbopad_eventHandler(Actor* arg0, s32 arg1, s32 arg2)
{

    switch (arg1)
    {
    case EVENT_91_ACTOR_STOOD_ON:

        if (!(arg0->unk64_19) && !(arg0->unk74_29) && !(arg0->marker->unk28_13))
        {
            chmumbopad_checkMumboInput(arg0, arg2);
        }
        func_80103110(arg0, 1U);
        break;
    case 0x32:
        chmumbopad_activateMagic(arg0, arg2);
        break;
    case 0xBB:
        if (arg2 == (arg0->unk6C_0))
        {
            arg0->marker->unk28_13 = 0;
        }
        break;
    case EVENT_2E_ACTOR_DIALOG_ENDED:
        if (((s16*)&arg2)[0] == ASSET_11DE_TEXT_HOPETHISWORKS)
        {
            _chintrotext_queueText(ASSET_18BD_TEXT_MAGICTITLES, arg0->unk6C_0, 0, 1);
            arg0->unk64_19 = 0;
        }
    default:
        return 0;
    }
    return 1;
}

void chmumbopad_interruptPlayer(Actor* arg0, s32 charIndex)
{
    character_interruptWithMarkerAndPosition(charIndex, arg0->marker, arg0->position);
    character_pressButtonB(charIndex);
}

void chmumbopad_activateMagic(Actor* arg0, s32 arg1)
{
    character_checkInterruptWithPosition(arg1, 0x43, arg0->actorDataf);
    func_800C067C(ASSET_11DD_TEXT_PRESSBTOMUMBO);
    if (chmumbopad_isMagicUnlocked(arg0) == 0)
    {
        _subaddiedialog_show(arg0->marker, ASSET_11DE_TEXT_HOPETHISWORKS, 6U, arg0->position, 0U);
        arg0->unk64_19 = 1;
    }
    arg0->unk64_20 = 1;
    arg0->unk74_30 = 0;
    func_800C067C(ASSET_11DD_TEXT_PRESSBTOMUMBO);
    switch (arg0->unk6C_0)
    {
        case 2:
            arg0->unk64_20 = 0;
            break;
        case 3:
            event_sendToActorsOfType(0x337, 0xA, 0);
            break;
        case 4:
            event_sendToActorsOfType(0x39D, 0xA, 0);
            break;
        case 5:
            event_sendToActorsOfType(0x39C, 0xA, 0);
            break;
        case 6:
            event_sendToActorsOfType(0x297, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 7:
            event_sendToActorsOfType(0x292, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 8:
            event_sendToActorsOfType(PROP_28E_SWAMP_PLATFORM, EVENT_4B_MUMBO_MAGIC, 8);
            break;
        case 9:
            event_sendToActorsOfType(PROP_28D_WUMBA_WIGWAM, EVENT_4B_MUMBO_MAGIC, 9);
            arg0->unk64_20 = 0;
            break;
        case 11:
            event_sendToActorsOfType(0x3EE, EVENT_4B_MUMBO_MAGIC, 0);
            arg0->unk64_20 = 0;
            break;
        case 10:
            event_sendToActorsOfType(0x3F5, EVENT_4B_MUMBO_MAGIC, 0);
            arg0->unk64_20 = 0;
            break;
        case 12:
            event_sendToActorsOfType(0x40E, EVENT_4B_MUMBO_MAGIC, 0xC);
            arg0->unk64_20 = 0;
            break;
        case 13:
            event_sendToActorsOfType(0x346, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 14:
            event_sendToActorsOfType(0x45A, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 15:
            event_sendToActorsOfType(0x457, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 16:
            event_sendToActorsOfType(0x4D8, EVENT_4B_MUMBO_MAGIC, 0);
            break;
        case 0:
        case 1:
        default:
            break;
    }
    if (arg0->unk64_20);
    arg0->marker->unk28_13 = arg0->unk64_20 < 1;
}
void chmumbopad_checkMumboInput(Actor* arg0, s32 charIndex)
{
    s32 sp30[6];

    if (character_getActiveIndex() == charIndex)
    {
        if (character_getTransform(charIndex) == TRANSFORM_D_MUMBO)
        {
            controller_getFaceButtons(0, &sp30);
            arg0->unk74_29 = 1;
            if (flag_getValue(FLAG_09B_FTT_MUMBO_PAD_INSTRUCTIONS) == 0)
            {
                flag_setValueTrue(FLAG_09B_FTT_MUMBO_PAD_INSTRUCTIONS);
                _subaddiedialog_show(arg0->marker, ASSET_11DD_TEXT_PRESSBTOMUMBO, 6U, arg0->position, 0U);
            }
            if ((sp30[1] == 1) && !(arg0->unk64_20) && (flag_getValue(FLAG3_9DE_UNK) == 0))
            {
                switch (arg0->unk6C_0)
                {
                    case 0:
                        if (flag_getValue(FLAG_095_PROGRESS_MUMBO_MAGIC_LEVITATE_CHUFFY_RAISED) == 0)
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        break;
                    case 1:
                        if (flag_getMultipleValue(FLAG_4FC_UNK, 4) == 0)
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        break;
                    case 2:
                        chmumbopad_interruptPlayer(arg0, charIndex);
                        return;
                    case 3:
                        chmumbopad_interruptPlayer(arg0, charIndex);
                        return;
                    case 4:
                        chmumbopad_interruptPlayer(arg0, charIndex);
                        return;
                    case 5:
                        chmumbopad_interruptPlayer(arg0, charIndex);
                        return;
                    case 6:
                        if (flag_getValue(FLAG_0E9_MAGIC_SUNLIGHT_OXYGENATED_WATER) == 0)
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        break;
                    case 7:
                        if (flag_getValue(FLAG_15F_UNK) == 0)
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        break;
                    case 8:
                        if (flag_getValue(FLAG_160_UNK) == 0)
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        break;
                    case 9:
                        chmumbopad_interruptPlayer(arg0, charIndex);
                        return;
                    case 11:
                        if ((flag_getValue(FLAG3_A05_UNK) == 0) && (flag_getValue(FLAG_329_PHYSICAL_GI_WallCrusherTurnedOff) == 0))
                        {
                            if (flag_getValue(FLAG3_A06_UNK) == 0)
                            {
                                chmumbopad_interruptPlayer(arg0, charIndex);
                                return;
                            }
                            if (!((s32)arg0->unk74_30))
                            {
                                arg0->unk74_30 = 1;
                                _subaddiedialog_show(arg0->marker, ASSET_11E9_TEXT_MUMBOMAGICONETHING, 0xEU, arg0->position, 0x10U);
                                return;
                            }
                        }
                        break;
                    case 10:
                        if (flag_getValue(FLAG3_A06_UNK) == 0)
                        {
                            if (flag_getValue(FLAG3_A05_UNK) == 0)
                            {
                                chmumbopad_interruptPlayer(arg0, charIndex);
                                return;
                            }
                            if (!((s32)arg0->unk74_30))
                            {
                                arg0->unk74_30 = 1;
                                _subaddiedialog_show(arg0->marker, ASSET_11E9_TEXT_MUMBOMAGICONETHING, 0xEU, arg0->position, 0x10U);
                                return;
                            }
                        }
                        break;
                    case 12:
                        if ((flag_getValue(FLAG_1E1_PHYSICAL_CCL_RainbowSpawned) == 0) || (flag_getValue(FLAG_358_UNK) == 0) || (flag_getValue(FLAG_359_UNK) == 0) || (flag_getValue(FLAG_35A_UNK) == 0)) {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        break;
                    case 13:
                        if (flag_getMultipleValue(FLAG_1CA_PROGRESS_SABREMAN_STATE_1, 2) == 0)
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        break;
                    case 14:
                        if ((flag_getValue(FLAG_375_PROGRESS_HFP_UFO_LANDED) != 0) && (flag_getValue(FLAG_376_PROGRESS_MUMBO_MAGIC_LIFEFORCE_ALIEN_ALIVE) == 0))
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        if (!((s32)arg0->unk74_30))
                        {
                            arg0->unk74_30 = 1;
                            _subaddiedialog_show(arg0->marker, ASSET_11EC_TEXT_MUMBONOTFIND, 0xEU, arg0->position, 0x10U);
                            return;
                        }
                        break;
                    case 15:
                        if ((flag_getValue(FLAG_373_PROGRESS_HFP_SAVED_KID_2) == 0) && (flag_getValue(FLAG2_6B4_UNK) != 0))
                        {
                            chmumbopad_interruptPlayer(arg0, charIndex);
                            return;
                        }
                        if (!(arg0->unk74_30))
                        {
                            arg0->unk74_30 = 1;
                            _subaddiedialog_show(arg0->marker, ASSET_11EC_TEXT_MUMBONOTFIND, 0xEU, arg0->position, 0x10U);
                            return;
                        }
                        break;
                    case 16:
                        if ((flag_getValue(FLAG_4F3_STATION_TRAIN_PARKED_IN_IoH) != 0) && (flag_getValue(FLAG_15E_UNK) == 0))
                        {
                            if (func_800C0638() == 0)
                            {
                                if (flag_getValue(FLAG_189_UNK) != 0)
                                {
                                    chmumbopad_interruptPlayer(arg0, charIndex);
                                    return;
                                }
                                if (flag_getValue(FLAG2_6DB_UNK) != 0)
                                {
                                    _subaddiedialog_show(arg0->marker, 0x150EU, 0xEU, arg0->position, 0x10U);
                                    return;
                                }
                                _subaddiedialog_show(arg0->marker, 0x150FU, 0xEU, arg0->position, 0x10U);
                                flag_setValueTrue(FLAG2_6DB_UNK);
                                return;
                            }
                        }
                        else if (func_800C0638() == 0)
                        {
                            if (flag_getValue(FLAG2_6DC_UNK) != 0)
                            {
                                _subaddiedialog_show(arg0->marker, 0x150DU, 0xEU, arg0->position, 0x10U);
                                return;
                            }
                            _subaddiedialog_show(arg0->marker, 0x150CU, 0xEU, arg0->position, 0x10U);
                            flag_setValueTrue(FLAG2_6DC_UNK);
                            return;
                        }
                        break;
                }
            }
        }
        else if (flag_getValue(FLAG_09A_FTT_MUMBO_PAD) == 0)
        {
            flag_setValueTrue(FLAG_09A_FTT_MUMBO_PAD);
            _subaddiedialog_show(arg0->marker, ASSET_11DC_TEXT_THISMUMBOPAD, 6U, arg0->position, 0U);
        }
    }
}

ActorData* chmumbopad_getActorData()
{
    return &D_80801110_chmumbopad;
}
