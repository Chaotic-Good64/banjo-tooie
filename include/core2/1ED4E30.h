#ifndef __CORE2_1ED4E30_H__
#define __CORE2_1ED4E30_H__

#include "common.h"
#include "freelist.h"
#include "core1/1E2E730.h"
#include "core2/1ED68A0.h"

// One of the six music players (0x50 bytes each, D_801357D0)
typedef struct {
    f32 unk0;  // delay before the volume starts to change
    f32 unk4;  // time since the song started, at most 600
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
    s32 unk20; // volume
    s32 unk24; // volume to change to
    s16 unk28; // song, -1: none
    s16 unk2A; // volume change per frame
    u32 unk2C; // channel mask
    u8 unk30_hi : 4;
    u8 unk30_lo : 4;
    u8 unk31; // stop when silent
    u8 unk32;
    u8 unk33;
    u8 unk34; // muted
    FreeList *unk38; // Struct_800FBEC8, the requested volumes
    s32 unk3C[5];
} unkStruct800FB540;


unkStruct800FB540* comusic_findTrackSlot(s32);
void comusic_resetVolumeRequests(unkStruct800FB540*, s32, s32);
void comusic_resetTrackSlot(unkStruct800FB540*, s32);
void comusic_free(void);
void comusic_update();
void comusic_playPauseMenuTrack(u32);
void comusic_stopPauseMenuTrack(void);
void comusic_fadeInactiveTracksWithMode(u32, u32, u32);
void comusic_startTrack(s32, s32, s32, s32);
void comusic_restartTrack(s32, s32);
void soundEffect_play(s32);
void func_800FC6B0(s32);
void comusic_stopTrack(s32);
void comusic_stopAllTracks();
void comusic_stopInactiveTrackSlots();
void comusic_setGlobalVolume(s32, f32);
void comusic_stopTrackWhenSilent(s32);
void comusic_fadeTrack(s32, s32, s32);
s32 comusic_isTrackQueued(s32);
void comusic_defragRequestLists(void);

#endif // __CORE2_1ED4E30_H__
