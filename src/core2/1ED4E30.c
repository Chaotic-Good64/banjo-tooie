#include "core2/1ED4E30.h"
#include "core2/1EB3750.h"


extern s16 D_80123DE0[];
extern u8 D_80123E40;
void musicSlot_stopAll(void);
void music_unloadUnusedSongs(void);

void comusic_fadeTrackWithRequest(s32, s32, s32, s32);
s32 comusic_isTrackActive(s16);

extern unkStruct800FB540 D_801357D0[];
extern unkStruct800FB540 D_80135960;
extern u8 D_801359B0;
extern u8 D_801359B1;
s32 musicTrack_getSong(u8);
s32 musicTrack_getState(u8);
s32 musicTrack_hasPendingSong(s32);
s32 audio_setTrackMask(s32, s32, f32);
s32 music_fadeTempoTo(s32, s32, s32);
s32 comusic_fadeTrackTempo(s32, s32, s32);
extern f32 D_801359B4;
extern f32 D_801359B8;
void musicTrack_setPlayerVolume(u8, f32, f32);
void audio_resetChannelStates(void);
s32 musicTrack_isIdle(s32);
void musicTrack_update(void);
s32 musicTrack_getActiveChannelMask(u8);
u32 musicTrack_getChannelMask(u8);
void music_updateTempoFade(s32);
s32 activePlayer_getCount(void);
s32 camera_getActivePlayerFogIndex(void);
f32 ml_min_f(f32, f32);
f32 time_getDelta(void);
void comusic_updateMapTheme(s32);
void comusic_initTrackState(void);
void comusic_stopTrackSlot(unkStruct800FB540 *);
void comusic_setTrackFade(s32, s32, s32, f32, void *);
void musicTrack_setTempo(s32, s32);
void comusic_startTrack(s32, s32, s32, s32);
void func_800FCB54(s32, s32, s32, f32);

typedef struct {
    s32 volume_1;
    s32 volume_2;
} Struct_800FBEC8;

//Set Jukebox song unlock
void comusic_startTrackCallback(unkStruct800FB540* arg0) {
    s16* var_v1;
    s32 var_v0;

    if (arg0->unk33 == 0) {
        comusic_addStartedTrackCategory(arg0->unk28, arg0);
        arg0->unk33 = 1U;
        var_v1 = &D_80123DE0;
        for (var_v0 = 0;var_v0 != 0x30;var_v0++)
        {
        if (arg0->unk28 == D_80123DE0[var_v0]) 
        {
            flag_setValueTrue(var_v0 + 0x53E);
            return;
        }
        var_v1 ++;
        }
    }
}

void comusic_stopTrackCallback(unkStruct800FB540* arg0) {
    if (arg0->unk33 != 0) {
        func_800FED90(arg0->unk28, arg0);
        arg0->unk33 = 0U;
    }
}

// The player that has this song, or else the first free one
unkStruct800FB540 *comusic_findTrackSlot(s32 song) {
    unkStruct800FB540 *player;
    unkStruct800FB540 *firstFree = NULL;

    for (player = D_801357D0; player < &D_801357D0[6]; player++) {
        if (song == player->unk28) {
            return player;
        }
        if (firstFree == NULL && player->unk28 < 0) {
            firstFree = player;
        }
    }
    return firstFree;
}

void comusic_resetVolumeRequests(unkStruct800FB540 *player, s32 volume, s32 arg2) {
    s32 index;
    s32 i;
    Struct_800FBEC8 *request;

    freelist_clear(player->unk38);
    for (i = 0; i < 5; i++) {
        player->unk3C[i] = 0;
    }
    request = (Struct_800FBEC8 *) freelist_next(&player->unk38, &index);
    request->volume_1 = volume;
    request->volume_2 = arg2;
}

void comusic_resetVolumeRequestLevel(unkStruct800FB540* arg0, s32 arg1) {
    comusic_resetVolumeRequests(arg0, arg1, arg1);
}

void comusic_resetTrackSlot(unkStruct800FB540 *player, s32 arg1) {
    player->unk0 = 0.0f;
    player->unk4 = 0.0f;
    player->unk8 = D_801359B4;
    player->unkC = D_801359B8;
    player->unk18 = D_801359B4;
    player->unk1C = D_801359B8;
    player->unk20 = 0;
    player->unk24 = 0;
    player->unk28 = -1;
    player->unk2A = 0;
    player->unk2C = -1;
    player->unk30_lo = 0;
    player->unk31 = 0;
    player->unk32 = 0;
    player->unk34 = 0;
    player->unk10 = 0;
    player->unk14 = 1.0f;
    if (arg1 == 0) {
        player->unk33 = 0;
    }
}

void comusic_stopTrackSlot(unkStruct800FB540 *player) {
    comusic_resetVolumeRequestLevel(player, music_getDefaultVolume(player->unk28));
    comusic_stopTrackCallback(player);
    player->unk28 = -1;
    player->unk30_hi = 0;
    musicTrack_setVolume(player - D_801357D0, player->unk20);
    comusic_resetTrackSlot(player, 0);
    musicTrack_playSong(player - D_801357D0, -1);
}

void comusic_init(void) {
    unkStruct800FB540 *player;
    s32 i;

    if (D_80123E40 != 0) {
        comusic_free();
    }
    D_80123E40 = 1;
    D_801359B4 = 0;
    D_801359B8 = 1.0f;
    for (player = D_801357D0; player < &D_801357D0[6]; player++) {
        player->unk28 = -1;
        player->unk20 = 0;
        player->unk2A = 0;
        player->unk24 = 0;
        player->unk4 = 0.0f;
        player->unk30_hi = 0;
        player->unk38 = freelist_new(sizeof(Struct_800FBEC8), 4);
        comusic_resetTrackSlot(player, 0);
        for (i = 0; i < 5; i++) {
            player->unk3C[i] = 0;
        }
    }
    comusic_initTrackState();
    audio_resetChannelStates();
}

void comusic_free(void) {
    unkStruct800FB540 *var_s0;
    musicSlot_stopAll();
    music_unloadUnusedSongs();
    var_s0 = D_801357D0; do {
        freelist_free(var_s0->unk38);
        var_s0->unk38 = NULL;
        var_s0++;
    } while ((u32)var_s0 < (u32)&D_801359B0);
    D_80123E40 = 0;
}

void comusic_update(void) {
    unkStruct800FB540 *player;
    s32 index;
    f32 delta;
    s32 channels;
    s32 isIdle;
    s32 mask;
    s32 ownChannels;

    delta = time_getDelta();
    index = D_801359B1;
    if (activePlayer_getCount()) {
        index = camera_getActivePlayerFogIndex();
        D_801359B1 = index;
    }
    for (player = D_801357D0; player < &D_801357D0[6]; player++) {
        if (player->unk28 < 0) {
            continue;
        }
        player->unk4 = ml_min_f(player->unk4 + delta, 600.0f);
        if (player->unk4 > 1.0f && musicTrack_isIdle(player - D_801357D0)) {
            comusic_stopTrackSlot(player);
            continue;
        }
        if (index) {
            if (player->unk10 != player->unk18 || player->unk14 != player->unk1C) {
                player->unk18 += (player->unk10 - player->unk18) * 0.05f;
                player->unk1C += (player->unk14 - player->unk1C) * 0.05f;
                musicTrack_setPlayerVolume(player - D_801357D0, player->unk18, player->unk1C);
            }
        } else {
            if (player->unk8 != player->unk18 || player->unkC != player->unk1C) {
                player->unk18 += (player->unk8 - player->unk18) * 0.05f;
                player->unk1C += (player->unkC - player->unk1C) * 0.05f;
                musicTrack_setPlayerVolume(player - D_801357D0, player->unk18, player->unk1C);
            }
        }
    }
    musicTrack_update();
    comusic_updateMapTheme(index);
    for (player = D_801357D0; player < &D_801357D0[6]; player++) {
        if (player->unk28 < 0) {
            continue;
        }
        index = player - D_801357D0;
        music_updateTempoFade(index);
        channels = musicTrack_getActiveChannelMask(index);
        mask = musicTrack_getChannelMask(index);
        isIdle = musicTrack_hasPendingSong(index);
        channels &= mask;
        ownChannels = player->unk2C & mask;
        if ((isIdle && ownChannels) || (!isIdle && !channels)) {
            if (channels || ownChannels) {
                musicTrack_setVolume(index, player->unk20);
                player->unk34 = 0;
            } else {
                musicTrack_setVolume(index, 0);
                player->unk34 = 1;
            }
        }
    }
    if (!D_801359B0) {
        return;
    }
    D_801359B0 = 0;
    for (player = D_801357D0; player < &D_801357D0[6]; player++) {
        if (player->unk28 < 0) {
            continue;
        }
        if (player->unk2A != 0) {
            // the volume starts to change when the delay is over
            if (player->unk0 > 0.0f) {
                player->unk0 -= time_getDelta();
                D_801359B0 = 1;
                continue;
            }
            if (player->unk2A < 0) {
                player->unk20 += player->unk2A;
                if (player->unk31 && player->unk24 == 0 && player->unk20 <= 0) {
                    comusic_stopTrackSlot(player);
                    continue;
                }
                if (player->unk20 <= player->unk24) {
                    player->unk20 = player->unk24;
                    player->unk2A = 0;
                } else {
                    D_801359B0 = 1;
                }
                if (!player->unk34) {
                    musicTrack_setVolume(player - D_801357D0, player->unk20);
                }
                continue;
            }
            if (player->unk20 < player->unk24) {
                if (player->unk20 == 0) {
                    player->unk4 = 0.0f;
                }
                player->unk20 += player->unk2A;
                if (player->unk20 >= player->unk24) {
                    player->unk20 = player->unk24;
                    player->unk2A = 0;
                } else {
                    D_801359B0 = 1;
                }
                if (!player->unk34) {
                    musicTrack_setVolume(player - D_801357D0, player->unk20);
                }
                continue;
            }
            player->unk2A = 0;
        }
    }
}

void comusic_getLowestVolumeRequest(unkStruct800FB540 *this, s32 *arg1, s32 *arg2) {
    int i;
    int cnt = freelist_capacity(this->unk38);
    s32 tmp_s1 = 0x7FFF;
    s32 tmp_s2 = 0x40000000;
    Struct_800FBEC8 *tmp_ptr;

    for (i = 1; i < cnt; i++) {
        if (freelist_is_element_alive(this->unk38, i)) {
            tmp_ptr = (Struct_800FBEC8 *) freelist_at(this->unk38, i);

            if (tmp_ptr->volume_1 < tmp_s1 || (tmp_s1 == tmp_ptr->volume_1 && tmp_ptr->volume_2 < tmp_s2)) {
                tmp_s1 = tmp_ptr->volume_1;
                tmp_s2 = tmp_ptr->volume_2;
            }
        }
    }

    *arg1 = tmp_s1;
    *arg2 = tmp_s2;
}

void comusic_updateVolumeRequest(unkStruct800FB540 *self, s32 *arg1, s32 *arg2, s32 *arg3) {
    Struct_800FBEC8 *temp_v0;
    f32 pad;
    s32 sp34;
    s32 var_s2;

    var_s2 = *arg1;
    sp34 = *arg2;
    if ((*arg3 != 0) && !freelist_is_element_alive(self->unk38, *arg3)) {
        *arg3 = 0;
    }
    if (var_s2 < 0) {
        temp_v0 = (Struct_800FBEC8 *)freelist_at(self->unk38, 1);
        if (temp_v0->volume_1 < music_getDefaultVolume(self->unk28)) {
            var_s2 = music_getDefaultVolume(self->unk28);
        } else {
            var_s2 = temp_v0->volume_1;
        }
        if (*arg3 != 0) {
            temp_v0 = (Struct_800FBEC8 *)freelist_at(self->unk38, *arg3);
            *arg2 = temp_v0->volume_2;
            freelist_erase(self->unk38, *arg3);
            *arg3 = 0;
            comusic_getLowestVolumeRequest(self, arg1, &sp34);
            return;
        }
    }
    if (*arg3 == 0) {
        temp_v0 = (Struct_800FBEC8 *)freelist_at(self->unk38, 1);
        if ((temp_v0->volume_1 < var_s2) || ((var_s2 == temp_v0->volume_1) && (sp34 >= temp_v0->volume_2))) {
            comusic_resetVolumeRequests(self, var_s2, sp34);
        } else {
            freelist_next(&self->unk38, arg3);
        }
    }
    if (*arg3 != 0) {
        temp_v0 = (Struct_800FBEC8 *)freelist_at(self->unk38, *arg3);
        temp_v0->volume_1 = var_s2;
        temp_v0->volume_2 = sp34;
    }
    comusic_getLowestVolumeRequest(self, arg1, arg2);
}

extern f32 D_80135964;
extern s32 D_80135980;
extern s16 D_80135988;
extern s16 D_8013598A;

void comusic_playPauseMenuTrack(u32 arg0) {
    s32 temp_v0;

    if (arg0 != D_80135988) {
        comusic_resetTrackSlot(&D_80135960, 0);
        musicTrack_playSong(5, arg0);
        D_80135988 = arg0;
        temp_v0 = music_getDefaultVolume(arg0);
        D_80135980 = temp_v0;
        D_8013598A = 0;
        D_80135964 = 0.0f;
        if (!temp_v0) {
        }
        comusic_resetVolumeRequestLevel(&D_80135960, temp_v0);
    }
}

void comusic_stopPauseMenuTrack()
{
    comusic_stopTrackSlot(&D_80135960);
}

void comusic_fadeAllTracks(s32 arg0, s32 arg1) {
    s16 temp_a0;
    unkStruct800FB540 *var_s0;

    var_s0 = D_801357D0; do { temp_a0 = var_s0->unk28;
        if (temp_a0 >= 0) {
            comusic_fadeTrackWithRequest(temp_a0, arg0, arg1, 1);
        }
        var_s0++;
    } while (var_s0 != &D_80135960);
}

void comusic_fadeInactiveTracks(s32 arg0, s32 arg1) {
    s16 temp_a0;
    unkStruct800FB540 *var_s0;

    var_s0 = D_801357D0; do { temp_a0 = var_s0->unk28;
        if ((temp_a0 >= 0) && (comusic_isTrackActive(temp_a0) == 0)) {
            comusic_fadeTrackWithRequest(var_s0->unk28, arg0, arg1, 1);
        }
        var_s0++;
    } while (var_s0 != &D_80135960);
}

void comusic_fadeUnmanagedTracks(s32 arg0, s32 arg1) {
    s16 temp_a0;
    unkStruct800FB540 *var_s0;
    unkStruct800FB540 *end;
    var_s0 = (unkStruct800FB540 *)D_801357D0; end = &D_80135960;
    do {
        temp_a0 = var_s0->unk28;
        if ((temp_a0 >= 0) && (var_s0->unk30_hi == 0)) {
            comusic_fadeTrackWithRequest(temp_a0, arg0, arg1, 1);
        }
        var_s0++;
    } while (var_s0 != end);
}

void comusic_fadeInactiveTracksWithMode(u32 arg0, u32 arg1, u32 arg2) {
    s16 temp_a0;
    unkStruct800FB540 *var_s0;

    var_s0 = D_801357D0; do { temp_a0 = var_s0->unk28;
        if ((temp_a0 >= 0) && (comusic_isTrackActive(temp_a0) == 0)) {
            comusic_fadeTrackWithRequest(var_s0->unk28, arg0, arg1, arg2);
        }
        var_s0++;
    } while (var_s0 != &D_80135960);
}

s32 comusic_calcFadeStep(s32 arg0, s32 arg1, s32 arg2, f32 arg3)
{
    s32 steps;

    if (arg3 == 0.0f)
    {
        return 0x7FFF;
    }
    if (arg2 == -1)
    {
        arg2 = music_getDefaultVolume(arg0);
    }
    if (arg1 == arg2)
    {
        return 1;
    }
    if (arg3 == 0.0f)
    {
        steps = arg1 - arg2;
    }
    else
    {
        steps = (s32)(((f32)(arg1 - arg2) / (arg3 * 30.0f)) + 1.0f);
        if (steps < 0)
        {
            steps = -steps;
        }
        else if (steps == 0)
        {
            steps = 1;
        }
    }
    return steps;
}

s32 comusic_calcFadeStepFromCurrent(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    unkStruct800FB540 *temp_v0;
    if (arg1 == -1) {
        temp_v0 = comusic_findTrackSlot(arg0);
        if (temp_v0 == NULL) {
            return 0;
        }
        arg1 = temp_v0->unk20;
    }
    return comusic_calcFadeStep(arg0, arg1, arg2, arg3);
}

void comusic_startTrack(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    unkStruct800FB540* temp_v0;

    if (arg1 == -1)
    {
        arg1 = music_getDefaultVolume(arg0);
    }
    if (arg3 == -1)
    {
        arg3 = arg1;
    }
    temp_v0 = comusic_findTrackSlot(arg0);
    if (temp_v0 != NULL)
    {
        if ((temp_v0->unk28 < 0) || (arg2 != 0))
        {
            comusic_resetTrackSlot(temp_v0, arg2);

            temp_v0->unk28 = (s16)arg0;
            temp_v0->unk2A = 0;
            temp_v0->unk31 = 0;
            temp_v0->unk4 = 0.0f;
            comusic_resetVolumeRequestLevel(temp_v0, arg3);
            musicTrack_playSong(((s32)temp_v0 - (s32)D_801357D0) / 0x50, arg0);
        }
        if (temp_v0->unk34 == 0)
        {
            musicTrack_setVolume(((s32)temp_v0 - (s32)D_801357D0) / 0x50, arg1);
        }
        temp_v0->unk20 = arg1;
        comusic_startTrackCallback(temp_v0);
    }
}

void comusic_playTrackNoRestart(s32 arg0, s32 arg1) {
    comusic_startTrack(arg0, arg1, 0, -1);
}

void comusic_restartTrack(s32 arg0, s32 arg1) {
    comusic_startTrack(arg0, arg1, 1, -1);
}

void soundEffect_play(s32 arg0)
{
    comusic_startTrack(arg0, -1, 1, -1);
}

void comusic_startTrackAtDefaultVolume(s32 arg0, s32 arg1) {
    comusic_startTrack(arg0, 1, 1, arg1);
}

void func_800FC6B0(s32 song) {
    unkStruct800FB540 *player = comusic_findTrackSlot(song);
    s32 volume;

    if (player != NULL) {
        if (player->unk28 < 0) {
            comusic_resetTrackSlot(player, 0);
            player->unk28 = song;
            player->unk2A = 0;
            player->unk4 = 0.0f;
            musicTrack_playSong(player - D_801357D0, song);
            player->unk20 = volume = music_getDefaultVolume(song);
            do {
                comusic_resetVolumeRequestLevel(player, volume);
            } while (0);
        }
        comusic_startTrackCallback(player);
    }
}

void comusic_stopTrack(s32 id) {
    unkStruct800FB540 *e = comusic_findTrackSlot(id);

    if (e != NULL && e->unk28 >= 0) {
        comusic_stopTrackSlot(e);
    }
}

void comusic_setTrackMode(s32 id, s32 arg1) {
    unkStruct800FB540 *e = comusic_findTrackSlot(id);

    if (e != NULL) {
        e->unk30_hi = arg1;
    }
}

void comusic_stopAllTracks(void) {
    unkStruct800FB540 *p;
    for (p = D_801357D0; p < D_801357D0 + 6; p++) {
        if (p->unk28 >= 0) {
            comusic_stopTrackSlot(p);
        }
    }
}

void comusic_stopInactiveTrackSlots(void) {
    s16 temp_a0;
    unkStruct800FB540 *var_s0;

    var_s0 = D_801357D0; do { temp_a0 = var_s0->unk28;
        if ((temp_a0 >= 0) && (comusic_isTrackActive(temp_a0) == 0)) {
            comusic_stopTrackSlot(var_s0);
        }
        var_s0++;
    } while ((u32)var_s0 < (u32)&D_801359B0);
}

void comusic_stopUnmanagedTracks(void) {

    unkStruct800FB540 *var_s0;

    var_s0 = D_801357D0; do {
        if ((var_s0->unk28 >= 0) && (var_s0->unk30_hi == 0)) {
            comusic_stopTrackSlot(var_s0);
        }
        var_s0++;
    } while ((u32)var_s0 < (u32)&D_801359B0);
}

void comusic_resetTrackFade(s32 id) {
    unkStruct800FB540 *e = comusic_findTrackSlot(id);

    if (e != NULL) {
        e->unkC = 1.0f;
        e->unk14 = 1.0f;
        e->unk8 = 0.0f;
        e->unk10 = 0.25f;
    }
}

void comusic_setTrackVolumeRange(s32 arg0, f32 arg1, f32 arg2) {
    unkStruct800FB540 *temp_v0;
    temp_v0 = comusic_findTrackSlot(arg0);
    if (temp_v0 != NULL) {
        temp_v0->unk8 = arg1;
        temp_v0->unkC = arg2;
        temp_v0->unk30_lo = 1;
    }
}

void comusic_setTrackFadeParams(s32 arg0, f32 arg1, f32 arg2) {
    unkStruct800FB540 *e = comusic_findTrackSlot(arg0);

    if (e != NULL) {
        e->unk10 = arg1;
        e->unk14 = arg2;
    }
}

void comusic_setGlobalVolume(s32 arg0, f32 arg1) {
    s32 i;

    if (arg0 != 0) {
        D_801359B4 = arg1;
        D_801359B8 = 1.0f;
    } else {
        D_801359B4 = 0.0f;
        D_801359B8 = 1.0f;
    }
    // the last of the six players is left out
    for (i = 0; i < 5; i++) {
        if (D_801357D0[i].unk28 >= 0 && !comusic_isTrackActive(D_801357D0[i].unk28) && D_801357D0[i].unk30_lo == 0) {
            D_801357D0[i].unk8 = D_801359B4;
            D_801357D0[i].unkC = D_801359B8;
        }
    }
}

void comusic_stopTrackWhenSilent(s32 id) {
    unkStruct800FB540 *e = comusic_findTrackSlot(id);

    if (e != NULL) {
        e->unk31 = 1;
        if (e->unk20 == 0 || e->unk34 != 0) {
            comusic_stopTrackSlot(e);
        }
    }
}

void comusic_fadeTrack(s32 arg0, s32 arg1, s32 arg2) {
    func_800FCB54(arg0, arg1, arg2, 0.0f);
}

void comusic_fadeTrackWithRequest(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    comusic_setTrackFade(arg0, arg1, arg2, 0.0f, (u8 *)comusic_findTrackSlot(arg0) + arg3 * 4 + 0x3C);
}

void func_800FCB54(s32 arg0, s32 arg1, s32 arg2, f32 arg3) {
    comusic_setTrackFade(arg0, arg1, arg2, 0.0f, comusic_findTrackSlot(arg0)->unk3C);
}

void comusic_setTrackFade(s32 song, s32 volume, s32 arg2, f32 delay, void *request) {
    unkStruct800FB540 *player = comusic_findTrackSlot(song);
    u8 index;

    if (player == NULL) {
        return;
    }
    if (player->unk28 < 0) {
        if (volume == 0) {
            return;
        }
        comusic_resetTrackSlot(player, 0);
        index = player - D_801357D0;
        musicTrack_playSong(index, song);
        player->unk28 = song;
        player->unk20 = 0;
        player->unk4 = 0.0f;
        comusic_resetVolumeRequestLevel(player, 0);
        if (!player->unk34) {
            musicTrack_setVolume(index, 0);
        }
    }
    comusic_updateVolumeRequest(player, &volume, &arg2, request);
    player->unk0 = delay;
    if (player->unk20 < volume) {
        player->unk2A = arg2;
    } else {
        player->unk2A = -arg2;
    }
    player->unk24 = volume;
    if (volume != 0) {
        comusic_startTrackCallback(player);
    } else {
        comusic_stopTrackCallback(player);
    }
    D_801359B0 = 1;
}

s32 comusic_isTrackQueued(s32 track_id) {
    unkStruct800FB540 *track = comusic_findTrackSlot(track_id);
    return ((track == NULL) || (track->unk28 == -1)) ? FALSE : TRUE;
}

void comusic_setTrackTempo(s32 id, s32 arg1) {
    unkStruct800FB540 *e = comusic_findTrackSlot(id);

    if (e != NULL) {
        musicTrack_setTempo((e - D_801357D0) & 0xFF, arg1);
    }
}

void comusic_defragRequestLists(void) {
    unkStruct800FB540 *var_s0;
    if (D_80123E40 != 0) {
        var_s0 = D_801357D0; do {
            var_s0->unk38 = freelist_defrag(var_s0->unk38);
            var_s0++;
        } while ((u32)var_s0 < (u32)&D_801359B0);
    }
}

s32 comusic_getTrackChannelMask(s32 arg0) {
    unkStruct800FB540 *e = comusic_findTrackSlot(arg0);

    if (e != NULL) {
        return e->unk2C;
    }
    return 0;
}


s32 comusic_setTrackChannelMask(s32 arg0, s32 arg1, f32 arg2) {
    unkStruct800FB540 *e = comusic_findTrackSlot(arg0);
    s32 idx;

    if (e == NULL) {
        return 0;
    }
    if (e->unk32 && (arg1 == e->unk2C)) {
        return 1;
    }
    idx = ((s32)e - (s32)D_801357D0) / 0x50;
    if ((musicTrack_getSong(idx) == arg0) && ((musicTrack_getState(idx) == 1) || musicTrack_hasPendingSong(idx)) && audio_setTrackMask(idx, arg1, arg2)) {
        e->unk2C = arg1;
        e->unk32 = 1;
        return 1;
    }
    e->unk2C = arg1;
    e->unk32 = 0;
    return 0;
}

s32 comusic_fadeTrackTempo(s32 song, s32 arg1, s32 arg2) {
    unkStruct800FB540 *player = comusic_findTrackSlot(song);

    if (player != NULL) {
        if (musicTrack_getSong(player - D_801357D0) != song) {
            return 0;
        }
        return music_fadeTempoTo(player - D_801357D0, arg1, arg2);
    }
    return 0;
}

s32 comusic_hasTrackBeenHeard(s32 arg0) {
    s32 i;

    for (i = 0; i < 0x30; i++) {
        if (arg0 == D_80123DE0[i]) {
            return flag_getValue(i + 0x53E);
        }
    }
    return 1;
}
