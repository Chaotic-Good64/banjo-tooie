#include "core2/1E7D460.h"

s32 func_800A3B70() 
{
    return 0x40;
}

void bacamctrl_setCameraState(PlayerState* arg0, s32 arg1) {
    PlayerState* temp_v0;

    temp_v0 = bacamctrl_getPlayerCamera(arg0);
    if (temp_v0 != NULL) {
        bacamera_setState(temp_v0, arg1);
    }
}

void bacamctrl_updateZoomSettings(PlayerState* arg0, s32 arg1) {
    PlayerState* temp_v0;
    ba_unknown_38_s* temp_v0_2;
    f32 temp_f0;

    temp_v0 = bacamctrl_getPlayerCamera(arg0);
    if (temp_v0 != NULL) {
        temp_v0_2 = arg0->unk38;
        switch (temp_v0_2->unk2) {
        case 1:
            temp_f0 = temp_v0_2->unk2C;
            bacamera_setFocusOffsetAndYawLimits(temp_v0, (f32) temp_v0_2->unk8 * temp_f0, (f32) temp_v0_2->unkC * temp_f0, (f32) temp_v0_2->unk10 * temp_v0_2->unk30, (f32) temp_v0_2->unk34);
            break;
        case 2:
            temp_f0 = temp_v0_2->unk2C;
            bacamera_setFocusOffsetAndYawLimits(temp_v0, (f32) temp_v0_2->unk14 * temp_f0, (f32) temp_v0_2->unk18 * temp_f0, (f32) temp_v0_2->unk1C * temp_v0_2->unk30, (f32) temp_v0_2->unk34);
            break;
        case 3:
            temp_f0 = temp_v0_2->unk2C;
            bacamera_setFocusOffsetAndYawLimits(temp_v0, (f32) temp_v0_2->unk20 * temp_f0, (f32) temp_v0_2->unk24 * temp_f0, (f32) temp_v0_2->unk28 * temp_v0_2->unk30, (f32) temp_v0_2->unk34);
            break;
        case 4:
            bacamera_setFocusOffsetAndYawLimits(temp_v0, 250.0f, 300.0f, 50.0f, (f32) temp_v0_2->unk34);
            break;
        }
        if (arg1 != 0) {
            bacamera_resetFocusDistance(temp_v0);
        }
    }
}

void bacamctrl_setZoomLevel(PlayerState* arg0, s32 arg1, s32 arg2) {
    ba_unknown_38_s* temp_v0;

    temp_v0 = arg0->unk38;
    if (arg1 != temp_v0->unk2) {
        temp_v0->unk2 = arg1;
        bacamctrl_updateZoomSettings(arg0, arg2);
    }
}

u8 bacamctrl_getZoomLevel(PlayerState* arg0) {
    return arg0->unk38->unk2;
}

void bacamctrl_setCameraNode(PlayerState* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    ba_unknown_38_s* temp_v0;

    temp_v0 = arg0->unk38;
    if ((arg1 != temp_v0->unk1) || (arg2 != temp_v0->unk34) || (arg3 != temp_v0->unk39)) {
        temp_v0->unk1 = (u8) arg1;
        temp_v0 = arg0->unk38;
        camera_getNodeVectors(temp_v0->unk1, &temp_v0->unk8, &temp_v0->unkC, &temp_v0->unk10, &temp_v0->unk14, &temp_v0->unk18, &temp_v0->unk1C, &temp_v0->unk20, &temp_v0->unk24, &temp_v0->unk28);
        arg0->unk38->unk34 = (s16) arg2;
        arg0->unk38->unk39 = (u8) arg3;
        if ((bacamctrl_getZoomLevel(arg0) == 3) && ((temp_v0 = arg0->unk38, (temp_v0->unk20 == 0)) || (temp_v0->unk39 != 0))) {
            bacamctrl_setZoomLevel(arg0, 2, arg4);
            return;
        }
        bacamctrl_updateZoomSettings(arg0, arg4);
    }
}

void func_800A3EC8(PlayerState* arg0, s32 arg1) {
    ba_unknown_38_s* temp_v0;

    temp_v0 = arg0->unk38;
    if (arg1 != temp_v0->unk7) {
        temp_v0->unk7 = arg1;
        func_80110D08(bacamctrl_getPlayerCamera(arg0), arg0->unk38->unk7, arg0);
    }
}

void bacamctrl_setMode(PlayerState* arg0, s32 arg1) {
    u8 temp_v1;

    temp_v1 = arg0->unk38->unk6;
    if (arg1 != temp_v1) {
        switch (temp_v1) {
        case 5:
            player_setCameraTracking(arg0, 1);
            break;
        case 7:
            bacamctrl_setZoomLevel(arg0, arg0->unk38->unk3A, 1);
            arg0->unk38->unk3A = 0;
            break;
        }
        switch (arg1) {
        case 2:
            bacamctrl_setCameraState(arg0, 0x13);
            break;
        case 7:
            bacamctrl_setCameraState(arg0, 0x1A);
            arg0->unk38->unk3A = bacamctrl_getZoomLevel(arg0);
            bacamctrl_setZoomLevel(arg0, 4, 1);
            break;
        case 8:
            bacamctrl_setCameraState(arg0, 0x18);
            break;
        case 6:
            bacamctrl_setCameraState(arg0, 2);
            break;
        }
        arg0->unk38->unk6 = arg1;
    }
}

void bacamctrl_resetAfterWarp(PlayerState* arg0) {
    if (arg0->unk38->unk6 == 9) {
        bacamctrl_init(arg0, 9);
        return;
    }
    bacamctrl_init(arg0, 2);
}

void bacamctrl_init(PlayerState* arg0, s32 arg1) {
    ba_unknown_38_s* temp_v0;

    camera_loadNodeVectors(arg0);
    player_resetCameraState(arg0);
    arg0->unk38->unk0 = 0;
    arg0->unk38->unk6 = 0;
    arg0->unk38->unk3 = 0;
    arg0->unk38->unk4 = 0;
    arg0->unk38->unk5 = 0;
    arg0->unk38->unk30 = 1.0f;
    temp_v0 = arg0->unk38;
    temp_v0->unk2C = temp_v0->unk30;
    bacamctrl_setMode(arg0, arg1);
    arg0->unk38->unk2 = 2;
    arg0->unk38->unk1 = 0xFF;
    bacamctrl_setCameraNode(arg0, 0, 0, 0, 1);
    arg0->unk38->unk7 = 0xFF;
    func_800A3EC8(arg0, 0);
    _batimer_set(arg0, 7, 0.5f);
    arg0->unk38->unk36 = -1;
}

void func_800A4160(PlayerState* arg0)
{

}

void bacamctrl_initPlayerCamera(PlayerState* arg0) {
    arg0->unk38->unk3C = 0;
    bacamctrl_init(arg0, 2);
}

void bacamctrl_updateZoomInput(PlayerState* arg0) {
    ba_unknown_38_s* temp_v0;
    u8 temp_v1;

    if ((bacamctrl_isFirstPerson(arg0) != 0) && (character_isSelected(arg0->unk184) != 0) && (bs_getControlState(arg0) == 0) && (player_getMoveCategory(arg0) != 4) && (_batimer_get(arg0, 7) == 0.0f) && (bainput_should_exit_first_person(arg0) != 0)) {
        temp_v0 = arg0->unk38;
        if ((temp_v0->unk4 == 0) && (temp_v0->unk3B == 0)) {
            temp_v1 = temp_v0->unk2;
            switch (temp_v1) {
            case 1:
                basfx_playWorldSound(arg0, 0x488, 1.0f, 0x2EE0);
                bacamctrl_setZoomLevel(arg0, 2, 1);
                break;
            case 2:
                if ((temp_v0->unk20 != 0) && (temp_v0->unk39 == 0)) {
                    basfx_playWorldSound(arg0, 0x488, 1.2f, 0x2EE0);
                    bacamctrl_setZoomLevel(arg0, 3, 1);
                } else {
                    basfx_playWorldSound(arg0, 0x487, 1.0f, 0x2EE0);
                    bacamctrl_setZoomLevel(arg0, 1, 1);
                }
                break;
            case 3:
                basfx_playWorldSound(arg0, 0x487, 1.0f, 0x2EE0);
                bacamctrl_setZoomLevel(arg0, 1, 1);
                break;
            }
            _batimer_set(arg0, 7, 0.4f);
        }
    }
}

s32 bacamctrl_updateCameraNode(PlayerState* arg0) {
    s32 sp84;
    s32 stateResult;
    s32 sp7C;
    s32 sp78;
    s32 sp74;
    s32 sp70;
    s32 sp6C;
    s32 sp68;
    f32 sp64;
    s32 sp60;
    s32 sp5C;
    s32 sp58;
    s32 sp4C[3];
    s32 sp40[3];

    sp84 = player_getCameraNode(arg0);
    sp6C = 0;
    sp68 = player_getZoomLevel(arg0);
    sp60 = cadbmgr_getNodeType(sp84);
    switch(sp84)
    {
        default:
            if (cadbmgr_hasNode(sp84) != 0) 
            {
                if ((arg0->unk38->pad38 == 0) || (sp60 == 4)) 
                {
                    break;
                }
            }
        case -1:
            arg0->unk38->unk4 = func_800A5B9C();
            if (arg0->unk38->unk4 == 5) 
            {
                sp6C = 1;
                arg0->unk38->unk4 = 0;
            }
            bacamctrl_setCameraNode(arg0, 0, func_800A5B7C(), sp6C, sp68);
            func_800A3EC8(arg0, func_800A5BBC());
            if (arg0->unk38->unk4) 
            {
                bacamctrl_setZoomLevel(arg0, arg0->unk38->unk4, sp68);
            } 
            else if (arg0->unk38->pad38 != 0)
            {
                if (arg0->unk38->unk3) 
                {
                    bacamctrl_setZoomLevel(arg0, arg0->unk38->unk3, sp68);
                } 
                else 
                {
                    bacamera_setNearestZoomLevel(bacamctrl_getPlayerCamera(arg0));
                }
            }
            arg0->unk38->unk5 = func_800A5BAC();
            func_80110D80(bacamctrl_getPlayerCamera(arg0), func_800A5BCC());
            bacamera_setDistance(bacamctrl_getPlayerCamera(arg0), func_800A5B6C());
            func_80110D58(bacamctrl_getPlayerCamera(arg0), func_800A5B8C());
            arg0->unk38->pad38 = 0;
            return 0;
    }

    stateResult = bs_getCurrentState(arg0);
    switch (sp60) 
    {
        case 4:
            cadbmgr_setCurrentNode(sp84);
            _cadbfunc_entrypoint_26(&sp7C);
            if (sp7C == 0 && (arg0->unk38->pad38 != 0) && (sp84 + 1 != arg0->unk38->pad38) && (arg0->unk38->unk3)) 
            {
                sp7C = arg0->unk38->unk3;
            }
            if (sp84 +1);
            if (sp7C == 5) 
            {
                sp6C = 1;
                sp7C = 0;
            }
            if (sp7C == 0) 
            {
                if (arg0->unk38->unk2 == 4) 
                {
                    sp7C = 1;
                }
            }
            if (arg0->unk38->pad38 == 0) 
            {
                _cadbfunc_getFlag(0x10, &sp78);
                if (sp78 != 0) 
                {
                    arg0->unk38->unk3 = bacamctrl_getZoomLevel(arg0);
                } 
                else 
                {
                    arg0->unk38->unk3 = 0;
                }
            }
            if (sp7C != 0) 
            {
                bacamctrl_setZoomLevel(arg0, sp7C, 0);
            }
            arg0->unk38->unk4 = sp7C;
            _cadbfunc_entrypoint_22(&sp74);
            _cadbfunc_entrypoint_24(&sp70);
            bacamctrl_setCameraNode(arg0, sp70, sp74, sp6C, 0);
            _cadbfunc_getFlag(0x40, &sp78);
            func_800A3EC8(arg0, sp78);
            _cadbfunc_getFlag(0x20, &sp78);
            arg0->unk38->unk5 = sp78;
            _cadbfunc_getFlag(0x80, &sp78);
            func_80110D80(bacamctrl_getPlayerCamera(arg0), sp78);
            _cadbfunc_getCameraDistance(&sp74);
            bacamera_setDistance(bacamctrl_getPlayerCamera(arg0), sp74);
            _cadbfunc_entrypoint_32(&sp64);
            func_80110D58(bacamctrl_getPlayerCamera(arg0), sp64);
            arg0->unk38->pad38 = sp84 + 1;
            return 0;
        case 3:
            if (bs_hasStateFlags(arg0, stateResult, 0x4000) != 0) 
            {
                sp5C = 0;
                cadbmgr_setCurrentNode(sp84);
                _cadbfunc_getFlag(4, &sp5C);
                if (sp5C == 0) {
                    return 0;
                }
            }
            bacamctrl_setCameraState(arg0, 0xD);
            _ncbadolly_loadSettings(bacamctrl_getPlayerCamera(arg0), sp84);
            bacamctrl_setMode(arg0, 4);
            return 1;
        case 1:
            if (bs_hasStateFlags(arg0, stateResult, 0x4000) != 0) 
            {
                sp58 = 0;
                cadbmgr_setCurrentNode(sp84);
                _cadbfunc_getFlag(4, &sp58);
                if (sp58 == 0) 
                {
                    return 0;
                }
            }
            bacamctrl_setCameraState(arg0, 6);
            _ncbafixpos_loadSettings(bacamctrl_getPlayerCamera(arg0), sp84);
            bacamctrl_setMode(arg0, 4);
            return 1;
        case 2:
            if (sp84 && sp84);
            if (sp84 != arg0->unk38->unk36) 
            {
                cadbmgr_setCurrentNode(sp84);
                _cadbfunc_getPosition(sp4C);
                _cadbfunc_getRotation(sp40);
                camera_setTransform(camera_getPlayerPosition(arg0), &sp4C, &sp40);
                bacamera_resetToCurrentView(bacamctrl_getPlayerCamera(arg0));
                arg0->unk38->unk36 = sp84;
            }
            return 0;
        case 7:
            bacamctrl_setCameraState(arg0, 0x12);
            _ncbaspiral_loadNodeCenter(bacamctrl_getPlayerCamera(arg0), sp84);
            bacamctrl_setMode(arg0, 4);
            bacamctrl_updateZoomInput(arg0);
            return 1;
        default:
            return 0;
    }
}


s32 bacamctrl_checkRotateInput(PlayerState* arg0) {
    PlayerState* sp24;
    PlayerState* temp_v0;

    if (!temp_v0) {
    }
    temp_v0 = bacamctrl_getPlayerCamera(arg0);
    sp24 = temp_v0;
    if (arg0->unk38->unk5 != 0) {
        return bacamera_tryStartButtonTurn(temp_v0, 2, sp24);
    }
    if ((bacamctrl_isFirstPerson(arg0) == 0) || (bs_getControlState(arg0) != 0) || (character_isSelected(arg0->unk184) == 0) || (arg0->unk38->unk3B != 0)) {
        return 0;
    }
    if (bainput_func_80097B4C(arg0) != 0) {
        return bacamera_tryStartButtonTurn(sp24, 2);
    }
    if (bainput_should_rotate_camera_left(arg0) != 0) {
        return bacamera_tryStartButtonTurn(sp24, 0);
    }
    if (bainput_should_rotate_camera_right(arg0) != 0) {
        return bacamera_tryStartButtonTurn(sp24, 1);
    }
    return 0;
}

s32 bacamctrl_updateUnderwaterMode(PlayerState* arg0) {
    s32 var_a1;

    if (player_getMovementMode(arg0) != 2) {
        return 0;
    }

    switch (player_getTransformation(arg0)) {
        case TRANSFORM_B_KAZOOIE:
            var_a1 = 7;
            if (arg0->unk38->unk3 != 0) {
                arg0->unk38->unk3 = 4;
            }
            break;
        case TRANSFORM_C_SUB:
            var_a1 = 8;
            break;
        default:
            var_a1 = 6;
            break;
    }

    bacamctrl_setMode(arg0, var_a1);
    bacamctrl_checkRotateInput(arg0);
    bacamctrl_updateZoomInput(arg0);
    return 1;
}


void bacamctrl_updateCameraInput(s32 arg0) {
    if (bacamctrl_updateCameraNode(arg0) == 0) {
        bacamctrl_updateZoomInput(arg0);
        bacamctrl_checkRotateInput(arg0);
    }
}

void bacamctrl_updateModeThree(s32 arg0)
{
    bacamctrl_updateZoomInput(arg0);
    bacamctrl_checkRotateInput(arg0);
}

void bacamctrl_updateModeTwo(PlayerState* arg0) {
    if ((bacamctrl_updateCameraNode(arg0) == 0) && (bacamctrl_updateUnderwaterMode(arg0) == 0)) {
        bacamctrl_updateZoomInput(arg0);
        if (arg0) {
        }
        bacamctrl_checkRotateInput(arg0);
        bacamctrl_setMode(arg0, 2);
    }
}

void bacamctrl_updateSplineMode(PlayerState* arg0) {
    if (_ncbaspline_isFinished(bacamctrl_getPlayerCamera(arg0)) != 0) {
        bacamctrl_setMode(arg0, 2);
    }
}


void bacamctrl_update(PlayerState* arg0) 
{
    _batimer_decrement(arg0, 7);
    if (character_isSelected(arg0->unk184) != 0) 
    {
        player_updateCameraTracking(arg0);
    }
    player_setCameraTracking(arg0, 0);
    switch (arg0->unk38->unk6) 
    {
        case 4:
            if (bacamctrl_updateCameraNode(arg0) == 0) 
            {
                if (arg0->unk38->unk0 != 0) 
                {
                    bacamctrl_setMode(arg0, 1);
                    bacamctrl_setCameraState(arg0, arg0->unk38->unk0);
                } 
                else 
                {
                    bacamctrl_setMode(arg0, 2);
                }
                break;
            }
        return;
        case 0:
        case 9:
            break;
            break;
        case 1:
            bacamctrl_updateCameraInput(arg0);
        break;
        case 3:
            bacamctrl_updateModeThree((s32) arg0);
        break;
        case 5:
            bacamctrl_updateSplineMode(arg0);
        break;
        default:
            if (arg0->unk38->unk0 != 0) 
            {
                bacamctrl_setMode(arg0, 1);
                bacamctrl_setCameraState(arg0, arg0->unk38->unk0);
            } 
            else 
            {
                bacamctrl_updateModeTwo(arg0);
            }
        break;
    }
    arg0->unk38->unk3B = 0;
}


f32* camera_getPlayerPosition(PlayerState* arg0) {
    return gcbound_getCameraPosition(arg0->unk184);
}

s32 camera_getViewport(PlayerState* arg0) {
    return gcbound_getViewport(arg0->unk184);
}

s32 bacamctrl_getBoundCamera(PlayerState* arg0) {
    return gcbound_getCamera(arg0->unk184);
}

PlayerState* bacamctrl_getPlayerCamera(PlayerState* arg0) {
    PlayerState* var_v1;
    s32 temp_v0;

    temp_v0 = bacamctrl_getBoundCamera(arg0);
    if (temp_v0 != 0) {
        var_v1 = camera_getPlayerCamera(temp_v0);
    } else {
        var_v1 = NULL;
    }
    return var_v1;
}

void camera_setPlayerCameraPosition(PlayerState* arg0, f32* arg1) {
    ml_vec3f_copy_reversed(camera_getPlayerPosition(arg0), arg1);
}

void bacamctrl_getTargetRotation(PlayerState* arg0, s32 arg1) {
    camera_getTargetRotation(camera_getPlayerPosition(arg0), arg1);
}

s32 bacamctrl_isFirstPerson(PlayerState* arg0) {
    return camera_getMode(bacamctrl_getBoundCamera(arg0)) == 2;
}

void bacamctrl_setZoomScale(PlayerState* arg0, f32 arg1, f32 arg2) {
    arg0->unk38->unk2C = arg1;
    arg0->unk38->unk30 = arg2;
    bacamctrl_updateZoomSettings(arg0, 1);
}

void bacamctrl_setOverrideState(PlayerState* arg0, s32 arg1) {
    u8 temp_v0;

    arg0->unk38->unk0 = (u8) arg1;
    temp_v0 = arg0->unk38->unk6;
    if ((temp_v0 != 4) && (temp_v0 != 5)) {
        bacamctrl_setMode(arg0, 1);
        bacamctrl_setCameraState(arg0, arg1);
    }
}

void bacamctrl_setForcedState(PlayerState* arg0, s32 arg1) {
    bacamctrl_setMode(arg0, 3);
    bacamctrl_setCameraState(arg0, arg1);
}

void bacamctrl_clearOverrideState(PlayerState* arg0) {
    u8 temp_v0;

    arg0->unk38->unk0 = 0;
    temp_v0 = arg0->unk38->unk6;
    if ((temp_v0 != 4) && (temp_v0 != 5)) {
        bacamctrl_setMode(arg0, 2);
    }
}

void bacamctrl_startSplineMode(PlayerState* arg0)
{
    bacamctrl_setMode(arg0,0x5);
}

void bacamctrl_startFirstPerson(PlayerState* arg0) {
    bacamctrl_setMode(arg0, 9);
    bacamera_startFirstPerson(bacamctrl_getPlayerCamera(arg0));
}

void bacamctrl_stopFirstPerson(PlayerState* arg0) {
    bacamctrl_setMode(arg0, 2);
    bacamera_stopFirstPerson(bacamctrl_getPlayerCamera(arg0));
}

void bacamctrl_setNearestZoomLevel(PlayerState* arg0, f32 arg1) {
    f32 sp34[3];
    s32 var_a3;
    ba_unknown_38_s* temp_v0;
    f32* var_v1;
    s32 var_v0;

    if (arg0 != NULL) {
        temp_v0 = arg0->unk38;
        if (temp_v0->unk4 == 0) {
            sp34[0] = mlAbsF(arg1 - (f32) temp_v0->unk8);
            sp34[1] = mlAbsF(arg1 - (f32) arg0->unk38->unk14);
            sp34[2] = mlAbsF(arg1 - (f32) arg0->unk38->unk20);
            var_a3 = 0;
            var_v0 = 1;
            var_v1 = &sp34[1];
            do {
                if (*var_v1 < sp34[var_a3]) {
                    var_a3 = var_v0;
                }
                var_v0 += 1;
                var_v1 += 1;
            } while (var_v0 != 3);
            bacamctrl_setZoomLevel(arg0, var_a3 + 1, player_getZoomLevel(arg0));
        }
    }
}

void bacamctrl_enterFirstPerson(PlayerState* arg0) {
    if (arg0->unk38->unk3C == 0) {
        arg0->unk38->unk3C = camera_newView();
        bacamctrl_startFirstPerson(arg0);
    }
}

void bacamctrl_exitFirstPerson(PlayerState* arg0) {
    if (arg0->unk38->unk3C != 0) {
        bacamctrl_stopFirstPerson(arg0);
        camera_freeView(arg0->unk38->unk3C);
        arg0->unk38->unk3C = 0;
    }
}

s32 func_800A5090(PlayerState* arg0) {
    return arg0->unk38->unk3C;
}

void func_800A509C(PlayerState* arg0) {
    arg0->unk38->unk3B = 1;
}
