#include "core1/n_synth.h"

// Tremolo and vibrato of the sequence player (the oscillators of the SDK's playseq demo)

#define TREMELO_SIN 1
#define VIBRATO_SIN 128
#define OSC_FRAME_TIME 16000 // microseconds between updates
#define TWO_PI 6.2831853f

typedef struct OscState_s {
    struct OscState_s *next;
    u8 type;
    u8 pad5[0x1D];
    u16 maxCount;
    u16 curCount;
    union {
        struct {
            u8 halfdepth;
            u8 baseVol;
        } tsin;
        struct {
            f32 depthcents;
        } vsin;
    } data;
} OscState;

extern OscState *D_8007EA40; // free list
extern OscState *D_8007EA44; // all of them

f32 func_8001395C(f32); // sin

// _depth2Cents
f32 midiOsc_getVibratoDepth(u8 depth) {
    f32 x = 1.0309929847717f;
    f32 cents = 1.0f;

    while (depth) {
        if (depth & 1) {
            cents *= x;
        }
        x *= x;
        depth >>= 1;
    }
    return cents;
}

// initOsc
ALMicroTime midiOsc_init(void **oscState, f32 *initVal, u8 oscType, u8 oscRate, u8 oscDepth, u8 oscDelay) {
    OscState *statePtr;
    ALMicroTime deltaTime = 0;

    if (!oscDelay) {
        return 0;
    }
    if (D_8007EA40) {
        statePtr = D_8007EA40;
        D_8007EA40 = D_8007EA40->next;
        statePtr->type = oscType;
        *oscState = statePtr;
        deltaTime = oscDelay * 0x4000;
        switch (oscType) {
            case TREMELO_SIN:
                statePtr->curCount = 0;
                statePtr->maxCount = 259 - oscRate;
                statePtr->data.tsin.halfdepth = oscDepth >> 1;
                statePtr->data.tsin.baseVol = 127 - statePtr->data.tsin.halfdepth;
                *initVal = (f32) statePtr->data.tsin.baseVol;
                break;
            case VIBRATO_SIN:
                statePtr->data.vsin.depthcents = midiOsc_getVibratoDepth(oscDepth);
                statePtr->curCount = 0;
                statePtr->maxCount = 259 - oscRate;
                *initVal = 1.0f;
                break;
            default:
                break;
        }
    }
    return deltaTime;
}

// updateOsc
ALMicroTime midiOsc_update(void *oscState, f32 *updateVal) {
    f32 tmpFlt;
    OscState *statePtr = (OscState *) oscState;
    ALMicroTime deltaTime = OSC_FRAME_TIME;

    switch (statePtr->type) {
        case TREMELO_SIN:
            statePtr->curCount++;
            if (statePtr->curCount >= statePtr->maxCount) {
                statePtr->curCount = 0;
            }
            tmpFlt = (f32) statePtr->curCount / (f32) statePtr->maxCount;
            tmpFlt = func_8001395C(tmpFlt * TWO_PI);
            tmpFlt = (f32) statePtr->data.tsin.halfdepth * tmpFlt;
            *updateVal = (f32) statePtr->data.tsin.baseVol + tmpFlt;
            break;
        case VIBRATO_SIN:
            statePtr->curCount++;
            if (statePtr->curCount >= statePtr->maxCount) {
                statePtr->curCount = 0;
            }
            tmpFlt = (f32) statePtr->curCount / (f32) statePtr->maxCount;
            tmpFlt = func_8001395C(tmpFlt * TWO_PI) * statePtr->data.vsin.depthcents;
            *updateVal = audio_getPitchRatio((s32) tmpFlt);
            break;
        default:
            break;
    }
    return deltaTime;
}

// stopOsc
void midiOsc_free(void *oscState) {
    ((OscState *) oscState)->next = D_8007EA40;
    D_8007EA40 = (OscState *) oscState;
}

// Makes the oscillators and tells the sequence player's settings about them
void midiOsc_initPool(ALSeqpConfig *config, s32 count) {
    OscState *statePtr;
    s32 i;

    D_8007EA44 = alHeapAlloc(config->heap, count, sizeof(OscState));
    D_8007EA40 = D_8007EA44;
    D_8007EA40 = D_8007EA44;
    statePtr = D_8007EA44;
    for (i = 0; i < count - 1; i++) {
        statePtr->next = &D_8007EA44[i + 1];
        statePtr = statePtr->next;
    }
    statePtr->next = 0;
    config->initOsc = midiOsc_init;
    config->updateOsc = midiOsc_update;
    config->stopOsc = midiOsc_free;
}
