#include "core1/n_synth.h"

// Low-pass filters of a voice, between the resampler and the envelope mixer (not in the SDK)

Acmd *midiVoice_applyFilter(PVoice *filter, s16 *outp, s32 outCount, Acmd *p) {
    Acmd *ptr = p;
    f32 ratio;

    ptr = midiVoice_resample(filter, outp, p);
    if (filter->unk8C && filter->unk8C < 64) {
        if (filter->unk8C >= 6) {
            ratio = 26755.0f / sqrtf(filter->unk8C + 1.0f);
        } else {
            ratio = 65536.0f / (filter->unk8C + 1.0f);
        }
        if (ratio < 7723.0f) {
            ratio = 7723.0f;
        }
        n_aUnk0(ptr++, *outp, (u32) ratio, filter->unk8C + 1);
    }
    if (filter->unk92 > 0) {
        if (filter->unkB8) {
            audio_updateLowPassFilter((ALLowPass *) &filter->unk90, 22050.0f);
        }
        n_aLoadADPCM(ptr++, 32, osVirtualToPhysical(filter->fccoef));
        if (filter->unkB8 == 2) {
            filter->unkB8 = 0;
        }
        n_aPoleFilter(ptr++, filter->unkB8, *outp, 0, osVirtualToPhysical(filter->unkBC) & 0xFFFFFF);
        filter->unkB8 = 0;
    }
    return ptr;
}

s32 midiVoice_setFilterParameter(PVoice *filter, s32 paramID, void *param) {
    f32 *value = (f32 *) &param;

    switch (paramID) {
        case AL_FILTER_RESET:
            filter->unk92 = 0;
            audio_setAdpcmWave(filter, AL_FILTER_RESET, param);
            break;
        case AL_FILTER_SET_LOWPASS_FC:
            filter->unk92 = (s32) param;
            filter->unkB8 |= 2;
            break;
        case AL_FILTER_SET_LOWPASS_GAIN:
            filter->unk90 = *value;
            filter->unkB8 |= 2;
            break;
        case AL_FILTER_SET_UNK17:
            filter->unk8C = (s32) param;
            break;
        default:
            audio_setAdpcmWave(filter, paramID, param);
            break;
    }
    return 0;
}
