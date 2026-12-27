#include "core1/n_synth.h"

// n_alSynSetPriority
void midiVoice_setPriority(ALVoice *voice, s16 priority) {
    voice->priority = priority;
}
