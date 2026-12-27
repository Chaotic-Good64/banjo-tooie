#include "core1/n_synth.h"

// Audio library set-up and the frame loop (n_synthesizer.c in the N64 SDK)

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

extern u8 D_8007EA30;
extern u8 D_8007EA31;
extern u8 D_8007EA32;
extern u8 D_8007EA33[];
extern u8 D_8007EA34[];
extern u8 D_8007EA35[];

void audio_recycleVoices(void);
s32 audio_convertMicrosToSamples(s32 micros);
s32 audio_getNextClientTime(ALPlayer **client);
void audio_setAuxBusMode(s32 bus, s32 mode);

// n_alSynNew
void audio_initSynth(N_ALSynConfig *c) {
    s32 i;
    s32 j;
    PVoice *pv;
    PVoice *pvoices;
    ALHeap *hp;
    ALParam *params;
    ALParam *paramPtr;

    hp = c->heap;
    D_800411F4->head = 0;
    D_800411F4->numPVoices = c->maxPVoices;
    D_800411F4->curSamples = 0;
    D_800411F4->paramSamples = 0;
    D_800411F4->outputRate = c->outputRate;
    D_800411F4->maxOutSamples = FIXED_SAMPLE;
    D_800411F4->dma = (ALDMANew) c->dmaproc;
    D_800411F4->sv_dramout = 0;
    D_800411F4->sv_first = 1;
    if (c->maxFXbusses >= 2) {
        D_800411F4->maxAuxBusses = 1;
    } else if (c->maxFXbusses <= 0) {
        D_800411F4->maxAuxBusses = 1;
    } else {
        D_800411F4->maxAuxBusses = c->maxFXbusses;
    }
    D_800411F4->auxBus = alHeapAlloc(hp, D_800411F4->maxAuxBusses, sizeof(ALAuxBus));
    for (i = 0; i < D_800411F4->maxAuxBusses; i++) {
        D_800411F4->auxBus[i].sourceCount = 0;
        D_800411F4->auxBus[i].maxSources = c->maxPVoices;
        D_800411F4->auxBus[i].sources = alHeapAlloc(hp, c->maxPVoices, sizeof(PVoice *));
        if (c->fxType[i]) {
            D_800411F4->auxBus[i].fx = midiReverb_new(i, c, hp);
        } else {
            D_800411F4->auxBus[i].fx = 0;
        }
        D_800411F4->auxBus[i].unk44 = alHeapAlloc(hp, 1, sizeof(ALLowPass));
        D_800411F4->auxBus[i].unk44->fgain = 0;
        D_800411F4->auxBus[i].unk44->fstate[0] = alHeapAlloc(hp, 1, sizeof(POLEF_STATE));
        D_800411F4->auxBus[i].unk44->fstate[1] = alHeapAlloc(hp, 1, sizeof(POLEF_STATE));
    }
    D_800411F4->mainBus = alHeapAlloc(hp, 1, sizeof(ALMainBus));
    D_800411F4->mainBus->handler = midiReverb_mixDelaySections;
    D_800411F4->pFreeList.next = 0;
    D_800411F4->pFreeList.prev = 0;
    D_800411F4->pLameList.next = 0;
    D_800411F4->pLameList.prev = 0;
    D_800411F4->pAllocList.next = 0;
    D_800411F4->pAllocList.prev = 0;
    pvoices = alHeapAlloc(hp, c->maxPVoices, sizeof(PVoice));
    for (i = 0; i < c->maxPVoices; i++) {
        pv = &pvoices[i];
        audio_insertLinkAfter((ALLink *) pv, &D_800411F4->pFreeList);
        pv->vvoice = 0;
        audio_initVoice(pv, D_800411F4->dma, hp);
        for (j = 0; j < D_800411F4->maxAuxBusses; j++) {
            D_800411F4->auxBus[j].sources[D_800411F4->auxBus[j].sourceCount++] = pv;
        }
    }
    params = alHeapAlloc(hp, c->maxUpdates, sizeof(ALParam));
    D_800411F4->paramList = 0;
    for (i = 0; i < c->maxUpdates; i++) {
        paramPtr = &params[i];
        paramPtr->next = D_800411F4->paramList;
        D_800411F4->paramList = paramPtr;
    }
    D_800411F4->heap = hp;
}

// n_alAudioFrame
Acmd *audio_buildCommandList(Acmd *cmdList, s32 *cmdLen, s16 *outBuf, s32 outLen) {
    ALPlayer *client;
    Acmd *cmdlEnd = cmdList;
    Acmd *cmdPtr;
    s32 nOut;
    s16 *lOutBuf = outBuf;

    if (D_800411F4->head == 0) {
        *cmdLen = 0;
        return cmdList;
    }
    for (D_800411F4->paramSamples = audio_getNextClientTime(&client); D_800411F4->paramSamples - D_800411F4->curSamples < outLen;
         D_800411F4->paramSamples = audio_getNextClientTime(&client)) {
        D_800411F4->paramSamples &= ~0xF;
        client->samplesLeft += audio_convertMicrosToSamples((*client->handler)(client));
    }
    D_800411F4->paramSamples &= ~0xF;
    while (outLen > 0) {
        nOut = MIN(D_800411F4->maxOutSamples, outLen);
        cmdPtr = cmdlEnd;
        D_800411F4->sv_dramout = (s32) lOutBuf;
        cmdlEnd = midiAudio_finishBuffer(D_800411F4->curSamples, cmdPtr);
        outLen -= nOut;
        lOutBuf += nOut << 1;
        D_800411F4->curSamples += nOut;
    }
    *cmdLen = (s32) (cmdlEnd - cmdList);
    audio_recycleVoices();
    return cmdlEnd;
}

// __allocParam
ALParam *audio_getParameter(void) {
    ALParam *update = 0;

    if (D_800411F4->paramList) {
        update = D_800411F4->paramList;
        D_800411F4->paramList = D_800411F4->paramList->next;
        update->next = 0;
    }
    return update;
}

// __freeParam
void audio_queueParameter(ALParam *param) {
    param->next = D_800411F4->paramList;
    D_800411F4->paramList = param;
}

// _collectPVoices
void audio_recycleVoices(void) {
    ALLink *dl;

    while ((dl = D_800411F4->pLameList.next) != 0) {
        audio_removeLink(dl);
        audio_insertLinkAfter(dl, &D_800411F4->pFreeList);
    }
}

// _freePVoice
void audio_retireVoice(PVoice *pvoice) {
    audio_removeLink((ALLink *) pvoice);
    audio_insertLinkAfter((ALLink *) pvoice, &D_800411F4->pLameList);
}

// _timeToSamplesNoRound
s32 audio_convertMicrosToSamples(s32 micros) {
    f32 tmp = ((f32) micros) * ((f32) D_800411F4->outputRate) / 1000000.0f + 0.5f;

    return (s32) tmp;
}

// _timeToSamples
s32 audio_roundMicrosToSamples(s32 micros) {
    return audio_convertMicrosToSamples(micros) & ~0xF;
}

// __nextSampleTime
s32 audio_getNextClientTime(ALPlayer **client) {
    ALMicroTime delta = 0x7FFFFFFF;
    ALPlayer *cl;

    *client = 0;
    for (cl = D_800411F4->head; cl != 0; cl = cl->next) {
        if ((cl->samplesLeft - D_800411F4->curSamples) < delta) {
            *client = cl;
            delta = cl->samplesLeft - D_800411F4->curSamples;
        }
    }
    return (*client)->samplesLeft;
}

// Output mode of the mixer: modes 1, 3 and 4 have a flag each
void audio_setFxMode(u8 mode) {
    s32 i;

    D_8007EA30 = 0;
    D_8007EA31 = 0;
    D_8007EA32 = 0;
    switch (mode) {
        case 1:
            D_8007EA31 = 1;
            break;
        case 3:
            D_8007EA32 = 1;
            break;
        case 4:
            D_8007EA30 = 1;
            break;
    }
    for (i = 0; i < 1; i++) {
        audio_setAuxBusMode(i, 0);
    }
}

// Reverb mode of an effect bus, 0 keeps the one it has
void audio_setAuxBusMode(s32 bus, s32 mode) {
    if (mode == 0) {
        mode = D_8007EA35[bus];
    }
    D_8007EA33[bus] = 0;
    D_8007EA34[bus] = 0;
    switch (mode) {
        case 2:
            if (D_8007EA30) {
                D_8007EA34[bus] = 1;
            }
            break;
        case 3:
            if (D_8007EA30) {
                D_8007EA33[bus] = 1;
            }
            break;
        case 4:
            if (!D_8007EA31) {
                D_8007EA33[bus] = 1;
            }
            break;
        case 5:
            if (!D_8007EA31) {
                D_8007EA33[bus] = 1;
                D_8007EA34[bus] = 1;
            }
            break;
    }
    D_8007EA35[bus] = mode;
}
