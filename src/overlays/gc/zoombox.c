#include "gc/zoombox.h"

void _gczoomboxdata_getDialogTypes(s32, s8 *, s8 *);
u16 _gczoomboxdata_getId(s32);
u8 _gczoomboxdata_getPointCount(s32);
void _gczoomboxdata_getPoint(s32, s32, s16 *, s16 *, f32 *);
f32 _suexpression_getTargetHeight(u8);
void controller_getFirstFaceButtons(s32, s32 *);
void controller_getFirstSideButtons(s32, s32 *);
f32 audio_getPitchRatio(s32);
s16 image_getFrameCount(void *);
void graphics_resetTextStyle(void);
void graphics_setTextOffset(s32);
s32 func_800C3528(u8, s32);
void sfxsource_setDuckable(u8, s32);
s32 sfxsource_setDistanceFalloff(u8, s32);
u8 sfxsource_newWithSfx(s32, s32);
s32 ability_isCooldownReady(s32);
void ncbaspline_setTextSoundIndex(s32);
void ncbaspline_setTextSoundId(s32);
f32 time_getUnclampedDelta(void);
s32 asset_isInflateEnabled(void);
s32 event_sendToAllActors(s32, s32);
void graphics_addSimpleText(s32, s32, char *);
void graphics_setSimpleTextAlpha(s32);
void graphics_setSimpleTextColors(s32, s32, s32);
void graphics_setSimpleTextFont(s32);
f32 _glintrosyncDll_getTimeDelta(void);

void gczoombox_cancelTextScrollRequest(ZoomboxStruct* arg0);
void gczoombox_cancelTextStopRequest(ZoomboxStruct* arg0);
void gczoombox_entrypoint_15(ZoomboxStruct* arg0);
void gczoombox_entrypoint_16(ZoomboxStruct* arg0);
void gczoombox_clearTextQueue(ZoomboxStruct* arg0);
void gczoombox_setTextTimingOptions(ZoomboxStruct *arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6);
void gczoombox_setTransitionSoundVolume(ZoomboxStruct* arg0, s32 arg1);
extern s16 D_80803E30_gczoombox[];
extern Vec2f D_80803E44_gczoombox[];
extern u8 D_80803E80_gczoombox[];

void gczoombox_freeSounds(ZoomboxStruct* arg0)
{
    s32 var_s1;

    if (arg0->unk14C[0] == -1.0f)
    {
        if (comusic_isTrackQueued(arg0->unk144[0]) != 0)
        {
            comusic_stopTrack(arg0->unk144[0]);
        }
    }
    else
    {
        for (var_s1 = 0; var_s1 < 5; var_s1++)
        {
            if (arg0->unk144[var_s1] != 0)
            {
                sfxsource_freeSfxsourceByIndex(arg0->unk144[var_s1]);
                arg0->unk178--;
            }

        }
    }
    for (var_s1 = 0; var_s1 < 5; var_s1++)
    {
        arg0->unk144[var_s1] = 0;
    }
}

void gczoombox_clearPreviousPortrait(ZoomboxStruct* arg0)
{
    if (arg0->unk142 != 0) {
        arg0->unk142 = 0U;
    }
}

void gczoombox_clearPortraits(ZoomboxStruct* arg0)
{
    if (arg0->unk140 != 0)
    {
        arg0->unk140 = 0U;
    }
    gczoombox_clearPreviousPortrait(arg0);
}

void gczoombox_free(ZoomboxStruct* arg0)
{
    if (arg0 != NULL) {
        ncbaspline_resetTextSoundState();
        gczoombox_freeSounds(arg0);
        gczoombox_clearPortraits(arg0);
        heap_free(arg0);
    }
}

void gczoombox_copyBytes(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    int i;

    for (i = arg2; i < arg3; i++) {
        arg1[i - arg2] = arg0[i];
    }
}

void _gczoombox_memClear(char* arg0, s32 arg1)
{
    s32 i;

    for (i = 0; i < arg1; i++) {
        arg0[i] = 0;
    }
}

void gczoombox_updateTextBounds(ZoomboxStruct *arg0) {
    arg0->unk1A4 = arg0->unk1B0 - (arg0->unk1E4_19 ? 0xF : 0xC) / 2;
    arg0->unk1A8 = (arg0->unk1E4_19 ? 0xF : 0xC) + arg0->unk1A4;
}

void func_80800294_gczoombox(ZoomboxStruct *arg0) {
    if (arg0->unk1E4_31 && !arg0->unk1E4_26) {
        arg0->unk1A4 = arg0->unk1B0;
    } else {
        gczoombox_updateTextBounds(arg0);
    }
}

void gczoombox_initTextState(ZoomboxStruct *arg0) {
    if (arg0->unk1E4_26 || arg0->unk1E4_31) {
        arg0->unk171 = 3;
        arg0->unk1C4 = arg0->unk1CC / 60.0f;
    } else {
        arg0->unk171 = 4;
    }
    arg0->unk19E = arg0->unk19C;
    arg0->unk1E4_23 = 0;
}

void gczoombox_setScrollSpeed(ZoomboxStruct* arg0, f32 arg1) {
    arg0->unk1F0 = arg1;
}

f32 gczoombox_updateScrollPosition(ZoomboxStruct *arg0) {
    f32 old = arg0->unk1EC;
    f32 d;

    if (arg0->unk1E4_1) {
        d = _glintrosyncDll_getTimeDelta();
    } else {
        d = time_getDelta();
    }
    d /= arg0->unk1F0;
    if (!arg0->unk1E4_2) {
        d = -d;
    }
    arg0->unk1EC += d;
    return old;
}

int gczoombox_isTextPositionCrossed(ZoomboxStruct *arg0, f32 arg1, f32 arg2) {
    if (arg0->unk1E4_2) {
        return arg1 <= arg2 && arg2 < arg0->unk1EC;
    }
    return arg2 <= arg1 && arg0->unk1EC < arg2;
}

void gczoombox_startTextScroll(ZoomboxStruct *arg0) {
    arg0->unk171 = 5;
    arg0->unk1E4_2 = 1;
    arg0->unk1E4_16 = 1;
    if (arg0->unk1E4_4) {
        gczoombox_setScrollSpeed(arg0, 0.2f);
    }
    arg0->unk170 = 0;
    gczoombox_cancelTextScrollRequest(arg0);
}

void gczoombox_stopTextScroll(ZoomboxStruct *arg0) {
    s32 i;

    arg0->unk171 = 6;
    arg0->unk1E4_2 = 0;
    arg0->unk1E4_16 = 1;
    arg0->unk1E4_23 = 0;
    _gczoombox_memClear(arg0->unk0, sizeof(arg0->unk0));
    _gczoombox_memClear(arg0->unk30, sizeof(arg0->unk30));
    arg0->unk1E4_30 = 0;
    arg0->unk1E4_29 = 0;
    arg0->unk1E4_27 = 0;
    arg0->unk1E4_26 = 0;
    arg0->unk1E4_31 = 0;
    if (arg0->unk14C[0] == -1.0f) {
        if (comusic_isTrackQueued(arg0->unk144[0])) {
            comusic_stopTrack(arg0->unk144[0]);
        }
    } else if (arg0->unk178) {
        for (i = 0; i < arg0->unk178; i++) {
            if (sfxsource_isPlaying(arg0->unk144[i])) {
                sfxsource_stop(arg0->unk144[i]);
            }
        }
    }
    arg0->unk170 = 0;
    gczoombox_cancelTextStopRequest(arg0);
}

int gczoombox_isPauseCharacter(u8 arg0, u8 arg1) {
    if (arg1 == 0) {
        return arg0 == '.' || arg0 == '!' || arg0 == ',' || arg0 == '-' || arg0 == '?';
    } else {
        return arg0 == '\1' || arg0 == '4' || arg0 == '@' || arg0 == 'B';
    }
}

s32 gczoombox_getStringLength(char* arg0)
{
    return string_length(arg0);
}

s32 gczoombox_isMarkerOwner(ActorMarker* arg0, s32 arg1)
{
    s32 temp = 0;
    if (arg1 == -1)
    {
        temp = 0;
    }
    else
    {
        temp = arg1 == arg0->unk12_1;
    }
    return temp;
}

void func_808006E0_gczoombox(ZoomboxStruct *arg0, s32 arg1) {
    s32 count = 0;
    s32 i;
    s32 j;

    for (i = 0; i < arg1 && count < 0x20; i++) {
        if (count != 0) {
            if (rand2_f() < 0.5f) {
                if (rand2_f() < 0.8f) {
                    D_80803E80_gczoombox[count] = 1;
                } else {
                    D_80803E80_gczoombox[count] = 0;
                }
                count++;
            }
        } else {
            D_80803E80_gczoombox[count] = 1;
            count++;
        }
    }
    D_80803E80_gczoombox[count++] = 0;
    i = 0;
    for (j = 0; j < count; j++) {
        if (D_80803E80_gczoombox[j] == 1) {
            if (D_80803E80_gczoombox[j + 1] == 1) {
                if (D_80803E80_gczoombox[j + 2] == 1) {
                    if (rand2_f() < 0.3f) {
                        arg0->unkF0[i] = 1;
                    } else {
                        arg0->unkF0[i] = 2;
                    }
                } else {
                    if (rand2_f() < 0.5f) {
                        arg0->unkF0[i] = 2;
                    } else {
                        arg0->unkF0[i] = (arg0->unk1D1 - 4) / 2;
                    }
                }
            } else {
                arg0->unkF0[i] = arg0->unk1D1 - 6;
            }
            i++;
        }
        arg0->unkF0[i] = 0;
        i++;
    }
    arg0->unk1D2 = i;
    arg0->unk1D0 = 0;
}

u8 gczoombox_createSoundSource(ZoomboxStruct *arg0, s32 arg1, s32 arg2) {
    u8 sp1F = sfxsource_newWithSfx(arg1, arg2);

    sfxsource_setDistanceMode(sp1F, 0);
    sfxsource_setDuckable(sp1F, 0);
    if (arg0->unk172 == 0x80 || arg0->unk172 == 0xBB) {
        sfxsource_setFxMix(sp1F, 0x40);
    }
    return sp1F;
}

void gczoombox_resetAudio(ZoomboxStruct *arg0) {
    s32 i;

    ncbaspline_resetTextSoundState();
    gczoombox_freeSounds(arg0);
    gczoombox_clearPortraits(arg0);
    for (i = 0; i < 8; i++) {
        arg0->unk17C[i] = NULL;
    }
    arg0->unk171 = 0;
    arg0->unk174 = arg0->unk1E4_20 = 0;
}

void gczoombox_playTextSound(ZoomboxStruct *arg0, s32 arg1) {
    s32 i;
    s32 index;
    f32 pitch;
    f32 min;
    f32 max;
    f32 lo;
    f32 hi;
    s32 rate_hi;
    f32 sp3C[3];

    index = 0;
    if (arg0 != NULL && arg0->unk178 && arg0->unk1E4_11) {
        if (arg0->unk14C[0] == -1.0f) {
            if (!comusic_isTrackQueued(arg0->unk144[0])) {
                func_800FC6B0(arg0->unk144[0]);
            }
        } else {
            for (i = 0; i < arg0->unk178; i++) {
                if (sfxsource_isPlaying(arg0->unk144[i])) {
                    sfxsource_stop(arg0->unk144[i]);
                }
            }
            if (arg0->unk178 != 1) {
                do {
                    index = rand2_iBounded(0, arg0->unk178);
                } while (index == arg0->unk1D3 || arg0->unk160[index] == 0);
            }
            arg0->unk1D3 = index;
            rate_hi = 0;
            lo = 0.2f;
            hi = 0.0f;
            pitch = arg0->unk14C[index]; if (pitch < -1.0f) {
                do {
                    min = rand2_iBounded(-12, 0);
                } while (min == -11.0f || min == -9.0f || min == -7.0f || min == -6.0f || min == -4.0f || min == -2.0f || min == -1.0f);
                pitch = arg0->unk14C[index];
                if (pitch < -2.0f) {
                    min -= pitch - -2.0f;
                }
                sfxsource_setPitch(arg0->unk144[index], audio_getPitchRatio(min * 100.0f));
            } else {
                min = (pitch - lo < 0.1f) ? 0.1f : pitch - lo;
                min = (min >= 2.0f) ? 1.99f : min;
                max = (pitch - hi < 2.0f) ? pitch - hi : 2.0f;
                max = (0.1f < max) ? max : 0.1f;
                sfxsource_setPitch(arg0->unk144[index], rand2_fBounded(min, max));
            }
            if (arg0->unk172 == arg0->unk13A) {
                if (gczoombox_isMarkerOwner(arg0->unk130, arg0->unk13C)) {
                    actorMarker_getRotation(arg0->unk130, arg0->unk134);
                    arg0->unk134[1] += _suexpression_getTargetHeight(arg0->unk172);
                }
                sp3C[0] = arg0->unk134[0];
                sp3C[1] = arg0->unk134[1];
                sp3C[2] = arg0->unk134[2];
                sfxsource_setVolume(arg0->unk144[index], rand2_iBounded((arg0->unk160[index] - 6000 < 0) ? 0 : arg0->unk160[index] - 6000, (arg0->unk160[index] - rate_hi < 0) ? 0 : arg0->unk160[index] - rate_hi));
            } else {
                sfxsource_setVolume(arg0->unk144[index], rand2_iBounded((arg0->unk160[index] - 6000 < 0) ? 0 : arg0->unk160[index] - 6000, (arg0->unk160[index] - rate_hi < 0) ? 0 : arg0->unk160[index] - rate_hi));
            }
            sfxsource_play(arg0->unk144[index]);
            ncbaspline_setTextSoundId(arg0->unk172);
            ncbaspline_setTextSoundIndex(index);
        }
    }
}

int gczoombox_isControlCharacter(u8 arg0)
{
    return arg0 >= 0x7F && arg0 < 0x88;
}

void gczoombox_expandControlCharacters(ZoomboxStruct* arg0, char* dst, char* arg2)
{
    char* var_s0 = dst;
    char* var_s1 = arg2;
    s32 sp34[3];
    f32 temp_f0;
    temp_f0 = arg0->unk1AC / 255.0f;
    sp34[0] = arg0->unk1B4 * temp_f0;
    sp34[1] = arg0->unk1B5 * temp_f0;
    sp34[2] = arg0->unk1B6 * temp_f0;
    *dst = 0;
    while (*var_s1 != '\0')
    {
        //is this character between 0x7F and 0x88
        if (gczoombox_isControlCharacter(*var_s1) != 0)
        {
            *var_s0 = 0;
            _fxfontstring_entrypoint_3(dst, D_80803E30_gczoombox[0x87 - *var_s1], arg0->unk1E8);
            var_s0 = dst;
            while (*var_s0 != '\0')
            {
                var_s0++;
            }
        }
        else
        {
            *var_s0 = *var_s1;
            var_s0++;
        }
        var_s1++;
    }

    *var_s0 = '\0';
}

void gczoombox_drawText(ZoomboxStruct *arg0) {
    s32 sp3C[3];
    f32 temp_f0;
    s32 sp34;

    temp_f0 = arg0->unk1AC / 255.0f;
    sp3C[0] = arg0->unk1B4 * temp_f0;
    sp3C[1] = arg0->unk1B5 * temp_f0;
    sp3C[2] = arg0->unk1B6 * temp_f0;
    graphics_resetTextStyle();
    graphics_setSimpleTextColors(sp3C[0], sp3C[1], sp3C[2]);
    graphics_setSimpleTextAlpha(arg0->unk1BC);
    if (arg0->unk1E4_15) {
        graphics_setSimpleTextFont(1);
    } else if (arg0->unk1E4_19) {
        graphics_setSimpleTextFont(2);
    }
    if (arg0->unk172 == 0x44) {
        sp34 = arg0->unk1AE + 4.0f * arg0->unk1DC;
    } else if (arg0->unk1E4_24) {
        if (func_800A8184() == 4) {
            sp34 = arg0->unk1AE - arg0->unk1F4 * (216.0f * arg0->unk1DC);
        } else {
            sp34 = (0x130 - arg0->unk1AE) + 8.0f * arg0->unk1DC;
        }
    } else if (arg0->unk1E4_15) {
        sp34 = arg0->unk1AE + (24.0f * arg0->unk1DC + 8.0f);
    } else {
        sp34 = arg0->unk1AE + (24.0f * arg0->unk1DC + 4.0f);
    }
    if (arg0->unk1E4_30) {
        if (arg0->unk1E4_17) {
            graphics_setTextOffset(arg0->unk1B0 - (arg0->unk1E4_19 ? 0xF : 0xC) / 2);
        }
        gczoombox_expandControlCharacters(arg0, arg0->unk60, arg0->unk0);
        graphics_addSimpleText(sp34, arg0->unk1A4, arg0->unk60);
    }
    if (arg0->unk1E4_29) {
        graphics_setTextOffset(-0x7FFF);
        gczoombox_expandControlCharacters(arg0, arg0->unk90, arg0->unk30);
        graphics_addSimpleText(sp34, arg0->unk1A8, arg0->unk90);
    }
    arg0->unk1E8 += (arg0->unk1E4_1 ? _glintrosyncDll_getTimeDelta() : time_getDelta()) * 10.0f * (arg0->unk1E4_7 ? 1.0f : -1.0f);
    if (arg0->unk1E8 >= 4.0f) {
        arg0->unk1E8 = 3.999f;
        arg0->unk1E4_7 = (s32) arg0->unk1E4_7 ^ 1;
    } else if (arg0->unk1E8 < 0) {
        arg0->unk1E4_7 = (s32) arg0->unk1E4_7 ^ 1;
        arg0->unk1E8 = 0.0f;
    }
}

void gczoombox_drawDialogModel(ZoomboxStruct *arg0, GraphicsBuffers *arg1) {
    _fxdialog_reset();
    _fxdialog_setPosition(arg0->unk1AE, arg0->unk1B0);
    _fxdialog_setScale(arg0->unk1DC);
    _fxdialog_drawGlyph(arg1, arg0->unk1EC * (216.0f * arg0->unk1DC), arg0->unk1E4_24 ? 2 : 0, arg0->unk1BC);
}

void gczoombox_drawDialogIcon(ZoomboxStruct *arg0, GraphicsBuffers *arg1, s32 arg2, s32 arg3, s32 arg4, f32 arg5) {
    if (arg0->unk172 != 0x44) {
        _fxdialog_drawIcon(arg1, arg4, arg0->unk1CF, arg2 * arg0->unk1DC, arg3 * arg0->unk1DC, arg0->unk1AC * arg0->unk1BC * arg5 / 255.0f, arg0->unk1E4_24);
    }
}

void gczoombox_updateTextInput(ZoomboxStruct *arg0, s32 arg1) {
    s32 sp38[6];
    s32 sp2C[3];

    if (!arg0->unk1E4_10) {
        controller_getFaceButtons(0, sp38);
        controller_getSideButtons(0, sp2C);
    } else {
        controller_getFirstFaceButtons(0, sp38);
        controller_getFirstSideButtons(0, sp2C);
    }
    if (arg0->unk140 == 0) {
        return;
    }
    if (arg1 && arg0->unk1E4_12 && sp38[0]) {
        if (arg0->unk14C[0] == -1.0f) {
            gczoombox_playTextSound(arg0, 1);
        } else {
            arg0->unk1CF++;
            arg0->unk1CF = arg0->unk1CF % 4;
            if (arg0->unk1CF == 0) {
                gczoombox_playTextSound(arg0, 1);
            }
        }
    } else if (arg0->unk1E4_22) {
        if (arg0->unk1E4_21) {
            arg0->unk1CF--;
            if (arg0->unk1D1 - 4 >= arg0->unk1CF) {
                arg0->unk1E4_21 = 0;
                arg0->unk1E4_22 = 0;
                arg0->unk1CF = 0;
            }
        } else {
            arg0->unk1CF++;
            if (arg0->unk1CF >= arg0->unk1D1) {
                arg0->unk1E4_21 = 1;
                arg0->unk1CF--;
            }
        }
    } else if (arg1) {
        if (arg0->unk1E4_12 && sp2C[0] != 0 && (func_8001211C() & 1)) {
            return;
        }
        if (arg0->unk14C[0] == -1.0f) {
            gczoombox_playTextSound(arg0, 1);
        } else if (arg0->unk178 != 0) {
            if (arg0->unk1CF == 0 && arg0->unk1CF < arg0->unkF0[arg0->unk1D0]) {
                gczoombox_playTextSound(arg0, 0);
            }
        }
        arg0->unk1E4_22 = 0;
        arg0->unk1E4_21 = 0;
        if (arg0->unk1CF == arg0->unkF0[arg0->unk1D0]) {
            arg0->unk1D0++;
            if (arg0->unk1D0 >= arg0->unk1D2) {
                arg0->unk1D0 = 0;
                arg0->unk1E4_23 = 0;
                if (rand2_f() < 0.4f) {
                    arg0->unk1E4_22 = 1;
                    arg0->unk1CF = arg0->unk1D1 - 4;
                }
            }
        } else if (arg0->unk1CF < arg0->unkF0[arg0->unk1D0]) {
            arg0->unk1CF++;
        } else {
            arg0->unk1CF--;
        }
    } else if (!arg0->unk1E4_22) {
        if (arg0->unk1CF > 0) {
            arg0->unk1CF--;
        } else if (rand2_f() < 0.01f) {
            arg0->unk1E4_22 = 1;
            arg0->unk1CF = arg0->unk1D1 - 4;
        }
    }
    if (arg0->unk1CF < 0) {
        arg0->unk1CF = 0;
    } else if (arg0->unk1CF >= arg0->unk1D1) {
        arg0->unk1CF = arg0->unk1D1 - 1;
    }
}

void gczoombox_draw(ZoomboxStruct *arg0, GraphicsBuffers *arg1) {
    s32 sp2C;

    if (arg0 != NULL && arg0->unk1E4_28 && arg0->unk171 != 0) {
        sp2C = arg0->unk1E4_6 ? 0xAA : 0x80;
        gczoombox_drawText(arg0);
        gczoombox_drawDialogModel(arg0, arg1);
        if (arg0->unk176 == 2 || (!func_800A819C() && !flag_getValue(FLAG2_650_UNK))) {
            gczoombox_updateTextInput(arg0, 0);
        } else {
            gczoombox_updateTextInput(arg0, arg0->unk1E4_23);
        }
        if (!arg0->unk1E4_13) {
            gczoombox_drawDialogIcon(arg0, arg1, arg0->unk1B7, arg0->unk1B8, arg0->unk140, 1.0f);
        } else {
            gczoombox_drawDialogIcon(arg0, arg1, arg0->unk1B7, arg0->unk1B8, arg0->unk140, 1.0f - arg0->unk1C0);
            gczoombox_drawDialogIcon(arg0, arg1, arg0->unk1B9, arg0->unk1BA, arg0->unk142, arg0->unk1C0);
        }
        if (!arg0->unk1E4_18 && sp2C < arg0->unk1AC) {
            arg0->unk1AC -= 0x10;
            arg0->unk1AC = (sp2C < arg0->unk1AC) ? arg0->unk1AC : sp2C;
        }
        if (arg0->unk1E4_18 && arg0->unk1AC < (arg0->unk1E4_5 ? 0xAA : 0xFF)) {
            arg0->unk1AC += 0x10;
            arg0->unk1AC = (arg0->unk1AC < (arg0->unk1E4_5 ? 0xAA : 0xFF)) ? arg0->unk1AC : (arg0->unk1E4_5 ? 0xAA : 0xFF);
        }
        if (arg0->unk1AC == 0xFF && arg0->unk1E4_5) {
            arg0->unk1AC = 0xAA;
        }
    }
}

void gczoombox_startClosing(ZoomboxStruct *arg0) {
    arg0->unk171 = 8;
    gczoombox_entrypoint_15(arg0);
    arg0->unk1E0 = 0.0f;
    if (arg0->unk1E4_24) {
        arg0->unk1AE = arg0->unk1B2 + 0x8C;
    } else {
        arg0->unk1AE = arg0->unk1B2 - 0x8C;
    }
}

void func_80801B90_gczoombox(ZoomboxStruct* arg0)
{
    arg0->unk171 = 9;
    gczoombox_entrypoint_16(arg0);
    arg0->unk1E0 = 0.0f;
}

s32 gczoombox_getState(ZoomboxStruct* arg0)
{
    return arg0->unk170;
}

void gczoombox_setState(ZoomboxStruct* arg0, s32 arg1)
{

    if (arg1 != arg0->unk170)
    {
        arg0->unk170 = arg1;
        if (arg0->unk16C != NULL)
        {
            arg0->unk16C(arg0->unk172);
        }
    }
}

s32 gczoombox_getLineBreak(ZoomboxStruct *arg0, u8 *arg1) {
    s32 limit = 216.0f * arg0->unk1DC - 24.0f * arg0->unk1DC;
    s32 space = 0;
    s32 font = arg0->unk1E4_19 ? 2 : (arg0->unk1E4_15 ? 1 : 0);
    s32 width;
    s32 temp;
    s32 i;

    for (i = 0, width = 0; arg1[i]; i++) {
        if (arg1[i] == 0xFD) {
            i++;
        } else {
            temp = gczoombox_isControlCharacter(arg1[i]) ? 0x18 : graphics_getGlyphWidth(font, arg1[i]);
            width += temp;
            if (limit < width) {
                if (space == 0) {
                    space = i;
                }
                if (arg1[i] == ' ') {
                    width -= temp;
                    break;
                }
            }
        }
    }
    if (space != 0 && !(width - limit < 6.0f * arg0->unk1DC)) {
        for (i--; i > 0 && arg1[i] != ' '; i--) {
        }
        if (i == 0) {
            i = gczoombox_getStringLength(arg1);
        }
    }
    return i;
}

void gczoombox_update(ZoomboxStruct *arg0) {
    s32 sp50[6];
    s32 sp44[3];
    f32 speed;
    f32 delta;
    f32 sp38;
    f32 temp;

    if (arg0 == NULL) {
        return;
    }
    if (!arg0->unk1E4_10) {
        controller_getFaceButtons(0, sp50);
        controller_getSideButtons(0, sp44);
        if (arg0->unk1E4_1) {
            delta = _glintrosyncDll_getTimeDelta();
        } else {
            delta = time_getDelta();
        }
    } else {
        controller_getFirstFaceButtons(0, sp50);
        controller_getFirstSideButtons(0, sp44);
        delta = time_getUnclampedDelta();
    }
    switch (arg0->unk171) {
        case 1:
            if (arg0->unk19D) {
                arg0->unk1A0 += arg0->unk19C + 1;
            } else {
                arg0->unk1A0 = arg0->unk17C[arg0->unk175];
                arg0->unk1E4_19 = _gldialog_isAlternateFont(arg0->unk1A0);
            }
            arg0->unk19C = gczoombox_getLineBreak(arg0, arg0->unk1A0);
            if (arg0->unk1A0[arg0->unk19C] != 0) {
                arg0->unk19D = 1;
            } else {
                arg0->unk19D = 0;
            }
            gczoombox_copyBytes(arg0->unk1A0, arg0->unkC0, 0, arg0->unk19C);
            arg0->unkC0[arg0->unk19C] = 0;
            if (!arg0->unk19D) {
                arg0->unk175++;
            }
            if (arg0->unk19D || arg0->unk175 < arg0->unk174) {
                arg0->unk1E4_25 = 0;
                arg0->unk1E4_31 = 0;
            } else {
                arg0->unk1E4_25 = 1;
                arg0->unk1E4_31 = 1;
            }
            if (arg0->unk1E4_27) {
                arg0->unk1E4_26 = 1;
                arg0->unk1E4_30 = 1;
                arg0->unk1E4_29 = 0;
            } else {
                arg0->unk1E4_26 = 0;
            }
            func_808006E0_gczoombox(arg0, arg0->unk19C);
            arg0->unk171 = 2;
            arg0->unk1CE = arg0->unk19E = 0;
            arg0->unk1D4 = 0;
            if (arg0->unk1E4_19) {
                arg0->unk19E += 2;
            }
            arg0->unk1E4_23 = 1;
            func_80800294_gczoombox(arg0);
            break;
        case 2:
            speed = arg0->unk1D8;
            if (arg0->unk1E4_19) {
                speed *= 1.5f;
            }
            if (arg0->unk1E4_4) {
                speed *= 0.01998901367f;
                arg0->unk1E4_4 = 0;
            } else if (sp50[0] && arg0->unk1E4_12) {
                speed *= 0.4499969482f;
            } else if (sp44[0] && arg0->unk1E4_12) {
                speed *= 2;
            }
            arg0->unk1D4 += delta;
            while (speed < arg0->unk1D4 && arg0->unk19C >= arg0->unk19E) {
                arg0->unk19E++;
                if (gczoombox_isPauseCharacter(arg0->unkC0[arg0->unk19E], arg0->unk1E4_19)) {
                    arg0->unk1D4 -= (sp50[0] && arg0->unk1E4_12) ? 0.04999542236f : 0.09999084473f;
                }
                arg0->unk1D4 -= speed;
            }
            if (arg0->unk1E4_26) {
                if (arg0->unk1E4_3) {
                    arg0->unk30[0] = 0xFD;
                    arg0->unk30[1] = 'h';
                    gczoombox_copyBytes(arg0->unkC0, &arg0->unk30[2], 0, arg0->unk19E);
                    arg0->unk30[arg0->unk19E + 2] = 0;
                } else {
                    gczoombox_copyBytes(arg0->unkC0, arg0->unk30, 0, arg0->unk19E);
                }
                arg0->unk1E4_29 = 1;
            } else {
                if (arg0->unk1E4_3) {
                    arg0->unk0[0] = 0xFD;
                    arg0->unk0[1] = 'h';
                    gczoombox_copyBytes(arg0->unkC0, &arg0->unk0[2], 0, arg0->unk19E);
                    arg0->unk0[arg0->unk19E + 2] = 0;
                } else {
                    gczoombox_copyBytes(arg0->unkC0, arg0->unk0, 0, arg0->unk19E);
                }
                arg0->unk1E4_27 = 1;
                arg0->unk1E4_30 = 1;
            }
            if (arg0->unk19C < arg0->unk19E) {
                gczoombox_initTextState(arg0);
            }
            break;
        case 3:
            if ((sp50[0] && arg0->unk1E4_12) || arg0->unk1C4 < 0) {
                arg0->unk171 = 4;
                arg0->unk1C8 = 60.0f * delta * arg0->unk1CD;
            } else {
                arg0->unk1C4 -= delta;
            }
            break;
        case 4:
            if (sp50[0] && arg0->unk1E4_12) {
                arg0->unk1C8 = 60.0f * delta * (arg0->unk1CD + 2);
                arg0->unk1E4_23 = 0;
            } else if (arg0->unk1E4_12 && sp44[0]) {
                arg0->unk1C8 = 60.0f * delta * (arg0->unk1CD - 1);
            }
            arg0->unk1E4_17 = 0;
            if (arg0->unk1E4_26 || arg0->unk1E4_31) {
                if (arg0->unk1E4_25) {
                    if (arg0->unk1E4_6 && arg0->unk171 != 0xA && arg0->unk1E4_26) {
                        event_sendToAllActors(0x6D, 0);
                    }
                    gczoombox_clearTextQueue(arg0);
                    arg0->unk171 = 0xA;
                }
                if (!arg0->unk1E4_23 && !arg0->unk1E4_25) {
                    arg0->unk1E4_17 = 1;
                    arg0->unk1A4 -= arg0->unk1C8;
                    arg0->unk1A8 -= arg0->unk1C8;
                }
                if (!arg0->unk1E4_25) {
                    if (arg0->unk1B0 - (arg0->unk1E4_19 ? 0xF : 0xC) * 3 / 2 >= arg0->unk1A4) {
                        gczoombox_copyBytes(arg0->unk30, arg0->unk0, 0, sizeof(arg0->unk0));
                        _gczoombox_memClear(arg0->unk30, sizeof(arg0->unk30));
                        gczoombox_updateTextBounds(arg0);
                        arg0->unk1E4_30 = 1;
                        arg0->unk1E4_29 = 0;
                        arg0->unk171 = 1;
                    }
                }
            } else if (!arg0->unk1E4_23) {
                arg0->unk171 = 1;
            }
            break;
        case 10:
            gczoombox_setState(arg0, 3);
            if (arg0->unk177 & 8) {
                arg0->unk1E4_27 = 0;
                gczoombox_stopTextScroll(arg0);
            } else if (arg0->unk177 & 4) {
                arg0->unk1E4_25 = 0;
                arg0->unk170 = 0;
                arg0->unk171 = 4;
            }
            break;
        case 5:
            sp38 = -1.0f;
            if (arg0->unk1E4_16) {
                sp38 = gczoombox_updateScrollPosition(arg0);
                if (arg0->unk1E4_14) {
                    arg0->unk1C0 = 1.0f - arg0->unk1EC / arg0->unk1F4;
                }
            }
            if (arg0->unk1E4_11 && arg0->unk1E4_16 && gczoombox_isTextPositionCrossed(arg0, sp38, arg0->unk1F4 * 0.1f)) {
                if (ability_isCooldownReady(0)) {
                    _gcaudiolist_playAtVolume(2, arg0->unk16A);
                }
            }
            if (arg0->unk1E4_16 && gczoombox_isTextPositionCrossed(arg0, sp38, arg0->unk1F4)) {
                arg0->unk1EC = arg0->unk1F4;
                if (arg0->unk1E4_14) {
                    gczoombox_clearPreviousPortrait(arg0);
                }
                arg0->unk1E4_14 = arg0->unk1E4_13 = 0;
                arg0->unk1E4_16 = 0;
            }
            if (!arg0->unk1E4_16) {
                gczoombox_setState(arg0, 2);
                if (arg0->unk177 & 4) {
                    arg0->unk171 = 1;
                } else if (arg0->unk177 & 8) {
                    gczoombox_stopTextScroll(arg0);
                }
            }
            break;
        case 6:
            temp = -1.0f;
            if (arg0->unk1E4_16) {
                temp = gczoombox_updateScrollPosition(arg0);
                if (arg0->unk1E4_14) {
                    arg0->unk1C0 = arg0->unk1EC / arg0->unk1F4;
                }
            }
            if (arg0->unk1E4_11 && arg0->unk1E4_16 && gczoombox_isTextPositionCrossed(arg0, temp, arg0->unk1F4 * 0.9f)) {
                if (ability_isCooldownReady(1)) {
                    _gcaudiolist_playAtVolume(3, arg0->unk16A);
                }
            }
            if (arg0->unk1E4_16 && arg0->unk1EC <= 0.0f) {
                arg0->unk1EC = 0.0f;
                if (arg0->unk1E4_14) {
                    gczoombox_clearPreviousPortrait(arg0);
                }
                arg0->unk1E4_14 = arg0->unk1E4_13 = 0;
                arg0->unk1E4_16 = 0;
            }
            if (!arg0->unk1E4_16) {
                gczoombox_setState(arg0, 4);
                if (arg0->unk177 & 0x10) {
                    func_80801B90_gczoombox(arg0);
                } else if (arg0->unk177 & 2) {
                    gczoombox_startTextScroll(arg0);
                }
            }
            break;
        case 7:
            gczoombox_resetAudio(arg0);
            gczoombox_setState(arg0, 6);
            break;
        case 8:
            if (arg0->unk1E0 == 0) {
                arg0->unk1E4_28 = 1;
            }
            if (arg0->unk1E4_11 && arg0->unk1E0 == 0.0f) {
                if (ability_isCooldownReady(2)) {
                    _gcaudiolist_playAtVolume(4, arg0->unk16A);
                }
            }
            if (arg0->unk1E4_24) {
                arg0->unk1AE = arg0->unk1B2 + func_800F3780(arg0->unk1E0, D_80803E44_gczoombox, 7);
            } else {
                arg0->unk1AE = arg0->unk1B2 - func_800F3780(arg0->unk1E0, D_80803E44_gczoombox, 7);
            }
            if (arg0->unk1E0 >= 1.0f) {
                arg0->unk1AE = arg0->unk1B2;
                gczoombox_setState(arg0, 1);
                if (arg0->unk177 & 2) {
                    gczoombox_startTextScroll(arg0);
                } else if (arg0->unk177 & 0x10) {
                    func_80801B90_gczoombox(arg0);
                }
            } else {
                arg0->unk1E0 += 5.0f * delta;
            }
            break;
        case 9:
            if (arg0->unk1E4_11 && arg0->unk1E0 == 0.0f) {
                if (ability_isCooldownReady(3)) {
                    _gcaudiolist_playAtVolume(5, arg0->unk16A);
                }
            }
            if (arg0->unk1E4_24) {
                arg0->unk1AE = arg0->unk1B2 + func_800F3780(1.0f - arg0->unk1E0, D_80803E44_gczoombox, 7);
            } else {
                arg0->unk1AE = arg0->unk1B2 - func_800F3780(1.0f - arg0->unk1E0, D_80803E44_gczoombox, 7);
            }
            if (arg0->unk1E0 >= 1.0f) {
                arg0->unk1E4_28 = 0;
                gczoombox_setState(arg0, 5);
                if (arg0->unk177 & 0x20) {
                    arg0->unk171 = 7;
                } else if (arg0->unk177 & 1) {
                    gczoombox_startClosing(arg0);
                }
            } else {
                arg0->unk1E0 += 5.0f * delta;
            }
            break;
        case 11:
            if (arg0->unk177 & 1) {
                gczoombox_startClosing(arg0);
            }
            break;
    }
}

void gczoombox_setDialogAsset(ZoomboxStruct *arg0, s32 arg1) {
    if (arg1 != 0x44) {
        arg0->unk140 = _gczoomboxdata_getId(arg1);
        arg0->unk1D1 = image_getFrameCount(asset_load(arg0->unk140));
        arg0->unk1CF = 0;
    } else {
        arg0->unk140 = 0;
        arg0->unk1D1 = 0;
    }
}

void func_80802BF4_gczoombox(ZoomboxStruct *arg0)
{
    s32 i;

    for (i = 0; i < arg0->unk178; i++) {
        if (arg0->unk1E4_8) {
            sfxsource_setDistanceFalloff(arg0->unk144[i], 0);
        }
        if (arg0->unk1E4_0) {
            func_800C3528(arg0->unk144[i], 1);
        }
    }
}

void gczoombox_initSounds(ZoomboxStruct *arg0, s32 arg1) {
    s32 i;
    s16 sp62;
    s32 count;
    s16 sp5A;

    arg0->unk178 = 0;
    for (i = 0; i < 5; i++) {
        arg0->unk144[i] = 0;
        arg0->unk160[i] = 0;
        arg0->unk14C[i] = 0.0f;
    }
    if (arg0->unk176 != 2) {
        _gczoomboxdata_getPoint(arg1, 0, &sp62, &arg0->unk160[0], &arg0->unk14C[0]);
        if (arg0->unk14C[0] == -1.0f) {
            arg0->unk144[0] = sp62;
        } else {
            count = _gczoomboxdata_getPointCount(arg1);
            for (i = 0; i < count; i++) {
                _gczoomboxdata_getPoint(arg1, i, &sp5A, &arg0->unk160[i], &arg0->unk14C[i]);
                if (arg0->unk160[i] != 0) {
                    arg0->unk144[i] = gczoombox_createSoundSource(arg0, sp5A, 3);
                    arg0->unk178++;
                }
            }
            arg0->unk1D3 = rand2_iBounded(0, arg0->unk178);
        }
    }
    func_80802BF4_gczoombox(arg0);
}

ZoomboxStruct *gczoombox_create(s32 arg0, s32 arg1, s32 arg2, s32 arg3, void (*arg4)(s32)) {
    ZoomboxStruct *zoombox;
    s32 i;

    zoombox = (ZoomboxStruct *)heap_alloc(sizeof(ZoomboxStruct));
    zoombox->unk16C = arg4;
    zoombox->unk171 = 0xB;
    zoombox->unk172 = arg1;
    zoombox->unk170 = zoombox->unk174 = zoombox->unk175 = 0;
    zoombox->unk176 = arg2;
    zoombox->unk177 = 0x20;
    zoombox->unk130 = NULL;
    zoombox->unk13A = 0;
    zoombox->unk13C = -1;
    for (i = 0; i < 8; i++) {
        zoombox->unk17C[i] = NULL;
    }
    zoombox->unk19E = 0;
    zoombox->unk19D = 0;
    zoombox->unk19C = 0;
    zoombox->unk1E4_19 = 0;
    zoombox->unk1A0 = NULL;
    zoombox->unk1AC = 0xFF;
    zoombox->unk1BC = 0xFF;
    zoombox->unk1B4 = 0xFF;
    zoombox->unk1B5 = 0xFF;
    zoombox->unk1B6 = 0xFF;
    zoombox->unk1E4_24 = arg3;
    zoombox->unk1E4_9 = 0;
    zoombox->unk179 = 0;
    zoombox->unk1E4_8 = 1;
    zoombox->unk1E4_7 = 1;
    zoombox->unk1E8 = 0.0f;
    if (zoombox->unk1E4_24) {
        zoombox->unk1B2 = 0x104;
        zoombox->unk1AE = 0x190;
    } else {
        zoombox->unk1B2 = 0x2C;
        zoombox->unk1AE = -0x60;
    }
    zoombox->unk1B0 = arg0;
    zoombox->unk1A4 = 0.0f;
    zoombox->unk1A8 = 0.0f;
    zoombox->unk1CE = zoombox->unk1C4 = zoombox->unk1CF = zoombox->unk1D0 = zoombox->unk1D2 = 0;
    zoombox->unk1E0 = 0.0f;
    zoombox->unk1D4 = 0.0f;
    zoombox->unk1DC = 1.0f;
    zoombox->unk1E4_1 = asset_isInflateEnabled();
    zoombox->unk1E4_31 = zoombox->unk1E4_30 = zoombox->unk1E4_29 = zoombox->unk1E4_28 = zoombox->unk1E4_27 = zoombox->unk1E4_26 = zoombox->unk1E4_25 = zoombox->unk1E4_23 = zoombox->unk1E4_22 = zoombox->unk1E4_21 = zoombox->unk1E4_20 = zoombox->unk1E4_17 = zoombox->unk1E4_16 = zoombox->unk1E4_15 = zoombox->unk1E4_14 = (s32) (zoombox->unk1E4_13 = 0);
    zoombox->unk1E4_0 = 0;
    zoombox->unk1E4_11 = zoombox->unk1E4_18 = 1;
    zoombox->unk1E4_6 = 0;
    zoombox->unk1E4_5 = 0;
    zoombox->unk1E4_4 = 0;
    zoombox->unk1E4_3 = 0;
    gczoombox_setDialogAsset(zoombox, arg1);
    zoombox->unk1E4_2 = 1;
    zoombox->unk1EC = 0.0f;
    zoombox->unk1F4 = 1.0f;
    gczoombox_setTextTimingOptions(zoombox, 15.0f, 5, 2, 0.4f, 0, 0);
    _gczoomboxdata_getDialogTypes(arg1, &zoombox->unk1B7, &zoombox->unk1B8);
    zoombox->unk142 = 0;
    zoombox->unk1B9 = zoombox->unk1BA = 0;
    zoombox->unk1C0 = 1.0f;
    gczoombox_initSounds(zoombox, arg1);
    gczoombox_setTransitionSoundVolume(zoombox, 18000);
    _gczoombox_memClear(zoombox->unk0, sizeof(zoombox->unk0));
    _gczoombox_memClear(zoombox->unk30, sizeof(zoombox->unk30));
    _gczoombox_memClear(zoombox->unkC0, sizeof(zoombox->unkC0));
    _gczoombox_memClear(zoombox->unkF0, sizeof(zoombox->unkF0));
    return zoombox;
}

s32 gczoombox_getSoundSourceCount(ZoomboxStruct* arg0) {
    return arg0->unk178;
}

s32 gczoombox_setStrings(ZoomboxStruct *arg0, s32 str_cnt, char **str_ptrs) {
    s32 i;

    if ((arg0->unk177 & 4) || (str_ptrs == NULL) || (str_cnt == 0)) {
        return FALSE;
    }
    arg0->unk175 = 0;
    arg0->unk174 = str_cnt;
    for (i = 0; i < str_cnt; i++) {
        arg0->unk17C[i] = str_ptrs[i];
    }
    for (i = str_cnt; i < 8; i++) {
        arg0->unk17C[i] = 0;
    }
    arg0->unk177 |= 4;
    return TRUE;
}

s32 gczoombox_setString(ZoomboxStruct *arg0, char *arg1) {
    char *sp1C;

    if ((arg0->unk177 & 4) || (arg1 == NULL)) {
        return FALSE;
    }
    sp1C = arg1;
    return gczoombox_setStrings(arg0, 1, &sp1C);
}

void gczoombox_entrypoint_9(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 1);
}

void gczoombox_entrypoint_10(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 0x10);
}

void gczoombox_requestTextScroll(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 2);
}

void gczoombox_requestTextScrollStop(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 8);
}

void gczoombox_resetInputState(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 | 0x20);
}

void gczoombox_clearTextQueue(ZoomboxStruct* arg0) {
    s32 var_v0;
    var_v0 = 0;
    for (var_v0 = 0; var_v0 < 8; var_v0++)
    {
        arg0->unk17C[var_v0] = 0;
    }
    arg0->unk174 = 0;
    arg0->unk175 = 0;
    arg0->unk177 = (u8)(arg0->unk177 & 0xFB);
}

void gczoombox_entrypoint_15(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xFE);
}

void gczoombox_entrypoint_16(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xEF);
}
void gczoombox_cancelTextScrollRequest(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xFD);
}

void gczoombox_cancelTextStopRequest(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xF7);
}

void gczoombox_entrypoint_19(ZoomboxStruct* arg0) {
    arg0->unk177 = (u8)(arg0->unk177 & 0xDF);
}

void gczoombox_setTextTimingOptions(ZoomboxStruct *arg0, f32 arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6) {
    if (arg0 != NULL) {
        arg0->unk1CC = arg2;
        arg0->unk1CD = arg3;
        arg0->unk1D8 = 1.0f / arg1;
        gczoombox_setScrollSpeed(arg0, arg4);
        if (arg5) {
            arg0->unk1E4_12 = 1;
        } else {
            arg0->unk1E4_12 = 0;
        }
        if (arg6) {
            arg0->unk1E4_10 = 1;
        } else {
            arg0->unk1E4_10 = 0;
        }
    }
}

void gczoombox_highlight(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_18 = 1;
        return;
    }
    arg0->unk1E4_18 = 0;
}

u32 gczoombox_isHighlighted(ZoomboxStruct* arg0) {
    return arg0->unk1E4_18;
}

void gczoombox_setSoundsEnabled(ZoomboxStruct* arg0, s32 arg1) {
    if (arg0 != NULL) {
        if (arg1 != 0) {
            arg0->unk1E4_11 = 1;
            return;
        }
        arg0->unk1E4_11 = 0;
    }
}

void gczoombox_setSoundFalloffDisabled(ZoomboxStruct *arg0, s32 arg1) {
    if (arg1) {
        arg0->unk1E4_8 = 1;
    } else {
        arg0->unk1E4_8 = 0;
    }
    func_80802BF4_gczoombox(arg0);
}

void gczoombox_setLayout(ZoomboxStruct *arg0, s32 arg1) {
    if (arg1) {
        arg0->unk1E4_0 = 1;
    } else {
        arg0->unk1E4_0 = 0;
    }
    func_80802BF4_gczoombox(arg0);
}

void gczoombox_setHorizontalLayout(ZoomboxStruct *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    if (arg0 != NULL) {
        if (arg0->unk1E4_24) {
            arg0->unk1B2 = 0x130 - arg1;
            arg0->unk1AE = 0x1BC - arg1;
        } else {
            arg0->unk1B2 = arg1;
            arg0->unk1AE = arg1 - 0x8C;
        }
        arg0->unk1DC = arg2;
        arg0->unk1F4 = arg3;
        if (arg4) {
            arg0->unk1E4_15 = 1;
        } else {
            arg0->unk1E4_15 = 0;
        }
    }
}

void gczoombox_setColorComponents(ZoomboxStruct* arg0, s16* arg1)
{
    if (arg0 != NULL)
    {
        arg0->unk1B4 = (s8)arg1[0];
        arg0->unk1B5 = (s8)arg1[1];
        arg0->unk1B6 = (s8)arg1[2];
    }
}

void gczoombox_entrypoint_28(ZoomboxStruct* arg0, s16 arg1) {
    if (arg0 != NULL) {
        arg0->unk1BC = arg1;
    }
}

s32 gczoombox_entrypoint_29(ZoomboxStruct* arg0) {
    if (arg0 == NULL) {
        return 0xFF;
    }
    return arg0->unk1BC;
}

void gczoombox_setTransitionSoundVolume(ZoomboxStruct* arg0, s32 arg1) {
    if (arg0 != NULL) {
        arg0->unk16A = arg1;
    }
}

void gczoombox_clear(ZoomboxStruct* arg0) {
    arg0->unk177 = 0;
}

s32 gczoombox_close(ZoomboxStruct *arg0) {
    if (arg0 == NULL || arg0->unk171 == 0 || arg0->unk171 == 0xB || arg0->unk171 == 9) {
        return FALSE;
    }
    _gczoombox_memClear(arg0->unkC0, sizeof(arg0->unkC0));
    _gczoombox_memClear(arg0->unk0, sizeof(arg0->unk0));
    _gczoombox_memClear(arg0->unk30, sizeof(arg0->unk30));
    arg0->unk1E4_30 = arg0->unk1E4_29 = arg0->unk1E4_27 = arg0->unk1E4_26 = arg0->unk1E4_31 = arg0->unk1E4_23 = arg0->unk19D = 0;
    arg0->unk1A0 = NULL;
    if (arg0->unk171 == 0xA || arg0->unk171 == 1 || arg0->unk171 == 2 || arg0->unk171 == 3 || arg0->unk171 == 4) {
        arg0->unk171 = 0xA;
        arg0->unk170 = 3;
    }
    gczoombox_clearTextQueue(arg0);
    return TRUE;
}

s32 gczoombox_skip(ZoomboxStruct *arg0) {
    if ((arg0 == NULL) || (arg0->unk171 == 0) || (arg0->unk171 == 7) || (arg0->unk171 == 9)) {
        return 0;
    }
    if ((arg0->unk171 == 6) && (arg0->unk170 == 4)) {
        return 0;
    }
    if (arg0->unk171 == 8) {
        arg0->unk1E4_16 = 0;
        arg0->unk171 = 6;
    } else if (arg0->unk171 != 6) {
        gczoombox_stopTextScroll(arg0);
    }
    gczoombox_clearTextQueue(arg0);
    gczoombox_cancelTextScrollRequest(arg0);
    return 1;
}

s32 gczoombox_closeImmediately(ZoomboxStruct *arg0) {
    u8 temp_v0;

    if ((arg0 == NULL) || (temp_v0 = arg0->unk171, (temp_v0 == 0)) || (temp_v0 == 7) || (temp_v0 == 9)) {
        return 0;
    }
    gczoombox_entrypoint_10(arg0);
    gczoombox_resetInputState(arg0);
    gczoombox_stopTextScroll(arg0);
    return 1;
}

void gczoombox_setActorContext(ZoomboxStruct* arg0, ActorMarker* arg1, s16 arg2, s32 arg3) {
    arg0->unk130 = arg1;
    arg0->unk13A = arg2;
    arg0->unk13C = arg3;
    actorMarker_getRotation(arg1, arg0->unk134);
}

void gczoombox_setDialogType(ZoomboxStruct *arg0, s16 arg1) {
    if (arg1 != arg0->unk172) {
        arg0->unk140 = 0;
        gczoombox_clearPreviousPortrait(arg0);
        gczoombox_setDialogAsset(arg0, arg1);
        _gczoomboxdata_getDialogTypes(arg1, &arg0->unk1B7, &arg0->unk1B8);
        gczoombox_freeSounds(arg0);
        gczoombox_initSounds(arg0, arg1);
        arg0->unk1E4_14 = 0;
        arg0->unk172 = arg1;
        arg0->unk1E4_13 = 0;
        arg0->unk1C0 = 1.0f;
    }
}

s32 gczoombox_transitionDialogType(ZoomboxStruct *arg0, s16 arg1) {
    if ((arg0 == NULL) || (arg1 == arg0->unk172) || !((arg0->unk171 == 6) || (arg0->unk171 == 0xA) || (arg0->unk171 == 0xB) || (arg0->unk171 == 9))) {
        return 0;
    }
    if ((arg0->unk171 == 0xB) || (arg0->unk171 == 9)) {
        gczoombox_setDialogType(arg0, arg1);
    } else {
        if (arg0->unk142 != 0) {
            arg0->unk142 = 0;
        }
        if (arg0->unk140 != 0) {
            arg0->unk142 = arg0->unk140;
        }
        arg0->unk1B9 = arg0->unk1B7;
        arg0->unk1BA = arg0->unk1B8;
        gczoombox_setDialogAsset(arg0, arg1);
        _gczoomboxdata_getDialogTypes(arg1, &arg0->unk1B7, &arg0->unk1B8);
        gczoombox_freeSounds(arg0);
        gczoombox_initSounds(arg0, arg1);
        arg0->unk172 = arg1;
        arg0->unk1E4_14 = 1;
        arg0->unk1E4_13 = 1;
        arg0->unk1C0 = 1.0f;
    }
    return 1;
}

void gczoombox_setPosition(ZoomboxStruct* arg0, s32 arg1) {
    if (arg0 != NULL) {
        arg0->unk1B0 = arg1;
        func_80800294_gczoombox(arg0);
    }
}

int gczoombox_isInactive(ZoomboxStruct* arg0) {
    return arg0 != NULL && arg0->unk171 == 0;
}

void gczoombox_setHighlight(ZoomboxStruct *arg0, s32 arg1) {
    u8 sp58[0x30];
    u8 sp28[0x30];

    if (arg0 != NULL) {
        if (arg0->unk1E4_30) {
            if (arg1 && !arg0->unk1E4_3) {
                if (arg0->unk0[0] == 0xFD) {
                    arg0->unk0[1] = 'h';
                } else {
                    gczoombox_copyBytes(arg0->unk0, sp58, 0, sizeof(sp58));
                    arg0->unk0[0] = 0xFD;
                    arg0->unk0[1] = 'h';
                    gczoombox_copyBytes(sp58, &arg0->unk0[2], 0, sizeof(arg0->unk0) - 2);
                }
                arg0->unk1E4_3 = 1;
            } else if (!arg1 && arg0->unk1E4_3) {
                if (arg0->unk0[0] == 0xFD) {
                    arg0->unk0[1] = 'l';
                }
                arg0->unk1E4_3 = 0;
            }
        }
        if (arg0->unk1E4_29) {
            if (arg1) {
                if (arg0->unk30[0] == 0xFD) {
                    arg0->unk30[1] = 'h';
                } else {
                    gczoombox_copyBytes(arg0->unk30, sp28, 0, sizeof(sp28));
                    arg0->unk30[0] = 0xFD;
                    arg0->unk30[1] = 'h';
                    gczoombox_copyBytes(sp28, &arg0->unk30[2], 0, sizeof(arg0->unk30) - 2);
                }
                arg0->unk1E4_3 = 1;
            } else {
                if (arg0->unk30[0] == 0xFD) {
                    arg0->unk30[1] = 'l';
                }
                arg0->unk1E4_3 = 0;
            }
        }
    }
}

void gczoombox_setAnimationDuration(ZoomboxStruct* arg0, f32 arg1) {
    arg0->unk1D8 = (f32)(1.0f / arg1);
}

void gczoombox_entrypoint_42(ZoomboxStruct* arg0, f32 arg1) {
    gczoombox_setScrollSpeed(arg0, arg1);
}

void gczoombox_entrypoint_43(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_6 = 1;
        return;
    }
    arg0->unk1E4_6 = 0;
}

void gczoombox_setHighlightDimmed(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_5 = 1;
        return;
    }
    arg0->unk1E4_5 = 0;
}

void gczoombox_entrypoint_45(ZoomboxStruct* arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0->unk1E4_4 = 1;
        return;
    }
    arg0->unk1E4_4 = 0;
}
