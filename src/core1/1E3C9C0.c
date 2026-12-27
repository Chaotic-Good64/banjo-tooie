#include "core1/n_synth.h"

// alCSPStop
void audioTrack_stop(N_ALCSPlayer *seqp) {
    N_ALEvent evt;

    evt.type = AL_SEQP_STOPPING_EVT;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}
