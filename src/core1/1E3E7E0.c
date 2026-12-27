#include "core1/n_synth.h"

// n_alSynStartVoiceParams, with three more settings
void audioVoice_start(ALVoice *voice, ALWaveTable *w, f32 pitch, s16 vol, u8 pan, u8 fxmix, u8 arg6, f32 arg7, u8 arg8,
                   ALMicroTime t) {
    ALStartParamAlt *update;

    if (voice->pvoice) {
        update = (ALStartParamAlt *) audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + voice->pvoice->offset;
        update->next = 0;
        update->type = AL_FILTER_START_VOICE_ALT;
        update->unity = voice->unityPitch;
        update->pan = pan;
        update->volume = vol;
        update->fxMix = fxmix;
        update->pitch = pitch;
        update->unk14 = arg8;
        update->unk15 = arg6;
        update->unk18 = arg7;
        update->samples = audio_roundMicrosToSamples(t);
        update->wave = w;
        audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
    }
}
