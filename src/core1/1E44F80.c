#include "core1/n_synth.h"

// Resampler of the audio library (n_resample.c in the N64 SDK)

// n_alResamplePull
Acmd *midiVoice_resample(PVoice *filter, s16 *outp, Acmd *p) {
    Acmd *ptr = p;
    s16 inp;
    s32 inCount;
    s32 incr;
    f32 finCount;

    inp = N_AL_TEMP_1;
    if (filter->rs_upitch) {
        ptr = audio_decodeAdpcm(filter, &inp, FIXED_SAMPLE, p);
        aDMEMMove(ptr++, inp, *outp, FIXED_SAMPLE << 1);
    } else {
        if (filter->rs_ratio > MAX_RATIO) {
            filter->rs_ratio = MAX_RATIO;
        }
        // quantize the pitch
        filter->rs_ratio = (s32) (filter->rs_ratio * UNITY_PITCH);
        filter->rs_ratio = filter->rs_ratio / UNITY_PITCH;
        // how many samples to generate
        finCount = filter->rs_delta + filter->rs_ratio * (f32) FIXED_SAMPLE;
        inCount = (s32) finCount;
        filter->rs_delta = finCount - (f32) inCount;
        ptr = audio_decodeAdpcm(filter, &inp, inCount, p);
        incr = (s32) (filter->rs_ratio * UNITY_PITCH);
        n_aResample(ptr++, osVirtualToPhysical(filter->rs_state), filter->rs_first, incr, inp, 0);
        filter->rs_first = 0;
    }
    return ptr;
}

// n_alResampleParam
s32 midiVoice_setAdpcmWave(PVoice *filter, s32 paramID, void *param) {
    audio_setAdpcmWave(filter, paramID, param);
    return 0;
}
