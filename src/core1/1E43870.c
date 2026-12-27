#include "core1/n_synth.h"

// n_alAuxBusPull. Voices with unk8C at 64 or more come first and share one low-pass, the rest is mixed after it
Acmd *midiAudio_mixAuxBus(s32 sampleOffset, Acmd *p, s32 bus, s32 *count) {
    Acmd *ptr = p;
    ALAuxBus *m = &D_800411F4->auxBus[bus];
    PVoice **sources = m->sources;
    u32 i;
    s32 n = 0;
    u32 max = 1;
    u32 ratio;

    aClearBuffer(ptr++, N_AL_AUX_L_OUT, FIXED_SAMPLE << 2);
    *count = 0;
    for (i = 0; i < m->sourceCount; i++) {
        if (sources[i]->vvoice && sources[i]->vvoice->fxBus == bus && sources[i]->vvoice->pvoice
            && sources[i]->vvoice->pvoice->unk8C >= 64) {
            ptr = audio_updateVoice(sources[i], sampleOffset, ptr);
            (*count)++;
            n++;
            if (sources[i]->vvoice->pvoice->unk8C > max) {
                max = sources[i]->vvoice->pvoice->unk8C;
            }
        }
    }
    if (n) {
        max -= 62;
        if (max >= 7) {
            ratio = 26755.0f / sqrtf(max);
        } else {
            ratio = 65536.0f / max;
        }
        n_aUnk0(ptr++, N_AL_MAIN_L_OUT, ratio, max);
        n_aUnk0(ptr++, N_AL_MAIN_R_OUT, ratio, max);
    }
    for (i = 0; i < m->sourceCount; i++) {
        if ((sources[i]->vvoice && sources[i]->vvoice->fxBus == bus
             && (!sources[i]->vvoice->pvoice || sources[i]->vvoice->pvoice->unk8C < 64))
            || (!sources[i]->vvoice && bus == 0)) {
            Acmd *prev = ptr;

            ptr = audio_updateVoice(sources[i], sampleOffset, ptr);
            if (ptr != prev) {
                (*count)++;
            }
        }
    }
    return ptr;
}
