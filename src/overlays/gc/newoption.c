#include "gc/newoption.h"

s32 _gczoombox_getState(s32);
void _gczoombox_update(s32);
s32 _gczoombox_create(s32, s32, s32, s32, s32);
s32 _gczoombox_setString(s32, char *);
void _gczoombox_entrypoint_9(s32);
void _gczoombox_entrypoint_10(s32);
void _gczoombox_requestTextScroll(s32);
void _gczoombox_requestTextScrollStop(s32);
void _gczoombox_setTextTimingOptions(s32, f32, s32, s32, f32, s32, s32);
s32 _gczoombox_isHighlighted(s32);
void _gczoombox_setSoundsEnabled(s32, s32);
void _gczoombox_setHorizontalLayout(s32, s32, f32, f32, s32);
void _gczoombox_setColorComponents(s32, s16 *);
void _gczoombox_entrypoint_28(s32, s16);
s32 _gczoombox_entrypoint_29(s32);
void _gczoombox_close(s32);
void _gczoombox_skip(s32);
void _gczoombox_closeImmediately(s32);
void _gczoombox_setDialogType(s32, s16);
void _gczoombox_setPosition(s32, s32);
void _gczoombox_setHighlight(s32, s32);
void _gczoombox_setAnimationDuration(s32, f32);
void _gczoombox_entrypoint_42(s32, f32);
void _gczoombox_setHighlightDimmed(s32, s32);
void _gczoombox_highlight(s32, s32);
u16 _gczoomboxdata_getTextId(s32);
s32 _gczoomboxdata_hasText(s32);
s32 rand_iBounded(s32, s32);

void gcnewoption_createZoomBoxes(OptionState *arg0);
s32 gcnewoption_updateOpening(OptionState *arg0);
void gcnewoption_updateSelectionDisplay(OptionState *arg0);
void gcnewoption_updateOptionDisplay(OptionState *arg0, s32 arg1);
void gcnewoption_updateOptionPositions(OptionState *arg0);
void gcnewoption_updateDescription(OptionState *arg0);
void gcnewoption_resetSelectionState(OptionState *arg0);
s32 gcnewoption_moveSelectionUp(OptionState *arg0);
s32 gcnewoption_moveSelectionDown(OptionState *arg0);
s32 gcnewoption_updateClosing(OptionState *arg0);
s32 gcnewoption_updateUnselectedBoxes(OptionState *arg0);
s32 gcnewoption_updateOptionText(OptionState *arg0);
void gcnewoption_freeZoomBoxes(OptionState *arg0);
s32 gcnewoption_updateHiddenBoxes(OptionState *arg0);
s32 gcnewoption_areOptionsSettled(OptionState *arg0);
void func_80802B24_gcnewoption(OptionState* arg0, s32 arg1);
void gcnewoption_init(OptionState *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, ActorMarker *arg4);
void gcnewoption_setLayout(OptionState* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5);
void gcnewoption_free(OptionState* a0);
void gcnewoption_setTransitionDelay(OptionState* arg0, f32 arg1);
void gcnewoption_setOptionTextId(OptionState *arg0, s32 arg1, s16 arg2);

s32 gcnewoption_getWrappedIndex(OptionState *arg0, s32 arg1) {
    s32 max = arg0->unk2;
    s32 val = arg0->unkA + arg1;

    if (val >= max) {
        val -= max;
    } else if (val < 0) {
        val += max;
    }
    return val;
}

s32 gcnewoption_getVisibleIndex(OptionState *arg0, s32 arg1) {
    s32 temp_v1;

    temp_v1 = arg1 - arg0->unk8;
    if (temp_v1 >= arg0->unk2) {
        return -1;
    }
    if (temp_v1 < 0) {
        return -1;
    }
    return temp_v1;
}

s32 gcnewoption_getOptionIndex(OptionState* arg0, s32 arg1) {
	return arg0->unk8 + arg1;
}

void gcnewoption_update(OptionState *arg0) {
    u8 sp67;
    s32 i;
    s32 index;
    s32 sp44[6];
    f32 sp3C[2];
    s32 controller;
    s32 pad;

    arg0->unk1C_31 = 0;
    if (arg0->unk20 != 0) {
        sp67 = arg0->unk24;
    }
    switch (arg0->unk0) {
        case 0:
            break;
        case 1:
            gcnewoption_createZoomBoxes(arg0);
            arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 0);
            arg0->unk0 = 2;
            break;
        case 2:
            arg0->unk0 = 3;
            break;
        case 3:
            if (gcnewoption_updateOpening(arg0)) {
                if ((s32)arg0->unk1C_24 == 3) {
                    arg0->unk0 = 4;
                } else {
                    arg0->unk0 = 5;
                    arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 8);
                    arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 0xA);
                }
            }
            gcnewoption_updateSelectionDisplay(arg0);
            break;
        case 4:
            for (i = 0; i < arg0->unk2; i++) {
                index = gcnewoption_getWrappedIndex(arg0, i);
                gcnewoption_updateOptionDisplay(arg0, i);
                _gczoombox_update(arg0->unk3C[index]);
            }
            gcnewoption_updateOptionPositions(arg0);
            if (arg0->unk20 != 0) {
                _gczoombox_update(arg0->unk20);
            }
            gcnewoption_updateDescription(arg0);
            break;
        case 5:
            gcnewoption_updateSelectionDisplay(arg0);
            gcnewoption_updateDescription(arg0);
            if (arg0->unk10 <= 0.0f && (controller = arg0->unk250) >= 0) {
                controller_getFaceButtons(controller * 1, sp44);
                if (sp44[1] == 1) {
                    if ((s32)arg0->unk1C_24 == 2) {
                        if (arg0->unk244 != NULL) {
                            arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 5);
                        }
                    } else {
                        arg0->unk1C_29 = 1;
                        gcnewoption_resetSelectionState(arg0);
                        arg0->unk0 = 6;
                    }
                } else if (sp44[0] == 1) {
                    switch ((s32)arg0->unk1C_24) {
                        case 0:
                            if (arg0->unkB0[arg0->unk6] == -1) {
                                if (arg0->unk244 != NULL) {
                                    arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 3);
                                    return;
                                }
                            } else {
                                gcnewoption_resetSelectionState(arg0);
                                arg0->unk0 = 6;
                            }
                            break;
                        case 1:
                            if (arg0->unk244 != NULL) {
                                arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 1);
                            }
                            break;
                        case 2:
                            if (arg0->unk244 != NULL) {
                                arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 4);
                            }
                            break;
                    }
                    arg0->unk10 = 0.6f;
                }
                if (arg0->unk0 != 5) {
                    break;
                }
                if (!arg0->unk1C_31 && !arg0->unk1C_27 && arg0->unk250 >= 0) {
                    controller_getStick(arg0->unk250, sp3C);
                    if (sp3C[1] > 0.8f) {
                        if (gcnewoption_moveSelectionUp(arg0)) {
                            arg0->unk10 = 0.2f;
                        }
                    } else if (sp3C[1] < -0.8f) {
                        if (gcnewoption_moveSelectionDown(arg0)) {
                            arg0->unk10 = 0.2f;
                        }
                    }
                }
                if ((s32)arg0->unk1C_24 == 2 && arg0->unk1C_27) {
                    controller_getStick(arg0->unk250, sp3C);
                    if (arg0->unk1C_30) {
                        if (mlAbsF(sp3C[0]) < 0.8f) {
                            arg0->unk1C_30 = 0;
                        }
                    } else if (sp3C[0] > 0.8f) {
                        if (arg0->unk244 != NULL) {
                            arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 7);
                        }
                        arg0->unk1C_30 = 1;
                    } else if (sp3C[0] < -0.8f) {
                        if (arg0->unk244 != NULL) {
                            arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 6);
                        }
                        arg0->unk1C_30 = 1;
                    }
                }
            } else if (arg0->unk10 > 0.0f) {
                arg0->unk10 -= time_getDelta();
            }
            break;
        case 6:
            gcnewoption_updateSelectionDisplay(arg0);
            if (gcnewoption_updateClosing(arg0)) {
                arg0->unk0 = 0xB;
            }
            break;
        case 7:
            gcnewoption_updateSelectionDisplay(arg0);
            if (gcnewoption_updateUnselectedBoxes(arg0)) {
                gcnewoption_resetSelectionState(arg0);
                arg0->unk0 = 8;
            }
            break;
        case 8:
            gcnewoption_updateSelectionDisplay(arg0);
            if (gcnewoption_updateOptionText(arg0)) {
                arg0->unk0 = 0xB;
            }
            break;
        case 11:
            gcnewoption_freeZoomBoxes(arg0);
            arg0->unk0 = 0xC;
            break;
        case 12:
            arg0->unk0 = 0xD;
            if (arg0->unk244 != NULL) {
                if (arg0->unk1C_29) {
                    arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 2);
                } else {
                    arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 3);
                }
                return;
            }
            break;
        case 13:
            break;
        case 9:
            gcnewoption_updateSelectionDisplay(arg0);
            if (gcnewoption_updateHiddenBoxes(arg0)) {
                arg0->unk0 = 5;
                if (arg0->unk244 != NULL) {
                    arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 0xA);
                }
            }
            break;
        case 10:
            gcnewoption_updateSelectionDisplay(arg0);
            if (gcnewoption_areOptionsSettled(arg0)) {
                arg0->unk0 = 5;
                func_80802B24_gcnewoption(arg0, 0);
                if (arg0->unk244 != NULL) {
                    arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 0xA);
                }
            }
            break;
        default:
            break;
    }
    if (arg0->unk20 != 0 && (arg0->unk0 == 3 || arg0->unk0 == 5 || arg0->unk0 == 0xA) && sp67 != 3 && arg0->unk24 == 3) {
        arg0->unk244(arg0->unk24C, arg0, arg0->unk6, 9);
    }
}

void gcnewoption_draw(OptionState *arg0, GraphicsBuffers *arg1) {
    s32 i;
    s32 index;
    s32 height;
    f32 y;

    if (arg0->unk0 >= 2 && arg0->unk0 < 0xC) {
        for (i = 0; i < arg0->unk2; i++) {
            index = gcnewoption_getWrappedIndex(arg0, i);
            _gczoombox_draw(arg0->unk3C[i], arg1);
            if (arg0->unk80[index] < arg0->unk14) {
                y = arg0->unk80[index];
                height = _gczoombox_entrypoint_29(arg0->unk3C[index]);
                _gczoombox_entrypoint_28(arg0->unk3C[index], arg0->unk34);
                _gczoombox_setPosition(arg0->unk3C[index], arg0->unk80[index] + arg0->unk14 * arg0->unk2 + arg0->unk256);
                _gczoombox_draw(arg0->unk3C[index], arg1);
                _gczoombox_setPosition(arg0->unk3C[index], arg0->unk256 + y);
                _gczoombox_entrypoint_28(arg0->unk3C[index], height);
            }
            if (arg0->unk80[index] > arg0->unk14 * arg0->unk2) {
                y = arg0->unk80[index];
                height = _gczoombox_entrypoint_29(arg0->unk3C[index]);
                _gczoombox_entrypoint_28(arg0->unk3C[index], arg0->unk34);
                _gczoombox_setPosition(arg0->unk3C[index], arg0->unk80[index] - arg0->unk14 * arg0->unk2 + arg0->unk256);
                _gczoombox_draw(arg0->unk3C[index], arg1);
                _gczoombox_setPosition(arg0->unk3C[index], arg0->unk256 + y);
                _gczoombox_entrypoint_28(arg0->unk3C[index], height);
            }
        }
        if (arg0->unk20 != 0) {
            _gczoombox_draw(arg0->unk20, arg1);
        }
    }
}

int gcnewoption_getSize(void)
{
	return sizeof(OptionState);
}

s32 gcnewoption_getAnswerIndex(OptionState *arg0) {
    s32 pos = 3;
    u8 *str = (u8 *)arg0->unk23C;

    while (str[pos] != 0x8D) {
        pos += str[pos + 1] + 2;
    }
    return (str + pos)[2] - 0x31;
}

void gcnewoption_initActor(Actor *arg0, s32 arg1, void (*arg2)(), void (*arg3)(), s32 arg4) {
    actor_resizeAdditionalMem(arg0, ((s16 *)&arg1)[1], sizeof(OptionState));
    gcnewoption_init(actor_getAdditionalMem(arg0, ((s16 *)&arg1)[1]), arg2, arg3, arg4, arg0->marker);
}

void gcnewoption_init(OptionState *arg0, void (*arg1)(), void (*arg2)(), s32 arg3, ActorMarker *arg4) {
    s32 i;

    arg0->unk0 = 0;
    arg0->unk23C = _gldbstring_load(arg0->unk23C, arg3);
    arg0->unk240 = arg3;
    arg0->unk244 = arg1;
    arg0->unk248 = arg2;
    arg0->unk24C = arg4;
    arg0->unk1C_28 = 0;
    arg0->unk1C_27 = 0;
    arg0->unk1C_20 = 0;
    arg0->unk1C_22 = 0;
    arg0->unk1C_23 = 0;
    arg0->unk1C_21 = 0;
    arg0->unk1C_19 = 0;
    arg0->unk238 = 0;
    arg0->unk1C_18 = 0;
    arg0->unk236 = 0xD;
    arg0->unkC = _gldialog_getLanguageIndex();
    arg0->unk1C_17 = 0;
    gcnewoption_setLayout(arg0, 0x2C, 0x1C, 0x32, 1.0f, 1.0f);
    arg0->unk18 = 0.0f;
    arg0->unk250 = 0;
    for (i = 0; i < 30; i++) {
        arg0->unkB0[i] = 0;
        arg0->unkEC[i] = -1;
        arg0->unk128[i][0] = 0xFF;
        arg0->unk128[i][1] = 0xFF;
        arg0->unk128[i][2] = 0xFF;
        arg0->unk1DC[i] = 0xC;
        arg0->unk218[i] = 0;
    }
}

void gcnewoption_freeActor(Actor *arg0, s32 arg1) {
    gcnewoption_free(actor_getAdditionalMem(arg0, ((s16 *)&arg1)[1]));
    actor_resizeAdditionalMem(arg0, ((s16 *)&arg1)[1], 0);
}

void gcnewoption_free(OptionState* a0)
{
	if ((a0->unk0 != 0xD) || (a0->unk20 != 0))
	{
		gcnewoption_freeZoomBoxes(a0);
	}
	_gldbstring_free(a0->unk240);
}

void gcnewoption_setOptionCount(OptionState* arg0, s32 arg1) {
	arg0->unk2 = arg1;
}

void gcnewoption_setTotalOptionCount(OptionState* arg0, s32 arg1) {
	arg0->unk4 = arg1;
}

void gcnewoption_setMode(OptionState* arg0, s32 arg1) {
	arg0->unk1C_24 = arg1;
}

void gcnewoption_start(OptionState* arg0) {
	arg0->unk0 = 1;
}

void gcnewoption_createZoomBoxes(OptionState *arg0) {
    s32 i;

    for (i = 0; i < arg0->unk2; i++) {
        arg0->unk3C[i] = _gczoombox_create((i + 1) * arg0->unk14 + arg0->unk256, arg0->unk1DC[i], 2, arg0->unk1C_17, 0);
        _gczoombox_setAnimationDuration(arg0->unk3C[i], 45.0f);
        _gczoombox_entrypoint_42(arg0->unk3C[i], 0.3f);
        _gczoombox_setHorizontalLayout(arg0->unk3C[i], arg0->unk254, arg0->unk258, arg0->unk25C, 0);
        _gczoombox_setHighlightDimmed(arg0->unk3C[i], arg0->unk1C_23);
        _gczoombox_setSoundsEnabled(arg0->unk3C[i], arg0->unk238 == 0);
        if (arg0->unk1C_21) {
            _gczoombox_setTextTimingOptions(arg0->unk3C[i], 100.0f, 0, 2, 0.1f, 0, 0);
        }
        if (arg0->unk1C_24 == 3) {
            _gczoombox_setAnimationDuration(arg0->unk3C[i], 1000.0f);
            _gczoombox_highlight(arg0->unk3C[i], 0);
        }
        arg0->unk80[i] = (i + 1) * arg0->unk14;
        arg0->unk5A[i][0] = arg0->unk5A[i][1] = arg0->unk5A[i][2] = 0xFF;
        arg0->unk50[i] = -1;
        arg0->unk78[i] = arg0->unk1DC[i];
    }
    if (arg0->unk1C_24 == 3) {
        arg0->unk6 = -1;
    } else {
        arg0->unk6 = 0;
    }
    arg0->unk8 = 0;
    arg0->unk1C_29 = 0;
    if (arg0->unk1C_28) {
        arg0->unk20 = 0;
    } else {
        arg0->unk20 = _gczoombox_create(0x1C, arg0->unk236, 0, 0, 0);
        if (!arg0->unk1C_20) {
            arg0->unk1C_18 = 1;
            _gczoombox_setString(arg0->unk20, _gldbstring_getLine(arg0->unk23C, arg0->unk26));
        }
        _gczoombox_setSoundsEnabled(arg0->unk20, arg0->unk238 == 0);
        if (arg0->unk1C_21) {
            _gczoombox_setTextTimingOptions(arg0->unk20, 30.0f, 0, 2, 0.1f, 0, 0);
        }
    }
    gcnewoption_resetSelectionState(arg0);
}

void gcnewoption_freeZoomBoxes(OptionState *arg0) {
    s32 i;

    for (i = 0; i < arg0->unk2; i++) {
        if (arg0->unk3C[i] != 0) {
            _gczoombox_free(arg0->unk3C[i]);
            arg0->unk3C[i] = 0;
            arg0->unk94[i] = -1;
        }
    }
    if (arg0->unk20 != 0) {
        _gczoombox_free(arg0->unk20);
        arg0->unk20 = 0;
        arg0->unk24 = 0xFF;
    }
}

void gcnewoption_playSelectionSound(OptionState *arg0, s32 arg1) {
    if (arg0->unk238 == 0) {
        _gczoomboxdata_playSound(arg0->unk1DC[arg1]);
    }
}

s32 gcnewoption_moveSelectionUp(OptionState *arg0) {
    if (arg0->unk6 <= 0) {
        return 0;
    }
    arg0->unk6--;
    if (gcnewoption_getVisibleIndex(arg0, arg0->unk6) == -1) {
        arg0->unk8--;
        arg0->unkA--;
        if (arg0->unkA < 0) {
            arg0->unkA = arg0->unk2 - 1;
        }
    }
    return 1;
}

s32 gcnewoption_moveSelectionDown(OptionState *arg0) {
    if (arg0->unk6 >= arg0->unk4 - 1) {
        return 0;
    }
    arg0->unk6++;
    if (gcnewoption_getVisibleIndex(arg0, arg0->unk6) == -1) {
        arg0->unk8++;
        arg0->unkA++;
        if (arg0->unkA >= arg0->unk2) {
            arg0->unkA = 0;
        }
    }
    return 1;
}

void gcnewoption_setOptionText(OptionState *arg0, u32 arg1, s16 arg2) {
    if (arg2 != arg0->unkEC[arg1]) {
        arg0->unkEC[arg1] = arg2;
    }
}

void gcnewoption_setOptionColor(OptionState *arg0, s32 arg1, s16 *arg2) {
    if (arg2[0] != arg0->unk128[arg1][0] || arg2[1] != arg0->unk128[arg1][1] || arg2[2] != arg0->unk128[arg1][2]) {
        arg0->unk128[arg1][0] = arg2[0];
        arg0->unk128[arg1][1] = arg2[1];
        arg0->unk128[arg1][2] = arg2[2];
    }
}

void gcnewoption_setTitleScroll(OptionState* arg0, s16 arg1, s16 arg2, s16 arg3, f32 arg4) {
	arg0->unk26 = arg1;
	arg0->unk28 = arg2;
	arg0->unk2A = arg3;
	arg0->unk2C = arg4;
	arg0->unk30 = arg4;
}

void gcnewoption_playOptionSound(s32 arg0) {
    u32 var_a1;

    var_a1 = 0;
    switch (arg0) {                                 /* irregular */
    case 0:
        var_a1 = 0x96;
        break;
    case 1:
        var_a1 = 0x97;
        break;
    case -1:
        var_a1 = 0xF;
        break;
    }
    if (var_a1 != 0) {
        func_800FC6B0(var_a1);
    }
}

void gcnewoption_updateToggleOption(ActorMarker *arg0, OptionState *arg1, s32 arg2, s32 arg3) {
    if (arg3 == 1) {
        switch (arg1->unkB0[arg2]) {
            case 0:
                arg1->unkB0[arg2] = 1;
                arg1->unk248(arg1->unk24C, arg1, arg2, arg3);
                break;
            case 1:
                arg1->unkB0[arg2] = 0;
                arg1->unk248(arg1->unk24C, arg1, arg2, arg3);
                break;
            case -1:
                arg1->unk248(arg1->unk24C, arg1, arg2, arg3);
                break;
        }
        gcnewoption_playOptionSound(arg1->unkB0[arg2]);
    } else {
        arg1->unk248(arg1->unk24C, arg1, arg2, arg3);
    }
}

void gcnewoption_entrypoint_16(ActorMarker *arg0, OptionState *arg1, s32 arg2, s32 arg3) {
    if (arg3 != 1) {
        arg1->unk248(arg1->unk24C, arg1, arg2, arg3);
    }
}

s32 gcnewoption_isOptionOff(OptionState *arg0, s32 arg1) {
    return arg0->unkB0[arg1] == 0;
}

s32 gcnewoption_isOptionOn(OptionState *arg0, s32 arg1) {
    return arg0->unkB0[arg1] == 1;
}

s32 gcnewoption_isOptionUnavailable(OptionState *arg0, s32 arg1) {
    return arg0->unkB0[arg1] == -1;
}

s16 gcnewoption_getOptionValue(OptionState *arg0, s32 arg1) {
    return arg0->unkB0[arg1];
}

void gcnewoption_setOptionOff(OptionState *arg0, s32 arg1) {
    arg0->unkB0[arg1] = 0;
}

void gcnewoption_setOptionOn(OptionState *arg0, s32 arg1) {
    arg0->unkB0[arg1] = 1;
}

void gcnewoption_setOptionUnavailable(OptionState *arg0, s32 arg1) {
    arg0->unkB0[arg1] = -1;
}

void gcnewoption_setOptionValue(OptionState *arg0, s32 arg1, s32 arg2) {
    arg0->unkB0[arg1] = arg2;
}

void gcnewoption_setDisplayUpdatesEnabled(OptionState *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1C_22 = 0;
    } else {
        arg0->unk1C_22 = 1;
    }
}

void gcnewoption_entrypoint_26(OptionState *arg0, s32 arg1) {
    s32 i;
    s32 index;

    if (arg1) {
        arg0->unk1C_23 = 0;
    } else {
        arg0->unk1C_23 = 1;
    }
    for (i = 0; i < arg0->unk2; i++) {
        index = gcnewoption_getWrappedIndex(arg0, i);
        if (arg0->unk3C[index] != 0) {
            _gczoombox_setHighlightDimmed(arg0->unk3C[index], arg1 ? 0 : 1);
        }
    }
}

void gcnewoption_setOptionHighlight(OptionState *arg0, s32 arg1, s32 arg2) {
    s32 index;
    s32 temp;

    arg0->unk218[arg1] = arg2;
    temp = gcnewoption_getVisibleIndex(arg0, arg1);
    index = gcnewoption_getWrappedIndex(arg0, temp);
    if (temp != -1) {
        index = gcnewoption_getWrappedIndex(arg0, temp);
        if (arg0->unk3C[index] != 0) {
            _gczoombox_setHighlight(arg0->unk3C[index], arg2);
        }
    }
}

void gcnewoption_setAnimationSpeed(OptionState *arg0) {
    s32 i;

    gcnewoption_setTransitionDelay(arg0, 0.1f);
    arg0->unk1C_21 = 1;
    if (arg0->unk20 != 0) {
        _gczoombox_setTextTimingOptions(arg0->unk20, 30.0f, 0, 2, 0.1f, 0, 0);
    }
    for (i = 0; i < arg0->unk2; i++) {
        if (arg0->unk3C[i] != 0) {
            _gczoombox_setTextTimingOptions(arg0->unk3C[i], 100.0f, 0, 2, 0.1f, 0, 0);
        }
    }
}

void gcnewoption_setSelectedHighlightOnly(OptionState* arg0, s32 arg1) {
	arg0->unk1C_19 = arg1;
}

void gcnewoption_randomizeOptionTexts(OptionState *arg0, s16 *arg1) {
    s16 sp64[30];
    s32 i;
    s32 j;
    s32 id;
    s32 valid;
    u16 text;

    for (i = 0; i < arg0->unk4; i++) {
        valid = FALSE;
        while (!valid) {
            id = rand_iBounded(0xC, 0xD2);
            if (_gczoomboxdata_hasText(id)) {
                text = _gczoomboxdata_getTextId(id);
                if (text != _gczoomboxdata_getTextId(arg0->unk236)) {
                    valid = TRUE;
                    if (arg1 != NULL) {
                        for (j = 0; arg1[j] != -1; j++) {
                            if (text == _gczoomboxdata_getTextId(arg1[j])) {
                                valid = FALSE;
                                break;
                            }
                        }
                    }
                    if (valid) {
                        for (j = i - 1; j >= 0; j--) {
                            if (text == _gczoomboxdata_getTextId(sp64[j])) {
                                valid = FALSE;
                                break;
                            }
                        }
                    }
                }
            }
        }
        gcnewoption_setOptionTextId(arg0, i, id);
        sp64[i] = id;
    }
}

void gcnewoption_setOptionTextId(OptionState *arg0, s32 arg1, s16 arg2) {
    arg0->unk1DC[arg1] = arg2;
}

void gcnewoption_setTitleTextId(OptionState *arg0, s16 arg1) {
    arg0->unk236 = arg1;
    _gczoombox_transitionDialogType(arg0->unk20, arg1);
}

void gcnewoption_hideZoomBoxes(OptionState *arg0) {
    s32 i;

    arg0->unk238 = 1;
    if (arg0->unk20 != 0) {
        _gczoombox_setSoundsEnabled(arg0->unk20, 0);
    }
    for (i = 0; i < arg0->unk2; i++) {
        _gczoombox_setSoundsEnabled(arg0->unk3C[i], 0);
    }
}

void gcnewoption_setTitleText(OptionState *arg0, s32 arg1) {
    if (arg0->unk20 != 0) {
        _gczoombox_close(arg0->unk20);
        _gczoombox_setString(arg0->unk20, _gldbstring_getLine(arg0->unk23C, arg1));
        arg0->unk1C_18 = 1;
        arg0->unk30 = arg0->unk2C;
    }
}

void gcnewoption_updateSelectionDisplay(OptionState *arg0) {
    s32 i;
    s32 index;
    s32 option;
    s32 selected;
    s32 state;
    s32 zoombox;

    if (!arg0->unk1C_22) {
        selected = gcnewoption_getVisibleIndex(arg0, arg0->unk6);
        for (i = 0; i < arg0->unk2; i++) {
            index = gcnewoption_getWrappedIndex(arg0, i);
            option = gcnewoption_getOptionIndex(arg0, i);
            gcnewoption_updateOptionDisplay(arg0, i);
            if (arg0->unk1C_19) {
                _gczoombox_setHighlight(arg0->unk3C[index], selected == i ? 1 : 0);
            } else {
                _gczoombox_setHighlight(arg0->unk3C[index], arg0->unk218[option]);
            }
            if (selected == i && !_gczoombox_isHighlighted(arg0->unk3C[index])) {
                gcnewoption_playSelectionSound(arg0, option);
            }
            _gczoombox_highlight(arg0->unk3C[index], selected == i);
            _gczoombox_update(arg0->unk3C[index]);
        }
        gcnewoption_updateOptionPositions(arg0);
    }
    if (arg0->unk20 != 0) {
        zoombox = arg0->unk20;
        state = _gczoombox_getState(arg0->unk20);
        _gczoombox_update(zoombox);
        if (arg0->unk0 == 3 || arg0->unk0 == 4 || arg0->unk0 == 5) {
            arg0->unk24 = state;
        }
    }
    arg0->unkC = _gldialog_getLanguageIndex();
}

void gcnewoption_updateOptionPositions(OptionState *arg0) {
    s32 i;
    s32 index;
    s32 height;
    s16 temp;
    f32 target;
    f32 diff;
    f32 limit;

    for (i = 0; i < arg0->unk2; i++) {
        index = gcnewoption_getWrappedIndex(arg0, i);
        target = (i + 1) * arg0->unk14;
        limit = arg0->unk14 * 1.9f;
        diff = target - arg0->unk80[index];
        if (diff > limit) {
            arg0->unk80[index] = (arg0->unk2 + 1) * arg0->unk14;
            _gczoombox_entrypoint_28(arg0->unk3C[index], 0);
            arg0->unk34 = 0xFF;
        } else if (diff < -limit) {
            arg0->unk80[index] = 0.0f;
            _gczoombox_entrypoint_28(arg0->unk3C[index], 0);
            arg0->unk34 = 0xFF;
        }
        if (arg0->unk34 >= 20.0f) {
            arg0->unk34 -= 20.0f;
        }
        if (arg0->unk80[index] > arg0->unk14 * 0.66f && arg0->unk80[index] < arg0->unk14 * (arg0->unk2 + 0.66f)) {
            height = _gczoombox_entrypoint_29(arg0->unk3C[index]);
            temp = height;
            if (height < 0xEC) {
                _gczoombox_entrypoint_28(arg0->unk3C[index], temp + 0x14);
            }
        } else {
            height = _gczoombox_entrypoint_29(arg0->unk3C[index]);
            temp = height;
            if (height >= 0x14) {
                _gczoombox_entrypoint_28(arg0->unk3C[index], temp - 0x14);
            }
        }
        if (target != arg0->unk80[index]) {
            if (target < arg0->unk80[index]) {
                arg0->unk80[index] -= 4.0f;
                if (arg0->unk80[index] <= target) {
                    arg0->unk80[index] = target;
                } else {
                    arg0->unk1C_31 = 1;
                }
            } else if (arg0->unk80[index] < target) {
                arg0->unk80[index] += 4.0f;
                if (target <= arg0->unk80[index]) {
                    arg0->unk80[index] = target;
                } else {
                    arg0->unk1C_31 = 1;
                }
            }
            _gczoombox_setPosition(arg0->unk3C[index], arg0->unk80[index] + arg0->unk256);
        }
    }
}

s32 gcnewoption_updateOpening(OptionState *arg0) {
    s32 i;
    s32 ret;
    s32 state;
    s32 titleState;

    ret = TRUE;
    for (i = 0; i < arg0->unk2; i++) {
        state = _gczoombox_getState(arg0->unk3C[i]);
        switch (state) {
            case 0:
                if (i == 0) {
                    if (arg0->unk20 == 0 || _gczoombox_getState(arg0->unk20) == 1 || _gczoombox_getState(arg0->unk20) == 2 || _gczoombox_getState(arg0->unk20) == 3 || timer_reachedZero(&arg0->unk38)) {
                        _gczoombox_entrypoint_9(arg0->unk3C[i]);
                        if (arg0->unk9C[i] == 0.0f) {
                            arg0->unk9C[i] = arg0->unk18;
                        }
                    }
                } else if (_gczoombox_getState(arg0->unk3C[i - 1]) == 1 || _gczoombox_getState(arg0->unk3C[i - 1]) == 2 || _gczoombox_getState(arg0->unk3C[i - 1]) == 3 || timer_reachedZero(&arg0->unk9C[i - 1])) {
                    _gczoombox_entrypoint_9(arg0->unk3C[i]);
                    if (arg0->unk9C[i] == 0.0f) {
                        arg0->unk9C[i] = arg0->unk18;
                    }
                }
                break;
            case 1:
                _gczoombox_requestTextScroll(arg0->unk3C[i]);
                arg0->unk94[i] = state;
                break;
            case 2:
            case 3:
                arg0->unk94[i] = state;
                break;
        }
        if (arg0->unk94[i] <= 0) {
            ret = FALSE;
        }
    }
    if (arg0->unk20 != 0) {
        titleState = _gczoombox_getState(arg0->unk20);
        switch (titleState) {
            case 0:
                ret = FALSE;
                if (titleState != arg0->unk24) {
                    _gczoombox_entrypoint_9(arg0->unk20);
                    _gczoombox_requestTextScroll(arg0->unk20);
                    if (arg0->unk38 == 0.0f) {
                        arg0->unk38 = arg0->unk18;
                    }
                }
                break;
            case 2:
                break;
            case 3:
                break;
        }
        arg0->unk24 = titleState;
    }
    return ret;
}

s32 gcnewoption_updateClosing(OptionState *arg0) {
    s32 i;
    s32 state;
    s32 titleState;
    s32 ret;
    s32 busy;

    ret = TRUE;
    busy = FALSE;
    for (i = 0; i < arg0->unk2; i++) {
        switch (_gczoombox_getState(arg0->unk3C[i])) {
            case 0:
            case 2:
            case 3:
                busy = TRUE;
                break;
        }
    }
    if (arg0->unk20 != 0) {
        switch (_gczoombox_getState(arg0->unk20)) {
            case 0:
            case 2:
            case 3:
                busy = TRUE;
                break;
        }
    }
    for (i = 0; i < arg0->unk2; i++) {
        state = _gczoombox_getState(arg0->unk3C[i]);
        switch (state) {
            case 0:
            case 2:
            case 3:
                ret = FALSE;
                if (state != arg0->unk94[i]) {
                    _gczoombox_skip(arg0->unk3C[i]);
                }
                arg0->unk94[i] = state;
                break;
            case 4:
                ret = FALSE;
                if (!busy) {
                    if (state != arg0->unk94[i]) {
                        _gczoombox_entrypoint_10(arg0->unk3C[i]);
                    }
                    arg0->unk94[i] = state;
                }
                break;
            case 5:
                arg0->unk94[i] = state;
                break;
            default:
                arg0->unk94[i] = state;
                break;
        }
    }
    if (arg0->unk20 != 0) {
        titleState = _gczoombox_getState(arg0->unk20);
        switch (titleState) {
            case 0:
            case 2:
            case 3:
                ret = FALSE;
                if (titleState != arg0->unk24) {
                    _gczoombox_skip(arg0->unk20);
                }
                break;
            case 4:
                ret = FALSE;
                if (titleState != arg0->unk24) {
                    _gczoombox_entrypoint_10(arg0->unk20);
                }
                break;
            case 5:
            case 6:
                break;
        }
        arg0->unk24 = titleState;
    }
    return ret;
}

s32 gcnewoption_updateUnselectedBoxes(OptionState *arg0) {
    s32 index;
    s32 state;
    s32 i;
    s32 ret;

    ret = TRUE;
    for (i = 0; i < arg0->unk2; i++) {
        if (gcnewoption_getOptionIndex(arg0, i) != arg0->unk6) {
            index = gcnewoption_getWrappedIndex(arg0, i);
            state = _gczoombox_getState(arg0->unk3C[index]);
            switch (state) {
                case 0:
                case 2:
                case 3:
                    ret = FALSE;
                    if (state != arg0->unk94[index]) {
                        _gczoombox_requestTextScrollStop(arg0->unk3C[index]);
                        _gczoombox_entrypoint_10(arg0->unk3C[index]);
                    }
                    break;
                case 4:
                    if (state != arg0->unk94[index]) {
                        _gczoombox_entrypoint_10(arg0->unk3C[index]);
                    }
                    break;
                case 5:
                    break;
                default:
                    break;
            }
            arg0->unk94[index] = state;
        }
    }
    return ret;
}

s32 gcnewoption_updateHiddenBoxes(OptionState *arg0) {
    s32 index;
    s32 state;
    s32 i;
    s32 ret;

    ret = TRUE;
    for (i = 0; i < arg0->unk2; i++) {
        if (gcnewoption_getOptionIndex(arg0, i) != arg0->unk6) {
            index = gcnewoption_getWrappedIndex(arg0, i);
            state = _gczoombox_getState(arg0->unk3C[index]);
            switch (state) {
                case 0:
                case 2:
                case 3:
                    ret = FALSE;
                    if (state != arg0->unk94[index]) {
                        _gczoombox_skip(arg0->unk3C[index]);
                        arg0->unk50[index] = -1;
                    }
                    break;
                case 4:
                case 5:
                    break;
                default:
                    break;
            }
            arg0->unk94[index] = state;
        }
    }
    return ret;
}

s32 gcnewoption_areOptionsSettled(OptionState *arg0) {
    s32 index;
    s32 state;
    s32 i;
    s32 ret;

    ret = TRUE;
    for (i = 0; i < arg0->unk2; i++) {
        if (gcnewoption_getOptionIndex(arg0, i) != arg0->unk6) {
            index = gcnewoption_getWrappedIndex(arg0, i);
            state = _gczoombox_getState(arg0->unk3C[index]);
            switch (state) {
                case 0:
                    ret = FALSE;
                    if (state != arg0->unk94[index]) {
                        _gczoombox_entrypoint_9(arg0->unk3C[index]);
                        _gczoombox_requestTextScroll(arg0->unk3C[index]);
                    }
                    break;
                case 4:
                    ret = FALSE;
                    if (state != arg0->unk94[index]) {
                        _gczoombox_requestTextScroll(arg0->unk3C[index]);
                    }
                    break;
                case 2:
                    break;
            }
            arg0->unk94[index] = state;
        }
    }
    return ret;
}

s32 gcnewoption_updateOptionText(OptionState *arg0) {
    s32 ret;
    s32 index;
    s32 state;

    ret = TRUE;
    index = gcnewoption_getWrappedIndex(arg0, gcnewoption_getVisibleIndex(arg0, arg0->unk6));
    state = _gczoombox_getState(arg0->unk3C[index]);
    switch (state) {
        case 0:
        case 3:
            if (state != arg0->unk94[index]) {
                _gczoombox_closeImmediately(arg0->unk3C[index]);
            }
            ret = FALSE;
            break;
        case 4:
            if (state != arg0->unk94[index]) {
                _gczoombox_entrypoint_10(arg0->unk3C[index]);
            }
            ret = FALSE;
            break;
        case 5:
        case 6:
            break;
        default:
            break;
    }
    arg0->unk94[index] = state;
    if (arg0->unk20 != 0) {
        state = _gczoombox_getState(arg0->unk20);
        switch (state) {
            case 0:
            case 2:
            case 3:
            case 6:
                ret = FALSE;
                if (state != arg0->unk24) {
                    _gczoombox_closeImmediately(arg0->unk20);
                }
                break;
            case 4:
                ret = FALSE;
                if (state != arg0->unk24) {
                    _gczoombox_entrypoint_10(arg0->unk20);
                }
                break;
            case 5:
                break;
        }
        arg0->unk24 = state;
    }
    return ret;
}

void gcnewoption_updateOptionDisplay(OptionState *arg0, s32 arg1) {
    s32 option;
    s32 index;
    s32 text;
    s32 language;

    option = gcnewoption_getOptionIndex(arg0, arg1);
    index = gcnewoption_getWrappedIndex(arg0, arg1);
    text = arg0->unkEC[option];
    language = _gldialog_getLanguageIndex();
    if (text != arg0->unk50[gcnewoption_getWrappedIndex(arg0, arg1)] || arg0->unk5A[index][0] != arg0->unk128[option][0] || arg0->unk5A[index][1] != arg0->unk128[option][1] || arg0->unk5A[index][2] != arg0->unk128[option][2] || arg0->unk78[index] != arg0->unk1DC[option] || language != arg0->unkC) {
        _gczoombox_close(arg0->unk3C[index]);
        _gczoombox_setColorComponents(arg0->unk3C[index], arg0->unk128[option]);
        _gczoombox_setString(arg0->unk3C[index], _gldbstring_getLine(arg0->unk23C, text));
        _gczoombox_setHighlight(arg0->unk3C[index], arg0->unk218[option]);
        _gczoombox_setDialogType(arg0->unk3C[index], arg0->unk1DC[option]);
        arg0->unk50[index] = text;
        arg0->unk5A[index][0] = arg0->unk128[option][0];
        arg0->unk5A[index][1] = arg0->unk128[option][1];
        arg0->unk5A[index][2] = arg0->unk128[option][2];
        arg0->unk78[index] = arg0->unk1DC[option];
    }
}

void gcnewoption_updateDescription(OptionState *arg0) {
    s16 n;

    if (arg0->unk20 == 0) {
        return;
    }
    if ((arg0->unk28 == 0) && (arg0->unk2A == 0)) {
        return;
    }
    if (arg0->unk30 <= 0.0f) {
        n = arg0->unk26 + 1;
        if (arg0->unk2A < n) {
            n = arg0->unk28 - 1;
        }
        _gczoombox_close(arg0->unk20);
        _gczoombox_setString(arg0->unk20, _gldbstring_getLine(arg0->unk23C, n));
        arg0->unk1C_18 = 1;
        arg0->unk26 = n;
        arg0->unk30 = arg0->unk2C;
    } else if (_gczoombox_getState(arg0->unk20) == 3) {
        arg0->unk30 -= time_getDelta();
    }
}

void gcnewoption_resetSelectionState(OptionState *arg0) {
    s32 i;

    for (i = 0; i < arg0->unk2; i++) {
        arg0->unk94[i] = -1;
    }
    arg0->unk24 = 0xFF;
}

void gcnewoption_setNoTitle(ActorMarker *arg0, OptionState *arg1, s32 arg2, s32 arg3) {
    struct { s16 unk0; s16 unk2; } sp1C;

    sp1C.unk0 = arg2;
    sp1C.unk2 = arg3;
    event_setPointerArg(arg1);
    event_sendToActorByMarker(arg0, 0x20, *(s32 *)&sp1C);
}

void gcnewoption_entrypoint_36(OptionState* arg0) {
	arg0->unk1C_28 = 1;
}

void func_80802B24_gcnewoption(OptionState* arg0, s32 arg1)
{
	if (arg1 != 0)
	{
		arg0->unk1C_27 = 1;
		return;
	}
	arg0->unk1C_27 = 0;
}

u32 gcnewoption_enterSelectionState(OptionState *a0, u32 a1) {
    s16 temp_v0;

    temp_v0 = a0->unk0;
    if ((temp_v0 == 5) || (temp_v0 == 4)) {
        if (a1 != 0) {
            a0->unk1C_29 = 1;
        } else {
            a0->unk1C_29 = 0;
        }
        gcnewoption_resetSelectionState(a0);
        a0->unk0 = 6;
        return 1U;
    }
    return 0U;
}

s32 gcnewoption_enterCloseState(OptionState *arg0, s32 arg1) {
    s32 index;

    if (arg0->unk0 == 5 || arg0->unk0 == 0xA) {
        index = gcnewoption_getWrappedIndex(arg0, gcnewoption_getVisibleIndex(arg0, arg0->unk6));
        gcnewoption_resetSelectionState(arg0);
        arg0->unk0 = 9;
        func_80802B24_gcnewoption(arg0, 1);
        if (arg1) {
            _gczoombox_setAnimationDuration(arg0->unk3C[index], 1000.0f);
        }
        return TRUE;
    }
    return FALSE;
}

s32 gcnewoption_enterCancelState(OptionState *arg0) {
    s32 index;

    if (arg0->unk0 == 5 || arg0->unk0 == 9) {
        index = gcnewoption_getWrappedIndex(arg0, gcnewoption_getVisibleIndex(arg0, arg0->unk6));
        gcnewoption_resetSelectionState(arg0);
        arg0->unk0 = 0xA;
        _gczoombox_setAnimationDuration(arg0->unk3C[index], 45.0f);
        return TRUE;
    }
    return FALSE;
}

void gcnewoption_setLayout(OptionState* arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4, f32 arg5) {
	arg0->unk254 = arg1;
	arg0->unk256 = arg2;
	arg0->unk14 = arg3;
	arg0->unk258 = arg4;
	arg0->unk25C = arg5;
}

void gcnewoption_setSelection(OptionState *arg0, s32 arg1) {
    arg0->unk6 = arg1;
    arg0->unkA = 0;
    arg0->unk8 = arg1 - (arg0->unk2 - 1) / 2;
    if (arg0->unk8 < 0) {
        arg0->unk8 = 0;
    }
    if (arg0->unk8 > arg0->unk4 - arg0->unk2) {
        arg0->unk8 = arg0->unk4 - arg0->unk2;
    }
    gcnewoption_playSelectionSound(arg0, arg1);
}

void gcnewoption_setTransitionDelay(OptionState* arg0, f32 arg1) {
	arg0->unk18 = arg1;
}

s32 gcnewoption_highlightOption(OptionState *arg0, s32 arg1, s32 arg2) {
    s32 temp;

    temp = gcnewoption_getVisibleIndex(arg0, arg1);
    if (temp != -1) {
        _gczoombox_highlight(arg0->unk3C[gcnewoption_getWrappedIndex(arg0, temp)], arg2);
        return TRUE;
    }
    return FALSE;
}

void gcnewoption_setDescriptionVisible(OptionState *arg0, s32 arg1) {
    arg0->unk1C_20 = arg1;
    if (arg1) {
        _gczoombox_setTextTimingOptions(arg0->unk20, 0.0f, 0, 2, 0.1f, 0, 0);
        return;
    }
    if (!arg0->unk1C_18) {
        _gczoombox_close(arg0->unk20);
        _gczoombox_setString(arg0->unk20, _gldbstring_getLine(arg0->unk23C, arg0->unk26));
        arg0->unk1C_18 = 1;
    }
    if (arg0->unk1C_21) {
        _gczoombox_setTextTimingOptions(arg0->unk20, 30.0f, 0, 2, 0.1f, 0, 0);
    } else {
        _gczoombox_setTextTimingOptions(arg0->unk20, 15.0f, 0, 2, 0.1f, 0, 0);
    }
}

s32 gcnewoption_getSelection(OptionState* arg0) {
	return arg0->unk6;
}

void gcnewoption_setController(OptionState* arg0, s32 arg1) {
	arg0->unk250 = arg1;
}

s32 gcnewoption_isSelectionActive(OptionState* arg0) {
	return arg0->unk24 == 3;
}

int gcnewoption_isActive(OptionState* arg0) {
	return arg0->unk0 >= 3 && arg0->unk0 < 0xB;
}

void gcnewoption_entrypoint_49(OptionState* arg0, s32 arg1) {
	arg0->unk1C_17 = arg1;
}
