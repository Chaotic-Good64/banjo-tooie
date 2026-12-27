#include "core1/n_synth.h"

// n_alSynAllocFX
ALFx *midiReverb_new(s16 bus, N_ALSynConfig *c, ALHeap *hp) {
    audio_initEffectsBus(&D_800411F4->auxBus[bus].fx24, c, bus, hp);
    return D_800411F4->auxBus[bus].fx24;
}
