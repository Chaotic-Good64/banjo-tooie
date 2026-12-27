#include "core1/n_synth.h"

// alCSPSetSeq
void musicTrack_setSequence(N_ALCSPlayer *seqp, N_ALCSeq *seq) {
    N_ALEvent evt;

    evt.type = AL_SEQP_SEQ_EVT;
    evt.msg.spseq.seq = seq;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}

// alCSPSetVol
void musicTrack_updateVolume(N_ALCSPlayer *seqp, s16 vol) {
    N_ALEvent evt;

    evt.type = AL_SEQP_VOL_EVT;
    evt.msg.spvol.vol = vol;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}

// alCSPPlay
void musicTrack_play(N_ALCSPlayer *seqp) {
    N_ALEvent evt;

    evt.type = AL_SEQP_PLAY_EVT;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}
