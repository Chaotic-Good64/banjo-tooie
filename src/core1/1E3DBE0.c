#include "core1/n_synth.h"

// alCSPGetTempo
s32 seqPlayer_getTempo(N_ALCSPlayer *seqp) {
    if (!seqp->target) {
        return 0;
    }
    return (s32) ((f32) seqp->uspt / seqp->target->qnpt);
}
