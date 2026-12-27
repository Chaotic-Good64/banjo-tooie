#include "common.h"
#include "gameflags.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Struct_80800730;

typedef struct {
    s16 map;
    s16 theme;
    s16 flag;
} Struct_cothemedll_D34;

extern Struct_cothemedll_D34 D_80800D34_cothemedll[];
extern Struct_80800730 D_80800730_cothemedll[];
s32 func_80800000_cothemedll(map)
s32 map;
{
    s32 i; s32 value = map;

    for (i = 0; D_80800D34_cothemedll[i].map != 0; i++) {
        if (value == D_80800D34_cothemedll[i].map && flag_getValue(D_80800D34_cothemedll[i].flag)) {
            value = D_80800D34_cothemedll[i].theme;
        }
    }
    for (i = 0; D_80800730_cothemedll[i].unk0 != 0; i++) {
        if (value == D_80800730_cothemedll[i].unk0) {
            return i;
        }
    }
    return 0;
}


typedef struct { s16 h[3]; } Struct_80800732;
extern Struct_80800732 D_80800732_cothemedll[];
s32 func_800FE890(void);
s32 func_80800000_cothemedll();
void music_loadSong(s32, s32);
void cothemedll_loadMapSong(s32 arg0) {
    s32 temp_t7;

    if (func_800FE890() == 0) {
        temp_t7 = (s16)D_80800732_cothemedll[func_80800000_cothemedll(arg0)].h[0] >> 2;
        if (temp_t7 != -1) {
            music_loadSong(temp_t7, 1);
        }
    }
}

typedef struct { s16 h[3]; } Struct_80800734;
extern Struct_80800734 D_80800734_cothemedll[];
s16 cothemedll_getMapSong(void) {
    return D_80800734_cothemedll[func_80800000_cothemedll()].h[0];
}

void music_unloadSongIfUnused(s32);
void comusic_updateSfxSource(s32, s32, f32, f32);

void cothemedll_unloadMapSong(u8 *arg0, s32 arg1) {
    s32 i;

    if (!func_800FE890()) {
        i = D_80800732_cothemedll[func_80800000_cothemedll(arg1)].h[0] >> 2;
        if (i != -1) {
            if (comusic_isTrackQueued(i)) {
                comusic_stopTrack(i);
            }
            music_unloadSongIfUnused(i);
        }
    }
    if (!flag_getAndSetValue(FLAG2_674_UNK, 0)) {
        func_800FDC28(0);
    }
    if (!flag_getAndSetValue(FLAG2_675_UNK, 0)) {
        for (i = 0; i < 2; i++) {
            comusic_updateSfxSource(i, 0, 1.0f, 0.0f);
        }
    }
    arg0[0x41] = 1;
}



typedef struct {
    s16 map;
    s16 value;
} Struct_80800CB4;

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[0x2];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0x5];
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[0x2];
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x11];
    u8 unk41;
} Struct_cothemedll_3;

extern Struct_80800730 D_80800730_cothemedll[];
extern Struct_80800CB4 D_80800CB4_cothemedll[];

void cothemedll_initMapTheme(Struct_cothemedll_3 *arg0) {
    s32 map;
    s32 index;
    s32 i;

    map = map_getCurrent();
    index = func_80800000_cothemedll(map);
    arg0->unk41 = 0;
    arg0->unk28 = -1;
    arg0->unk2C = -1;
    arg0->unk10 = 0xFF;
    arg0->unk11 = 0xFF;
    if (func_800FE890() == 2) {
        return;
    }
    arg0->unk1C = 0;
    arg0->unk22 = 0;
    arg0->unk20 = 0;
    arg0->unk12 = 0;
    arg0->unk13 = 0;
    arg0->unk14 = 1;
    arg0->unk15 = 1;
    arg0->unk4 = 1.0f;
    if (arg0->unk16 == 0) {
        return;
    }
    arg0->unkC = (u16)D_80800730_cothemedll[index].unk2 & 3;
    arg0->unk8 = D_80800730_cothemedll[index].unk2 >> 2;
    if (arg0->unk8 != -1) {
        arg0->unkA = music_getDefaultVolume(arg0->unk8);
    } else {
        arg0->unkA = 20000;
    }
    arg0->unk24 = 0;
    for (i = 0; D_80800CB4_cothemedll[i].map != -1; i++) {
        if (map == D_80800CB4_cothemedll[i].map) {
            arg0->unk20 = D_80800CB4_cothemedll[i].value;
        }
    }
}


void func_80800388_cothemedll(s32 arg0) {
    s32 temp_v0;

    temp_v0 = map_getCurrent();
    switch (temp_v0) {                              /* switch 1; irregular */
    case 0xB8:                                      /* switch 1 */
    case 0xBB:                                      /* switch 1 */
    case 0xC6:                                      /* switch 1 */
    case 0xC8:                                      /* switch 1 */
    case 0xC9:                                      /* switch 1 */
        switch (arg0) {                             /* switch 2 */
        case 0xB8:                                  /* switch 2 */
        case 0xBB:                                  /* switch 2 */
        case 0xC6:                                  /* switch 2 */
        case 0xC8:                                  /* switch 2 */
        case 0xC9:                                  /* switch 2 */
            func_800FE870();
            return;
        default:                                    /* switch 2 */
            return;
        }
        break;
    case 0x127:                                     /* switch 1 */
    case 0x12D:                                     /* switch 1 */
    case 0x12E:                                     /* switch 1 */
    case 0x12F:                                     /* switch 1 */
    case 0x130:                                     /* switch 1 */
        switch (arg0) {                             /* switch 3 */
        case 0x127:                                 /* switch 3 */
        case 0x12D:                                 /* switch 3 */
        case 0x12E:                                 /* switch 3 */
        case 0x12F:                                 /* switch 3 */
        case 0x130:                                 /* switch 3 */
            func_800FE870();
            break;
        }
        break;
    }
}

void cothemedll_updateMapTheme(u8 *arg0, s32 arg1)
{
  s16 new_var;
  *((s8 *) (((s8 *) arg0) + 0x12)) = 1;
 dummy_label_33177: ;
  if (flag_getValue(FLAG2_674_UNK) == 0)
  {
    func_800FDC28(0);
  }
  func_80800388_cothemedll(arg1);
  if (func_800FE890() == 0)
  {
    new_var = D_80800732_cothemedll[func_80800000_cothemedll(arg1)].h[0];
    if (((((s16) new_var) >> 2) != (*((s16 *) (((s8 *) arg0) + 8)))) || ((*((u8 *) (((s8 *) arg0) + 0x41))) != 0))
    {
      comusic_fadeUnmanagedTracks(0, 0x7D0);
      comusic_stopTracksWhenSilent();
    }
    else
    {
      *((s8 *) (((s8 *) arg0) + 0xE)) = 1;
    }
  }
  *((u8 *) (((s8 *) arg0) + 0x41)) = 1U;
}


typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0x2];
    s16 unkC;
    u8 unkE;
} Struct_co_themedll_arg0;

void cothemedll_stopThemeMusic(Struct_co_themedll_arg0 *arg0, s32 arg1) {
    s16 temp_a0;

    if (arg1 != 0) {
        comusic_stopUnmanagedTracks();
    }
    temp_a0 = arg0->unk8;
    if ((temp_a0 != -1) && (comusic_isTrackQueued(temp_a0) == 0)) {
        comusic_requestThemeStop();
    }
}


void cothemedll_updateMusicMode(Struct_co_themedll_arg0 *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 1) {
        comusic_fadeInactiveTracksWithMode(-1, 0xFA0, 4, arg2);
        func_800FECB8(2);
    }
    switch (arg2) {                                 /* irregular */
    case 1:
        comusic_fadeInactiveTracksWithMode(0, 0xFA0, 4, arg2);
        comusic_addSoundCategory(2);
        return;
    case 0:
    case 2:
        if (arg0->unkE == 0) {
            if (arg0->unkC & 1) {
                cothemedll_stopThemeMusic(arg0, 0);
                return;
            }
            cothemedll_stopThemeMusic(arg0, 1);
            return;
        }
        arg0->unkE = 0U;
        return;
    }
}
