#include "common.h"
#include "core1/n_synth.h"

// Music player: up to 6 songs can be loaded/playing at once (e.g. a level theme plus
// the variations that fade in underwater, in buildings, etc).

#define MUSIC_TRACK_COUNT 6
#define MUSIC_ASSET_BASE 0x1DDD // song id + this = the song's asset id
#define MUSIC_ASSET_LAST 0x1ED7 // highest possible asset id of a song

typedef struct {
    /* 0x000 */ u16 volume;
    /* 0x002 */ u8 unk2;
    /* 0x003 */ u8 unk3;
    /* 0x004 */ u8 unk4;
    /* 0x005 */ u8 unk5;
    /* 0x008 */ N_ALCSeq seq;
    /* 0x1E0 */ N_ALCSPlayer player;
    /* 0x26C */ s16 song_id;        // song currently in this slot
    /* 0x26E */ s16 next_song_id;   // song requested for this slot
    /* 0x270 */ s32 unk270;
} MusicTrack; // size 0x274

MusicTrack music_tracks[MUSIC_TRACK_COUNT]; // the 6 music slots
ALSeqpConfig D_8007AE58;
s32 D_8007AE74;           // unused
u16 music_songCount;     // number of song ids
extern u16 music_defaultVolumes[];   // default volume for each song id

s32 asset_isCached(s32);
s32 asset_getAssetType(s32);
void asset_forceLoad(void);
u8 *asset_load(s32);
void asset_setLastLoadedLocked(s32);
void asset_setLastLoadedPinned(s32);
void asset_setLocked(s32, s32);
void asset_setPinned(s32, s32);
void asset_free(s32);
void func_800E9574(void);
s32 comusic_getTrackChannelMask(s32);
ALHeap *audioMgr_getHeap(void);
void midiOsc_initPool(ALSeqpConfig *, s32);
void midiPlayer_init(N_ALCSPlayer *, ALSeqpConfig *);
void audioTrack_stop(N_ALCSPlayer *);
void midiSeq_getTicks(N_ALCSeq *, s32);
void musicTrack_setSequence(N_ALCSPlayer *, N_ALCSeq *);
void musicTrack_updateVolume(N_ALCSPlayer *, s16);
void musicTrack_play(N_ALCSPlayer *);
void midiPlayer_setVolume(N_ALCSPlayer *, f32, f32);
void audio_setChannelDirty(s32);
s32 audio_setTrackMask(s32, s32, f32);
s32 music_fadeTempoTo(s32, s32, f32);
void music_unloadSongIfUnused(s32);
void musicTrack_loadSong(u8, s32);
void musicSlot_stopAll(void);
int musicTrack_isIdle(s32);
void musicTrack_stop(u8);
void musicTrack_resume(u8, s16);

// Counts the songs, sets up the 6 sequence players and empties every slot.
void musicTrack_init(void) {
    s32 i;

    func_800E9574();
    for (i = MUSIC_ASSET_LAST; i > MUSIC_ASSET_BASE && asset_getAssetType(i) == 4; i--) {
    }
    music_songCount = i - MUSIC_ASSET_BASE + 1;
    D_8007AE58.maxVoices = 24;
    D_8007AE58.maxEvents = 120;
    D_8007AE58.maxChannels = 32;
    D_8007AE58.heap = audioMgr_getHeap();
    D_8007AE58.initOsc = NULL;
    D_8007AE58.updateOsc = NULL;
    D_8007AE58.stopOsc = NULL;
    midiOsc_initPool(&D_8007AE58, 48);
    for (i = 0; i < MUSIC_TRACK_COUNT; i++) {
        midiPlayer_init(&music_tracks[i].player, &D_8007AE58);
    }
    for (i = 0; i < MUSIC_TRACK_COUNT; i++) {
        music_tracks[i].unk2 = FALSE;
        music_tracks[i].unk3 = FALSE;
        music_tracks[i].next_song_id = 0;
        music_tracks[i].unk4 = 0;
        music_tracks[i].unk5 = FALSE;
    }
    musicSlot_stopAll();
}

// Loads a song's data if it isn't loaded yet.
void music_loadSong(s32 song, s32 arg1) {
    s32 asset_id = song + MUSIC_ASSET_BASE;

    if (!asset_isCached(asset_id)) {
        if (arg1) {
            asset_forceLoad();
        }
        asset_load(asset_id);
        asset_setLastLoadedLocked(1);
        asset_setLastLoadedPinned(1);
    }
}

// Frees a loaded song if no slot is using it.
void music_unloadSongIfUnused(s32 song) {
    s32 i;

    if (asset_isCached(song + MUSIC_ASSET_BASE)) {
        for (i = 0; i < MUSIC_TRACK_COUNT; i++) {
            if (song == music_tracks[i].song_id) {
                return;
            }
        }
        asset_setPinned(song + MUSIC_ASSET_BASE, 0);
        asset_setLocked(song + MUSIC_ASSET_BASE, 0);
        asset_free(song + MUSIC_ASSET_BASE);
    }
}

// Frees every loaded song that no slot is using.
void music_unloadUnusedSongs(void) {
    s32 song;

    for (song = 0; song < music_songCount; song++) {
        music_unloadSongIfUnused(song);
    }
}

// Puts a song in a slot and starts it (-1 stops the slot).
void musicTrack_loadSong(u8 index, s32 song) {
    volatile OSTime time;

    if (song == -1) {
        if (song != music_tracks[index].song_id) {
            audioTrack_stop(&music_tracks[index].player);
        }
        music_tracks[index].song_id = song;
    } else {
        if (music_tracks[index].song_id != -1) {
            musicTrack_loadSong(index, -1);
        }
        time = osGetTime();
        while (music_tracks[index].player.state != 0) {
            osGetTime();
        }
        music_tracks[index].unk2 = FALSE;
        music_tracks[index].unk3 = FALSE;
        music_tracks[index].song_id = song;
        music_tracks[index].unk5 = FALSE;
        music_loadSong(music_tracks[index].song_id, 1);
        midiSeq_init(&music_tracks[index].seq, asset_load(music_tracks[index].song_id + MUSIC_ASSET_BASE));
        musicTrack_setSequence(&music_tracks[index].player, &music_tracks[index].seq);
        audio_setChannelDirty(index);
        if (music_tracks[index].song_id != -1) {
            audio_setTrackMask(index, comusic_getTrackChannelMask(music_tracks[index].song_id), 0.0f);
        }
        music_fadeTempoTo(index, -1, 0.0f);
        musicTrack_updateVolume(&music_tracks[index].player, music_tracks[index].volume);
        musicTrack_play(&music_tracks[index].player);
        music_tracks[index].unk4 = 2;
    }
}

// A bit mask with one bit per MIDI channel of the slot's song (all bits if nothing is loaded).
u32 musicTrack_getChannelMask(u8 index) {
    N_ALCSeq *seq = music_tracks[index].player.target;
    s32 shift;

    if (seq == NULL) {
        return -1;
    }
    shift = 32 - seq->base->trackCount;
    return (u32)(-1 << shift) >> shift;
}

s32 musicTrack_getActiveChannelMask(u8 index) {
    return music_tracks[index].player.chanMask;
}

// Which song is in this slot.
s16 musicTrack_getSong(u8 index) {
    return music_tracks[index].song_id;
}

void musicTrack_setNextSong(u8 index, s32 track_id) {
    s32 current_track_id;
    volatile OSTime time;

    current_track_id = music_tracks[index].song_id;
    if ((track_id == current_track_id) || (current_track_id == -1)) {
        musicTrack_loadSong(index, track_id);
    } else {
        musicTrack_loadSong(index, -1);
        time = osGetTime();
        while (music_tracks[index].player.state != 0) {
            osGetTime();
        }
        music_tracks[index].player.target = NULL;
        music_unloadSongIfUnused(current_track_id);
        musicTrack_loadSong(index, track_id);
    }
}

s32 musicTrack_getState(u8 index) {
    return music_tracks[index].player.state;
}

void musicSlot_stopAll(void) {
    int i;
    s32 still_running;
    volatile OSTime time;

    for (i = 0; i < 6; i++) {
        musicTrack_loadSong(i, -1);
    }

    time = osGetTime();

    do {
        still_running = FALSE;
        for (i = 0; i < 6; i++) {
            if (musicTrack_getState(i) != 0) {
                still_running++;
            }
        }
        osGetTime();
    } while (still_running);
}

// Asks a slot to switch to a song, at that song's default volume.
void musicTrack_playSong(u8 index, s32 song) {
    MusicTrack *track = &music_tracks[index];

    track->next_song_id = song;
    track->unk2 = 1;
    track->unk5 = 1;
    track->unk3 = 0;
    track->volume = music_defaultVolumes[song];
}

void musicTrack_stop(u8 index) {
    s32 track_id = music_tracks[index].song_id;
    if ((track_id == 0x10) || (track_id == 0x18)) {
        music_tracks[index].unk2 = TRUE;
        music_tracks[index].unk3 = FALSE;
        music_tracks[index].next_song_id = music_tracks[index].song_id;
    } else {
        music_tracks[index].next_song_id = -1;
        music_tracks[index].unk3 = TRUE;
        music_tracks[index].unk2 = TRUE;
        music_tracks[index].unk5 = TRUE;
        music_tracks[index].volume = 0;
    }
}

// Restarts the slot's current song at the given volume.
void musicTrack_resume(u8 index, s16 volume) {
    MusicTrack *track = &music_tracks[index];

    track->unk3 = 1;
    track->unk2 = 1;
    track->unk5 = 1;
    track->volume = volume;
    track->next_song_id = track->song_id;
}

void musicTrack_setVolume(u8 index, s16 volume) {
    music_tracks[index].volume = volume;
    musicTrack_updateVolume(&music_tracks[index].player, volume);

    if (music_tracks[index].unk3 && volume) {
        musicTrack_resume(index, volume);
    } else if (!music_tracks[index].unk3 && (volume == 0)) {
        if (!musicTrack_isIdle(index)) {
            musicTrack_stop(index);
        }
    }
}

// Changes a slot's tempo at once, if it is playing.
void musicTrack_setTempo(u8 index, s32 tempo) {
    if (!musicTrack_isIdle(index) && music_tracks[index].unk2 == 0) {
        music_fadeTempoTo(index, tempo, 0.0f);
    }
}

void musicTrack_setPlayerVolume(u8 index, f32 arg1, f32 arg2) {
    if (!musicTrack_isIdle(index)) {
        midiPlayer_setVolume(&music_tracks[index].player, arg1, arg2);
    }
}

void musicTrack_getSequenceTicks(u8 index) {
    midiSeq_getTicks(&music_tracks[index].seq, index);
}

void musicTrack_update(void)
{
  s32 i;
  func_800E96B0(0);
  for (i = 0; i < 6; i++)
  {
    switch (music_tracks[i].player.state)
    {
      case 2:
        break;

      case 1:
        if (((music_tracks[i].unk2 != 0) && (music_tracks[i].unk5 == 0)) && (music_tracks[i].unk4 == 0))
      {
        audioTrack_stop(&music_tracks[i].player);
        if (music_tracks[i].unk3 != 0)
        {
          music_tracks[i].unk2 = 0;
        }
      }
      else
      {
        music_tracks[i].unk5 = 0;
      }
        if (music_tracks[i].unk4 > 0)
      {
        music_tracks[i].unk4--;
      }
        break;

      case 0:
        if (((music_tracks[i].unk2 != 0) && (music_tracks[i].unk4 == 0)) && (music_tracks[i].player.evtq.eventCount == 0))
      {
        if (music_tracks[i].unk3 != 0)
        {
          musicTrack_play(&music_tracks[i].player);
          music_tracks[i].unk4 = 2;
        }
        else
        {
          musicTrack_setNextSong(i, music_tracks[i].next_song_id);
        }
        music_tracks[i].unk3 = 0;
        music_tracks[i].unk5 = (music_tracks[i].unk2 = 0);
        musicTrack_setVolume(i, (s16) music_tracks[i].volume);
      }
        if (music_tracks[i].unk4 > 0)
      {
        music_tracks[i].unk4--;
      }
        break;

    }

  }

}

// A song's default volume.
u16 music_getDefaultVolume(s32 song) {
    return music_defaultVolumes[song];
}

int musicTrack_isIdle(s32 index) {
    MusicTrack *track = &music_tracks[index];

    return track->player.state == 0 && track->unk3 == 0;
}

int musicTrack_hasPendingSong(s32 index)
{
  MusicTrack *track;
  track = &music_tracks[index];
  return (track->player.state == 0) && (track->unk3 != 0);
}

N_ALCSPlayer *musicTrack_getPlayer(s32 index) {
    return &music_tracks[index].player;
}

void func_80017840(void) {
}
