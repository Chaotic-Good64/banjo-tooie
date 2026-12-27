#include "core1/n_synth.h"

// Like n_alSynSetPan, for Rare's own setting 17
void func_8002AB30(ALVoice *voice, u8 arg1) {
    ALParam *update;

    if (voice->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
        update->type = AL_FILTER_SET_UNK17;
        update->data.i = arg1;
        update->next = 0;
        audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}

// __alCSeqNextDelta
s32 midiSeq_getNextDelta(N_ALCSeq *seq, s32 *pDeltaTicks) {
    u32 i;
    u32 firstTime = 0xFFFFFFFF;
    u32 lastTicks = seq->lastDeltaTicks;

    if (!seq->validTracks) {
        return FALSE;
    }
    for (i = 0; i < seq->base->trackCount; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) {
                seq->evtDeltaTicks[i] -= lastTicks;
            }
            if (seq->evtDeltaTicks[i] < firstTime) {
                firstTime = seq->evtDeltaTicks[i];
            }
        }
    }
    seq->deltaFlag = 0;
    *pDeltaTicks = firstTime;
    return TRUE;
}
