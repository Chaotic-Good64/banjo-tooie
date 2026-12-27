#ifndef __CORE2_1E9A960_H__
#define __CORE2_1E9A960_H__

#include "common.h"
#include "core2/1ED68A0.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1E99980.h"
#include "core2/1EB2840.h"
#include "ba/playerstate.h"

#include "core2/1EB5C70.h"
#include "core2/1EB5980.h"
#include "pl/su.h"

typedef void (*unkFunc800C3CE8)(u8, s32);

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    s16 unk18;
    s8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    s32 unk20;
    s32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
    f32 unk50;
    f32 unk54;
    s16 unk58;
    s16 unk5A;
    s16 unk5C;
    s16 unk5E;
    u8 unk60;
    u8 unk61;
    u8 unk62;
    u8 unk63;
    unkFunc800C3CE8 unk64;
    s32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
    u8 unk78;
    u8 unk79;
    u32 unk7A_13 : 3;
    u32 unk7A_10 : 3;
    u32 unk7A_6 : 4;
    u32 unk7B_5 : 1;
    u32 unk7B_4 : 1;
    u32 unk7B_3 : 1;
    u32 unk7B_2 : 1;
    u32 unk7B_1 : 1;
    u32 unk7B_0 : 1;
    u16 unk7C;
} unkStruct800C39D0;

typedef struct {
    s32 unk0;
    s32 unk4;
} unkStructD_80128B08;

typedef struct {
    f32 unk0;
    s16 unk4;
    s16 unk6;
} unkStructD_8012A990;

void sfxsource_getListenerPosition(f32*, void*);
s32 func_800C1104(unkStruct800C39D0*);
void func_800C11F8(unkStruct800C39D0*, s32);
void sfxsource_setState(unkStruct800C39D0*, s32);
s32 sfxsource_getEncodedFxMix(s32, s32, s32, s32);
void sfxsource_setFlags(unkStruct800C39D0*, s32);
void sfxsource_clearFlags(unkStruct800C39D0*, s32);
s32 sfxsource_hasFlags(unkStruct800C39D0*, s32);
s32 sfxsource_hasNoFlags(unkStruct800C39D0*, s32);
unkStruct800C39D0* sfxsource_getByIndex(u8);
unkStructD_80128B08* sfxsource_getChannelConfig(s32);
s32 sfxsource_getMidiSoundId(s32);
u8 sfxsource_allocSlot(void);
void sfxsource_freeChannel(s32);
s32 sfxsource_allocChannel(void);
void sfxsource_free(u8);
void sfxsource_startOnChannel(unkStruct800C39D0*, s32);
void sfxsource_stopChannelSound(unkStruct800C39D0*);
void sfxsource_setChannelFxMix(s32, s32, s32, s32, s32);
void sfxsource_setChannelPan(s32, s32);
void sfxsource_setChannelPitch(s32, f32);
void sfxsource_setChannelVolume(s32, s32, s32);
s32 sfxsource_calcDistanceVolume(unkStruct800C39D0*, s32);
void sfxsource_updatePan(unkStruct800C39D0*);
s32 sfxsource_updateDistanceVolume(unkStruct800C39D0*, s32);
s32 sfxsource_updateChannel(u8);
void sfxsource_update(u8);
s32 sfxsource_isFinished(u8);
void sfxsource_updateAll(void);
void gcsfx_playOneShot(s32, f32, s32, s32, s32);
void sfxsource_initAll(void);
void sfxsource_freeAllAndWait(void);
void func_800C2A5C(s32 arg0, s32 arg1);
void music_stopAllAndUnload();
void sfxsource_stopAllAudio();
void sfxsource_freeFinishedSounds(void);
void sfxsource_ageMapLifetimes(void);
void sfxsource_initSlot(u8 id);
u8 sfxsource_new(void);
void sfxsource_reset(u8);
s32 sfxsource_freeSfxsourceByIndex(u8 id);
void sfxsource_setSfxId(u8 id, s32);
void sfxsource_setVolume(u8 id, s32);
void sfxsource_setDistanceVolume(u8, s32, f32*, f32, f32);
void sfxsource_setVolumeFlutter(u8, s32, s32, f32);
void sfxsource_setPitch(u8 id, f32);
void sfxsource_wanderPitch(u8, f32, f32, f32);
void sfxsource_setFxMix(u8 id, s32);
void sfxSource_setunk43_7ByIndex(u8 id, s32);
void sfxsource_setPan(u8 id, s32);
void func_800C33DC(u8 id, s32);
void sfxsource_setDistanceMode(u8 id, s32);
void sfxsource_set_fade_distances(u8, f32, f32);
void sfxsource_setPosition(u8, f32[3]);
void sfxsource_setPositional(u8 id, s32);
void sfxsource_setMapLifetime(u8 id, s32);
void sfxsource_setPitchSlide(u8 id, f32, f32, f32);
void func_800C3798(u8 id, f32, f32);
// sfxsource_setPitchFlutter
// sfxsource_setTimedPitchRamp
// sfxsource_getSfxId
s16 sfxsource_getVolume(u8);
f32 sfxsource_getPitch(u8);
s32 sfxsource_getState(u8 id);
s32 sfxsource_isAudible(unkStruct800C39D0*);
void sfxsource_setEnvelope(u8, f32, f32, f32);
void sfxsource_play(u8 id);
void sfxsource_stop(u8 id);
int sfxsource_isPlaying(u8);
s32 gcsfx_isSfxPlaying(s32);
void gcsfx_play(s32);
void gcsfx_playPacked(u32);
void gcsfx_playWithPitch(s32, f32, s32);
void sfxsource_playOneShot(s32, f32, s32);
void sfxsource_playAtPositionWithFilter(s32, f32, s32, f32*, f32, f32, s32);
void sfxsource_playAtPosition(s32, f32, s32, f32*, f32, f32);
void sfxsource_playPackedAtPosition(u32, f32*, u32);
void sfxsource_playFilteredAtPosition(s32, f32, s32, f32*, f32, f32);
void sfxsource_playAtPositionUnfiltered(s32, f32, u32, f32*, f32, f32);
void func_800C427C();
s32 sfxsource_isSoundChannelFree(s32);
void sfxsource_setVolumeFactors(f32, f32);
u8 sfxsource_playSoundList(u8, f32*, s16*);
void func_800C4AF0(f32 *, void*);
void sfxsource_setSoundListPitch(f32);
void sfxsource_setSoundListVolume(s32);
void sfxsource_setSoundId(s32);
s32 gcbound_getAmbientTrack(s32);
s32 func_800CBC00(s32);
s32 gcbound_findNextRoutePoint(unkStruct800C39D0*, s32*, s32*, s32, s32);
void coords_setTargetRotation(Vec3f*);
void ml_rotateOffsetYawPitchRoll(Vec3f*, Vec3f*, f32, f32, f32);
s32 camera_getActivePlayerFogIndex(void);
s32 character_getCount(void);
s32 character_getMovementMode(s32);
#ifndef MERGE_OWN_func_8010FFA8
s32 func_8010FFA8(s32);
#endif
s32 camera_getFogIndex(s32);

#endif // __CORE2_1E9A960_H__