#include "core1/n_synth.h"

extern u8 D_8007EA33[];
extern u8 D_8007EA34[];

// n_alMainBusPull
Acmd *midiAudio_mixMainBus(s32 sampleOffset, Acmd *p) {
    Acmd *ptr = p;
    s32 i;

    aClearBuffer(ptr++, N_AL_MAIN_L_OUT, FIXED_SAMPLE << 2);
    for (i = 0; i < D_800411F4->maxAuxBusses; i++) {
        ptr = (*D_800411F4->mainBus->handler)(sampleOffset, ptr, i);
        if (D_8007EA33[i]) {
            if (D_8007EA34[i]) {
                aMix(ptr++, 0, 0x8000, N_AL_AUX_L_OUT, N_AL_MAIN_L_OUT);
            } else {
                aMix(ptr++, 0, 0x7FFF, N_AL_AUX_L_OUT, N_AL_MAIN_R_OUT);
            }
        } else {
            if (D_8007EA34[i]) {
                aMix(ptr++, 0, 0x8000, N_AL_AUX_L_OUT, N_AL_MAIN_R_OUT);
            } else {
                aMix(ptr++, 0, 0x7FFF, N_AL_AUX_L_OUT, N_AL_MAIN_R_OUT);
            }
            aMix(ptr++, 0, 0x7FFF, N_AL_AUX_L_OUT, N_AL_MAIN_L_OUT);
        }
        if (D_800411F4->auxBus[i].unk44->fgain > 0) {
            ALLowPass *lp = D_800411F4->auxBus[i].unk44;

            if (lp->first) {
                audio_updateLowPassFilter(lp, D_800411F4->outputRate);
            }
            n_aLoadADPCM(ptr++, 32, osVirtualToPhysical(lp->fcvec.fccoef));
            n_aPoleFilter(ptr++, 0, N_AL_MAIN_L_OUT, 0, osVirtualToPhysical(lp->fstate[0]) & 0xFFFFFF);
            n_aPoleFilter(ptr++, 0, N_AL_MAIN_R_OUT, 0, osVirtualToPhysical(lp->fstate[1]) & 0xFFFFFF);
            lp->first = 0;
        }
    }
    return ptr;
}
