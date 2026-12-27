#include "core1/n_synth.h"

// n_alSynSetPan
void audio_setPan(ALVoice *voice, u8 pan) {
    ALParam *update;

    if (voice->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
        update->type = AL_FILTER_SET_PAN;
        update->data.i = pan;
        update->next = 0;
        audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}

// n_alSynSetPitch
void audio_setPitch(ALVoice *voice, f32 pitch) {
    ALParam *update;

    if (voice->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
        update->type = AL_FILTER_SET_PITCH;
        update->data.f = pitch;
        update->next = 0;
        audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}

// n_alSynSetFXMix
void audio_setFxMix(ALVoice *voice, u8 fxmix) {
    ALParam *update;

    if (voice->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
        update->type = AL_FILTER_SET_FXAMT;
        update->data.i = fxmix;
        update->next = 0;
        audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}

// n_alSynStopVoice
void audio_stopVoice(ALVoice *voice) {
    ALParam *update;

    if (voice->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
        update->type = AL_FILTER_STOP_VOICE;
        update->next = 0;
        audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}

// n_alSynFreeVoice
void audio_freeVoice(ALVoice *voice) {
    ALFreeParam *update;

    if (voice->pvoice) {
        if (voice->pvoice->offset) {
            update = (ALFreeParam *) audio_getParameter();
            if (update == 0) {
                return;
            }
            update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
            update->type = AL_FILTER_FREE_VOICE;
            update->pvoice = voice->pvoice;
            audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
        } else {
            audio_retireVoice(voice->pvoice);
        }
        voice->pvoice = 0;
    }
}
