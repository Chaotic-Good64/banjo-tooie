#include "core1/n_synth.h"

// alCents2Ratio
f32 audio_getPitchRatio(s32 cents) {
    f32 x;
    f32 ratio = 1.0f;

    if (cents >= 0) {
        x = 1.00057779f;
    } else {
        x = 0.9994225441f;
        cents = -cents;
    }
    while (cents) {
        if (cents & 1) {
            ratio *= x;
        }
        x *= x;
        cents >>= 1;
    }
    return ratio;
}

// n_alSynDelete
void audio_resetPlayerList(void) {
    D_800411F4->head = 0;
}
