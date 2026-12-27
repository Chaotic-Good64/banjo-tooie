#include "core2/1E9A960.h"

extern s16 D_8012A996;
extern unkStructD_80128B08 D_80128B08[];
extern unkStructD_8012A990 D_8012A990;
extern unkStructD_80128B08 D_80128B10[];
extern unkStruct800C39D0 D_80128B90[];
extern unkStruct800C39D0 D_80128C10[];
extern f32 D_8011A870;
extern f32 D_8011A874;
extern f32 D_8011A878;
extern f32 D_801257D4;
extern f32 D_801257D8;
extern f32 D_801257F0;
extern f32 D_801257F4;
extern f32 D_801257F8;
extern f32 D_801257FC;

void sfxsource_getListenerPosition(f32* arg0, void* arg1) {
    s32 pad;
    s32 sp28;
    f32 sp1C[3];

    if (character_getCount() != 0) {
        if (map_hasSectionFlag(0x20) != 0) {
            _plsu_findNearestCharacter(arg0, arg1);
            return;
        }
        sp28 = character_getCameraIndex(_plsu_findNearestCharacter(arg0, arg1));
        if (func_8010FFA8(sp28) != 2) {
            camera_getPositionRotation(sp28, arg0, sp1C);
        }
    } else {
        camera_getCoords(arg0);
    }
}

s32 func_800C1104(unkStruct800C39D0* arg0) {
    f32 sp24[3];
    s32 sp20;
    s32 sp1C;
    s32 sp18;

    if (character_getCount() != 0) {
        if (map_hasSectionFlag(0x20) != 0) {
            sp20 = _plsu_findNearestCharacter(sp24, arg0);
            if (character_getMovementMode(sp20) == 2) {
                return 1;
            }
            return 0;
        }
        sp1C = _plsu_findNearestCharacter(sp24, arg0);
        sp18 = character_getCameraIndex(sp1C);
        if (func_8010FFA8(sp18) == 2) {
            if (character_getMovementMode(sp1C) == 2) {
                return 1;
            }
            return 0;
        }
        if (camera_getFogIndex(sp18) != 0) {
            return 1;
        }
        return 0;
    }
    if (camera_getActivePlayerFogIndex() != 0) {
        return 1;
    }
    return 0;
}


void func_800C11F8(unkStruct800C39D0* arg0, s32 arg1) {
    arg0->unk7A_13 = arg1;
}

void sfxsource_setState(unkStruct800C39D0* arg0, s32 arg1) {
    arg0->unk7A_10 = arg1;
}

s32 sfxsource_getEncodedFxMix(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 temp_f0;
    f32 temp_f0_2;
    f32 var_f0;
    f32 var_f2;
    f32 var_f2_2;
    f32 var_f2_3;
    f32 var_f2_4;

    if (arg3 != 0) {
        if ((arg1 == 0) || (arg2 == 0)) {
            return arg0;
        }
        return arg0 + 0x80;
    }
    if ((arg1 == 0) || (arg2 == 0)) {
        temp_f0 = ((f32)arg0 + (D_8011A870 * 127.0f)) * D_8011A874;
        if (temp_f0 > 127.0f) {
            var_f2_2 = 127.0f;
        } else {
            var_f2_2 = temp_f0;
        }
        if (var_f2_2 < 0.0f) {
            var_f0 = 0.0f;
        } else {
            if (temp_f0 > 127.0f) {
                var_f2 = 127.0f;
            } else {
                var_f2 = temp_f0;
            }
            var_f0 = var_f2;
        }
        return (s32)var_f0;
    }
    temp_f0_2 = ((f32)arg0 + (D_8011A870 * 127.0f)) * D_8011A874;
    if (temp_f0_2 > 127.0f) {
        var_f2_3 = 127.0f;
    } else {
        var_f2_3 = temp_f0_2;
    }
    if (var_f2_3 < 0.0f) {
        var_f0 = 0.0f;
    } else {
        if (temp_f0_2 > 127.0f) {
            var_f2_4 = 127.0f;
        } else {
            var_f2_4 = temp_f0_2;
        }
        var_f0 = var_f2_4;
    }
    return (s32)(var_f0 + 128.0f);
}


void sfxsource_setFlags(unkStruct800C39D0* arg0, s32 arg1) {
    arg0->unk7C |= arg1;
}

void sfxsource_clearFlags(unkStruct800C39D0* arg0, s32 arg1) {
    arg0->unk7C &= ~arg1;
}

s32 sfxsource_hasFlags(unkStruct800C39D0* arg0, s32 arg1) {
    return arg0->unk7C & arg1;
}


s32 sfxsource_hasNoFlags(unkStruct800C39D0* arg0, s32 arg1) {
    return (arg0->unk7C & arg1) == 0;
}

void sfxsource_clearSlotsInUse(void) {
    s32 i;

    for (i = 0; i < 0x3C; i++) {
        D_80128B90[i].unk78 = 0;
    }
}

unkStruct800C39D0* sfxsource_getByIndex(u8 arg0) {
    return &D_80128B90[arg0];
}

unkStructD_80128B08* sfxsource_getChannelConfig(s32 arg0) {
    return &D_80128B10[arg0 - 1];
}

s32 sfxsource_getMidiSoundId(s32 arg0) {
    return D_80128B08[arg0].unk0;
}

u8 sfxsource_allocSlot(void) {
    s32 i;

    for (i = 1; i < 0x3C; i++) {
        if (D_80128B90[i].unk78 == 0) {
            D_80128B90[i].unk78 = 1;
            return i;
        }
    }
    return 0;
}


void sfxsource_freeChannel(s32 arg0) {
    D_80128B08[arg0].unk4 = 0;
}

void sfxsource_initChannels(void) {
    s32 i;

    for (i = 1; i < 0x11; i++) {
        D_80128B08[i].unk0 = 0;
        D_80128B08[i].unk4 = 0;
    }
}

s32 sfxsource_allocChannel(void) {
    s32 i;
    s32 count;

    do {
        count = 0;
        for (i = 0; i < 0x10; i++) {
            if (D_80128B10[i].unk4 != 0) {
                count++;
            } else if (D_80128B10[i].unk0 == 0) {
                D_80128B10[i].unk4 = 1;
                return i + 1;
            }
        }
    } while (count < 0x10);
    return 0;
}

void sfxsource_free(u8 arg0) {
    unkStruct800C39D0* temp_v0;
    temp_v0 = sfxsource_getByIndex(arg0);
    if (temp_v0->unk79 != 0) {
        sfxsource_freeChannel(temp_v0->unk79);
        temp_v0->unk79 = 0;
    }
    D_80128B90[arg0].unk78 = 0;
}

void sfxsource_startOnChannel(unkStruct800C39D0* arg0, s32 arg1) {
    s32 temp_v0_2;
    s32 sp28;
    u8 temp_v0;

    if (arg1 != 0) {
        temp_v0 = arg0->unk79;
        if (temp_v0 != 0) {
            sfxsource_freeChannel(temp_v0);
        }
        arg0->unk79 = arg1 & 0xFF;
        sfxsource_setState(arg0, 1);
        sfxsource_setFlags(arg0, 4);
        sfxsource_setFlags(arg0, 8);
        sfxsource_setFlags(arg0, 0x10);
        arg0->unk20 = -1;
        arg0->unk24 = -1;
        if ((gcbound_findNextRoutePoint(arg0, &arg0->unk20, &arg0->unk24, 0, 0) != 0) && (func_800CBC00(arg0->unk20) != 0)) {
            temp_v0_2 = gcbound_getAmbientTrack(arg0->unk20);
            switch (temp_v0_2) {
            case 2:
                arg0->unk60 = 0x19;
                break;
            case 3:
                arg0->unk60 = 0x14;
                break;
            case 4:
                arg0->unk60 = 0xF;
                break;
            case 5:
                arg0->unk60 = 0xA;
                break;
            case 6:
                arg0->unk60 = 5;
                break;
            }
        }
        sp28 = sfxsource_getEncodedFxMix(arg0->unk60, arg0->unk1B, arg0->unk1C, sfxsource_hasFlags(arg0, 0x400));
        midiSoundPlayer_play(arg0->unk58 - 0x3E9, arg0->unk6C, arg0->unk5A, arg0->unk61, sp28, sfxsource_getChannelConfig(arg0->unk79));
    }
}


void sfxsource_stopChannelSound(unkStruct800C39D0* arg0) {
    u8 temp_v0;

    if (arg0->unk7A_10 == 1) {
        sfxsource_clearFlags(arg0, 0x20);
        sfxsource_setState(arg0, 2);
        temp_v0 = arg0->unk79;
        if (temp_v0) {
            midiSoundPlayer_stopActiveSoundChain(sfxsource_getMidiSoundId(temp_v0));
        }
    }
}

void sfxsource_setChannelFxMix(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 pad;
    s32 sp18;

    if (arg0 != 0) {
        sp18 = sfxsource_getMidiSoundId(arg0);
        midiSoundPlayer_setChannelFxMix(sp18, sfxsource_getEncodedFxMix(arg1, arg2, arg3, arg4));
    }
}

void sfxsource_setChannelPan(s32 arg0, s32 arg1) {
    if (arg0 != 0) {
        midiSoundPlayer_setPan(sfxsource_getMidiSoundId(arg0), arg1);
    }
}


void sfxsource_setChannelPitch(s32 arg0, f32 arg1) {
    if (arg0 != 0) {
        midiSoundPlayer_setChannelPitch(sfxsource_getMidiSoundId(arg0), arg1);
    }
}


void sfxsource_setChannelVolume(s32 arg0, s32 arg1, s32 arg2) {
    if (arg0 != 0) {
        if (arg2 == 0) {
            arg1 = arg1 * D_8011A878;
        }
        midiSoundPlayer_setVolume(sfxsource_getMidiSoundId(arg0), arg1 & 0xFFFF);
    }
}

s32 sfxsource_calcDistanceVolume(unkStruct800C39D0* arg0, s32 arg1) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 temp_f0;
    f32 temp_f12;
    f32 temp_f2;
    s32 var_v1;

    sfxsource_getListenerPosition(sp3C, arg0);
    ml_getdiff_vec3f(sp30, arg0, sp3C);
    temp_f0 = ml_vec3f_magnitude_sq(sp30);
    temp_f12 = arg0->unkC;
    if (temp_f0 < temp_f12) {
        var_v1 = arg1;
    } else {
        temp_f2 = arg0->unk10;
        if (temp_f0 < temp_f2) {
            var_v1 = (s32)((f32)arg0->unk18 + (((temp_f2 - temp_f0) / (temp_f2 - temp_f12)) * (f32)(arg1 - arg0->unk18)));
        } else {
            var_v1 = (s32)arg0->unk18;
        }
    }
    return var_v1;
}

void sfxsource_updatePan(unkStruct800C39D0* arg0) {
    f32 sp5C[3];
    Vec3f sp50;
    s32 pad;
    s32 temp_f6;
    f32 sp44;
    Vec3f sp38;
    Vec3f sp2C;

    camera_getCoords(sp5C);
    ml_getdiff_vec3f(sp50.f, arg0->unk0, sp5C);
    if ((SQ(sp50.f[0]) + SQ(sp50.f[1]) + SQ(sp50.f[2])) < 10.0f) {
        arg0->unk14 = 64.0f;
    } else {
        arg0->unk1C = arg0->unk1D;
        if (!arg0->unk1C) {
            coords_setTargetRotation(&sp2C);
            sp2C.f[1] = -sp2C.f[1];
            sp2C.f[0] = -sp2C.f[0];
            sp2C.f[2] = -sp2C.f[2];
            ml_rotateOffsetYawPitchRoll(&sp38, &sp2C, sp50.f[0], sp50.f[1], sp50.f[2]);
            ml_getYawFromVector(sp38.f, &sp44);
            sp44 = 180.0f - sp44;
            if (sp44 < -90.0f) {
                sp44 = -180.0f - sp44;
                if (arg0->unk1B != 0) {
                    arg0->unk1C = 1;
                }
            } else {
                if (sp44 > 90.0f) {
                    sp44 = 180.0f - sp44;
                    if (arg0->unk1B != 0) {
                        arg0->unk1C = 1;
                    }
                }
            }
        }
        sfxsource_setChannelFxMix(arg0->unk79, arg0->unk60, arg0->unk1B, arg0->unk1C, sfxsource_hasFlags(arg0, 0x400));
        temp_f6 = (sp44 * 0.7f) + 64.0f;
        if ((u8)arg0->unk1A != 0) {
            arg0->unk14 += 0.07f * (temp_f6 - arg0->unk14);
        } else {
            arg0->unk14 = temp_f6;
        }
    }
    sfxsource_setChannelPan(arg0->unk79, arg0->unk14);
}


s32 sfxsource_updateDistanceVolume(unkStruct800C39D0* arg0, s32 arg1) {
    s32 sp24;

    if (sfxsource_hasFlags(arg0, 0x40) != 0) {
        sp24 = func_800C1104(arg0);
        if (sfxsource_hasFlags(arg0, 0x80) != 0) {
            if (sp24 == 1) {
                arg1 = arg1 * arg0->unk74;
            }
        } else if (sp24 == 0) {
            arg1 = arg1 * arg0->unk70;
        }
    }
    return arg1;
}

s32 sfxsource_updateChannel(u8 arg0) {
    s32 sp34;
    s32 sp30;
    s32 pad;
    s32 sp28;
    unkStruct800C39D0* temp_v0;

    sp34 = 0;
    temp_v0 = sfxsource_getByIndex(arg0);
    if ((temp_v0->unk7A_10 == 1) && (temp_v0->unk79 != 0)) {
        sp28 = map_getCurrent() != temp_v0->unk5E;
        if (sfxsource_hasFlags(temp_v0, 4) != 0) {
            sfxsource_setChannelPitch(temp_v0->unk79, temp_v0->unk6C);
        }
        if ((sfxsource_hasFlags(temp_v0, 0x10) != 0) && (temp_v0->unk1B == 0)) {
            sfxsource_setChannelFxMix(temp_v0->unk79, temp_v0->unk60, temp_v0->unk1B, temp_v0->unk1C, sfxsource_hasFlags(temp_v0, 0x400));
        }
        if (sfxsource_hasFlags(temp_v0, 2) != 0) {
            if (sp28 != 0) {
                sfxsource_setChannelVolume(temp_v0->unk79, temp_v0->unk5C, sfxsource_hasFlags(temp_v0, 0x200));
            } else {
                if (temp_v0->unk63 != 0) {
                    sp30 = sfxsource_calcDistanceVolume(temp_v0, temp_v0->unk5A);
                } else {
                    sp30 = temp_v0->unk5A;
                }
                if (sp30 < 0x64) {
                    sp34 = 1;
                }
                sp30 = sfxsource_updateDistanceVolume(temp_v0, sp30);
                temp_v0->unk5C = sp30;
                sfxsource_setChannelVolume(temp_v0->unk79, sp30, sfxsource_hasFlags(temp_v0, 0x200));
                if (map_hasSectionFlag(0x20) == 0) {
                    sfxsource_updatePan(temp_v0);
                }
            }
        } else {
            if (sfxsource_hasFlags(temp_v0, 0x100) != 0) {
                sfxsource_setChannelPan(temp_v0->unk79, temp_v0->unk61);
            }
            if (sp28 != 0) {
                sfxsource_setChannelVolume(temp_v0->unk79, temp_v0->unk5C, sfxsource_hasFlags(temp_v0, 0x200));
            } else if (sfxsource_hasFlags(temp_v0, 8) != 0) {
                sp30 = sfxsource_updateDistanceVolume(temp_v0, temp_v0->unk5A);
                temp_v0->unk5C = sp30;
                if (sp30 < 0x64) {
                    sp34 = 1;
                }
                sfxsource_setChannelVolume(temp_v0->unk79, sp30, sfxsource_hasFlags(temp_v0, 0x200));
            }
        }
        sfxsource_clearFlags(temp_v0, 4);
        sfxsource_clearFlags(temp_v0, 8);
        sfxsource_clearFlags(temp_v0, 0x10);
    }
    if (func_800A8184() == 4) {
        sp34 += 1;
    }
    return sp34;
}

void sfxsource_update(u8 arg0) {
    s32 pad44;
    s32 sp40;
    f32 sp3C;
    s32 sp38;
    s32 pad34;
    s32 pad30;
    f32 sp2C;
    f32 new_var;
    s32 pad28;
    s16 temp_v0_2;
    s16 temp_v0_3;
    s16 temp_v1_3;
    s16 temp_v1_4;
    u8 temp_v0_5;
    u8 temp_v0_7;
    u32 temp_t6;
    unkStruct800C39D0* temp_v0;

    sp3C = time_getDelta();
    temp_v0 = sfxsource_getByIndex(arg0);
    temp_v0->unk54 += sp3C;
    if (temp_v0->unk7B_5) {
        if (temp_v0->unk44 == 0.0f) {
            temp_v0->unk5A = 0;
        } else {
            temp_v0->unk5A = (s32)((f32)temp_v0->unk5A - (((f32)temp_v0->unk4E / temp_v0->unk44) * sp3C));
            temp_v0->unk5A = ml_max_i(0, temp_v0->unk5A);
            if (map_getCurrent() != temp_v0->unk5E) {
                temp_v0->unk5C = ml_min_i(temp_v0->unk5C, temp_v0->unk5A);
            }
        }
        if (temp_v0->unk5A <= 0) {
            sfxsource_freeSfxsourceByIndex(arg0);
            return;
        }
        sfxsource_setFlags(temp_v0, 8);
    } else if (temp_v0->unk7B_3) {
        if (temp_v0->unk54 < temp_v0->unk40) {
            temp_v0->unk5A = (s32)(((temp_v0->unk54 / temp_v0->unk40) * (f32)(temp_v0->unk4C + temp_v0->unk4E)) / 2);
        } else if (temp_v0->unk54 <= (temp_v0->unk40 + temp_v0->unk48)) {
            if ((temp_v0->unk5A < temp_v0->unk4C) || (temp_v0->unk4E < temp_v0->unk5A)) {
                temp_v0->unk5A = (s32)(temp_v0->unk4C + temp_v0->unk4E) / 2;
            }
            new_var = rand2_fBounded(-1.0f, 1.0f);
            temp_v0->unk5A = (s32)((f32)temp_v0->unk5A + (new_var * temp_v0->unk50));
            temp_v0_2 = temp_v0->unk5A;
            temp_v1_3 = temp_v0->unk4E;
            if (temp_v1_3 < temp_v0_2) {
                temp_v0->unk5A = temp_v1_3;
            } else {
                temp_v0->unk5A = temp_v0_2;
            }
            temp_v0_3 = temp_v0->unk5A;
            temp_v1_4 = temp_v0->unk4C;
            if (temp_v0_3 < temp_v1_4) {
                temp_v0->unk5A = temp_v1_4;
            } else {
                temp_v0->unk5A = temp_v0_3;
            }
        } else {
            temp_v0->unk5A = (s32)(((1.0f - (((temp_v0->unk54 - temp_v0->unk40) - temp_v0->unk48) / temp_v0->unk44)) * (f32)(temp_v0->unk4C + temp_v0->unk4E)) / 2);
        }
        if (map_getCurrent() != temp_v0->unk5E) {
            temp_v0->unk5C = ml_min_i(temp_v0->unk5C, temp_v0->unk5A);
        }
        sfxsource_setFlags(temp_v0, 8);
    }
    if (temp_v0->unk7B_4 && ((temp_v0->unk40 + temp_v0->unk48 + temp_v0->unk44) <= temp_v0->unk54)) {
        if (temp_v0->unk7B_1) {
            sfxsource_freeSfxsourceByIndex(arg0);
            return;
        }
        sfxsource_stopChannelSound(temp_v0);
    }
    temp_v0_5 = temp_v0->unk79;
    if ((temp_v0_5) && (temp_v0->unk7A_10 == 1) && (sfxsource_getMidiSoundId(temp_v0_5) != 0)) {
        switch (temp_v0->unk7A_6) {
        case 0:
            break;
        case 1:
            temp_v0->unk6C += temp_v0->unk28 * sp3C;
            if (temp_v0->unk28 > 0.0f) {
                temp_v0->unk6C = ml_min_f(temp_v0->unk6C, temp_v0->unk2C);
            } else {
                temp_v0->unk6C = ml_max_f(temp_v0->unk6C, temp_v0->unk2C);
            }
            sfxsource_setFlags(temp_v0, 4);
            break;
        case 2:
            temp_v0->unk6C += rand2_fBounded(-temp_v0->unk30, temp_v0->unk30) * sp3C;
            temp_v0->unk6C = ml_clamp_f(temp_v0->unk6C, temp_v0->unk2C, temp_v0->unk28);
            sfxsource_setFlags(temp_v0, 4);
            break;
        case 3:
            temp_v0->unk6C = ml_map_f(temp_v0->unk54, temp_v0->unk28, temp_v0->unk2C, temp_v0->unk30, temp_v0->unk34);
            sfxsource_setFlags(temp_v0, 4);
            break;
        case 4:
            sp2C = temp_v0->unk54;
            if (sp2C < temp_v0->unk28) {
                temp_v0->unk6C = ml_map_f(sp2C, 0.0f, temp_v0->unk28, temp_v0->unk34, temp_v0->unk38);
            } else if (sp2C < (temp_v0->unk28 + temp_v0->unk2C)) {
                temp_v0->unk6C = temp_v0->unk38;
            } else {
                temp_v0->unk6C = ml_map_f(sp2C - (temp_v0->unk28 + temp_v0->unk2C), 0.0f, temp_v0->unk30, temp_v0->unk38, temp_v0->unk3C);
            }
            sfxsource_setFlags(temp_v0, 4);
            break;
        }
    }
    switch (temp_v0->unk7A_13) {
    case 1:
        temp_t6 = temp_v0->unk7A_10;
        if ((temp_t6 == 0) || ((temp_t6 == 1) && (temp_v0->unk79 == 0))) {
            sfxsource_freeSfxsourceByIndex(arg0);
            return;
        }
        goto block_60;
    case 2:
        if ((temp_v0->unk7A_10 == 1) && (sfxsource_hasNoFlags(temp_v0, 1) != 0)) {
            sfxsource_stop(arg0);
        } else {
            sfxsource_clearFlags(temp_v0, 1);
        }
    default:
    case 3:
block_60:
        sp40 = sfxsource_updateChannel(arg0);
        if (temp_v0->unk7A_10 == 1) {
            if (sfxsource_isSoundChannelFree(temp_v0->unk58) != 0) {
                if (sfxsource_hasFlags(temp_v0, 0x20) != 0) {
                    if (sp40 == 0) {
                        sp38 = sfxsource_allocChannel();
                        osSetThreadPri(NULL, 0x33);
                        sfxsource_startOnChannel(temp_v0, sp38);
                        sfxsource_clearFlags(temp_v0, 0x20);
                        sfxsource_updateChannel(arg0);
                        osSetThreadPri(NULL, 0x14);
                    }
                } else if (sp40 != 0) {
                    sfxsource_stopChannelSound(temp_v0);
                    sfxsource_setState(temp_v0, 1);
                    sfxsource_setFlags(temp_v0, 0x20);
                }
            }
        }
        temp_v0_7 = temp_v0->unk79;
        if ((temp_v0_7) && (sfxsource_getMidiSoundId(temp_v0_7) == 0)) {
            sfxsource_freeChannel(temp_v0->unk79);
            temp_v0->unk79 = 0;
        }
        return;
    }
}


s32 sfxsource_isFinished(u8 arg0) {
    unkStruct800C39D0* temp_v0;

    temp_v0 = sfxsource_getByIndex(arg0);
    if (temp_v0->unk7A_10 != 3) {
        return 0;
    }
    if (temp_v0->unk79 == 0) {
        return 1;
    }
    if (sfxsource_getMidiSoundId(temp_v0->unk79) != 0) {
        return 0;
    }
    return 1;
}


void sfxsource_updateAll(void) {
    unkStruct800C39D0* var_s2;
    s32 var_s1;

    if (func_800C0638() != 0) {
        D_8011A878 -= time_getDelta();
        if (D_8011A878 < 0.5f) {
            D_8011A878 = 0.5f;
        }
    } else {
        D_8011A878 += time_getDelta();
        if (D_8011A878 > 1.0f) {
            D_8011A878 = 1.0f;
        }
    }
    var_s2 = D_80128C10;
    var_s1 = 1;
    do {
        if (var_s2->unk78 != 0) {
            if (var_s2->unk7A_10 != 3) {
                sfxsource_update(var_s1);
            }
            if (sfxsource_isFinished(var_s1) != 0) {
                sfxsource_free(var_s1);
            }
        }
        var_s1 += 1;
        var_s2 += 1;
    } while (var_s1 != 0x3C);
}


void gcsfx_playOneShot(s32 arg0, f32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 temp_v0;
    u8 temp_s0;

    temp_v0 = sfxsource_new();
    temp_s0 = temp_v0;
    if (temp_v0 != 0) {
        sfxsource_setSfxId(temp_s0, arg0);
        sfxsource_setVolume(temp_s0, arg2);
        sfxsource_setPitch(temp_s0, arg1);
        sfxsource_setFxMix(temp_s0, arg3);
        sfxSource_setunk43_7ByIndex(temp_s0, 1);
        sfxsource_setDistanceMode(temp_s0, arg4);
        sfxsource_setMapLifetime(temp_s0, 0);
        sfxsource_play(temp_s0);
    }
}

void sfxsource_initAll()
{
    sfxsource_initChannels();
    sfxsource_clearSlotsInUse();
}

void sfxsource_freeAllAndWait(void) {
    s32 var_s1;
    s32 i;

    for (i = 1; i < 0x3C; i++) {
        if (D_80128B90[i].unk78 != 0) {
            sfxsource_freeSfxsourceByIndex(i);
        }
    }
    do {
        var_s1 = 0;
        sfxsource_updateAll();
        for (i = 1; i < 0x3C; i++) {
            if (D_80128B90[i].unk78 != 0) {
                var_s1++;
            }
        }
    } while (var_s1 != 0);
}

void sfxsource_initSystem(void) {
    sfxsource_initAll();
    sfxsource_setVolumeFactors(0.0f, 1.0f);
    sfxsource_setSoundListPitch(1.0f);
    sfxsource_setSoundListVolume(0x55F0);
    sfxsource_setSoundId(-1);
}

void func_800C2A5C(s32 arg0, s32 arg1) {
}
void music_stopAllAndUnload()
{
    musicSlot_stopAll();
    music_unloadUnusedSongs();
}

void sfxsource_stopAllAudio()
{
    sfxsource_freeAllAndWait();
    music_stopAllAndUnload();
}

void sfxsource_freeFinishedSounds(void) {
    unkStruct800C39D0* var_s1;
    s32 var_s2;
    s32 var_s3;

    sfxsource_ageMapLifetimes();
    do {
        var_s1 = D_80128C10;
        var_s2 = 1;
        var_s3 = 0;
        do {
            if (var_s1->unk78 != 0) {
                if (var_s1->unk7A_10 == 3) {
                    if (sfxsource_isFinished(var_s2) != 0) {
                        sfxsource_free(var_s2);
                    } else {
                        var_s3 += 1;
                    }
                }
            }
            var_s2 += 1;
            var_s1 += 1;
        } while (var_s2 != 0x3C);
    } while (var_s3 != 0);
}


void sfxsource_ageMapLifetimes(void) {
    unkStruct800C39D0* var_s0;
    s32 var_s1;

    var_s0 = D_80128C10;
    var_s1 = 1;
    while (var_s1 != 0x3C) {
        if ((var_s0->unk78 != 0) && (var_s0->unk7A_10 != 3)) {
            if (var_s0->unk62 != 0xFF) {
                if (var_s0->unk62 == ((var_s1 != 0x3C) * 0)) {
                    sfxsource_freeSfxsourceByIndex(var_s1);
                } else {
                    var_s0->unk62 = var_s0->unk62 - 1;
                    if (var_s0->unk62 == 0) {
                        var_s0->unk54 = 0.0f;
                        var_s0->unk7B_5 = 1;
                    }
                }
            }
        }
        var_s1++;
        var_s0++;
    }
}


void sfxsource_initSlot(u8 id) {
    s16 temp_v0_2;
    unkStruct800C39D0* temp_v0;

    temp_v0 = sfxsource_getByIndex(id);
    temp_v0->unk64 = NULL;
    temp_v0->unk58 = -1;
    temp_v0->unk5C = 0;
    temp_v0->unk5A = 0x55F0;
    temp_v0->unk60 = 0;
    temp_v0->unk61 = 0x3F;
    temp_v0->unk79 = 0;
    temp_v0->unk62 = 0xFF;
    temp_v0->unk6C = 1.0f;
    temp_v0_2 = map_getCurrent();
    temp_v0->unk40 = 1.0f;
    temp_v0->unk44 = 1.0f;
    temp_v0->unk48 = 3.0f;
    temp_v0->unk54 = 0.0f;
    temp_v0->unk63 = 1;
    temp_v0->unk7A_6 = 0;
    temp_v0->unk5E = temp_v0_2;
    temp_v0->unk7B_4 = 0;
    temp_v0->unk7B_1 = 1;
    temp_v0->unk7B_3 = 0;
    temp_v0->unk7B_5 = 0;
    temp_v0->unk7B_2 = 0;
    sfxsource_setState(temp_v0, 0);
    func_800C11F8(temp_v0, 0);
    sfxsource_setFlags(temp_v0, 1);
    sfxsource_setFlags(temp_v0, 4);
    sfxsource_setFlags(temp_v0, 8);
    sfxsource_setFlags(temp_v0, 0x10);
    temp_v0->unkC = 62500.0f;
    temp_v0->unk10 = 1440000.0f;
    temp_v0->unk14 = 64.0f;
    temp_v0->unk18 = 0xA;
    temp_v0->unk1A = 0;
    temp_v0->unk1B = 0;
    temp_v0->unk1C = 0;
    temp_v0->unk1D = 0;
    ml_vec3f_clear((f32*)temp_v0);
    sfxsource_clearFlags(temp_v0, 2);
    sfxsource_clearFlags(temp_v0, 0x20);
    sfxsource_clearFlags(temp_v0, 0x200);
    sfxsource_clearFlags(temp_v0, 0x400);
    sfxsource_setDistanceMode(id, 2);
    func_800C3798(id, 0.2f, 0.1f);
}

u8 sfxsource_new(void) {
    u8 sp1F;
    s32 temp_v0;

    temp_v0 = sfxsource_allocSlot();
    sp1F = temp_v0;
    if (temp_v0 == 0) {
        return 0;
    }
    sfxsource_initSlot(sp1F);
    return sp1F;
}
void sfxsource_reset(u8 arg0) {
    s16 temp_v0_2;
    unkStruct800C39D0* temp_v0;

    sfxsource_stop(arg0);
    temp_v0 = sfxsource_getByIndex(arg0);
    temp_v0->unk64 = NULL;
    temp_v0->unk58 = -1;
    temp_v0->unk5C = 0;
    temp_v0->unk5A = 0x55F0;
    temp_v0->unk60 = 0;
    temp_v0->unk61 = 0x3F;
    temp_v0->unk62 = 0xFF;
    temp_v0->unk6C = 1.0f;
    temp_v0_2 = map_getCurrent();
    temp_v0->unk40 = 1.0f;
    temp_v0->unk44 = 1.0f;
    temp_v0->unk48 = 3.0f;
    temp_v0->unk54 = 0.0f;
    temp_v0->unk63 = 1;
    temp_v0->unk7A_6 = 0;
    temp_v0->unk5E = temp_v0_2;
    temp_v0->unk7B_4 = 0;
    temp_v0->unk7B_1 = 1;
    temp_v0->unk7B_3 = 0;
    temp_v0->unk7B_5 = 0;
    temp_v0->unk7B_2 = 0;
    sfxsource_setState(temp_v0, 0);
    func_800C11F8(temp_v0, 0);
    sfxsource_setFlags(temp_v0, 1);
    sfxsource_setFlags(temp_v0, 4);
    sfxsource_setFlags(temp_v0, 8);
    sfxsource_setFlags(temp_v0, 0x10);
    temp_v0->unkC = 62500.0f;
    temp_v0->unk10 = 1440000.0f;
    temp_v0->unk18 = 0xA;
    temp_v0->unk1A = 0;
    temp_v0->unk1B = 0;
    temp_v0->unk14 = 64.0f;
    ml_vec3f_clear((f32*)temp_v0);
    sfxsource_clearFlags(temp_v0, 2);
    sfxsource_clearFlags(temp_v0, 0x20);
    sfxsource_setDistanceMode(arg0, 2);
    func_800C3798(arg0, 0.2f, 0.1f);
}

s32 sfxsource_freeSfxsourceByIndex(u8 id) {
    unkStruct800C39D0* temp_v0;

    temp_v0 = sfxsource_getByIndex(id);
    sfxsource_stop(id);
    sfxsource_setState(temp_v0, 3);
    return 0;
}

void sfxsource_setSfxId(u8 id, s32 arg1) {
    if (id != 0) {
        sfxsource_getByIndex(id)->unk58 = arg1;
    }
}

void sfxsource_setVolume(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk5A = arg1;
        if (!temp_v0->unk7B_3) {
            temp_v0->unk4C = arg1;
            temp_v0->unk4E = arg1;
            temp_v0->unk50 = 0.0f;
        }
        sfxsource_setFlags(temp_v0, 8);
    }
}

void sfxsource_setDistanceVolume(u8 arg0, s32 arg1, f32* arg2, f32 arg3, f32 arg4) {
    f32 sp24[3];
    f32 temp_f0;
    f32 var_f2;

    sfxsource_getListenerPosition(sp24, arg2);
    temp_f0 = ml_vec3f_distance(arg2, sp24);
    if (arg4 <= temp_f0) {
        var_f2 = 0.0f;
    } else if (arg3 <= temp_f0) {
        var_f2 = 1.0f - ((temp_f0 - arg3) / (arg4 - arg3));
    } else {
        var_f2 = 1.0f;
    }
    sfxsource_setVolume(arg0, (s32)((f32)arg1 * var_f2));
}


void sfxsource_setVolumeFlutter(u8 id, s32 arg1, s32 arg2, f32 arg3) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk7B_3 = 1;
        temp_v0->unk4C = arg1;
        temp_v0->unk4E = arg2;
        temp_v0->unk50 = arg3;
        temp_v0->unk5A = 0;
        sfxsource_setFlags(temp_v0, 8);
    }
}

void sfxsource_setPitch(u8 id, f32 arg1) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk6C = arg1;
        sfxsource_setFlags(temp_v0, 4);
    }
}

void sfxsource_wanderPitch(u8 id, f32 arg1, f32 arg2, f32 arg3) {
    f32 new_var;
    f32 var_f20;

    var_f20 = sfxsource_getPitch(id);
    if (var_f20 < arg1) {
        var_f20 = var_f20 + arg3;
    } else if (arg2 < var_f20) {
        var_f20 = var_f20 - arg3;
    } else {
        new_var = rand2_fBounded(-arg3, arg3);
        var_f20 = ml_clamp_f(var_f20 + new_var, arg1, arg2);
    }
    sfxsource_setPitch(id, var_f20);
    if (var_f20) {
    }
}

void sfxsource_setFxMix(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk60 = arg1;
        sfxsource_setFlags(temp_v0, 0x10);
    }
}

void sfxSource_setunk43_7ByIndex(u8 id, s32 arg1) {
    if (id != 0) {
        func_800C11F8(sfxsource_getByIndex(id), arg1);
    }
}

void sfxsource_setPan(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk61 = arg1;
        sfxsource_setFlags(temp_v0, 0x100);
    }
}

void sfxsource_setStopCallback(u8 id, unkFunc800C3CE8 arg1, s32 arg2) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk64 = arg1;
        temp_v0->unk68 = arg2;
    }
}

void func_800C33DC(u8 id, s32 arg1) {
    if (id != 0) {
        sfxsource_getByIndex(id)->unk1B = arg1;
    }
}


void sfxsource_setDistanceMode(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_s0;

    if (id != 0) {
        temp_s0 = sfxsource_getByIndex(id);
        switch (arg1) {
        case 0:
            sfxsource_clearFlags(temp_s0, 0x40);
            sfxsource_clearFlags(temp_s0, 0x80);
            break;
        case 1:
            sfxsource_setFlags(temp_s0, 0x40);
            sfxsource_clearFlags(temp_s0, 0x80);
            break;
        case 2:
            sfxsource_setFlags(temp_s0, 0x40);
            sfxsource_setFlags(temp_s0, 0x80);
            break;
        }
    }
}

void sfxsource_setDuckable(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_a0;

    if (id != 0) {
        temp_a0 = sfxsource_getByIndex(id);
        if (arg1 != 0) {
            sfxsource_clearFlags(temp_a0, 0x200);
        } else {
            sfxsource_setFlags(temp_a0, 0x200);
        }
    }
}

void func_800C3528(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_a0;

    if (id != 0) {
        temp_a0 = sfxsource_getByIndex(id);
        if (arg1 != 0) {
            sfxsource_setFlags(temp_a0, 0x400);
        } else {
            sfxsource_clearFlags(temp_a0, 0x400);
        }
    }
}

void sfxsource_set_fade_distances(u8 id, f32 arg1, f32 arg2) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unkC = arg1 * arg1;
        temp_v0->unk10 = arg2 * arg2;
        sfxsource_setPositional(id, 1);
    }
}

void sfxsource_setPosition(u8 id, f32 arg1[3]) {
    unkStruct800C39D0* sp1C;

    if (id != 0) {
        sp1C = sfxsource_getByIndex(id);
        ml_vec3f_copy(sp1C, arg1);
        sfxsource_setPositional(id, 1);
        sp1C->unk5E = map_getCurrent();
    }
}

void sfxsource_setCurrentMap(u8 id, s32 arg1) {
    unkStruct800C39D0* sp1C;

    if (id != 0) {
        sp1C = sfxsource_getByIndex(id);
        sp1C->unk5E = map_getCurrent();
    }
}

void sfxsource_setPositional(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        if (arg1 != 0) {
            sfxsource_setFlags(temp_v0, 2);
        } else {
            sfxsource_clearFlags(temp_v0, 2);
        }
        func_800C33DC(id, arg1);
    }
}

void sfxsource_setMapLifetime(u8 id, s32 arg1) {
    if (id != 0) {
        sfxsource_getByIndex(id)->unk62 = arg1;
    }
}

void sfxsource_setPitchSlide(u8 id, f32 arg1, f32 arg2, f32 arg3) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk7A_6 = 1;
        temp_v0->unk28 = arg3;
        temp_v0->unk2C = arg2;
        sfxsource_setPitch(id, arg1);
    }
}

void func_800C3798(u8 id, f32 arg1, f32 arg2) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk70 = arg1;
        temp_v0->unk74 = arg2;
    }
}

void sfxsource_setPitchFlutter(u8 id, f32 arg1, f32 arg2, f32 arg3) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk7A_6 = 2;
        temp_v0->unk30 = arg3;
        temp_v0->unk2C = arg1;
        temp_v0->unk28 = arg2;
        sfxsource_setPitch(id, (arg1 + arg2) * 0.5f);
    }
}

void sfxsource_setTimedPitchRamp(u8 id, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk7A_6 = 3;
        temp_v0->unk28 = arg1;
        temp_v0->unk2C = arg2;
        temp_v0->unk30 = arg3;
        temp_v0->unk34 = arg4;
        sfxsource_setPitch(id, arg3);
    }
}

s16 sfxsource_getSfxId(u8 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return sfxsource_getByIndex(arg0)->unk58;
}


s16 sfxsource_getVolume(u8 arg0) {
    if (arg0 == 0) {
        return 0;
    }
    return sfxsource_getByIndex(arg0)->unk5A;
}

f32 sfxsource_getPitch(u8 arg0) {
    if (arg0 == 0) {
        return 1.0f;
    }
    return sfxsource_getByIndex(arg0)->unk6C;
}

s32 sfxsource_getState(u8 id) {
    return sfxsource_getByIndex(id)->unk7A_13;
}

s32 sfxsource_isAudible(unkStruct800C39D0* arg0) {
    s32 var_v1;

    if (sfxsource_hasFlags(arg0, 0x800) != 0) {
        return 1;
    }
    if ((arg0->unk63 != 0) && (sfxsource_hasFlags(arg0, 2) != 0)) {
        var_v1 = sfxsource_calcDistanceVolume(arg0, arg0->unk5A);
    } else {
        var_v1 = arg0->unk5A;
    }
    return var_v1 >= 0x65;
}

void sfxsource_setEnvelope(u8 id, f32 arg1, f32 arg2, f32 arg3) {
    unkStruct800C39D0* temp_v0;

    s16 temp_v1;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk7B_4 = 1;
        temp_v0->unk7B_1 = 1;
        temp_v0->unk40 = arg1;
        temp_v0->unk44 = arg3;
        temp_v0->unk48 = arg2;
        temp_v0->unk54 = 0.0f;
        if (!temp_v0->unk7B_3) {
            temp_v1 = temp_v0->unk5A;
            temp_v0->unk7B_3 = 1;
            temp_v0->unk5A = 0;
            temp_v0->unk4C = temp_v1;
            temp_v0->unk4E = temp_v1;
            temp_v0->unk50 = 0.0;
        }
    }
}

void sfxsource_scaleVolume(u8 id, f32 arg1) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        if (temp_v0->unk7B_3) {
            temp_v0->unk4C = (s32)((f32)temp_v0->unk4C * arg1);
            temp_v0->unk4E = (s32)((f32)temp_v0->unk4E * arg1);
        } else {
            temp_v0->unk5A = (s32)((f32)temp_v0->unk5A * arg1);
        }
    }
}

void sfxsource_setFreeAfterEnvelope(u8 id, s32 arg1) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        temp_v0->unk7B_1 = arg1;
    }
}

void sfxsource_play(u8 id) {
    unkStruct800C39D0* temp_v0;
    s32 sp20;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        if (temp_v0->unk7B_2) {
            comusic_addSoundCategory(4);
        }
        if ((sfxsource_isAudible(temp_v0) != 0) || (sfxsource_isSoundChannelFree(temp_v0->unk58) != 0)) {
            if (temp_v0->unk7A_13 == 2) {
                sfxsource_setFlags(temp_v0, 1);
                if (temp_v0->unk7A_10 == 1) {
                    return;
                }
            } else if (temp_v0->unk7A_10 == 1) {
                sfxsource_stop(id);
            }
            sp20 = sfxsource_allocChannel();
            osSetThreadPri(NULL, 0x33);
            sfxsource_startOnChannel(temp_v0, sp20);
            sfxsource_updateChannel(id);
            osSetThreadPri(NULL, 0x14);
        }
    }
}

void sfxsource_stop(u8 id) {
    unkStruct800C39D0* temp_v0;

    if (id != 0) {
        temp_v0 = sfxsource_getByIndex(id);
        if (temp_v0->unk7A_10 == 1) {
            sfxsource_stopChannelSound(temp_v0);
            if (temp_v0->unk7B_2) {
                func_800FECB8(4);
            }
            if (temp_v0->unk64 != NULL) {
                temp_v0->unk64(id, temp_v0->unk68);
            }
        }
    }
}

int sfxsource_isPlaying(u8 arg0) {
    unkStruct800C39D0* temp_a0;

    if ((arg0 != 0) == 0) {
        return 0;
    }

    temp_a0 = sfxsource_getByIndex(arg0);
    return arg0 != 0 && temp_a0->unk7A_10 == 1 && temp_a0->unk79 && sfxsource_getMidiSoundId(temp_a0->unk79);
}

s32 gcsfx_isSfxPlaying(s32 arg0) {
    s32 i;
    unkStruct800C39D0* var_s1;

    for (i = 1, var_s1 = D_80128C10; i < 0x3C; i++, var_s1++) {
        if ((var_s1->unk78 != 0) && (sfxsource_isPlaying(i) != 0) && (arg0 == var_s1->unk58)) {
            return 1;
        }
        if (0) {
        }
    }
    return 0;
}

void sfxsource_playHighPriority(s32 arg0) {
    gcsfx_playOneShot(arg0, 1.0f, 0x55F0, 0, 2);
}

void gcsfx_play(s32 arg0) {
    gcsfx_playOneShot(arg0, 1.0f, 0x55F0, 0, 0);
}

void gcsfx_playAtVolume(s32 arg0, s32 arg1) {
    gcsfx_playOneShot(arg0, 1.0f, arg1, 0, 2);
}

void gcsfx_playAtPitchFiltered(s32 arg0, f32 arg1) {
    gcsfx_playOneShot(arg0, arg1, 0x55F0, 0, 2);
}


void gcsfx_playPacked(u32 arg0) {
    gcsfx_playOneShot(arg0 & 0x7FF, (f32)((arg0 >> 21) & 0x7FF) / 1024, (arg0 >> 6) & 0x7FE0, 0, 2);
}

void gcsfx_playWithPitch(s32 arg0, f32 arg1, s32 arg2) {
    gcsfx_playOneShot(arg0, arg1, arg2, 0, 2);
}

void sfxsource_playOneShot(s32 arg0, f32 arg1, s32 arg2) {
    gcsfx_playOneShot(arg0, arg1, arg2, 0, 0);
}

void sfxsource_playAtPositionWithFilter(s32 arg0, f32 arg1, s32 arg2, f32* arg3, f32 arg4, f32 arg5, s32 arg6) {
    u8 temp_s0;
    f32 sp20[3];

    sfxsource_getListenerPosition(sp20, arg3);
    if (!(arg5 <= ml_vec3f_distance(sp20, arg3))) {
        temp_s0 = sfxsource_new();
        if (temp_s0 != 0) {
            sfxsource_setDistanceMode(temp_s0, arg6);
            sfxsource_setSfxId(temp_s0, arg0);
            sfxsource_setVolume(temp_s0, arg2);
            sfxsource_setPitch(temp_s0, arg1);
            sfxsource_set_fade_distances(temp_s0, arg4, arg5);
            sfxsource_setPosition(temp_s0, arg3);
            sfxSource_setunk43_7ByIndex(temp_s0, 1);
            func_800C33DC(temp_s0, 1);
            sfxsource_setMapLifetime(temp_s0, 0);
            sfxsource_play(temp_s0);
        }
    }
}

void sfxsource_playAtPosition(s32 arg0, f32 arg1, s32 arg2, f32* arg3, f32 arg4, f32 arg5) {
    sfxsource_playAtPositionWithFilter(arg0, arg1, arg2, arg3, arg4, arg5, 2);
}


void sfxsource_playPackedAtPosition(u32 arg0, f32* arg1, u32 arg2) {
    sfxsource_playAtPositionWithFilter(
        arg0 & 0x7FF,
        (f32)((arg0 >> 21) & 0x7FF) / 1024, 
        (arg0 >> 6) & 0x7FE0, arg1, 
        (f32)(arg2 & 0xFFFF), 
        (f32)((arg2 >> 16) & 0xFFFF), 2
    );
}


void sfxsource_playFilteredAtPosition(s32 arg0, f32 arg1, s32 arg2, f32* arg3, f32 arg4, f32 arg5) {
    sfxsource_playAtPositionWithFilter(arg0, arg1, arg2, arg3, arg4, arg5, 1);
}

void sfxsource_playAtPositionUnfiltered(s32 arg0, f32 arg1, u32 arg2, f32* arg3, f32 arg4, f32 arg5) {
    sfxsource_playAtPositionWithFilter(arg0, arg1, (s32) arg2, arg3, arg4, arg5, 0);
}


void func_800C427C()
{
    sfxsource_updateAll();
}

u8 sfxsource_newWithSfx(s32 arg0, s32 arg1) {
    u8 sp1F;

    sp1F = sfxsource_new();
    sfxsource_setSfxId(sp1F, arg0);
    sfxSource_setunk43_7ByIndex(sp1F, arg1);
    return sp1F;
}

s32 sfxsource_isSoundChannelFree(s32 arg0) {
    return midiSoundPlayer_isSoundFree(0, arg0 - 0x3E9, arg0);
}

void sfxsource_setVolumeFactors(f32 arg0, f32 arg1) {
    D_8011A870 = arg0;
    D_8011A874 = arg1;
}

void sfxsource_setDistanceFalloff(u8 id, s32 arg1) {
    sfxsource_getByIndex(id)->unk63 = arg1;
}

u8 sfxsource_playSoundList(u8 arg0, f32* arg1, s16* arg2) {
    s16 var_v1;
    s16 var_a1;
    s16 var_a2;
    s32 var_s4;
    s32 temp_v0;
    unkStruct800C39D0* var_v0;
    f32 var_fv0;
    f32 var_fv1;
    f32 var_fa0;
    f32 var_fa1;
    f32 var_fa2;
    f32 var_fa3;

    var_s4 = 0;
    if (arg0 == 0) {
        arg0 = sfxsource_new();
        if (arg0 == 0) {
            return 0;
        }
        var_v0 = sfxsource_getByIndex(arg0);
    } else {
        var_v0 = sfxsource_getByIndex(arg0);
    }
    if (arg1 != NULL) {
        ml_vec3f_copy((f32*)var_v0, arg1);
        sfxsource_setFlags(var_v0, 2);
        var_v0->unk1B = 1;
        var_v0->unk5E = map_getCurrent();
    }
    if (arg2 == NULL) {
        if (arg0 != 0) {
            sfxsource_play(arg0);
        }
        return arg0;
    }
    while ((var_v1 = *arg2++) != 0) {
        switch (var_v1 & 0xFF) {
        case 1:
            var_fv0 = arg2[0];
            var_fv1 = arg2[1];
            if (arg1 != NULL) {
                var_v0->unk1B = 1;
                var_v0->unkC = SQ(var_fv0);
                var_v0->unk10 = SQ(var_fv1);
                sfxsource_setFlags(var_v0, 2);
            }
            arg2 += 2;
            break;
        case 2:
            var_v0->unk63 = (s32)(var_v1 & 0xFF00) >> 8;
            break;
        case 32:
            if (((s32)(var_v1 & 0xFF00) >> 8) != 0) {
                sfxsource_clearFlags(var_v0, 0x200);
            } else {
                sfxsource_setFlags(var_v0, 0x200);
            }
            break;
        case 34:
            if (((s32)(var_v1 & 0xFF00) >> 8) != 0) {
                sfxsource_clearFlags(var_v0, 0x400);
            } else {
                sfxsource_setFlags(var_v0, 0x400);
            }
            break;
        case 36:
            if (((s32)(var_v1 & 0xFF00) >> 8) != 0) {
                sfxsource_setFlags(var_v0, 0x800);
            } else {
                sfxsource_clearFlags(var_v0, 0x800);
            }
            break;
        case 3:
            return arg0;
        case 4:
            sfxsource_freeSfxsourceByIndex(arg0);
            return 0;
        case 5:
            var_v0->unk60 = (s32)(var_v1 & 0xFF00) >> 8;
            sfxsource_setFlags(var_v0, 0x10);
            break;
        case 6:
            func_800C11F8(var_v0, (s32)(var_v1 & 0xFF00) >> 8);
            break;
        case 7:
            var_v0->unk62 = (s32)(var_v1 & 0xFF00) >> 8;
            break;
        case 8:
            var_v0->unk61 = (s32)(var_v1 & 0xFF00) >> 8;
            sfxsource_setFlags(var_v0, 0x100);
            break;
        case 9:
            if (((s32)(var_v1 & 0xFF00) >> 8) & 0xFF) {
                var_v0->unk1A = 1;
            } else {
                var_v0->unk1A = 0;
            }
            break;
        case 10:
            var_fv0 = *arg2++ * (1.0f / 256.0f);
            var_v0->unk6C = var_fv0;
            sfxsource_setFlags(var_v0, 4);
            break;
        case 11:
            var_fv0 = *arg2++ * (1.0f / 256.0f);
            var_fv1 = *arg2++ * (1.0f / 256.0f);
            var_fa0 = *arg2++ * (1.0f / 256.0f);
            var_v0->unk6C = var_fv0;
            var_v0->unk2C = var_fv1;
            var_v0->unk28 = var_fa0;
            var_v0->unk7A_6 = 1;
            sfxsource_setFlags(var_v0, 4);
            break;
        case 12:
            var_fv0 = *arg2++ * (1.0f / 256.0f);
            var_fv1 = *arg2++ * (1.0f / 256.0f);
            var_fa0 = *arg2++ * (1.0f / 256.0f);
            var_fa1 = *arg2++ * (1.0f / 256.0f);
            var_v0->unk28 = var_fv0;
            var_v0->unk2C = var_fv1;
            var_v0->unk30 = var_fa0;
            var_v0->unk34 = var_fa1;
            var_v0->unk7A_6 = 3;
            sfxsource_setFlags(var_v0, 4);
            break;
        case 13:
            var_fa0 = *arg2++ * (1.0f / 256.0f);
            var_fa1 = *arg2++ * (1.0f / 256.0f);
            var_v0->unk6C = rand2_fBounded(var_fa0, var_fa1);
            sfxsource_setFlags(var_v0, 4);
            break;
        case 29:
            var_fv0 = D_8012A990.unk0;
            var_v0->unk6C = var_fv0;
            sfxsource_setFlags(var_v0, 4);
            break;
        case 14:
            var_fv0 = *arg2++ * (1.0f / 256.0f);
            var_fv1 = *arg2++ * (1.0f / 256.0f);
            var_fa0 = *arg2++ * (1.0f / 256.0f);
            var_v0->unk2C = var_fv0;
            var_v0->unk28 = var_fv1;
            var_v0->unk30 = var_fa0;
            var_v0->unk6C = (var_v0->unk2C + var_v0->unk28) * 0.5f;
            var_v0->unk7A_6 = 2;
            sfxsource_setFlags(var_v0, 4);
            break;
        case 15:
            func_800C11F8(var_v0, 1);
            var_s4 = 1;
            var_v0->unk62 = 0;
            break;
        case 16:
            sfxsource_reset(arg0);
            break;
        case 17:
            var_s4 = 1;
            break;
        case 18:
            var_s4 = 0;
            if (var_v0->unk7A_10 == 1) {
                sfxsource_stopChannelSound(var_v0);
                if (var_v0->unk64 != NULL) {
                    var_v0->unk64(arg0, var_v0->unk68);
                }
            }
            break;
        case 19:
            temp_v0 = *arg2++;
            var_v0->unk58 = temp_v0;
            break;
        case 20:
            if (arg1 != NULL) {
                var_v0->unk1B = (s32)(var_v1 & 0xFF00) >> 8;
                if (((s32)(var_v1 & 0xFF00) >> 8) != 0) {
                    sfxsource_setFlags(var_v0, 2);
                } else {
                    sfxsource_clearFlags(var_v0, 2);
                }
            }
            break;
        case 21:
            var_fv0 = *arg2++ * (1.0f / 256.0f);
            var_fv1 = *arg2++ * (1.0f / 256.0f);
            var_fa0 = *arg2++ * (1.0f / 256.0f);
            sfxsource_setEnvelope(arg0, var_fv0, var_fv1, var_fa0);
            break;
        case 31:
            var_v0->unk1D = 1;
            break;
        case 22:
            sfxsource_setVolume(arg0, *arg2++);
            break;
        case 23:
            var_a1 = *arg2++;
            var_a2 = *arg2++;
            var_fv0 = *arg2++;
            sfxsource_setVolumeFlutter(arg0, var_a1, var_a2, var_fv0);
            break;
        case 24:
            sfxsource_setVolume(arg0, 0x7FFF);
            break;
        case 25:
            sfxsource_setVolume(arg0, rand2_iBounded(arg2[0], arg2[1]));
            arg2 += 2;
            break;
        case 30:
            sfxsource_setVolume(arg0, D_8012A990.unk4);
            break;
        case 26:
            var_fv0 = *arg2++ * (1.0f / 256.0f);
            var_fv1 = *arg2++ * (1.0f / 256.0f);
            var_v0->unk70 = var_fv0;
            var_v0->unk74 = var_fv1;
            break;
        case 27:
            sfxsource_setDistanceMode(arg0, (s32)(var_v1 & 0xFF00) >> 8);
            break;
        case 28:
            var_v0->unk7B_2 = 1;
            break;
        case 33:
            sfxsource_setSfxId(arg0, D_8012A990.unk6);
            break;
        case 35:
            var_fv0 = *arg2++ * (1.0f / 256.0f);
            var_fv1 = *arg2++ * (1.0f / 256.0f);
            var_fa0 = *arg2++ * (1.0f / 256.0f);
            var_fa1 = *arg2++ * (1.0f / 256.0f);
            var_fa2 = *arg2++ * (1.0f / 256.0f);
            var_fa3 = *arg2++ * (1.0f / 256.0f);
            var_v0->unk28 = var_fv0;
            var_v0->unk2C = var_fv1;
            var_v0->unk30 = var_fa0;
            var_v0->unk34 = var_fa1;
            var_v0->unk38 = var_fa2;
            var_v0->unk3C = var_fa3;
            var_v0->unk7A_6 = 4;
            sfxsource_setFlags(var_v0, 4);
            break;
        }
    }
    if (var_s4 != 0) {
        sfxsource_play(arg0);
    }
    return arg0;
}

void func_800C4AF0(f32* arg0, void* arg1) {
    s32 temp_v0;
    u8 temp_s0;

    temp_v0 = sfxsource_playSoundList(0, arg0, arg1);
    temp_s0 = temp_v0;
    if (temp_v0 != 0) {
        if (arg0 == NULL) {
            func_800C33DC(temp_s0, 0);
        }
        sfxSource_setunk43_7ByIndex(temp_s0, 1);
        sfxsource_setMapLifetime(temp_s0, 0);
        sfxsource_play(temp_s0);
    }
}

void sfxsource_setSoundListPitch(f32 arg0) {
    D_8012A990.unk0 = arg0;
}

void sfxsource_setSoundListVolume(s32 arg0) {
    D_8012A990.unk4 = arg0;
}

void sfxsource_setSoundId(s32 arg0) {
    D_8012A996 = (s16) arg0;
}

