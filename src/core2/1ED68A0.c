#define MERGE_OWN_func_800FE8EC
#include "core2/1ED68A0.h"
#include "core1/1E2E730.h"
#include "core2/1E691A0.h"
#include "core2/1E9A960.h"
#include "core2/1EA0AA0.h"
#include "core2/1EC3810.h"
#include "core2/1EC9740.h"
#include "core2/1ECA640.h"
#include "core2/1ED4E30.h"

// Music theme state, also passed to the cotheme DLL.
typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8; // playing track, -1 for none
    s16 unkA;
    u8 padC[2];
    u8 unkE;
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 pad12[1];
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 pad19[7];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s32 unk28;
    s32 unk2C;
    f32 unk30;
    u8 unk34[2];
    s16 unk36[2];
    f32 unk3C;
    u8 unk40;
    u8 unk41;
} Struct_801359C0;

// Channel masks and tempos of a theme. unk0/unk8 are the normal version, unk4/unkA the alternate one.
typedef struct {
    u32 unk0;
    u32 unk4;
    s16 unk8;
    s16 unkA;
} Struct_80123E84;

// Ambient sound: sfx id, sample rate, volume.
typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} Struct_80123E64;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_80124224;

typedef struct {
    f32 unk0;
    f32 unk4;
} Struct_80124314;

extern s32 D_80123E60;
extern Struct_80123E64 D_80123E64[];
extern Struct_80123E84 D_80123E84[];
extern f32 D_801241E4[4];
extern f32 D_801241F4[3];
extern f32 D_80124200[3];
extern f32 D_8012420C[3];
extern f32 D_80124218[3];
extern Struct_80124224 D_80124224[];
extern s32 D_801242DC[14];
extern Struct_80124314 D_80124314[14];
extern u8 D_8012762C;
extern Struct_801359C0 D_801359C0;
extern Struct_80123E84 *D_80135A04;
extern Struct_80123E84 *D_80135A08;
extern f32 D_80135A0C;
u8 D_80135A10[14];
u8 D_80135A1E;
extern s32 D_80135A20[3];
extern f32 D_80135A30[3];
extern u8 D_80135A3C[3];
extern s32 D_80135A40;
extern f32 D_80135A44;

s32 _cothemedll_getMapSong(s32);
void _cothemedll_unloadMapSong(Struct_801359C0 *, s32);
void _cothemedll_initMapTheme(Struct_801359C0 *);
void _cothemedll_updateMapTheme(Struct_801359C0 *, s32);
void _cothemedll_updateMusicMode(Struct_801359C0 *, s32, s32);
s32 _gcmapsects_findSection(f32 *);
s32 activePlayer_getCount(void);
void sfxsource_setCurrentMap(u8 id, s32 arg1);
s32 comusic_calcFadeStepFromCurrent(s32, s32, s32, f32);
void comusic_startTrackAtDefaultVolume(s32, s32);
void comusic_setTrackVolumeRange(s32, f32, f32);
void comusic_setTrackFadeParams(s32, f32, f32);
void comusic_fadeTrackWithRequest(s32, s32, s32, s32);
s32 comusic_setTrackChannelMask(s32, s32, f32);
s32 comusic_fadeTrackTempo(s32, s32, f32);
void comusic_updateVolume(s32);
void comusic_updateSfxSource(s32, s32, f32, f32);
f32 sqrtf(f32);
f32 time_getDelta(void);

void comusic_setTrackTempoAndChannels(s32 arg0, s32 arg1, Struct_80123E84 *arg2, s32 arg3, f32 arg4) {
    if (D_80135A20[arg0] == arg1) {
        if (arg3 != 0) {
            if (arg2->unkA != -1) {
                comusic_fadeTrackTempo(arg1, 60000000 / arg2->unkA, arg4);
            }
            comusic_setTrackChannelMask(arg1, arg2->unk4, arg4);
        } else {
            if (arg2->unk8 != -1) {
                comusic_fadeTrackTempo(arg1, 60000000 / arg2->unk8, arg4);
            }
            comusic_setTrackChannelMask(arg1, arg2->unk0, arg4);
        }
        D_80135A3C[arg0] = 1;
    } else if (D_80135A20[arg0] == 0) {
        D_80135A20[arg0] = arg1;
        if (!comusic_isTrackQueued(arg1)) {
            comusic_startTrackAtDefaultVolume(arg1, music_getDefaultVolume(arg1));
            D_801359C0.unk15 = 1;
        }
        if (arg1 == 0x4B) {
            comusic_setTrackFadeParams(arg1, 0.125f, 1.0f);
        } else {
            comusic_setTrackFadeParams(arg1, 0.25f, 1.0f);
        }
        if (arg3 != 0) {
            if (arg2->unkA != -1) {
                comusic_fadeTrackTempo(arg1, 60000000 / arg2->unkA, arg4);
            }
            comusic_setTrackChannelMask(arg1, arg2->unk4, arg4);
        } else {
            if (arg2->unk8 != -1) {
                comusic_fadeTrackTempo(arg1, 60000000 / arg2->unk8, arg4);
            }
            comusic_setTrackChannelMask(arg1, arg2->unk0, arg4);
        }
        D_80135A3C[arg0] = 1;
        D_80135A30[arg0] = arg4;
        if (D_80135A40 == -1) {
            D_80135A40 = 1;
        } else {
            D_80135A40++;
        }
    }
}

void comusic_updateAmbient(f32 *arg0, s32 arg1) {
    s32 section;
    f32 volume;

    switch (D_801359C0.unk20) {
    case 1:
        switch (gcbound_getAmbientTrack(D_801359C0.unk28)) {
        case 3:
            if (((arg0[0] < D_801241E4[2] || arg0[2] < D_801241E4[1] || D_801241E4[0] < arg0[0] || D_801241E4[3] < arg0[2])
                     ? 0
                     : ((D_801241E4[0] < arg0[0] + arg0[2] - D_801241E4[1]) ? 1 : 2)) == 2) {
                D_80135A04 = &D_80123E84[19];
            }
            break;
        case 2:
            if (arg0[1] > 2000.0f) {
                comusic_setTrackTempoAndChannels(0, 0x4A, D_80123E84, arg1, 1.75f);
                D_80135A04 = &D_80123E84[27];
            }
            break;
        }
        break;
    case 7:
        comusic_updateSfxSource(0, 1, 1.0f, 1.75f);
        break;
    case 12:
        comusic_updateSfxSource(0, 2, 1.0f, 1.75f);
        comusic_updateSfxSource(1, 3, 1.0f, 1.75f);
        break;
    case 13:
        comusic_updateSfxSource(0, 2, 0.9f, 1.75f);
        comusic_updateSfxSource(1, 3, 0.9f, 1.75f);
        break;
    case 14:
        volume = ml_map_f(ml_vec3f_distance(arg0, D_801241F4), 2500.0f, 3500.0f, 0.8f, 0.0f);
        comusic_updateSfxSource(0, 2, volume, 1.75f);
        comusic_updateSfxSource(1, 3, volume, 1.75f);
        break;
    case 21:
        comusic_updateSfxSource(0, 4, ml_map_f(ml_vec3f_distance(arg0, D_80124200), 2500.0f, 5000.0f, 1.0f, 0.0f), 1.75f);
        break;
    case 23:
        comusic_updateSfxSource(0, 2, 0.7f, 1.75f);
        comusic_updateSfxSource(1, 3, 0.7f, 1.75f);
        break;
    case 20:
        comusic_updateSfxSource(0, 2, ml_map_f(ml_vec3f_distance(arg0, D_8012420C), 2500.0f, 3500.0f, 0.5f, 0.0f), 1.75f);
        break;
    case 17:
        section = _gcmapsects_findSection(arg0);
        if (section != -1) {
            D_801359C0.unk11 = section;
        }
        switch (D_801359C0.unk11) {
        case 2:
        case 3:
        case 4:
            comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[34], arg1, 1.75f);
            D_80135A04 = &D_80123E84[33];
            break;
        }
        break;
    case 18:
        section = _gcmapsects_findSection(arg0);
        if (section != -1) {
            D_801359C0.unk11 = section;
        }
        switch (D_801359C0.unk11) {
        case 3:
            if (arg1 != 0) {
                comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[34], arg1, 1.75f);
            } else {
                comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[32], arg1, 1.75f);
            }
            D_80135A04 = &D_80123E84[33];
            break;
        case 0:
        case 2:
            comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[34], arg1, 1.75f);
            D_80135A04 = &D_80123E84[33];
            D_80135A1E = 0;
            break;
        case 1:
            if (D_80135A1E != 0) {
                comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[35], arg1, 1.75f);
            } else {
                comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[34], arg1, 1.75f);
            }
            D_80135A04 = &D_80123E84[33];
            break;
        }
        break;
    case 19:
        section = _gcmapsects_findSection(arg0);
        if (section != -1) {
            D_801359C0.unk11 = section;
        }
        switch (D_801359C0.unk11) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (arg1 != 0) {
                comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[35], arg1, 1.75f);
            } else {
                comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[32], arg1, 1.75f);
            }
            D_80135A04 = &D_80123E84[33];
            D_80135A1E = 1;
            break;
        }
        break;
    case 22:
        if (arg1 != 0) {
            comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[34], arg1, 1.75f);
        } else {
            comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[32], arg1, 1.75f);
        }
        D_80135A04 = &D_80123E84[33];
        break;
    case 5:
        if (D_801359C0.unk40 == 0) {
            comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[32], arg1, 1.75f);
        }
        D_80135A04 = &D_80123E84[33];
        break;
    case 6:
        comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[37], arg1, 1.75f);
        D_80135A04 = &D_80123E84[33];
        break;
    case 8:
        if (flag_getValue(FLAG3_9F0_UNK)) {
            comusic_setTrackTempoAndChannels(1, 0x50, D_80123E84, arg1, 1.75f);
        } else {
            comusic_setTrackTempoAndChannels(0, 0x4F, D_80123E84, arg1, 1.75f);
        }
        D_80135A04 = &D_80123E84[33];
        break;
    case 9:
        comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[36], arg1, 1.75f);
        D_80135A04 = &D_80123E84[33];
        break;
    case 10:
        comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[34], arg1, 1.75f);
        D_80135A04 = &D_80123E84[33];
        break;
    case 11:
        comusic_setTrackTempoAndChannels(0, 0x4B, &D_80123E84[35], arg1, 1.75f);
        D_80135A04 = &D_80123E84[33];
        break;
    case 15:
        if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
            if (position_isWithinRangeOf(arg0, 1750.0f, D_80124218)) {
                if (D_80135A44 < 0.5f) {
                    D_80135A44 += time_getDelta();
                }
            } else if (D_80135A44 > 0.0f) {
                D_80135A44 -= time_getDelta();
            }
            if (D_80135A44 > 0.0f) {
                if (D_80135A44 >= 0.5f) {
                    D_80135A04 = &D_80123E84[70];
                } else {
                    D_80135A04 = &D_80123E84[71];
                }
            }
        }
        break;
    case 16:
        if (D_80135A44 >= 1.0f) {
            comusic_setTrackTempoAndChannels(0, 0x8D, D_80123E84, arg1, 1.75f);
        }
        D_80135A44 = 1.0f;
        break;
    }
}

void comusic_startConfiguredTrack(s32 arg0) {
    s32 pad;
    s32 track;

    track = D_80124224[D_801359C0.unk40].unk0;
    if (track != -1) {
        comusic_setTrackTempoAndChannels(track, D_80124224[D_801359C0.unk40].unk4, D_80123E84, arg0, 0.0f);
        D_80135A04 = &D_80123E84[33];
    }
}

void func_800FDC28(u32 arg0) {
    if (arg0 != D_801359C0.unk40) {
        D_801359C0.unk40 = arg0;
        if ((u8)arg0 == 0) {
            D_801359C0.unk18 = 1;
        }
    }
}

void comusic_updateMapTheme(s32 arg0) {
    f32 position[3];
    s32 temp_unkF;
    s32 i;
    f32 fade;
    s32 theme;
    s32 j;
    s32 duration;

    temp_unkF = D_801359C0.unkF;
    if (D_801359C0.unk41 == 0 && D_801359C0.unk16 != 0) {
        if (D_801359C0.unk3C > 0.0f) {
            D_801359C0.unk3C -= time_getDelta();
        }
        if (activePlayer_getCount()) {
            arg0 = (func_8008FF94() == 2) ? 1 : 0;
            if (D_801359C0.unk17 == 0) {
                if (D_801359C0.unk22 != -1) {
                    D_80135A04 = &D_80123E84[D_801359C0.unk22];
                } else {
                    D_80135A04 = NULL;
                }
                activePlayer_getCoords(position);
                for (i = 0; i < 3; i++) {
                    D_80135A3C[i] = 0;
                }
                if (gcbound_findNextRoutePoint((unkStruct800C39D0 *)position, &D_801359C0.unk28, &D_801359C0.unk2C, 0, 0)) {
                    theme = gcbound_getAmbientTrack(D_801359C0.unk28);
                    if (func_800CBC00(D_801359C0.unk28) == 0) {
                        D_80135A04 = &D_80123E84[theme];
                    } else {
                        switch (gcbound_getAmbientTrack(D_801359C0.unk28)) {
                        case 0:
                            comusic_setTrackTempoAndChannels(0, 0x47, D_80123E84, arg0, 1.75f);
                            D_80135A04 = &D_80123E84[27];
                            break;
                        case 1:
                            comusic_setTrackTempoAndChannels(0, 0x4A, D_80123E84, arg0, 1.75f);
                            D_80135A04 = &D_80123E84[27];
                            break;
                        case 7:
                            D_80135A1E = 1;
                            break;
                        case 8:
                            D_80135A1E = 0;
                            break;
                        case 9:
                            comusic_setTrackTempoAndChannels(0, 0x4A, D_80123E84, arg0, 1.75f);
                            D_80135A04 = &D_80123E84[40];
                            break;
                        case 12:
                            if (flag_getValue(FLAG_360_PROGRESS_JINGALING_LIFE_SAPPED)) {
                                D_80135A04 = &D_80123E84[70];
                            }
                            break;
                        case 13:
                            D_80135A44 = 0.0f;
                            break;
                        case 14:
                            comusic_setTrackTempoAndChannels(0, 0x4A, D_80123E84, arg0, 1.75f);
                            break;
                        case 15:
                            comusic_setTrackTempoAndChannels(0, 0x8D, D_80123E84, arg0, 1.75f);
                            D_80135A04 = &D_80123E84[66];
                            break;
                        case 16:
                            if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) && !flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1)) {
                                comusic_setTrackTempoAndChannels(0, 0x9A, D_80123E84, arg0, 1.75f);
                                D_80135A04 = &D_80123E84[33];
                            } else {
                                D_80135A04 = &D_80123E84[56];
                            }
                            break;
                        case 17:
                            if (flag_getValue(FLAG_03B_PROGRESS_FINISHED_TOWER_OF_TRAGEDY) && !flag_getValue(FLAG_043_PROGRESS_DEFEATED_HAG_1)) {
                                comusic_setTrackTempoAndChannels(0, 0x9A, D_80123E84, arg0, 1.75f);
                                D_80135A04 = &D_80123E84[33];
                            }
                            break;
                        }
                    }
                }
                if (D_801359C0.unk20 != 0) {
                    comusic_updateAmbient(position, arg0);
                }
                comusic_startConfiguredTrack(arg0);
                if (D_80135A40 > 0) {
                    for (i = 0; i < 3; i++) {
                        if (D_80135A20[i] != 0 && (D_80135A3C[i] == 0 || !comusic_isTrackQueued(D_80135A20[i]))) {
                            fade = 666.0f;
                            comusic_fadeTrack(D_80135A20[i], 0, fade);
                            comusic_stopTrackWhenSilent(D_80135A20[i]);
                            D_80135A20[i] = 0;
                            D_80135A3C[i] = 0;
                            D_80135A30[i] = 0.0f;
                            D_80135A40--;
                        }
                    }
                }
            }
            comusic_updateVolume(temp_unkF);
            if (D_801359C0.unk17 == 0) {
                if (D_80135A04 != D_80135A08 || arg0 != D_801359C0.unk10 || D_801359C0.unkF != 0 || D_801359C0.unk18 != 0) {
                    if (D_801359C0.unkF == 0) {
                        duration = 1;
                    } else {
                        D_801359C0.unkF--;
                        duration = 0;
                        if (D_801359C0.unk8 != -1) {
                            comusic_setTrackFadeParams(D_801359C0.unk8, 0.25f, 1.0f);
                        }
                    }
                    D_80135A08 = D_80135A04;
                    D_801359C0.unk10 = arg0;
                    if (D_80135A04 != NULL && D_801359C0.unk8 != -1) {
                        if (arg0 != 0) {
                            if (!comusic_setTrackChannelMask(D_801359C0.unk8, D_80135A04->unk4, duration)) {
                                D_801359C0.unkF = 1;
                            }
                            if (D_80135A04->unkA != -1) {
                                if (!comusic_fadeTrackTempo(D_801359C0.unk8, 60000000 / D_80135A04->unkA * D_801359C0.unk4, duration)) {
                                    D_801359C0.unkF = 1;
                                }
                            }
                        } else {
                            if (!comusic_setTrackChannelMask(D_801359C0.unk8, D_80135A04->unk0, duration)) {
                                D_801359C0.unkF = 1;
                            }
                            if (D_80135A04->unk8 != -1) {
                                if (!comusic_fadeTrackTempo(D_801359C0.unk8, 60000000 / D_80135A04->unk8 * D_801359C0.unk4, duration)) {
                                    D_801359C0.unkF = 1;
                                }
                            }
                        }
                    }
                    D_801359C0.unk18 = D_801359C0.unkF;
                }
                if (D_801359C0.unk14 != 0) {
                    if (D_801359C0.unk13 != 0) {
                        if (D_801359C0.unk8 != -1) {
                            comusic_setTrackVolumeRange(D_801359C0.unk8, D_801359C0.unk0, 1.0f);
                        }
                        for (j = 0; j < 3; j++) {
                            if (D_80135A20[j] != 0) {
                                comusic_setTrackVolumeRange(D_80135A20[j], D_801359C0.unk0, 1.0f);
                            }
                        }
                    } else {
                        if (D_801359C0.unk8 != -1) {
                            comusic_setTrackVolumeRange(D_801359C0.unk8, 0.0f, 1.0f);
                        }
                        for (j = 0; j < 3; j++) {
                            if (D_80135A20[j] != 0) {
                                comusic_setTrackVolumeRange(D_80135A20[j], 0.0f, 1.0f);
                            }
                        }
                    }
                    D_801359C0.unk14 = 0;
                }
            }
        }
    }
}


void comusic_stopTracksWhenSilent(void) {
    s32 i;
    s32 id;

    id = D_801359C0.unk8;
    if (id != -1) {
        comusic_stopTrackWhenSilent(id);
    }
    if (D_80135A40 > 0) {
        for (i = 0; i < 3; i++) {
            if (D_80135A20[i] != 0 && D_80135A3C[i] != 0) {
                comusic_stopTrackWhenSilent(D_80135A20[i]);
                D_80135A20[i] = 0;
                D_80135A3C[i] = 0;
                D_80135A30[i] = 0.0f;
                D_80135A40--;
            }
        }
    }
}

s32 comusic_stopTracks(void) {
    s32 i;
    s32 track;

    if (D_801359C0.unk17 != 0) {
        return 0;
    }
    comusic_setMode(1);
    func_800FDC28(0);
    track = D_801359C0.unk8;
    if (track != -1) {
        comusic_stopTrack(track);
    }
    if (D_80135A40 > 0) {
        for (i = 0; i < 3; i++) {
            if (D_80135A20[i] != 0 && D_80135A3C[i] != 0) {
                comusic_stopTrack(D_80135A20[i]);
                D_80135A20[i] = 0;
                D_80135A3C[i] = 0;
                D_80135A30[i] = 0.0f;
                D_80135A40--;
            }
        }
    }
    D_801359C0.unk41 = 1;
    return 1;
}

void comusic_initTrackState(void) {
    s32 i;
    D_801359C0.unk16 = 1;
    D_801359C0.unk17 = 0;
    D_80135A40 = -1;
    for (i = 0; i < 2; i++) {
        D_801359C0.unk34[i] = 0;
        D_801359C0.unk36[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        D_80135A20[i] = 0;
        D_80135A30[i] = 0.0f;
        D_80135A3C[i] = 0;
    }
    for (i = 0; i < 14; i++) {
        D_80135A10[i] = 0;
    }
    func_800FDC28(0);
}

void comusic_setThemeUpdatesEnabled(s32 arg0) {
    if ((arg0 == 0) && (D_801359C0.unk16 != 0)) {
        comusic_stopTracks();
    }
    D_801359C0.unk16 = arg0;
}

void comusic_setUpdateMode(u32 arg0) {
    D_801359C0.unk17 = arg0;
}

void comusic_initMapTheme(void) {
    s32 map;

    map = map_getCurrent();
    if (D_80135A10[6] != 0) {
        D_80135A10[6] = 0;
    }
    D_80135A08 = NULL;
    D_80135A0C = 0.0f;
    _cothemedll_initMapTheme(&D_801359C0);
    D_801359C0.unk22 = _cothemedll_getMapSong(map);
}

s32 comusic_isTrackActive(s32 arg0) {
    s32 i;

    if (arg0 == D_801359C0.unk8) {
        return 1;
    }
    if (D_80135A40 > 0) {
        for (i = 0; i < 3; i++) {
            if (D_80135A3C[i] != 0 && arg0 == D_80135A20[i]) {
                return 1;
            }
        }
    }
    return 0;
}

void comusic_setFadeDuration(f32 duration) {
    D_801359C0.unk10 = 0xFF;
    D_801359C0.unk4 = 1.0f / duration;
}

void func_800FE844(u32 arg0) {
    D_801359C0.unkE = arg0;
}

void func_800FE850()
{
    flag_setValueTrue(FLAG2_674_UNK);
}

void func_800FE870()
{
    flag_setValueTrue(FLAG2_675_UNK);
}

u8 func_800FE890(void) {
    return D_801359C0.unkE;
}

void comusic_requestThemeStop(void) {
    D_801359C0.unkF = 1;
}

void comusic_requestThemeRefresh(void) {
    D_801359C0.unk18 = 1;
}

void comusic_updateMusicMode(s32 arg0, s32 arg1) {
    _cothemedll_updateMusicMode(&D_801359C0, arg0, arg1);
}

void comusic_updateThemeForTransition(s32 arg0) {
    _cothemedll_updateMapTheme(&D_801359C0, arg0);
}

void comusic_updateVolume(s32 arg0) {
    s32 volume;
    f32 duration;
    s32 temp;
    s32 i;
    s32 j;

    duration = 1.75f;
    volume = D_801359C0.unkA;
    for (i = 0; i < 14; i++) {
        if (D_80135A10[i] != 0) {
            switch (i) {
            case 3:
                if (D_801359C0.unkA * D_801359C0.unk30 < volume) {
                    volume = D_801359C0.unkA * D_801359C0.unk30;
                }
                break;
            default:
                if (D_801242DC[i] < volume) {
                    volume = D_801242DC[i];
                }
                break;
            }
            if (D_80124314[i].unk0 < duration) {
                duration = D_80124314[i].unk0;
            }
            if (D_80135A0C < D_80124314[i].unk4) {
                D_80135A0C = D_80124314[i].unk4;
            }
        }
    }
    if (D_801359C0.unk24 < volume) {
        duration = D_80135A0C;
    }
    if (volume != D_801359C0.unk24 || D_80123E60 != 0) {
        if (D_801359C0.unk8 != -1) {
            if (!comusic_isTrackQueued(D_801359C0.unk8)) {
                comusic_startTrackAtDefaultVolume(D_801359C0.unk8, music_getDefaultVolume(D_801359C0.unk8));
            }
            temp = comusic_calcFadeStepFromCurrent(D_801359C0.unk8, -1, volume, (arg0 != 0) ? 0.0f : duration);
            if (temp != 0) {
                comusic_fadeTrackWithRequest(D_801359C0.unk8, volume, temp, 0);
            }
        }
        D_80123E60 = 0;
    }
    if (volume != D_801359C0.unk24 || D_801359C0.unk15 != 0 || D_80123E60 != 0) {
        if (D_80135A40 > 0) {
            for (j = 0; j < 3; j++) {
                if (D_80135A20[j] != 0 && D_80135A3C[j] != 0 && comusic_isTrackQueued(D_80135A20[j])) {
                    duration = (arg0 != 0) ? 0.0f : ((duration < D_80135A30[j]) ? duration : D_80135A30[j]);
                    temp = comusic_calcFadeStepFromCurrent(D_80135A20[j], -1, volume, duration);
                    if (temp != 0) {
                        comusic_fadeTrackWithRequest(D_80135A20[j], volume, temp, 0);
                    }
                }
            }
        } else {
            D_80135A0C = 0.0f;
        }
        D_801359C0.unk15 = 0;
    }
    D_801359C0.unk24 = volume;
}

void comusic_setThemeVolumeScale(f32 arg0) {
    D_801359C0.unk30 = arg0;
}

s32 comusic_getModeForTrack(s32 arg0) {
    if (arg0 == 0) {
        return (D_8012762C == 0xD) ? 7 : 0;
    }
    return arg0;
}

void comusic_addSoundCategory(u32 arg0) {
    s32 index;

    index = comusic_getModeForTrack(arg0);
    D_80135A10[index]++;
    if (index == 3) {
        D_801359C0.unk30 = 1.0f;
    }
    D_80123E60 = 1;
}

void func_800FECB8(u32 arg0) {
    s32 i;

    D_80135A10[comusic_getModeForTrack(arg0)]--;
    for (i = 0; i < 14; i++) {
    }
    D_80123E60 = 1;
}

void comusic_addTrackCategory(s32 arg0, s32 arg1) {
    s32 index;

    switch (arg0) {
    case 0x1:
        return;
    case 0x2:
        index = 12;
        break;
    case 0x5:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0x12:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x1B:
    case 0x2E:
    case 0x31:
    case 0x3A:
    case 0x44:
    case 0x53:
    case 0x60:
    case 0x77:
    case 0x83:
        index = 13;
        break;
    case 0x2B:
    case 0x68:
        index = 13;
        break;
    default:
        return;
    }
    D_80135A10[index] += arg1;
    D_80123E60 = 1;
}

void comusic_addStartedTrackCategory(s32 arg0)
{
    comusic_addTrackCategory(arg0,1);
}

void func_800FED90(arg0)
    s32 arg0;
{
    s32 i;

    comusic_addTrackCategory(arg0, -1);
    for (i = 2; i < 14; i++) {
    }
}

void comusic_updateSfxSource(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    if (arg1 == D_801359C0.unk36[arg0] && arg1 != 0) {
        sfxsource_setCurrentMap(D_801359C0.unk34[arg0], map_getCurrent());
        sfxsource_setVolume(D_801359C0.unk34[arg0], D_80123E64[arg1 - 1].unk2 * arg2);
    } else {
        if (D_801359C0.unk34[arg0] != 0) {
            if (arg3 != 0.0f) {
                sfxsource_setEnvelope(D_801359C0.unk34[arg0], 0.0f, 0.0f, arg3);
            } else {
                sfxsource_freeSfxsourceByIndex(D_801359C0.unk34[arg0]);
            }
            D_801359C0.unk34[arg0] = 0;
        }
        if (arg1 != 0) {
            D_801359C0.unk34[arg0] = sfxsource_new();
            sfxSource_setunk43_7ByIndex(D_801359C0.unk34[arg0], 3);
            sfxsource_setSfxId(D_801359C0.unk34[arg0], D_80123E64[arg1 - 1].unk0);
            sfxsource_setVolume(D_801359C0.unk34[arg0], D_80123E64[arg1 - 1].unk2 * arg2);
            sfxsource_setPitch(D_801359C0.unk34[arg0], D_80123E64[arg1 - 1].unk4);
            sfxsource_setMapLifetime(D_801359C0.unk34[arg0], 0xFF);
            sfxsource_setPositional(D_801359C0.unk34[arg0], 0);
            func_800C33DC(D_801359C0.unk34[arg0], 0);
            sfxsource_play(D_801359C0.unk34[arg0]);
        }
        D_801359C0.unk36[arg0] = arg1;
    }
}

void comusic_getTrackSettings(void *arg0, s32 index, u32 *arg2, u32 *arg3, s16 *arg4) {
    if (arg2 != NULL) {
        *arg3 = D_80123E84[index].unk4;
        *arg4 = D_80123E84[index].unkA;
    } else {
        *arg3 = D_80123E84[index].unk0;
        *arg4 = D_80123E84[index].unk8;
    }
}

void func_800FF000(s32 arg0) {
    D_801359C0.unk13 = arg0;
    D_801359C0.unk0 = 0.2f;
}

void func_800FF01C(f32 arg0) {
    D_801359C0.unk13 = 1;
    D_801359C0.unk14 = 1;
    D_801359C0.unk0 = arg0;
}

void comusic_unloadMapSong(s32 arg0) {
    _cothemedll_unloadMapSong(&D_801359C0, arg0);
}

// Moves a distance with acceleration arg2, deceleration arg3 and speed limit arg4 for arg5 seconds. Returns the distance covered.
f32 comusic_stepTowardsDistance(f32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 v0;
    f32 v1;
    f32 d1;
    f32 d2;
    f32 d3;
    f32 d4;
    f32 t1;
    f32 t2;
    f32 t3;
    f32 t4;
    f32 peak;
    f32 accel;
    f32 stop;
    s32 direction;
    s32 pad;
    f32 sign;

    direction = (arg0 < 0.0f) ? -1 : 1;
    sign = direction;
    arg0 *= sign;
    v0 = *arg1 * sign;
    if (v0 < 0.0f) {
        accel = (-arg3 < arg2) ? arg2 : -arg3;
        t1 = 0.0f - v0 / accel;
        if (arg5 < t1) {
            t1 = arg5;
        }
        v1 = accel * t1 + v0;
        d1 = (v0 + v1) * t1 * 0.5f;
    } else {
        t1 = 0;
        v1 = v0;
        d1 = 0;
    }
    arg5 -= t1;
    arg0 -= d1;
    v0 = v1;
    peak = (v0 * v0 * 0.5f + arg3 * arg0) / (arg3 - arg2);
    if (peak > 0.0f) {
        v1 = sqrtf(v0 * v0 + 2 * arg2 * peak);
        if (arg4 <= v1) {
            v1 = arg4;
        }
        t2 = (v1 - v0) / arg2;
        if (arg5 < t2) {
            t2 = arg5;
        }
        v1 = arg2 * t2 + v0;
        d2 = (v0 + v1) * 0.5f * t2;
    } else {
        v1 = v0;
        t2 = 0.0f;
        d2 = 0.0f;
    }
    if (v1 == 0.0f) {
        *arg1 = 0.0f;
        return sign * d1;
    }
    arg5 -= t2;
    arg0 -= d2;
    v0 = v1;
    if (arg5 > 0.0f) {
        stop = (0.0f - v1 * v1) / (2 * arg3);
        if (stop < arg0) {
            t3 = (arg0 - stop) / v1;
            if (arg5 < t3) {
                t3 = arg5;
            }
            d3 = t3 * v1;
        } else {
            d3 = 0.0f;
            t3 = 0.0f;
        }
    } else {
        d3 = 0.0f;
        t3 = 0.0f;
    }
    arg5 -= t3;
    arg0 -= d3;
    if (arg5 > 0.0f) {
        t4 = arg5;
        v1 = arg3 * arg5 + v0;
        if (v1 < 0.0f) {
            v1 = 0.0f;
            t4 = -v0 / arg3;
        }
        d4 = (v0 + v1) * 0.5f * t4;
    } else {
        d4 = 0.0f;
    }
    arg0 -= d4;
    *arg1 = sign * v1;
    return (d1 + d2 + d3 + d4) * sign;
}
