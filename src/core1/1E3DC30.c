#include "core1/n_synth.h"

void midiPlayer_initChannels(N_ALCSPlayer *seqp) {
    s32 i;

    seqp->chanMask = 0xFFFFFFFF;
    for (i = 0; i < seqp->maxChannels; i++) {
        seqp->chanState[i].unkA = 0xFF;
        seqp->chanState[i].unk9 = 0xFF;
    }
}

void func_80026188(N_ALCSPlayer *seqp, s32 chan) {
    audio_queueMidiEvent(seqp, 0, AL_MIDI_ControlChange, chan, 0xFC, 0);
}

void midiPlayer_enableChannel(N_ALCSPlayer *seqp, s32 chan) {
    seqp->chanMask |= 1 << chan;
    audio_queueMidiEvent(seqp, 0, AL_MIDI_ControlChange, chan, 0xFC, 0xFF);
}

void midiPlayer_setChannelVolume(N_ALCSPlayer *seqp, s32 chan, u8 arg2, s32 arg3) {
    audio_queueMidiEvent(seqp, 0, AL_MIDI_ControlChange, chan, 0xFF, arg2);
}

void midiPlayer_setChannelSustain(N_ALCSPlayer *seqp, s32 chan, u8 arg2) {
    audio_queueMidiEvent(seqp, 0, AL_MIDI_ControlChange, chan, 0x41, arg2);
}

void midiPlayer_setChannelExpression(N_ALCSPlayer *seqp, s32 chan, u8 arg2) {
    audio_queueMidiEvent(seqp, 0, AL_MIDI_ControlChange, chan, 0xFC, arg2);
}
