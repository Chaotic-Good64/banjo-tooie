#include "core1/n_synth.h"

// The compact sequence player (n_csplayer.c in the N64 SDK), with Rare's changes: up to 32 channels, volume fades,
// a low-pass filter per channel, and messages to the game when marked notes start or stop

#define KILL_TIME 50000        // 50 ms
#define MIN_RELEASE_TIME 16000 // one frame

// Controllers added by Rare
#define N_AL_MIDI_CTRL_1A 0x1A // does nothing
#define N_AL_MIDI_CTRL_1E 0x1E // sends a message to the game
#define N_AL_MIDI_PROGRAM_BANK_CTRL 0x20
#define N_AL_MIDI_CTRL_21 0x21
#define N_AL_MIDI_CTRL_22 0x22
#define N_AL_MIDI_CTRL_23 0x23
#define N_AL_MIDI_TEMPO_CTRL 0x29
#define N_AL_MIDI_FXMIX_FLAG_CTRL 0x41
#define N_AL_MIDI_FXBUS_CTRL 0x5C
#define N_AL_MIDI_SET_VOLUME_CTRL 0xFC
#define N_AL_MIDI_FADE_TIME_CTRL 0xFD
#define N_AL_MIDI_FADE_STEP_CTRL 0xFE
#define N_AL_MIDI_FADE_CTRL 0xFF

extern s32 D_8007EA50[N_CSEQ_TRACKS]; // length of the last note of each channel

void audio_initEventQueue(ALEventQueue *evtq, N_ALEventListItem *items, s32 itemCount); // alEvtqNew
ALMicroTime audio_getNextEvent(ALEventQueue *evtq, N_ALEvent *evt); // alEvtqNextEvent
void audio_flushEvents(ALEventQueue *evtq, s16 type); // alEvtqFlushType
void midiPlayer_initChannels(N_ALCSPlayer *seqp);
void audio_addMidiPlayer(ALPlayer *client); // n_alSynAddSeqPlayer
s32 audio_allocateVoice(ALVoice *voice, ALVoiceConfig *vc); // n_alSynAllocVoice
void audio_setVoiceVolume(ALVoice *voice, s16 volume, ALMicroTime t); // n_alSynSetVol
void audioVoice_start(ALVoice *voice, N_ALWaveTable *w, f32 pitch, s16 vol, u8 pan, u8 fxmix, u8 arg6, f32 arg7, u8 arg8,
                   ALMicroTime t); // n_alSynStartVoiceParams
void audio_setPan(ALVoice *voice, u8 pan); // n_alSynSetPan
void audio_setPitch(ALVoice *voice, f32 pitch); // n_alSynSetPitch
void audio_setFxMix(ALVoice *voice, u8 fxmix); // n_alSynSetFXMix
void audio_stopVoice(ALVoice *voice); // n_alSynStopVoice
void audio_freeVoice(ALVoice *voice); // n_alSynFreeVoice
f32 audio_getSemitoneRatio(s32 semitones);
void audio_freeVoiceState(N_ALCSPlayer *seqp, ALVoice *voice); // __unmapVoice
void audio_releaseVoice(N_ALCSPlayer *seqp, ALVoice *voice, ALMicroTime deltaTime); // __seqpReleaseVoice
u8 audio_needsNoteKill(N_ALCSPlayer *seqp, ALVoice *voice, ALMicroTime killTime); // __voiceNeedsNoteKill
N_ALVoiceState *audio_allocVoiceState(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 channel, void *sound); // __mapVoice
N_ALVoiceState *audio_findVoiceByKey(N_ALCSPlayer *seqp, u8 key, u8 channel); // __lookupVoice
N_ALSound *audio_findSoundByKey(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 chan); // __lookupSoundQuick
s16 audio_getVoiceVolume(N_ALVoiceState *vs, N_ALCSPlayer *seqp); // __vsVol
u8 audio_getVoiceFxMix(N_ALVoiceState *vs, N_ALCSPlayer *seqp);
ALMicroTime audio_getVoiceReleaseTime(N_ALVoiceState *vs, ALMicroTime t); // __vsDelta
u8 audio_getVoicePan(N_ALVoiceState *vs, N_ALCSPlayer *seqp); // __vsPan
void audio_initChannels(N_ALCSPlayer *seqp, ALBank *bank); // __initFromBank
void audio_resetChannels(N_ALCSPlayer *seqp); // __initChanState
void audio_setChannelInstrument(N_ALCSPlayer *seqp, s32 instrument, s32 chan); // __setInstChanState
void audio_stopOscillators(N_ALCSPlayer *seqp, N_ALVoiceState *vs); // __seqpStopOsc
void audio_setVoicePitch(ALVoice *v, f32 arg1);
void audio_setVoiceLowPass(ALVoice *v, u8 arg1);
ALFx *audio_getEffectsBus(s16 bus); // n_alSynGetFXRef
void *audio_getLowPassFilter(s16 bus);
void audio_setEffectsParameter(ALFx *fx, s16 paramID, void *param); // n_alSynSetFXParam
void audio_setLowPassParameter(ALLowPass *lp, s16 paramID, s32 *param);
void func_8002AB30(ALVoice *voice, u8 arg1);
s32 midiSeq_getNextDelta(N_ALCSeq *seq, s32 *pDeltaTicks); // __alCSeqNextDelta
s16 func_800E9048(void);
N_ALInstrument *func_800E93AC(s32 arg0);

ALMicroTime midiPlayer_update(void *node);
void midiPlayer_readSequenceEvent(N_ALCSPlayer *seqp);
void midiPlayer_playEvent(N_ALCSPlayer *seqp, N_ALEvent *event);
void midiPlayer_updateTempo(N_ALCSPlayer *seqp, N_ALEvent *event);
void midiPlayer_insertEvent(ALEventQueue *evtq, N_ALEventListItem *item);
void midiPlayer_setTempo(N_ALCSPlayer *seqp, f32 tempo);
void midiPlayer_scheduleNextEvent(N_ALCSPlayer *seqp);

// n_alCSPNew
void midiPlayer_init(N_ALCSPlayer *seqp, ALSeqpConfig *c) {
    s32 i;
    N_ALEventListItem *items;
    N_ALVoiceState *vs;
    N_ALVoiceState *voices;
    ALHeap *hp = c->heap;

    seqp->bank = 0;
    seqp->target = NULL;
    seqp->drvr = D_800411F4;
    midiPlayer_initChannels(seqp);
    seqp->uspt = 488;
    seqp->nextDelta = 0;
    seqp->state = AL_STOPPED;
    seqp->vol = 0x7FFF;
    seqp->debugFlags = c->debugFlags;
    seqp->frameTime = AL_USEC_PER_FRAME;
    seqp->curTime = 0;
    seqp->initOsc = c->initOsc;
    seqp->updateOsc = c->updateOsc;
    seqp->stopOsc = c->stopOsc;
    seqp->unk7C = 0.0f;
    seqp->unk80 = 1.0f;
    seqp->unk84 = 0;
    seqp->voiceCount = 0;
    seqp->maxVoices = c->maxVoices;
    seqp->nextEvent.type = AL_SEQP_API_EVT; // starts the voice handler
    seqp->maxChannels = c->maxChannels;
    seqp->chanState = alHeapAlloc(hp, c->maxChannels, sizeof(N_ALChanState));
    audio_resetChannels(seqp);

    voices = alHeapAlloc(hp, c->maxVoices, sizeof(N_ALVoiceState));
    seqp->vFreeList = 0;
    for (i = 0; i < c->maxVoices; i++) {
        vs = &voices[i];
        vs->next = seqp->vFreeList;
        seqp->vFreeList = vs;
    }
    seqp->vAllocHead = 0;
    seqp->vAllocTail = 0;

    items = alHeapAlloc(hp, c->maxEvents, sizeof(N_ALEventListItem));
    audio_initEventQueue(&seqp->evtq, items, c->maxEvents);

    seqp->node.next = NULL;
    seqp->node.handler = midiPlayer_update;
    seqp->node.clientData = seqp;
    audio_addMidiPlayer(&seqp->node);
}

// __CSPVoiceHandler
ALMicroTime midiPlayer_update(void *node) {
    N_ALCSPlayer *seqp = (N_ALCSPlayer *) node;
    N_ALEvent evt;
    ALVoice *voice;
    ALMicroTime delta;
    N_ALVoiceState *vs;
    void *oscState;
    f32 oscValue;
    u8 chan;

    do {
        switch (seqp->nextEvent.type) {
            case AL_SEQ_REF_EVT:
                midiPlayer_readSequenceEvent(seqp);
                break;
            case AL_SEQP_API_EVT:
                evt.type = AL_SEQP_API_EVT;
                audio_postEvent(&seqp->evtq, &evt, seqp->frameTime, 1);
                break;
            case AL_NOTE_END_EVT:
                voice = seqp->nextEvent.msg.note.voice;
                audio_stopVoice(voice);
                audio_freeVoice(voice);
                vs = (N_ALVoiceState *) voice->clientPrivate;
                if (vs->flags) {
                    audio_stopOscillators(seqp, vs);
                }
                audio_freeVoiceState(seqp, voice);
                break;
            case AL_SEQP_ENV_EVT:
                voice = seqp->nextEvent.msg.vol.voice;
                vs = (N_ALVoiceState *) voice->clientPrivate;
                if (vs->envPhase == AL_PHASE_ATTACK) {
                    vs->envPhase = AL_PHASE_DECAY;
                }
                delta = seqp->nextEvent.msg.vol.delta;
                vs->envEndTime = seqp->curTime + delta;
                vs->envGain = seqp->nextEvent.msg.vol.vol;
                audio_setVoiceVolume(voice, audio_getVoiceVolume(vs, seqp), delta);
                break;
            case AL_TREM_OSC_EVT:
                vs = (N_ALVoiceState *) seqp->nextEvent.msg.osc.vs;
                oscState = seqp->nextEvent.msg.osc.oscState;
                delta = (*seqp->updateOsc)(oscState, &oscValue);
                vs->tremelo = (u8) oscValue;
                audio_setVoiceVolume(&vs->voice, audio_getVoiceVolume(vs, seqp), audio_getVoiceReleaseTime(vs, seqp->curTime));
                evt.type = AL_TREM_OSC_EVT;
                evt.msg.osc.vs = (struct ALVoiceState_s *) vs;
                evt.msg.osc.oscState = oscState;
                audio_postEvent(&seqp->evtq, &evt, delta, 0);
                break;
            case AL_VIB_OSC_EVT:
                vs = (N_ALVoiceState *) seqp->nextEvent.msg.osc.vs;
                oscState = seqp->nextEvent.msg.osc.oscState;
                chan = seqp->nextEvent.msg.osc.chan;
                delta = (*seqp->updateOsc)(oscState, &oscValue);
                vs->vibrato = oscValue;
                audio_setPitch(&vs->voice, vs->pitch * vs->vibrato * seqp->chanState[chan].pitchBend);
                if (seqp->chanState[chan].unk11) {
                    audio_setVoicePitch(&vs->voice, 440.0f * audio_getSemitoneRatio(seqp->chanState[chan].unk12 + (vs->key - vs->sound->keyMap.keyBase) - 64) * seqp->chanState[chan].pitchBend * vs->vibrato);
                }
                evt.type = AL_VIB_OSC_EVT;
                evt.msg.osc.vs = (struct ALVoiceState_s *) vs;
                evt.msg.osc.oscState = oscState;
                evt.msg.osc.chan = chan;
                audio_postEvent(&seqp->evtq, &evt, delta, 0);
                break;
            case AL_SEQP_MIDI_EVT:
            case AL_CSP_NOTEOFF_EVT:
                midiPlayer_playEvent(seqp, &seqp->nextEvent);
                break;
            case AL_SEQP_META_EVT:
                midiPlayer_updateTempo(seqp, &seqp->nextEvent);
                break;
            case AL_SEQP_VOL_EVT:
                seqp->vol = seqp->nextEvent.msg.spvol.vol;
                for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                    audio_setVoiceVolume(&vs->voice, audio_getVoiceVolume(vs, seqp), audio_getVoiceReleaseTime(vs, seqp->curTime));
                }
                break;
            case AL_SEQP_UNK24_EVT:
                seqp->unk7C = seqp->nextEvent.msg.unk24.unk0;
                seqp->unk80 = seqp->nextEvent.msg.unk24.unk4;
                for (vs = seqp->vAllocHead; vs != 0;) {
                    if (vs->envPhase != AL_PHASE_RELEASE) {
                        audio_setFxMix(&vs->voice, audio_getVoiceFxMix(vs, seqp));
                    }
                    vs = vs->next;
                }
                break;
            case AL_SEQP_FX_PARAM_EVT:
                if (seqp->nextEvent.msg.fxParam.param < 8) {
                    ALFx *fx = audio_getEffectsBus(seqp->nextEvent.msg.fxParam.bus);

                    if (fx) {
                        audio_setEffectsParameter(fx, (seqp->nextEvent.msg.fxParam.section << 3) | (seqp->nextEvent.msg.fxParam.param & 7), &seqp->nextEvent.msg.fxParam.value);
                    }
                } else {
                    ALLowPass *lp = audio_getLowPassFilter(seqp->nextEvent.msg.fxParam.bus);

                    if (lp) {
                        audio_setLowPassParameter(lp, seqp->nextEvent.msg.fxParam.param, &seqp->nextEvent.msg.fxParam.value);
                    }
                }
                break;
            case AL_SEQP_PLAY_EVT:
                if (seqp->state != AL_PLAYING) {
                    seqp->state = AL_PLAYING;
                    midiPlayer_scheduleNextEvent(seqp);
                }
                break;
            case AL_SEQP_STOP_EVT:
                if (seqp->state == AL_STOPPING) {
                    for (vs = seqp->vAllocHead; vs != 0; vs = seqp->vAllocHead) {
                        audio_stopVoice(&vs->voice);
                        audio_freeVoice(&vs->voice);
                        if (vs->flags) {
                            audio_stopOscillators(seqp, vs);
                        }
                        audio_freeVoiceState(seqp, &vs->voice);
                    }
                    seqp->state = AL_STOPPED;
                }
                break;
            case AL_SEQP_STOPPING_EVT:
                if (seqp->state == AL_PLAYING) {
                    audio_flushEvents(&seqp->evtq, AL_SEQ_REF_EVT);
                    audio_flushEvents(&seqp->evtq, AL_CSP_NOTEOFF_EVT);
                    audio_flushEvents(&seqp->evtq, AL_SEQP_MIDI_EVT);
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (audio_needsNoteKill(seqp, &vs->voice, KILL_TIME)) {
                            audio_releaseVoice(seqp, &vs->voice, KILL_TIME);
                        }
                    }
                    for (chan = 0; chan < N_CSEQ_TRACKS; chan++) {
                        seqp->chanState[chan].unk9 = seqp->chanState[chan].unkA;
                        if (seqp->chanState[chan].unk9 == 0) {
                            seqp->chanMask &= (1 << chan) ^ 0xFFFFFFFF;
                        } else {
                            seqp->chanMask |= 1 << chan;
                        }
                    }
                    seqp->state = AL_STOPPING;
                    evt.type = AL_SEQP_STOP_EVT;
                    audio_postEvent(&seqp->evtq, &evt, AL_EVTQ_END, 0);
                }
                break;
            case AL_SEQP_PRIORITY_EVT:
                chan = seqp->nextEvent.msg.sppriority.chan;
                seqp->chanState[chan].priority = seqp->nextEvent.msg.sppriority.priority;
                break;
            case AL_SEQP_SEQ_EVT:
                seqp->target = seqp->nextEvent.msg.spseq.seq;
                seqp->chanMask = 0xFFFFFFFF;
                audio_initChannels(seqp, seqp->bank);
                break;
            case AL_SEQP_BANK_EVT:
                break;
            case AL_SEQ_END_EVT:
            case AL_TEMPO_EVT:
            case AL_SEQ_MIDI_EVT:
                break;
        }
        seqp->nextDelta = audio_getNextEvent(&seqp->evtq, &seqp->nextEvent);
    } while (seqp->nextDelta == 0);

    seqp->curTime += seqp->nextDelta;
    return seqp->nextDelta;
}

// __CSPHandleNextSeqEvent
void midiPlayer_readSequenceEvent(N_ALCSPlayer *seqp) {
    N_ALEvent evt;

    if (seqp->target == NULL) {
        return;
    }
    midiSeq_getNextEvent(seqp->target, &evt, 1);
    switch (evt.type) {
        case AL_SEQ_MIDI_EVT:
            midiPlayer_playEvent(seqp, &evt);
            midiPlayer_scheduleNextEvent(seqp);
            break;
        case AL_TEMPO_EVT:
            midiPlayer_updateTempo(seqp, &evt);
            midiPlayer_scheduleNextEvent(seqp);
            break;
        case AL_SEQ_END_EVT:
            seqp->state = AL_STOPPING;
            evt.type = AL_SEQP_STOP_EVT;
            audio_postEvent(&seqp->evtq, &evt, AL_EVTQ_END, 0);
            break;
        case AL_TRACK_END:
        case AL_CSP_LOOPSTART:
        case AL_CSP_LOOPEND:
            midiPlayer_scheduleNextEvent(seqp);
            break;
        default:
            break;
    }
}

// Updates the volume of a channel's voices
void midiPlayer_updateChannelVolume(N_ALCSPlayer *seqp, u8 chan) {
    N_ALVoiceState *vs;
    s16 vol;

    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
        if (vs->channel == chan && vs->envPhase != AL_PHASE_RELEASE) {
            vol = audio_getVoiceVolume(vs, seqp);
            audio_setVoiceVolume(&vs->voice, vol, audio_getVoiceReleaseTime(vs, seqp->curTime));
        }
    }
}

// Updates the low-pass filter of a channel's voices
void midiPlayer_updateChannelFilter(N_ALCSPlayer *seqp, u8 chan) {
    N_ALVoiceState *vs;
    s16 lowPass;
    s8 offset = (s8) seqp->chanState[chan].unk12 - 64;
    f32 pitchBend = seqp->chanState[chan].pitchBend;

    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
        if (vs->channel == chan) {
            lowPass = seqp->chanState[chan].unk11;
            audio_setVoiceLowPass(&vs->voice, lowPass);
            if (lowPass) {
                audio_setVoicePitch(&vs->voice, audio_getSemitoneRatio(vs->key - vs->sound->keyMap.keyBase + offset) * 440.0f * pitchBend);
            }
        }
    }
}

// __CSPHandleMIDIMsg
void midiPlayer_playEvent(N_ALCSPlayer *seqp, N_ALEvent *event) {
    ALVoice *voice;
    N_ALVoiceState *vs;
    s32 status;
    u8 chan;
    u8 key;
    u8 vel;
    u8 byte1;
    u8 byte2;
    N_ALMIDIEvent *midi = &event->msg.midi;
    s16 vol;
    N_ALEvent evt;
    ALMicroTime deltaTime;
    N_ALVoiceState *vstate;
    ALPan pan;
    N_ALChanState *cs;
    s32 temp;

    status = midi->status & AL_MIDI_StatusMask;
    chan = midi->track;
    byte1 = key = midi->byte1;
    byte2 = vel = midi->byte2;

    switch (status) {
        case AL_MIDI_NoteOn:
            if (vel != 0) {
                ALVoiceConfig config;
                N_ALSound *sound;
                s16 cents;
                f32 pitch;
                f32 oscValue;
                u8 fxmix;
                u8 lowPass;
                f32 frequency;
                void *oscState = 0;
                N_ALInstrument *inst;

                if (seqp->state != AL_PLAYING || !(seqp->chanMask & (1 << chan))) {
                    if (midi->duration) {
                        evt.type = AL_CSP_NOTEOFF_EVT;
                        evt.msg.midi.status = AL_MIDI_NoteOff;
                        evt.msg.midi.track = chan;
                        evt.msg.midi.byte1 = key;
                        evt.msg.midi.byte2 = 0;
                        deltaTime = seqp->uspt * midi->duration;
                        D_8007EA50[chan] = deltaTime;
                        audio_postEvent(&seqp->evtq, &evt, deltaTime, 0);
                    }
                    break;
                }
                cs = &seqp->chanState[chan];
                sound = audio_findSoundByKey(seqp, key, vel, chan);
                if (!sound) {
                    return;
                }
                config.priority = cs->priority;
                config.fxBus = cs->fxBus;
                config.unityPitch = 0;
                vstate = audio_allocVoiceState(seqp, key, vel, chan, sound);
                if (!vstate) {
                    return;
                }
                voice = &vstate->voice;
                audio_allocateVoice(voice, &config);

                vstate->instrument = seqp->chanState[chan].instrument;
                vstate->soundIndex = seqp->chanState[chan].soundIndex;
                vstate->sound = sound;
                vstate->envPhase = AL_PHASE_ATTACK;
                if (cs->sustain > AL_SUSTAIN) {
                    vstate->phase = AL_PHASE_SUSTAIN;
                } else {
                    vstate->phase = AL_PHASE_NOTEON;
                }
                cents = (key - sound->keyMap.keyBase) * 100 + sound->keyMap.detune;
                if (cs->unk24) {
                    cents += cs->detune;
                }
                vstate->pitch = audio_getPitchRatio(cents);
                if (cs->unk24) {
                    vstate->envGain = cs->attackVolume;
                    vstate->envEndTime = seqp->curTime + cs->attackTime;
                } else {
                    vstate->envGain = sound->attackVolume;
                    vstate->envEndTime = seqp->curTime + sound->attackTime;
                }

                // tremolo and vibrato
                vstate->flags = 0;
                if (cs->unk24) {
                    temp = cs->tremType;
                } else {
                    inst = func_800E93AC(seqp->chanState[chan].instrument);
                    temp = inst->tremType;
                }
                oscValue = (f32) AL_VOL_FULL;
                if (temp) {
                    if (seqp->initOsc) {
                        if (cs->unk24) {
                            deltaTime = (*seqp->initOsc)(&oscState, &oscValue, cs->tremType, cs->tremRate, cs->tremDepth, cs->tremDelay, cs->unk31);
                        } else {
                            deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->tremType, inst->tremRate, inst->tremDepth, inst->tremDelay, cs->unk31);
                        }
                        if (deltaTime) {
                            evt.type = AL_TREM_OSC_EVT;
                            evt.msg.osc.vs = (struct ALVoiceState_s *) vstate;
                            evt.msg.osc.oscState = oscState;
                            audio_postEvent(&seqp->evtq, &evt, deltaTime, 0);
                            vstate->flags |= 1;
                            vstate->tremOscState = oscState;
                        }
                    }
                }
                vstate->tremelo = (u8) oscValue;

                oscValue = 1.0f;
                if (cs->unk24) {
                    temp = cs->vibType;
                } else {
                    temp = inst->vibType;
                }
                if (temp) {
                    if (seqp->initOsc) {
                        if (cs->unk24) {
                            deltaTime = (*seqp->initOsc)(&oscState, &oscValue, cs->vibType, cs->vibRate, cs->vibDepth, cs->vibDelay, cs->unk31);
                        } else {
                            deltaTime = (*seqp->initOsc)(&oscState, &oscValue, inst->vibType, inst->vibRate, inst->vibDepth, inst->vibDelay, cs->unk31);
                        }
                        if (deltaTime) {
                            evt.type = AL_VIB_OSC_EVT;
                            evt.msg.osc.vs = (struct ALVoiceState_s *) vstate;
                            evt.msg.osc.oscState = oscState;
                            evt.msg.osc.chan = chan;
                            audio_postEvent(&seqp->evtq, &evt, deltaTime, 0);
                            vstate->flags |= 2;
                            vstate->vibOscState = oscState;
                        }
                    }
                }
                vstate->vibrato = oscValue;

                pitch = vstate->pitch * cs->pitchBend * vstate->vibrato;
                fxmix = audio_getVoiceFxMix(vstate, seqp);
                lowPass = cs->unk11;
                if (lowPass) {
                    frequency = audio_getSemitoneRatio(cents / 100 + cs->unk12 - 64) * 440.0f * cs->pitchBend;
                } else {
                    frequency = 127.0f;
                }
                pan = audio_getVoicePan(vstate, seqp);
                vol = audio_getVoiceVolume(vstate, seqp);
                if (cs->unk24) {
                    deltaTime = cs->attackTime;
                } else {
                    deltaTime = sound->attackTime;
                }
                audioVoice_start(voice, &sound->wavetable, pitch, vol, pan, fxmix, lowPass, frequency, cs->unk13, deltaTime);

                evt.type = AL_SEQP_ENV_EVT;
                evt.msg.vol.voice = voice;
                if (cs->unk24) {
                    evt.msg.vol.vol = cs->decayVolume;
                    evt.msg.vol.delta = cs->decayTime;
                } else {
                    evt.msg.vol.vol = sound->decayVolume;
                    evt.msg.vol.delta = sound->decayTime;
                }
                audio_postEvent(&seqp->evtq, &evt, deltaTime, 0);

                if (midi->duration) {
                    evt.type = AL_CSP_NOTEOFF_EVT;
                    evt.msg.midi.status = AL_MIDI_NoteOff;
                    evt.msg.midi.track = chan;
                    evt.msg.midi.byte1 = key;
                    evt.msg.midi.byte2 = 0;
                    deltaTime = seqp->uspt * midi->duration;
                    D_8007EA50[chan] = deltaTime;
                    audio_postEvent(&seqp->evtq, &evt, deltaTime, 0);
                }
                if ((cs->unk10 & 1) && seqp->unk84) {
                    osSendMesg(seqp->unk84, (OSMesg) ((D_8007EA50[chan] & 0xFFFFFF00) | (cs->unk10 >> 2)), OS_MESG_NOBLOCK);
                }
                break;
            }
            // fall through: a note on with velocity 0 is a note off

        case AL_MIDI_NoteOff:
            vstate = audio_findVoiceByKey(seqp, key, chan);
            if (!vstate) {
                return;
            }
            cs = &seqp->chanState[chan];
            if (vstate->phase == AL_PHASE_SUSTAIN) {
                vstate->phase = AL_PHASE_SUSTREL;
            } else {
                vstate->phase = AL_PHASE_RELEASE;
                if (cs->unk24) {
                    audio_releaseVoice(seqp, &vstate->voice, cs->releaseTime);
                } else {
                    audio_releaseVoice(seqp, &vstate->voice, vstate->sound->releaseTime);
                }
            }
            if ((cs->unk10 & 2) && seqp->unk84) {
                osSendMesg(seqp->unk84, (OSMesg) ((key << 16) | 8 | (cs->unk10 >> 2)), OS_MESG_NOBLOCK);
            }
            break;

        case AL_MIDI_PolyKeyPressure:
            vstate = audio_findVoiceByKey(seqp, key, chan);
            if (!vstate) {
                return;
            }
            vstate->velocity = byte2;
            audio_setVoiceVolume(&vstate->voice, audio_getVoiceVolume(vstate, seqp), audio_getVoiceReleaseTime(vstate, seqp->curTime));
            break;

        case AL_MIDI_ChannelPressure:
            for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                if (vs->channel == chan) {
                    vs->velocity = byte1;
                    audio_setVoiceVolume(&vs->voice, audio_getVoiceVolume(vs, seqp), audio_getVoiceReleaseTime(vs, seqp->curTime));
                }
            }
            break;

        case AL_MIDI_ControlChange:
            switch (byte1) {
                case AL_MIDI_PAN_CTRL:
                    seqp->chanState[chan].pan = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan) {
                            pan = audio_getVoicePan(vs, seqp);
                            audio_setPan(&vs->voice, pan);
                        }
                    }
                    break;
                case N_AL_MIDI_FADE_TIME_CTRL:
                    seqp->chanState[chan].unkB = byte2;
                    break;
                case N_AL_MIDI_FADE_CTRL:
                    if (seqp->chanState[chan].unkB == 0) {
                        seqp->chanState[chan].unkB = 0x88;
                    }
                    if (seqp->chanState[chan].unkA != byte2) {
                        f32 distance = byte2 - seqp->chanState[chan].unk9;
                        f32 step = distance / (seqp->chanState[chan].unkB & 0x7F);

                        if (step < 0.0f) {
                            step = -step;
                        }
                        seqp->chanState[chan].unkC = step;
                        if (seqp->chanState[chan].unkA == seqp->chanState[chan].unk9) {
                            seqp->chanState[chan].unkA = byte2;
                        } else {
                            // a fade is already running
                            seqp->chanState[chan].unkA = byte2;
                            break;
                        }
                    } else {
                        break;
                    }
                    midi->byte1 = N_AL_MIDI_FADE_STEP_CTRL;
                    // fall through
                case N_AL_MIDI_FADE_STEP_CTRL: {
                    u8 volume = seqp->chanState[chan].unk9;
                    u8 target = seqp->chanState[chan].unkA;
                    s32 distance;
                    s32 step;
                    f32 rate = seqp->chanState[chan].unkC;
                    f32 time;

                    vel = seqp->chanState[chan].unkB;
                    distance = target - volume;
                    if (distance > 0) {
                        if (seqp->chanState[chan].unkB & 0x80) {
                            rate *= 2.0f;
                        }
                        step = rate;
                        if (step == 0) {
                            step = 1;
                            time = 1.0f / rate;
                        } else {
                            time = step / rate;
                        }
                        if (distance > step) {
                            distance = step;
                        }
                    } else {
                        step = rate;
                        if (step == 0) {
                            step = 1;
                            time = rate;
                        } else {
                            time = step / rate;
                        }
                        step = -step;
                        if (distance < step) {
                            distance = step;
                        }
                    }
                    volume += distance;
                    seqp->chanState[chan].unk9 = volume;
                    if (volume != target) {
                        audio_postEvent(&seqp->evtq, event, seqp->uspt * 100 * time, 0);
                    }
                    if (volume) {
                        seqp->chanMask |= 1 << chan;
                    } else {
                        seqp->chanMask &= ~(1 << chan);
                    }
                    midiPlayer_updateChannelVolume(seqp, chan);
                    break;
                }
                case N_AL_MIDI_SET_VOLUME_CTRL:
                    seqp->chanState[chan].unk9 = byte2;
                    seqp->chanState[chan].unkA = byte2;
                    if (byte2 == 0) {
                        seqp->chanMask &= (1 << chan) ^ 0xFFFFFFFF;
                    } else {
                        seqp->chanMask |= 1 << chan;
                    }
                    midiPlayer_updateChannelVolume(seqp, chan);
                    break;
                case N_AL_MIDI_CTRL_21:
                    seqp->chanState[chan].unk11 = byte2;
                    midiPlayer_updateChannelFilter(seqp, chan);
                    break;
                case N_AL_MIDI_CTRL_22:
                    seqp->chanState[chan].unk12 = byte2;
                    midiPlayer_updateChannelFilter(seqp, chan);
                    break;
                case N_AL_MIDI_CTRL_23:
                    seqp->chanState[chan].unk13 = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan) {
                            func_8002AB30(&vs->voice, byte2);
                        }
                    }
                    break;
                case N_AL_MIDI_CTRL_1E:
                    if (seqp->unk84) {
                        osSendMesg(seqp->unk84, (OSMesg) ((byte2 & 7) | 0x10 | ((seqp->node.samplesLeft << 5) & 0xFFFFFF00)), OS_MESG_NOBLOCK);
                    }
                    break;
                case AL_MIDI_VOLUME_CTRL:
                    seqp->chanState[chan].vol = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan && vs->envPhase != AL_PHASE_RELEASE) {
                            vol = audio_getVoiceVolume(vs, seqp);
                            audio_setVoiceVolume(&vs->voice, vol, audio_getVoiceReleaseTime(vs, seqp->curTime));
                        }
                    }
                    break;
                case AL_MIDI_PRIORITY_CTRL:
                    seqp->chanState[chan].priority = byte2;
                    break;
                case AL_MIDI_SUSTAIN_CTRL:
                    seqp->chanState[chan].sustain = byte2;
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan && vs->phase != AL_PHASE_RELEASE) {
                            if (byte2 > AL_SUSTAIN) {
                                if (vs->phase == AL_PHASE_NOTEON) {
                                    vs->phase = AL_PHASE_SUSTAIN;
                                }
                            } else {
                                if (vs->phase == AL_PHASE_SUSTAIN) {
                                    vs->phase = AL_PHASE_NOTEON;
                                } else if (vs->phase == AL_PHASE_SUSTREL) {
                                    vs->phase = AL_PHASE_RELEASE;
                                    if (cs->unk24) {
                                        audio_releaseVoice(seqp, &vs->voice, (seqp->chanState[chan].releaseTime < MIN_RELEASE_TIME) ? MIN_RELEASE_TIME : seqp->chanState[chan].releaseTime);
                                    } else {
                                        audio_releaseVoice(seqp, &vs->voice, (vstate->sound->releaseTime < MIN_RELEASE_TIME) ? MIN_RELEASE_TIME : vstate->sound->releaseTime);
                                    }
                                }
                            }
                        }
                    }
                    break;
                case AL_MIDI_FX1_CTRL:
                    seqp->chanState[chan].fxmix = (seqp->chanState[chan].fxmix & 0x80) | byte2;
                    byte2 = seqp->chanState[chan].fxmix >> 7;
                    // fall through
                case N_AL_MIDI_FXMIX_FLAG_CTRL:
                    seqp->chanState[chan].fxmix = (seqp->chanState[chan].fxmix & 0x7F) | (byte2 << 7);
                    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                        if (vs->channel == chan && vs->envPhase != AL_PHASE_RELEASE) {
                            audio_setFxMix(&vs->voice, seqp->chanState[chan].fxmix);
                        }
                    }
                    break;
                case N_AL_MIDI_FXBUS_CTRL:
                    if (byte2 < D_800411F4->maxAuxBusses) {
                        seqp->chanState[chan].fxBus = byte2;
                    }
                    break;
                case N_AL_MIDI_CTRL_1A:
                    break;
                case N_AL_MIDI_PROGRAM_BANK_CTRL:
                    seqp->chanState[chan].programBank = byte2;
                    break;
                case N_AL_MIDI_TEMPO_CTRL: {
                    s32 tempo = seqp->uspt / seqp->target->qnpt;

                    tempo = 60000000 / tempo;
                    tempo += byte2 - 64;
                    midiPlayer_setTempo(seqp, 60000000 / tempo);
                    break;
                }
                default:
                    break;
            }
            break;

        case AL_MIDI_ProgramChange:
            temp = (seqp->chanState[chan].programBank << 7) + key;
            if (temp < func_800E9048()) {
                audio_setChannelInstrument(seqp, temp, chan);
            } else {
            }
            break;

        case AL_MIDI_PitchBendChange: {
            s32 bendVal;
            f32 bendRatio;
            s32 cents;

            bendVal = ((byte2 << 7) + byte1) - 8192;
            cents = (seqp->chanState[chan].bendRange * bendVal) / 8192;
            bendRatio = audio_getPitchRatio(cents);
            seqp->chanState[chan].pitchBend = bendRatio;
            for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
                if (vs->channel == chan) {
                    audio_setPitch(&vs->voice, vs->pitch * bendRatio * vs->vibrato);
                    if (seqp->chanState[chan].unk11) {
                        audio_setVoicePitch(&vs->voice, audio_getSemitoneRatio(seqp->chanState[chan].unk12 + (vs->key - vs->sound->keyMap.keyBase) - 64) * 440.0f * bendRatio * vs->vibrato);
                    }
                }
            }
            break;
        }

        default:
            break;
    }
}

// __CSPHandleMetaMsg
void midiPlayer_updateTempo(N_ALCSPlayer *seqp, N_ALEvent *event) {
    ALTempoEvent *tevt = &event->msg.tempo;
    s32 tempo;
    s32 oldUspt;
    u32 ticks;
    ALMicroTime tempDelta;
    ALMicroTime curDelta = 0;
    N_ALEventListItem *thisNode;
    N_ALEventListItem *nextNode;
    N_ALEventListItem *firstTemp = 0;

    if (event->msg.tempo.status == AL_MIDI_Meta) {
        if (event->msg.tempo.type == AL_MIDI_META_TEMPO) {
            oldUspt = seqp->uspt;
            tempo = (tevt->byte1 << 16) | (tevt->byte2 << 8) | (tevt->byte3 << 0);
            midiPlayer_setTempo(seqp, (f32) tempo);

            // take the note-offs out of the queue, with their times counted from now
            thisNode = (N_ALEventListItem *) seqp->evtq.allocList.next;
            while (thisNode) {
                curDelta += thisNode->delta;
                nextNode = (N_ALEventListItem *) thisNode->node.next;
                if (thisNode->evt.type == AL_CSP_NOTEOFF_EVT) {
                    audio_removeLink((ALLink *) thisNode);
                    if (firstTemp) {
                        audio_insertLinkAfter((ALLink *) thisNode, (ALLink *) firstTemp);
                    } else {
                        thisNode->node.next = 0;
                        thisNode->node.prev = 0;
                        firstTemp = thisNode;
                    }
                    tempDelta = curDelta;
                    if (nextNode) {
                        curDelta -= thisNode->delta;
                        nextNode->delta += thisNode->delta;
                    }
                    thisNode->delta = tempDelta;
                }
                thisNode = nextNode;
            }

            // and put them back at the new tempo
            thisNode = firstTemp;
            while (thisNode) {
                nextNode = (N_ALEventListItem *) thisNode->node.next;
                ticks = thisNode->delta / oldUspt;
                thisNode->delta = ticks * seqp->uspt;
                midiPlayer_insertEvent(&seqp->evtq, thisNode);
                thisNode = nextNode;
            }
        }
    }
}

// __CSPRepostEvent
void midiPlayer_insertEvent(ALEventQueue *evtq, N_ALEventListItem *item) {
    OSIntMask mask;
    ALLink *node;
    N_ALEventListItem *nextItem;

    mask = osSetIntMask(OS_IM_NONE);
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            audio_insertLinkAfter((ALLink *) item, node);
            break;
        } else {
            nextItem = (N_ALEventListItem *) node->next;
            if (item->delta < nextItem->delta) {
                nextItem->delta -= item->delta;
                audio_insertLinkAfter((ALLink *) item, node);
                break;
            }
            item->delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

// __setUsptFromTempo
void midiPlayer_setTempo(N_ALCSPlayer *seqp, f32 tempo) {
    if (seqp->target) {
        seqp->uspt = (s32) ((f32) tempo * seqp->target->qnpt);
    } else {
        seqp->uspt = 488;
    }
}

// __CSPPostNextSeqEvent
void midiPlayer_scheduleNextEvent(N_ALCSPlayer *seqp) {
    N_ALEvent evt;
    s32 deltaTicks;

    if (seqp->state != AL_PLAYING || seqp->target == NULL) {
        return;
    }
    if (!midiSeq_getNextDelta(seqp->target, &deltaTicks)) {
        return;
    }
    evt.type = AL_SEQ_REF_EVT;
    audio_postEvent(&seqp->evtq, &evt, deltaTicks * seqp->uspt, 0);
}

void midiPlayer_setMaxVoices(N_ALCSPlayer *seqp, u8 maxVoices) {
    seqp->maxVoices = maxVoices;
}
