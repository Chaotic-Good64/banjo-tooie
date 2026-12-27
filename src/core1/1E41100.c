#include "core1/n_synth.h"

// n_alSavePull
Acmd *midiAudio_finishBuffer(s32 sampleOffset, Acmd *p) {
    Acmd *ptr = p;

    ptr = midiAudio_mixMainBus(sampleOffset, ptr);
    n_aInterleave(ptr++);
    n_aSaveBuffer(ptr++, N_AL_TEMP_2, 0, D_800411F4->sv_dramout);
    return ptr;
}
