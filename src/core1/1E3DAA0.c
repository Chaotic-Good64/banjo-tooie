#include "core1/n_synth.h"

// alCSPSetChlFXMix
void midiPlayer_setFxMix(N_ALCSPlayer *seqp, u8 chan, u8 fxmix) {
    N_ALEvent evt;

    evt.type = AL_SEQP_MIDI_EVT;
    evt.msg.midi.ticks = 0;
    evt.msg.midi.status = AL_MIDI_ControlChange;
    evt.msg.midi.track = chan;
    evt.msg.midi.byte1 = AL_MIDI_FX1_CTRL;
    evt.msg.midi.byte2 = fxmix;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}

void midiPlayer_setVolume(N_ALCSPlayer *seqp, f32 arg1, f32 arg2) {
    N_ALEvent evt;

    evt.type = AL_SEQP_UNK24_EVT;
    evt.msg.unk24.unk0 = arg1;
    evt.msg.unk24.unk4 = arg2;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}

void midiPlayer_setChannelController(N_ALCSPlayer *seqp, u8 chan, u8 arg2) {
    N_ALEvent evt;

    evt.type = AL_SEQP_MIDI_EVT;
    evt.msg.midi.ticks = 0;
    evt.msg.midi.status = AL_MIDI_ControlChange;
    evt.msg.midi.track = chan;
    evt.msg.midi.byte1 = 0x5C;
    evt.msg.midi.byte2 = arg2;
    audio_postEvent(&seqp->evtq, &evt, 0, 0);
}
