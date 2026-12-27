#include "core1/n_synth.h"

// Voice handling of the compressed MIDI sequence player and a few synthesizer calls
// (n_csplayer.c, n_synsetpitch.c, n_synsetfxmix.c, n_syngetfxref.c, n_synsetfxparam.c in the N64 SDK)

void audio_setVoiceVolume(ALVoice *v, s16 volume, ALMicroTime t);
void midiVoice_setPriority(ALVoice *v, s16 priority);
s16 func_800E9054(s32 arg0);
void func_800E9070(void *arg0, s32 arg1);
void func_800E90A4(void *arg0, s32 arg1);
N_ALSound *func_800E9300(s32 arg0, s32 arg1);
N_ALInstrument *func_800E93AC(s32 arg0);

void audio_initChannel(N_ALCSPlayer *seqp, s32 chan);
void audio_setChannelInstrument(N_ALCSPlayer *seqp, s32 instrument, s32 chan);

// __unmapVoice
void audio_freeVoiceState(N_ALCSPlayer *seqp, ALVoice *voice) {
    N_ALVoiceState *prev = 0;
    N_ALVoiceState *vs;

    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
        if (&vs->voice == voice) {
            if (prev) {
                prev->next = vs->next;
            } else {
                seqp->vAllocHead = vs->next;
            }
            if (vs == seqp->vAllocTail) {
                seqp->vAllocTail = prev;
            }
            func_800E90A4(vs->sound, 1);
            vs->next = seqp->vFreeList;
            seqp->vFreeList = vs;
            seqp->voiceCount--;
            return;
        }
        prev = vs;
    }
}

// __seqpReleaseVoice
void audio_releaseVoice(N_ALCSPlayer *seqp, ALVoice *voice, ALMicroTime deltaTime) {
    N_ALEvent evt;
    N_ALVoiceState *vs = (N_ALVoiceState *) voice->clientPrivate;

    if (vs->envPhase == AL_PHASE_ATTACK) {
        ALLink *thisNode;
        ALLink *nextNode;
        N_ALEventListItem *thisItem;
        N_ALEventListItem *nextItem;

        thisNode = seqp->evtq.allocList.next;
        while (thisNode != 0) {
            nextNode = thisNode->next;
            thisItem = (N_ALEventListItem *) thisNode;
            nextItem = (N_ALEventListItem *) nextNode;
            if (thisItem->evt.type == AL_SEQP_ENV_EVT) {
                if (thisItem->evt.msg.vol.voice == voice) {
                    if (nextItem) {
                        nextItem->delta += thisItem->delta;
                    }
                    audio_removeLink(thisNode);
                    audio_insertLinkAfter(thisNode, &seqp->evtq.freeList);
                }
            }
            thisNode = nextNode;
        }
    }
    vs->velocity = 0;
    vs->envPhase = AL_PHASE_RELEASE;
    vs->envGain = 0;
    vs->envEndTime = seqp->curTime + deltaTime;
    midiVoice_setPriority(voice, 0);
    audio_setVoiceVolume(voice, 0, deltaTime);
    evt.type = AL_NOTE_END_EVT;
    evt.msg.note.voice = voice;
    deltaTime += 32000;
    audio_postEvent(&seqp->evtq, &evt, deltaTime, 0);
}

// __voiceNeedsNoteKill
u8 audio_needsNoteKill(N_ALCSPlayer *seqp, ALVoice *voice, ALMicroTime killTime) {
    ALLink *thisNode;
    ALLink *nextNode;
    N_ALEventListItem *thisItem;
    ALMicroTime itemTime = 0;
    u8 needsNoteKill = TRUE;

    thisNode = seqp->evtq.allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        thisItem = (N_ALEventListItem *) thisNode;
        itemTime += thisItem->delta;
        if (thisItem->evt.type == AL_NOTE_END_EVT) {
            if (thisItem->evt.msg.note.voice == voice) {
                if (itemTime > killTime) {
                    if ((N_ALEventListItem *) nextNode) {
                        ((N_ALEventListItem *) nextNode)->delta += thisItem->delta;
                    }
                    audio_removeLink(thisNode);
                    audio_insertLinkAfter(thisNode, &seqp->evtq.freeList);
                } else {
                    needsNoteKill = FALSE;
                }
                break;
            }
        }
        thisNode = nextNode;
    }
    return needsNoteKill;
}

// __mapVoice
N_ALVoiceState *audio_allocVoiceState(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 channel, void *sound) {
    N_ALVoiceState *vs = seqp->vFreeList;

    if (seqp->voiceCount > seqp->maxVoices) {
        return 0;
    }
    if (vs) {
        seqp->vFreeList = vs->next;
        vs->next = 0;
        if (!seqp->vAllocHead) {
            seqp->vAllocHead = vs;
        } else {
            seqp->vAllocTail->next = vs;
        }
        seqp->vAllocTail = vs;
        vs->channel = channel;
        vs->key = key;
        vs->velocity = vel;
        vs->voice.clientPrivate = vs;
        vs->envEndTime = 0;
        seqp->voiceCount++;
        func_800E9070(sound, 1);
    }
    return vs;
}

// __lookupVoice
N_ALVoiceState *audio_findVoiceByKey(N_ALCSPlayer *seqp, u8 key, u8 channel) {
    N_ALVoiceState *vs;

    for (vs = seqp->vAllocHead; vs != 0; vs = vs->next) {
        if (vs->key == key && vs->channel == channel && vs->phase != AL_PHASE_RELEASE && vs->phase != AL_PHASE_SUSTREL) {
            return vs;
        }
    }
    return 0;
}

// __lookupSoundQuick: binary search, the sounds of an instrument are sorted by key and velocity
N_ALSound *audio_findSoundByKey(N_ALCSPlayer *seqp, u8 key, u8 vel, u8 chan) {
    s32 instrument = seqp->chanState[chan].instrument;
    s32 l = 1;
    s32 r = func_800E9054(instrument);
    s32 i;
    ALKeyMap *keyMap;
    N_ALSound *sound;

    while (r >= l) {
        i = (l + r) / 2;
        sound = func_800E9300(instrument, i - 1);
        keyMap = &sound->keyMap;
        if (key >= keyMap->keyMin && key <= keyMap->keyMax && vel >= keyMap->velocityMin && vel <= keyMap->velocityMax) {
            seqp->chanState[chan].soundIndex = i - 1;
            return sound;
        } else if (key < keyMap->keyMin || (vel < keyMap->velocityMin && key <= keyMap->keyMax)) {
            r = i - 1;
        } else {
            l = i + 1;
        }
    }
    return 0;
}

// __vsVol
s16 audio_getVoiceVolume(N_ALVoiceState *vs, N_ALCSPlayer *seqp) {
    u32 t1;
    u32 t2;

    t1 = (vs->tremelo * vs->velocity * vs->envGain) >> 6;
    t2 = (vs->sound->sampleVolume * seqp->vol * seqp->chanState[vs->channel].vol) >> 14;
    if (seqp->chanState[vs->channel].unk9 != 0xFF) {
        t2 = (seqp->chanState[vs->channel].unk9 * t2 + 1) >> 8;
    }
    t1 *= t2;
    t1 >>= 15;
    return (s16) t1;
}

// Effect mix of a voice, scaled by the player's own mix; the top bit is a flag
u8 audio_getVoiceFxMix(N_ALVoiceState *vs, N_ALCSPlayer *seqp) {
    s32 flag = seqp->chanState[vs->channel].fxmix & 0x80;
    s32 mix = ((seqp->chanState[vs->channel].fxmix & 0x7F) + (s32) (seqp->unk7C * 127.0f)) * seqp->unk80;

    return (((mix >= 0x80) ? 0x7F : mix) < 0 ? 0 : ((mix >= 0x80) ? 0x7F : mix)) | flag;
}

// __vsDelta
ALMicroTime audio_getVoiceReleaseTime(N_ALVoiceState *vs, ALMicroTime t) {
    s32 delta = vs->envEndTime - t;

    if (delta >= 0) {
        return delta;
    } else {
        return 1000;
    }
}

// __vsPan
u8 audio_getVoicePan(N_ALVoiceState *vs, N_ALCSPlayer *seqp) {
    s32 pan = seqp->chanState[vs->channel].pan + vs->sound->samplePan - AL_PAN_CENTER;

    pan = (pan > 0) ? pan : 0;
    pan = (pan < 0x7F) ? pan : 0x7F;
    return (u8) pan;
}

// __initFromBank
void audio_initChannels(N_ALCSPlayer *seqp, ALBank *bank) {
    s32 i;
    s32 instrument;

    for (instrument = 0; func_800E9054(instrument) == 0; instrument++) {
    }
    for (i = 0; i < seqp->maxChannels; i++) {
        audio_initChannel(seqp, i);
        audio_setChannelInstrument(seqp, instrument, i);
    }
}

// __initChanState
void audio_resetChannels(N_ALCSPlayer *seqp) {
    s32 i;

    for (i = 0; i < seqp->maxChannels; i++) {
        seqp->chanState[i].instrument = 0;
        audio_initChannel(seqp, i);
    }
}

// __resetPerfChanState
void audio_initChannel(N_ALCSPlayer *seqp, s32 chan) {
    seqp->chanState[chan].unk2 = 0;
    seqp->chanState[chan].fxmix = 0;
    seqp->chanState[chan].pan = AL_PAN_CENTER;
    seqp->chanState[chan].vol = 0x7F;
    seqp->chanState[chan].priority = 5;
    seqp->chanState[chan].sustain = 0;
    seqp->chanState[chan].bendRange = 200;
    seqp->chanState[chan].pitchBend = 1.0f;
    seqp->chanState[chan].unk10 = 0;
    seqp->chanState[chan].unk9 = 0xFF;
    seqp->chanState[chan].unkA = 0xFF;
    seqp->chanState[chan].unkB = 0;
    seqp->chanState[chan].fxBus = 0;
    seqp->chanState[chan].unk13 = 0;
    seqp->chanState[chan].unk12 = 0;
    seqp->chanState[chan].unk11 = 0;
    seqp->chanState[chan].programBank = 0;
}

// __setInstChanState
void audio_setChannelInstrument(N_ALCSPlayer *seqp, s32 instrument, s32 chan) {
    N_ALInstrument *inst = func_800E93AC(instrument);
    N_ALSound *sound;

    seqp->chanState[chan].instrument = instrument;
    seqp->chanState[chan].pan = inst->pan;
    seqp->chanState[chan].vol = inst->volume;
    seqp->chanState[chan].priority = inst->priority;
    seqp->chanState[chan].bendRange = inst->bendRange;
    if (func_800E9054(instrument) == 0) {
        return;
    }
    sound = func_800E9300(instrument, 0);
    seqp->chanState[chan].attackTime = sound->attackTime;
    seqp->chanState[chan].decayTime = sound->decayTime;
    seqp->chanState[chan].releaseTime = sound->releaseTime;
    seqp->chanState[chan].attackVolume = sound->attackVolume;
    seqp->chanState[chan].decayVolume = sound->decayVolume;
    seqp->chanState[chan].detune = 0;
    seqp->chanState[chan].tremType = inst->tremType;
    seqp->chanState[chan].tremRate = inst->tremRate;
    seqp->chanState[chan].tremDepth = inst->tremDepth;
    seqp->chanState[chan].tremDelay = inst->tremDelay;
    seqp->chanState[chan].vibType = inst->vibType;
    seqp->chanState[chan].vibRate = inst->vibRate;
    seqp->chanState[chan].vibDepth = inst->vibDepth;
    seqp->chanState[chan].vibDelay = inst->vibDelay;
    seqp->chanState[chan].unk24 = 0;
    seqp->chanState[chan].unk31 = 0;
}

// __seqpStopOsc
void audio_stopOscillators(N_ALCSPlayer *seqp, N_ALVoiceState *vs) {
    N_ALEventListItem *thisNode;
    N_ALEventListItem *nextNode;
    s16 evtType;

    thisNode = (N_ALEventListItem *) seqp->evtq.allocList.next;
    while (thisNode) {
        nextNode = (N_ALEventListItem *) thisNode->node.next;
        evtType = thisNode->evt.type;
        if (evtType == AL_TREM_OSC_EVT || evtType == AL_VIB_OSC_EVT) {
            if (thisNode->evt.msg.osc.vs == (struct ALVoiceState_s *) vs) {
                (*seqp->stopOsc)(thisNode->evt.msg.osc.oscState);
                audio_removeLink((ALLink *) thisNode);
                if (nextNode) {
                    nextNode->delta += thisNode->delta;
                }
                audio_insertLinkAfter((ALLink *) thisNode, &seqp->evtq.freeList);
                if (evtType == AL_TREM_OSC_EVT) {
                    vs->flags = vs->flags & 0xFE;
                } else {
                    vs->flags = vs->flags & 0xFD;
                }
                if (!vs->flags) {
                    return;
                }
            }
        }
        thisNode = nextNode;
    }
}

void audio_setVoicePitch(ALVoice *v, f32 arg1) {
    ALParam *update;

    if (v->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + v->pvoice->offset;
        update->type = 0x13;
        update->data.f = arg1;
        update->next = 0;
        audio_setVoiceParameter(v->pvoice, 3, update);
    }
}

void audio_setVoiceLowPass(ALVoice *v, u8 arg1) {
    ALParam *update;

    if (v->pvoice) {
        update = audio_getParameter();
        if (update == 0) {
            return;
        }
        update->delta = D_800411F4->paramSamples + v->pvoice->offset;
        update->type = 0x12;
        update->data.i = arg1;
        update->next = 0;
        audio_setVoiceParameter(v->pvoice, 3, update);
    }
}

// n_alSynGetFXRef
ALFx *audio_getEffectsBus(s16 bus) {
    ALMainBus *mainBus = D_800411F4->mainBus;

    if (mainBus->handler == midiReverb_mixDelaySections) {
        return D_800411F4->auxBus[bus].fx;
    } else {
        return 0;
    }
}

void *audio_getLowPassFilter(s16 bus) {
    ALMainBus *mainBus = D_800411F4->mainBus;

    if (mainBus->handler == midiReverb_mixDelaySections) {
        return D_800411F4->auxBus[bus].unk44;
    } else {
        return 0;
    }
}

// n_alSynSetFXParam
void audio_setEffectsParameter(ALFx *fx, s16 paramID, void *param) {
    ALFx *f = fx;

    midiReverb_setParameter(f, paramID, param);
}

void audio_setLowPassParameter(ALLowPass *lp, s16 paramID, s32 *param) {
    if (paramID == 8) {
        lp->fgain = *param * 0.1f;
    } else if (paramID == 9) {
        lp->fc = *param;
    }
    audio_updateLowPassFilter(lp, D_800411F4->outputRate);
}
