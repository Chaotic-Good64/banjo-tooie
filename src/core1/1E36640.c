#include "core1/n_synth.h"

// The sound player (n_sndplayer.c in the N64 SDK, rewritten by Rare): a sound can start a chain of further sounds,
// and every sound belongs to a category with its own volume. The end of the file is alInit and alClose (sl.c)

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif
#ifndef MAX
#define MAX(a, b) (((a) > (b)) ? (a) : (b))
#endif

#define RETRY_TIME 33333 // two frames
#define STEAL_TIME 1000

// In a sound of the sound player, the key map holds other things
#define SOUND_NEXT(keyMap) ((keyMap)->velocityMin + ((keyMap)->keyMin & 0xC0) * 4) // number of the next sound in the chain
#define SOUND_DELAY(keyMap) ((keyMap)->velocityMax * RETRY_TIME)
#define SOUND_CATEGORY(keyMap) ((keyMap)->keyMin & 0x1F)
#define SOUND_FXMIX(keyMap) (((keyMap)->keyMax & 0xF) * 8)
#define SOUND_FLAGS(keyMap) ((keyMap)->keyMax & 0xF0)

// Event types, one bit each
#define N_AL_SNDP_PLAY_EVT 1
#define N_AL_SNDP_STOP_EVT 2
#define N_AL_SNDP_PAN_EVT 4
#define N_AL_SNDP_VOL_EVT 8
#define N_AL_SNDP_PITCH_EVT 0x10
#define N_AL_SNDP_API_EVT 0x20
#define N_AL_SNDP_DECAY_EVT 0x40
#define N_AL_SNDP_END_EVT 0x80
#define N_AL_SNDP_FX_EVT 0x100
#define N_AL_SNDP_REPEAT_EVT 0x200      // plays the rest of the chain again
#define N_AL_SNDP_STOP_CHAIN_EVT 0x400
#define N_AL_SNDP_CATEGORY_VOL_EVT 0x800
#define N_AL_SNDP_STOP_NEXT_EVT 0x1000  // what a stop event becomes for the rest of the chain
#define N_AL_SNDP_FXBUS_EVT 0x2000

// Flags of a sound state
#define SOUND_FLAG_FIRST 1
#define SOUND_FLAG_LOOPED 2 // no decay, plays until it is stopped
#define SOUND_FLAG_HAS_VOICE 4
#define SOUND_FLAG_REPEAT 0x10
#define SOUND_FLAG_PITCH_SLIDE 0x20

// States of a sound state
enum {
    SOUND_STATE_FREE,
    SOUND_STATE_PLAYING,
    SOUND_STATE_STOPPING,
    SOUND_STATE_STOLEN,
    SOUND_STATE_WAITING,
    SOUND_STATE_NEW
};

typedef struct N_ALSoundState_s {
    struct N_ALSoundState_s *next;
    struct N_ALSoundState_s *prev;
    N_ALSound *sound;
    ALVoice voice;
    f32 basePitch;
    f32 pitch;
    struct N_ALSoundState_s **handle;
    s32 retries;
    s16 vol;
    s16 envVolume;
    ALMicroTime envEndTime;
    u8 priority;
    u8 pan;
    u8 fxMix;
    u8 fxBus;
    u8 flags;
    u8 state;
} N_ALSoundState;

typedef union {
    N_ALEvent msg;
    struct {
        u16 type;
        N_ALSoundState *state;
        s32 data;
    } common;
    struct {
        u16 type;
        N_ALSoundState *state;
        f32 pitch;
    } pitch;
} N_ALSndpEvent;

typedef struct {
    u32 maxStates;
    u32 maxEvents;
    s32 maxSounds;
    ALHeap *heap;
    u16 categoryCount;
} N_ALSndpConfig;

typedef struct {
    N_ALSynth drvr;
} N_ALGlobals;

extern N_ALSoundState *D_800411D0; // sounds in use, newest first
extern N_ALSoundState *D_800411D4; // the oldest sound in use
extern N_ALSoundState *D_800411D8; // free sound states
extern ALSndPlayer *D_800411DC;
extern s16 D_800411E0; // number of sounds with a voice
extern N_ALGlobals *D_800411F0; // n_alGlobals
extern s16 *D_8007EA24; // volume of each category

#define SOUND_VOLUME(state, sound, keyMap) \
    MAX(0, D_8007EA24[SOUND_CATEGORY(keyMap)] * ((state)->envVolume * (state)->vol * (sound)->sampleVolume / (127 * 127)) / 0x7FFF - 1)

void audio_initSynth(N_ALSynConfig *c); // n_alSynNew
void audio_resetPlayerList(void); // n_alSynDelete
void audio_initEventQueue(ALEventQueue *evtq, N_ALEventListItem *items, s32 itemCount); // alEvtqNew
ALMicroTime audio_getNextEvent(ALEventQueue *evtq, N_ALEvent *evt); // alEvtqNextEvent
void audio_addSoundPlayer(ALPlayer *client); // n_alSynAddSndPlayer
s32 audio_allocateVoice(ALVoice *voice, ALVoiceConfig *vc); // n_alSynAllocVoice
void audio_setVoiceVolume(ALVoice *voice, s16 volume, ALMicroTime t); // n_alSynSetVol
void audioVoice_start(ALVoice *voice, N_ALWaveTable *w, f32 pitch, s16 vol, u8 pan, u8 fxmix, u8 arg6, f32 arg7, u8 arg8,
                   ALMicroTime t); // n_alSynStartVoiceParams
void audio_setPan(ALVoice *voice, u8 pan); // n_alSynSetPan
void audio_setPitch(ALVoice *voice, f32 pitch); // n_alSynSetPitch
void audio_setFxMix(ALVoice *voice, u8 fxmix); // n_alSynSetFXMix
void audio_stopVoice(ALVoice *voice); // n_alSynStopVoice
void audio_freeVoice(ALVoice *voice); // n_alSynFreeVoice
void func_800E9070(void *arg0, s32 arg1);
void func_800E90A4(void *arg0, s32 arg1);
N_ALSound *func_800E9320(s32 arg0, s32 arg1);

ALMicroTime midiSoundPlayer_processNextEvent(void *node);
void midiSoundPlayer_handleEvent(N_ALSndpEvent *event);
void midiSoundPlayer_freeSoundState(N_ALSoundState *state);
void midiSoundPlayer_updatePitch(N_ALSoundState *state);
void midiSoundPlayer_removeEvents(ALEventQueue *evtq, N_ALSoundState *state, u16 types);
u16 midiSoundPlayer_getStateCounts(u16 *freeCount, u16 *usedCount);
N_ALSoundState *midiSoundPlayer_allocSoundState(N_ALSound *sound);
void midiSoundPlayer_recycleSoundState(N_ALSoundState *state);
N_ALSoundState *midiSoundPlayer_startSoundChain(s16 id, u16 vol, u8 pan, f32 pitch, u8 fxMix, u8 fxBus, N_ALSoundState **handle);

// n_alSndpNew
void midiSoundPlayer_init(N_ALSndpConfig *c) {
    u32 i;
    void *ptr;
    N_ALEvent evt;
    N_ALSoundState *sState;

    D_800411DC->maxSounds = c->maxSounds;
    D_800411DC->target = 0;
    D_800411DC->frameTime = AL_USEC_PER_FRAME;
    ptr = alHeapAlloc(c->heap, 1, c->maxStates * sizeof(N_ALSoundState));
    D_800411DC->sndState = ptr;
    ptr = alHeapAlloc(c->heap, 1, c->maxEvents * sizeof(N_ALEventListItem));
    audio_initEventQueue(&D_800411DC->evtq, ptr, c->maxEvents);

    D_800411D8 = D_800411DC->sndState;
    for (i = 1; i < c->maxStates; i++) {
        sState = D_800411DC->sndState;
        audio_insertLinkAfter((ALLink *) &sState[i], (ALLink *) &sState[i - 1]);
    }

    D_8007EA24 = alHeapAlloc(c->heap, 2, c->categoryCount);
    for (i = 0; i < c->categoryCount; i++) {
        D_8007EA24[i] = 0x7FFF;
    }

    D_800411DC->node.next = NULL;
    D_800411DC->node.handler = midiSoundPlayer_processNextEvent;
    D_800411DC->node.clientData = D_800411DC;
    audio_addSoundPlayer(&D_800411DC->node);

    evt.type = N_AL_SNDP_API_EVT;
    audio_postEvent(&D_800411DC->evtq, &evt, D_800411DC->frameTime, 1);
    D_800411DC->nextDelta = audio_getNextEvent(&D_800411DC->evtq, (N_ALEvent *) &D_800411DC->nextEvent);
}

// _sndpVoiceHandler
ALMicroTime midiSoundPlayer_processNextEvent(void *node) {
    ALSndPlayer *sndp = (ALSndPlayer *) node;
    N_ALEvent evt;

    do {
        switch (sndp->nextEvent.type) {
            case N_AL_SNDP_API_EVT:
                evt.type = N_AL_SNDP_API_EVT;
                audio_postEvent(&sndp->evtq, &evt, sndp->frameTime, 1);
                break;
            default:
                midiSoundPlayer_handleEvent((N_ALSndpEvent *) &sndp->nextEvent);
                break;
        }
        sndp->nextDelta = audio_getNextEvent(&sndp->evtq, (N_ALEvent *) &sndp->nextEvent);
    } while (sndp->nextDelta == 0);
    sndp->curTime += sndp->nextDelta;
    return sndp->nextDelta;
}

// _handleEvent: most events are for all sounds of a chain
void midiSoundPlayer_handleEvent(N_ALSndpEvent *event) {
    ALVoiceConfig vc;
    N_ALSound *snd;
    ALKeyMap *keyMap;
    ALPan pan;
    N_ALSndpEvent evt;
    N_ALSndpEvent nextEvt;
    ALMicroTime delta;
    s32 fxMix;
    s32 vol;
    s32 tmp;
    s32 full;
    s32 single;
    s32 done = TRUE;
    s32 allocated = FALSE;
    N_ALSoundState *state = NULL;
    N_ALSoundState *next = NULL;
    u16 freeCount;
    u16 usedCount;

    do {
        if (next) {
            nextEvt.common.state = state;
            nextEvt.common.type = event->common.type;
            nextEvt.common.data = event->common.data;
            event = &nextEvt;
        }
        state = event->common.state;
        snd = state->sound;
        if (snd == NULL) {
            midiSoundPlayer_getStateCounts(&freeCount, &usedCount);
            return;
        }
        keyMap = &snd->keyMap;
        next = state->next;

        switch (event->common.type) {
            case N_AL_SNDP_PLAY_EVT:
                if (state->state != SOUND_STATE_NEW && state->state != SOUND_STATE_WAITING) {
                    return;
                }
                vc.fxBus = state->fxBus;
                vc.priority = state->priority;
                vc.unityPitch = 0;
                full = D_800411E0 >= D_800411DC->maxSounds;
                if (!full || (state->flags & SOUND_FLAG_REPEAT)) {
                    allocated = audio_allocateVoice(&state->voice, &vc);
                }
                if (!allocated) {
                    if ((state->flags & (SOUND_FLAG_REPEAT | SOUND_FLAG_LOOPED)) || state->retries > 0) {
                        state->state = SOUND_STATE_WAITING;
                        state->retries--;
                        audio_postEvent(&D_800411DC->evtq, &event->msg, RETRY_TIME, 0);
                    } else if (full) {
                        // take the voice of the oldest sound that can be stopped
                        N_ALSoundState *oldest = D_800411D4;
                        N_ALSndpEvent endEvt;

                        do {
                            if (!(oldest->flags & (SOUND_FLAG_REPEAT | SOUND_FLAG_LOOPED)) && (oldest->flags & SOUND_FLAG_HAS_VOICE) && oldest->state != SOUND_STATE_STOLEN) {
                                full = FALSE;
                                endEvt.common.type = N_AL_SNDP_END_EVT;
                                endEvt.common.state = oldest;
                                oldest->state = SOUND_STATE_STOLEN;
                                audio_postEvent(&D_800411DC->evtq, &endEvt.msg, STEAL_TIME, 0);
                                audio_setVoiceVolume(&oldest->voice, 0, STEAL_TIME);
                            }
                            oldest = oldest->prev;
                        } while (full && oldest);
                        if (!full) {
                            state->retries = 2;
                            audio_postEvent(&D_800411DC->evtq, &event->msg, STEAL_TIME + 1, 0);
                        } else {
                            midiSoundPlayer_freeSoundState(state);
                        }
                    } else {
                        midiSoundPlayer_freeSoundState(state);
                    }
                    return;
                }
                state->flags |= SOUND_FLAG_HAS_VOICE;
                state->envVolume = snd->attackVolume;
                state->fxBus = vc.fxBus;
                delta = snd->attackTime / state->pitch / state->basePitch;
                state->envEndTime = D_800411DC->curTime + delta;
                vol = SOUND_VOLUME(state, snd, keyMap);
                tmp = state->pan + snd->samplePan - AL_PAN_CENTER;
                pan = MIN(MAX(tmp, AL_PAN_LEFT), AL_PAN_RIGHT);
                fxMix = (state->fxMix & 0x7F) + SOUND_FXMIX(keyMap);
                fxMix = MIN(127, MAX(0, fxMix));
                fxMix |= state->fxMix & 0x80;
                audioVoice_start(&state->voice, &snd->wavetable, state->pitch * state->basePitch, vol, pan, fxMix, 0, 0.0f, 0, delta);
                state->state = SOUND_STATE_PLAYING;
                D_800411E0++;
                if (!(state->flags & SOUND_FLAG_LOOPED)) {
                    if (delta == 0) {
                        // no attack: go on with the decay
                        state->envVolume = snd->decayVolume;
                        vol = SOUND_VOLUME(state, snd, keyMap);
                        delta = snd->decayTime / state->basePitch / state->pitch;
                        state->envEndTime = D_800411DC->curTime + delta;
                        audio_setVoiceVolume(&state->voice, vol, delta);
                        evt.common.type = N_AL_SNDP_STOP_EVT;
                        evt.common.state = state;
                        audio_postEvent(&D_800411DC->evtq, &evt.msg, delta, 0);
                        if (state->flags & SOUND_FLAG_PITCH_SLIDE) {
                            midiSoundPlayer_updatePitch(state);
                        }
                    } else {
                        evt.common.type = N_AL_SNDP_DECAY_EVT;
                        evt.common.state = state;
                        delta = snd->attackTime / state->pitch / state->basePitch;
                        audio_postEvent(&D_800411DC->evtq, &evt.msg, delta, 0);
                    }
                }
                break;

            case N_AL_SNDP_STOP_EVT:
            case N_AL_SNDP_STOP_CHAIN_EVT:
            case N_AL_SNDP_STOP_NEXT_EVT:
                if (event->common.type != N_AL_SNDP_STOP_NEXT_EVT || (state->flags & SOUND_FLAG_LOOPED)) {
                    switch (state->state) {
                        case SOUND_STATE_PLAYING:
                            midiSoundPlayer_removeEvents(&D_800411DC->evtq, state, N_AL_SNDP_DECAY_EVT);
                            delta = snd->releaseTime / state->basePitch / state->pitch;
                            audio_setVoiceVolume(&state->voice, 0, delta);
                            if (delta) {
                                evt.common.type = N_AL_SNDP_END_EVT;
                                evt.common.state = state;
                                audio_postEvent(&D_800411DC->evtq, &evt.msg, delta, 0);
                                state->state = SOUND_STATE_STOPPING;
                            } else {
                                midiSoundPlayer_freeSoundState(state);
                            }
                            break;
                        case SOUND_STATE_WAITING:
                        case SOUND_STATE_NEW:
                            midiSoundPlayer_freeSoundState(state);
                            break;
                        default:
                            break;
                    }
                    if (event->common.type == N_AL_SNDP_STOP_EVT) {
                        event->common.type = N_AL_SNDP_STOP_NEXT_EVT;
                    }
                }
                break;

            case N_AL_SNDP_PAN_EVT:
                state->pan = event->common.data;
                if (state->state == SOUND_STATE_PLAYING) {
                    tmp = state->pan + snd->samplePan - AL_PAN_CENTER;
                    pan = MIN(MAX(tmp, AL_PAN_LEFT), AL_PAN_RIGHT);
                    audio_setPan(&state->voice, pan);
                }
                break;

            case N_AL_SNDP_PITCH_EVT:
                state->pitch = event->pitch.pitch;
                if (state->state == SOUND_STATE_PLAYING) {
                    audio_setPitch(&state->voice, state->pitch * state->basePitch);
                    if (state->flags & SOUND_FLAG_PITCH_SLIDE) {
                        midiSoundPlayer_updatePitch(state);
                    }
                }
                break;

            case N_AL_SNDP_FX_EVT:
                state->fxMix = event->common.data;
                if (state->state == SOUND_STATE_PLAYING) {
                    fxMix = (state->fxMix & 0x7F) + SOUND_FXMIX(keyMap);
                    fxMix = MIN(127, MAX(0, fxMix));
                    fxMix |= state->fxMix & 0x80;
                    audio_setFxMix(&state->voice, fxMix);
                }
                break;

            case N_AL_SNDP_FXBUS_EVT:
                state->fxBus = event->common.data;
                if (state->fxBus >= D_800411F4->maxAuxBusses) {
                    state->fxBus = 0;
                }
                if (state->state == SOUND_STATE_PLAYING) {
                    state->voice.fxBus = state->fxBus;
                }
                break;

            case N_AL_SNDP_VOL_EVT:
                state->vol = event->common.data;
                if (state->state == SOUND_STATE_PLAYING) {
                    vol = SOUND_VOLUME(state, snd, keyMap);
                    audio_setVoiceVolume(&state->voice, vol, MAX(1000, state->envEndTime - D_800411DC->curTime));
                }
                break;

            case N_AL_SNDP_CATEGORY_VOL_EVT:
                if (state->state == SOUND_STATE_PLAYING) {
                    delta = snd->releaseTime / state->basePitch / state->pitch;
                    vol = SOUND_VOLUME(state, snd, keyMap);
                    audio_setVoiceVolume(&state->voice, vol, delta);
                }
                break;

            case N_AL_SNDP_DECAY_EVT:
                if (!(state->flags & SOUND_FLAG_LOOPED)) {
                    state->envVolume = snd->decayVolume;
                    vol = SOUND_VOLUME(state, snd, keyMap);
                    delta = snd->decayTime / state->basePitch / state->pitch;
                    state->envEndTime = D_800411DC->curTime + delta;
                    audio_setVoiceVolume(&state->voice, vol, delta);
                    evt.common.type = N_AL_SNDP_STOP_EVT;
                    evt.common.state = state;
                    audio_postEvent(&D_800411DC->evtq, &evt.msg, delta, 0);
                    if (state->flags & SOUND_FLAG_PITCH_SLIDE) {
                        midiSoundPlayer_updatePitch(state);
                    }
                }
                break;

            case N_AL_SNDP_END_EVT:
                midiSoundPlayer_freeSoundState(state);
                break;

            case N_AL_SNDP_REPEAT_EVT:
                if (state->flags & SOUND_FLAG_REPEAT) {
                    midiSoundPlayer_startSoundChain(event->common.data, state->vol, state->pan, state->pitch, state->fxMix, state->fxBus, state->handle);
                }
                break;

            default:
                break;
        }

        single = event->common.type & (N_AL_SNDP_PLAY_EVT | N_AL_SNDP_PITCH_EVT | N_AL_SNDP_DECAY_EVT | N_AL_SNDP_END_EVT | N_AL_SNDP_REPEAT_EVT);
        if ((state = next) && !single) {
            done = state->flags & SOUND_FLAG_FIRST;
        }
    } while (!done && state && !single);
}

// Ends a sound
void midiSoundPlayer_freeSoundState(N_ALSoundState *state) {
    if (state->flags & SOUND_FLAG_HAS_VOICE) {
        audio_stopVoice(&state->voice);
        audio_freeVoice(&state->voice);
    }
    midiSoundPlayer_recycleSoundState(state);
    midiSoundPlayer_removeEvents(&D_800411DC->evtq, state, 0xFFFF);
}

// Next step of a pitch slide
void midiSoundPlayer_updatePitch(N_ALSoundState *state) {
    N_ALSndpEvent evt;
    f32 pitch = audio_getPitchRatio(state->sound->keyMap.detune) * state->pitch;

    evt.common.type = N_AL_SNDP_PITCH_EVT;
    evt.common.state = state;
    evt.common.data = *(s32 *) &pitch;
    audio_postEvent(&D_800411DC->evtq, &evt.msg, RETRY_TIME, 0);
}

// _removeEvents
void midiSoundPlayer_removeEvents(ALEventQueue *evtq, N_ALSoundState *state, u16 types) {
    ALLink *thisNode;
    ALLink *nextNode;
    N_ALEventListItem *thisItem;
    N_ALEventListItem *nextItem;
    N_ALSndpEvent *thisEvent;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        thisItem = (N_ALEventListItem *) thisNode;
        nextItem = (N_ALEventListItem *) nextNode;
        thisEvent = (N_ALSndpEvent *) &thisItem->evt;
        if (thisEvent->common.state == state && (thisEvent->common.type & types)) {
            if (nextItem) {
                nextItem->delta += thisItem->delta;
            }
            audio_removeLink(thisNode);
            audio_insertLinkAfter(thisNode, &evtq->freeList);
        }
        thisNode = nextNode;
    }
    osSetIntMask(mask);
}

// Counts the sound states; the result is the number in use, counted from the oldest
u16 midiSoundPlayer_getStateCounts(u16 *freeCount, u16 *usedCount) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);
    u16 used;
    u16 unused;
    u16 usedBackwards;
    N_ALSoundState *head = D_800411D0;
    N_ALSoundState *freeHead = D_800411D8;
    N_ALSoundState *tail = D_800411D4;

    for (used = 0; head != NULL; used++, head = head->next) {
    }
    for (unused = 0; freeHead != NULL; unused++, freeHead = freeHead->next) {
    }
    for (usedBackwards = 0; tail != NULL; usedBackwards++, tail = tail->prev) {
    }
    *freeCount = unused;
    *usedCount = used;
    osSetIntMask(mask);
    return usedBackwards;
}

// Takes a free sound state for a sound
N_ALSoundState *midiSoundPlayer_allocSoundState(N_ALSound *sound) {
    N_ALSoundState *state;
    ALKeyMap *keyMap = &sound->keyMap;
    s32 looped;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    state = D_800411D8;
    if (state != NULL) {
        D_800411D8 = state->next;
        audio_removeLink((ALLink *) state);
        if (D_800411D0 != NULL) {
            state->next = D_800411D0;
            state->prev = NULL;
            D_800411D0->prev = state;
            D_800411D0 = state;
        } else {
            state->next = state->prev = NULL;
            D_800411D0 = state;
            D_800411D4 = state;
        }
        osSetIntMask(mask);
        func_800E9070(sound, 0);
        looped = sound->decayTime == -1;
        state->sound = sound;
        state->priority = looped + 64;
        state->state = SOUND_STATE_NEW;
        state->pitch = 1.0f;
        state->retries = 2;
        state->flags = SOUND_FLAGS(keyMap);
        state->handle = NULL;
        if (state->flags & SOUND_FLAG_PITCH_SLIDE) {
            state->basePitch = audio_getPitchRatio(keyMap->keyBase * 100 - 6000);
        } else {
            state->basePitch = audio_getPitchRatio(keyMap->keyBase * 100 + keyMap->detune - 6000);
        }
        if (looped) {
            state->flags |= SOUND_FLAG_LOOPED;
        }
        state->fxMix = 0;
        state->pan = AL_PAN_CENTER;
        state->vol = 0x7FFF;
    } else {
        osSetIntMask(mask);
    }
    return state;
}

// Gives a sound state back
void midiSoundPlayer_recycleSoundState(N_ALSoundState *state) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);

    if (D_800411D0 == state) {
        D_800411D0 = state->next;
    }
    if (D_800411D4 == state) {
        D_800411D4 = state->prev;
    }
    audio_removeLink((ALLink *) state);
    if (D_800411D8 != NULL) {
        state->next = D_800411D8;
        state->prev = NULL;
        D_800411D8->prev = state;
        D_800411D8 = state;
    } else {
        state->next = state->prev = NULL;
        D_800411D8 = state;
    }
    if (state->flags & SOUND_FLAG_HAS_VOICE) {
        D_800411E0--;
    }
    state->state = SOUND_STATE_FREE;
    if (state->handle != NULL) {
        if (*state->handle == state) {
            *state->handle = NULL;
        }
        state->handle = NULL;
    }
    func_800E90A4(state->sound, 0);
    osSetIntMask(mask);
}

// n_alSndpSetPriority
void midiSoundPlayer_setPriority(N_ALSoundState *state, u8 priority) {
    if (state != NULL) {
        state->priority = (s16) priority;
    }
}

// n_alSndpGetState
u8 func_80020760(N_ALSoundState *state) {
    if (state != NULL) {
        return state->state;
    } else {
        return SOUND_STATE_FREE;
    }
}

// Plays a sound and those chained to it. The handle is cleared when the sound ends
N_ALSoundState *midiSoundPlayer_startSoundChain(s16 id, u16 vol, u8 pan, f32 pitch, u8 fxMix, u8 fxBus, N_ALSoundState **handle) {
    N_ALSoundState *state;
    N_ALSoundState *first = NULL;
    ALKeyMap *keyMap;
    N_ALSound *sound;
    s16 repeatId = 0;
    s32 repeatDelay;
    s32 delay;
    s32 totalDelay = 0;

    if (id != 0) {
        do {
            sound = func_800E9320(0, id - 1);
            state = midiSoundPlayer_allocSoundState(sound);
            if (state != NULL) {
                s32 newPan;
                N_ALSndpEvent evt;

                D_800411DC->target = (s32) state;
                evt.common.type = N_AL_SNDP_PLAY_EVT;
                evt.common.state = state;
                newPan = pan + state->pan - AL_PAN_CENTER;
                if (newPan > AL_PAN_RIGHT) {
                    newPan = AL_PAN_RIGHT;
                } else if (newPan < AL_PAN_LEFT) {
                    newPan = AL_PAN_LEFT;
                }
                state->pan = newPan;
                state->vol = (u32) (vol * state->vol) >> 15;
                state->pitch *= pitch;
                state->fxMix = fxMix;
                state->fxBus = fxBus;
                delay = SOUND_DELAY(&sound->keyMap);
                if (state->flags & SOUND_FLAG_REPEAT) {
                    state->flags &= ~SOUND_FLAG_REPEAT;
                    audio_postEvent(&D_800411DC->evtq, &evt.msg, totalDelay + 1, 0);
                    repeatDelay = delay + 1;
                    repeatId = id;
                } else {
                    audio_postEvent(&D_800411DC->evtq, &evt.msg, delay + 1, 0);
                }
                first = state;
            }
            totalDelay += delay;
            keyMap = &sound->keyMap;
            id = SOUND_NEXT(keyMap);
        } while (id != 0 && state != NULL);
        if (first != NULL) {
            first->flags |= SOUND_FLAG_FIRST;
            first->handle = handle;
            if (repeatId != 0) {
                N_ALSndpEvent evt;

                first->flags |= SOUND_FLAG_REPEAT;
                evt.common.type = N_AL_SNDP_REPEAT_EVT;
                evt.common.state = first;
                evt.common.data = repeatId;
                audio_postEvent(&D_800411DC->evtq, &evt.msg, repeatDelay, 0);
            }
        }
    }
    if (handle != NULL) {
        *handle = first;
    }
    return first;
}

// n_alSndpStop
void midiSoundPlayer_stopSoundChain(N_ALSoundState *state) {
    N_ALSndpEvent evt;

    evt.common.type = N_AL_SNDP_STOP_CHAIN_EVT;
    evt.common.state = state;
    if (state != NULL) {
        evt.common.state->flags &= ~SOUND_FLAG_REPEAT;
        audio_postEvent(&D_800411DC->evtq, &evt.msg, 0, 0);
    }
}

// Stops all sounds that have these flags
void midiSoundPlayer_stopSoundsByFlags(u8 flags) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);
    N_ALSndpEvent evt;
    N_ALSoundState *state = D_800411D0;

    while (state != NULL) {
        evt.common.type = N_AL_SNDP_STOP_CHAIN_EVT;
        evt.common.state = state;
        if ((state->flags & flags) == flags) {
            evt.common.state->flags &= ~SOUND_FLAG_REPEAT;
            audio_postEvent(&D_800411DC->evtq, &evt.msg, 0, 0);
        }
        state = state->next;
    }
    osSetIntMask(mask);
}

void midiSoundPlayer_stopFirstSounds(void) {
    midiSoundPlayer_stopSoundsByFlags(SOUND_FLAG_FIRST);
}

void midiSoundPlayer_stopRepeatedSounds(void) {
    midiSoundPlayer_stopSoundsByFlags(SOUND_FLAG_REPEAT | SOUND_FLAG_FIRST);
}

void midiSoundPlayer_stopLoopedSounds(void) {
    midiSoundPlayer_stopSoundsByFlags(SOUND_FLAG_LOOPED | SOUND_FLAG_FIRST);
}

// Posts an event for a sound, e.g. a new volume
void midiSoundPlayer_postEvent(N_ALSoundState *state, s16 type, s32 data) {
    N_ALSndpEvent evt;

    evt.common.type = type;
    evt.common.state = state;
    evt.common.data = data;
    if (state != NULL) {
        audio_postEvent(&D_800411DC->evtq, &evt.msg, 0, 0);
    }
}

// Volume of a category
u16 midiSoundPlayer_getCategoryVolume(u8 category) {
    return D_8007EA24[category];
}

void midiSoundPlayer_setCategoryVolume(u8 category, u16 vol) {
    OSIntMask mask = osSetIntMask(OS_IM_NONE);
    N_ALSoundState *state = D_800411D0;
    s32 i;

    D_8007EA24[category] = vol;
    for (i = 0; state != NULL; i++, state = state->next) {
        if (SOUND_CATEGORY(&state->sound->keyMap) == category) {
            N_ALSndpEvent evt;

            evt.common.type = N_AL_SNDP_CATEGORY_VOL_EVT;
            evt.common.state = state;
            audio_postEvent(&D_800411DC->evtq, &evt.msg, 0, 0);
        }
    }
    osSetIntMask(mask);
}

// n_alInit
void midiSoundPlayer_initSynth(N_ALGlobals *g, N_ALSynConfig *c) {
    if (!D_800411F0) {
        D_800411F0 = g;
        if (!D_800411F4) {
            D_800411F4 = &D_800411F0->drvr;
            audio_initSynth(c);
        }
    }
}

// n_alClose
void midiSoundPlayer_reset(N_ALGlobals *g) {
    if (D_800411F0) {
        audio_resetPlayerList();
        D_800411F0 = 0;
        D_800411F4 = 0;
    }
}
