#include "core1/n_synth.h"

// alCSPSetTempo
void seqPlayer_setTempo(N_ALCSPlayer *seqp, s32 tempo) {
    N_ALEvent evt;

    evt.type = AL_SEQP_META_EVT;
    evt.msg.tempo.status = AL_MIDI_Meta;
    evt.msg.tempo.type = AL_MIDI_META_TEMPO;
    evt.msg.tempo.byte1 = (tempo & 0xFF0000) >> 16;
    evt.msg.tempo.byte2 = (tempo & 0xFF00) >> 8;
    evt.msg.tempo.byte3 = tempo & 0xFF;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}
