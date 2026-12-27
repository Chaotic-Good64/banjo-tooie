#include "core2/1EA0AA0.h"

typedef struct {
    u8 unk0;
    s8 unk1;
} D_8012760C_unk;
extern u8 D_8011A904;
extern s16 D_8011A910[];
extern D_8012760C_unk D_8012760C;
extern s8 D_8012AAF0;

typedef struct {
    u8 pad0[6];
    u16 unk6_7 : 9;
    u16 unk6_0 : 7;
} Struct_800C71B0_4;

typedef struct {
    s32 unk0;
    Struct_800C71B0_4 *unk4;
} Struct_800C71B0;

f32 badrone_mapVolume(s32 arg0, f32 arg1) {
    f32 ret;

    if (((Struct_800C71B0 *)arg0)->unk4->unk6_7 == 0x32) {
        ret = arg1;
    } else {
        ret = ml_map_f(((Struct_800C71B0 *)arg0)->unk4->unk6_7, 50.0f, 100.0f, 0.0f, 1.0f);
    }
    return ret;
}

void badrone_setVolume(s32 arg0)
{
    func_800FF01C(badrone_mapVolume(arg0, 0.2f));
}

void badrone_setFxMix(s32 arg0)
{
    sfxsource_setVolumeFactors(badrone_mapVolume(arg0, 0.51f), 1.0f);
}

void badrone_setMusicVolume(s32 arg0) 
{
    comusic_setGlobalVolume(1, badrone_mapVolume(arg0, 0.2f));
}
void func_800C72C0(s32* arg0)
{
    if (D_8011A904 != 0)
    {
        D_8011A904 = 0;
        arg0[1] = 0;
    }
}

void func_800C72E4(s32 arg0) 
{
}
void func_800C72EC(s32* arg0)
{
    if (D_8011A904 != 0) {
        D_8011A904 = 0;
        arg0[1] = 0;
    }
}

void func_800C7310(s32 arg0) 
{
    _gcgoto_entrypoint_8(0, 0);
}

s32 gccubesearch_hasCube(s32 arg0)
{
    f32 sp1C[3];

    if (_gccubesearch_getPositionFromActorId(arg0, sp1C) != 0)
    {
        return 1;
    }
    return 0;
}

void gccubesearch_setFrameDivisor(s32 arg0, s32 arg1, s32* arg2)
{
    if ((gccubesearch_hasCube(arg0) != 0) && (*arg2 == 0))
    {
        *arg2 = arg1;
    }
}
typedef struct Struct_800C7494 {
    s16 unk0;
    s16 unk2;
    s32 unk4;
    void (*unk8)(struct Struct_800C7494 *);
    void (*unkC)(struct Struct_800C7494 *);
    s32 unk10;
} Struct_800C7494;
extern Struct_800C7494 D_8011A8A0[5];
void func_800FF000(s32);

void gccubesearch_init(void) {
    Struct_800C7494 *i_ptr;
    s32 frame_divisor;

    i_ptr = D_8011A8A0;
    func_800FF000(0);
    comusic_setGlobalVolume(0, 0.0f);
    for (; i_ptr != &D_8011A8A0[5]; i_ptr++) {
        i_ptr->unk4 = _gccubesearch_findByActorIdNearPosition(i_ptr->unk0, 0);
        if (i_ptr->unk4 != 0 && i_ptr->unk8 != NULL) {
            i_ptr->unk8(i_ptr);
        }
    }

    frame_divisor = 0;
    gccubesearch_setFrameDivisor(0x7B, 1, &frame_divisor);
    gccubesearch_setFrameDivisor(0x7C, 2, &frame_divisor);
    gccubesearch_setFrameDivisor(0x7D, 3, &frame_divisor);
    gccubesearch_setFrameDivisor(0x7E, 4, &frame_divisor);
    gccubesearch_setFrameDivisor(0x7F, 5, &frame_divisor);
    frame_divisor = (frame_divisor == 0) ? 2 : frame_divisor;
    video_setFrameInterval(frame_divisor);
}


void gccubesearch_update(void) {
    Struct_800C7494 *i_ptr;

    if ((u8) D_8012AAF0 != 0) {
        for (i_ptr = D_8011A8A0; i_ptr != &D_8011A8A0[5]; i_ptr++) {
            if (i_ptr->unk4 != 0 && i_ptr->unkC != NULL) {
                i_ptr->unkC(i_ptr);
            }
        }
    }
}

void gccubesearch_cleanup(void) {
    Struct_800C7494 *p;

    for (p = D_8011A8A0; p != &D_8011A8A0[5]; p++) {
        if ((p->unk4 != 0) && (p->unk10 != 0)) {
            ((void (*)(Struct_800C7494 *))p->unk10)(p);
        }
    }
    sfxsource_setVolumeFactors(0.0f, 1.0f);
}

void gccubesearch_setEnabled(s32 arg0, s32 arg1)
{
    if (arg1 == 2)
    {
        D_8012AAF0 = 1;
        return;
    }
    D_8012AAF0 = 0;
}

s32 comusic_getTrackForMode(s32 arg0)
{
    return D_8011A910[arg0];
}

u8 func_800C75B4(void) {
    return D_8012760C.unk0;
}

void badrone_enter(void)
{
    comusic_setMode(1);
    comusic_stopInactiveTrackSlots();
}

void comusic_resetMode(void)
{
    D_8012760C.unk0 = 0;
    D_8012760C.unk1 = 0;
    comusic_setMode(1);
}

void comusic_setTrackChannelMask(s32, s32, f32);
void comusic_setTrackMode(s32, s32);

void comusic_updateTrackMode(s32 arg0, s32 arg1) {
    if (arg1) {
        if (comusic_isTrackQueued(arg0)) {
            if (arg1 == 1) {
                comusic_setTrackChannelMask(arg0, 0, 1.5f);
            } else {
                comusic_setTrackChannelMask(arg0, -1, 1.5f);
            }
            comusic_fadeTrack(arg0, arg1, 1000);
        } else {
            soundEffect_play(arg0);
            comusic_setTrackMode(arg0, 1);
        }
    } else {
        comusic_fadeTrack(arg0, arg1, 1000);
        comusic_stopTrackWhenSilent(arg0);
        comusic_setTrackMode(arg0, 0);
    }
}

extern s8 D_8012760D;

void comusic_fadeTrackIn(void)
{
  s8 var_v1;
  var_v1 = D_8012760C.unk1;
  if (((var_v1 == 0) && (D_8012760C.unk0 != 0)) && (D_8012760C.unk0 != 1))
  {
    comusic_updateTrackMode(comusic_getTrackForMode((s32) D_8012760C.unk0), 1);
    func_800FECB8(0xAU);
    var_v1 = D_8012760D;
  }
  if (D_8012760C.unk0 && D_8012760C.unk0)
  {
  }
  D_8012760C.unk1 = var_v1 + 1;
}

void comusic_fadeTrackOut(void) {
    s32 state = D_8012760C.unk1;

    /* The comma expressions preserve IDO's comparison scheduling. */
    if (((state | (0, 0)) == 1) && D_8012760C.unk0 != 0 &&
        (D_8012760C.unk0 != (0, 1))) {
        comusic_updateTrackMode(comusic_getTrackForMode(D_8012760C.unk0), -1);
        comusic_addSoundCategory(10);
    }
    D_8012760C.unk1--;
    if (D_8012760C.unk1 < 0) {
        D_8012760C.unk1 = 0;
    }
}

void comusic_setMode(s32 arg0) {
    switch (D_8012760C.unk0) {
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
        comusic_updateTrackMode(comusic_getTrackForMode(D_8012760C.unk0), 0);
        break;
    case 1:
    default:
        if (D_8012760C.unk1 == 0) {
            comusic_addSoundCategory(10);
        }
        break;
    }
    D_8012760C.unk0 = arg0;
    if (D_8012760C.unk1 == 0) {
        switch (D_8012760C.unk0) {
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
        case 8:
            comusic_updateTrackMode(comusic_getTrackForMode(D_8012760C.unk0), -1);
            break;
        case 1:
        default:
            func_800FECB8(10);
            break;
        }
    }
}

void comusic_updateModeFade(u32 arg0)
{
    if (arg0 != 0) {
        comusic_fadeTrackIn();
        return;
    }
    comusic_fadeTrackOut();
}

void comusic_updateQueuedTrack(void) 
{
    s32 sp1C;
    s32 temp_v0;

    if ((D_8012760C.unk1 == 0) && ((s32)D_8012760C.unk0 >= 2) && (main_getFrameCountBits(3) != 0))
    {
        temp_v0 = comusic_getTrackForMode(D_8012760C.unk0);
        sp1C = temp_v0;
        if (comusic_isTrackQueued(temp_v0) == 0)
        {
            comusic_updateTrackMode(sp1C, -1);
        }
    }
}
