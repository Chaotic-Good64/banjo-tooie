#include "core1/n_synth.h"

// n_alSynSetVol
void audio_setVoiceVolume(ALVoice *voice, s16 volume, ALMicroTime t) {
    ALParam *update;

    if (voice->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
        update->type = AL_FILTER_SET_VOLUME;
        update->data.i = volume;
        update->moredata.i = audio_roundMicrosToSamples(t);
        update->next = 0;
        audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}
