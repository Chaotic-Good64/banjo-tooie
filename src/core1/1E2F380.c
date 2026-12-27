#include "common.h"
#include "core1/n_synth.h"

u8 D_8007AE80[0x20];
s32 music_tempoTarget[6]; // per music slot: tempo being faded towards (-1 = none)
s32 music_tempoStep[6]; // per music slot: tempo change per frame
s32 D_8007AED0[6]; // per music slot: which channels are switched on (one bit per channel)
u8 D_8007AEE8[6];

N_ALCSPlayer *musicTrack_getPlayer(s32 slot);
// The game's own copies of the audio library's alCSPGetTempo / alCSPSetTempo.
s32 seqPlayer_getTempo(N_ALCSPlayer *player);
void seqPlayer_setTempo(N_ALCSPlayer *player, s32 tempo);
void midiPlayer_setChannelVolume(N_ALCSPlayer *seqp, s32 chan, u8 arg2, s32 arg3);
void midiPlayer_setChannelExpression(N_ALCSPlayer *seqp, s32 chan, u8 arg2);
s32 musicTrack_isIdle(s32 slot);

void audio_setChannelDirty(s32 i) {
    D_8007AEE8[i] = TRUE;
}

void audio_resetChannelStates(void) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        D_8007AE80[i] = 0xFF;
    }
    for (i = 0; i < 6; i++) {
        D_8007AEE8[i] = TRUE;
    }
}

s32 audio_setTrackMask(s32 slot, s32 channelMask, f32 fadeTime) {
    N_ALCSPlayer *player;
    s32 i;
    u32 ticks;
    s32 j;
    UNUSED s32 pad[8];

    player = musicTrack_getPlayer(slot);
    if (player == NULL) {
        return 0;
    }
    if (player->target != NULL) {
        ticks = fadeTime * 1000000.0f * player->target->base->division / (u32) seqPlayer_getTempo(player);
        if (ticks == 0) {
            for (j = 0; j < player->target->base->trackCount; j++) {
                if (D_8007AEE8[slot] || (channelMask & (1U << j)) != (D_8007AED0[slot] & (1U << j))) {
                    if (channelMask & (1U << j)) {
                        midiPlayer_setChannelExpression(player, j, D_8007AE80[j]);
                    } else {
                        midiPlayer_setChannelExpression(player, j, 0);
                    }
                }
            }
            D_8007AED0[slot] = channelMask;
        } else {
            for (j = 0; j < player->target->base->trackCount; j++) {
                if (D_8007AEE8[slot] || (channelMask & (1U << j)) != (D_8007AED0[slot] & (1U << j))) {
                    s32 vol;

                    if (channelMask & (1U << j)) {
                        vol = D_8007AE80[j];
                    } else {
                        vol = 0;
                    }

                    player->chanState[j].unkB = fadeTime * 10.0f;
                    midiPlayer_setChannelVolume(player, j, vol, 0);
                }
            }
            D_8007AED0[slot] = channelMask;
        }
        for (i = 0; i < player->target->base->trackCount; i++) {
            D_8007AE80[i] = 0xFF;
        }
        return 1;
    } else {
        for (i = 0; i < 0x20; i++) {
            if (D_8007AEE8[slot] || (channelMask & (1U << i)) != (D_8007AED0[slot] & (1U << i))) {
                if (channelMask & (1U << i)) {
                    midiPlayer_setChannelExpression(player, i, D_8007AE80[i]);
                } else {
                    midiPlayer_setChannelExpression(player, i, 0);
                }
            }
        }
        D_8007AED0[slot] = channelMask;
        for (i = 0; i < 0x20; i++) {
            D_8007AE80[i] = 0xFF;
        }
        return 0;
    }
}

#define STOP_TEMPO_FADE(slot)         \
    do {                              \
        music_tempoTarget[slot] = -1; \
        music_tempoStep[slot] = 0;    \
    } while (0)

// Fades a music slot's tempo to `tempo` over `duration` seconds (-1 stops a running fade).
s32 music_fadeTempoTo(s32 slot, s32 tempo, f32 duration) {
    N_ALCSPlayer *player = musicTrack_getPlayer(slot);
    s32 current;
    s32 delta;

    if (player->target != NULL) {
        if (tempo == -1) {
            STOP_TEMPO_FADE(slot);
        } else if (tempo != music_tempoTarget[slot]) {
            current = seqPlayer_getTempo(player);
            if (duration == 0.0f) {
                seqPlayer_setTempo(player, tempo);
                music_tempoTarget[slot] = tempo;
            } else {
                delta = (current < tempo) ? tempo - current : current - tempo;
                music_tempoTarget[slot] = tempo;
                music_tempoStep[slot] = delta / (duration * 30.0f);
            }
        }
        return 1;
    }
    STOP_TEMPO_FADE(slot);
    return 0;
}

// Each frame: moves a music slot's tempo one step towards its fade target.
void music_updateTempoFade(s32 slot) {
    N_ALCSPlayer *player = musicTrack_getPlayer(slot);
    s32 vol; // current tempo

    if (player != NULL && player->target && music_tempoStep[slot] && !musicTrack_isIdle(slot)) {
        vol = seqPlayer_getTempo(player);
        if (vol == music_tempoTarget[slot]) {
            music_tempoStep[slot] = 0;
            return;
        }
        if (music_tempoStep[slot] + vol < music_tempoTarget[slot]) {
            vol = (music_tempoTarget[slot] < music_tempoStep[slot] + vol) ? music_tempoTarget[slot] : music_tempoStep[slot] + vol;
        } else if (music_tempoTarget[slot] < vol - music_tempoStep[slot]) {
            vol = (vol - music_tempoStep[slot] < music_tempoTarget[slot]) ? music_tempoTarget[slot] : vol - music_tempoStep[slot];
        } else {
            vol = music_tempoTarget[slot];
            music_tempoStep[slot] = 0;
        }
        seqPlayer_setTempo(player, vol);
    }
}
