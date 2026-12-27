#include "core1/n_synth.h"

// Event queue and player list of the audio library (event.c, synaddplayer.c and synallocvoice.c in the N64 SDK)

s32 audio_findVoice(PVoice **pvoice, s16 priority);

// alEvtqNew
void audio_initEventQueue(ALEventQueue *evtq, N_ALEventListItem *items, s32 itemCount) {
    s32 i;

    evtq->eventCount = 0;
    evtq->allocList.next = 0;
    evtq->allocList.prev = 0;
    evtq->freeList.next = 0;
    evtq->freeList.prev = 0;
    for (i = 0; i < itemCount; i++) {
        audio_insertLinkAfter((ALLink *) &items[i], &evtq->freeList);
    }
}

// alEvtqNextEvent
ALMicroTime audio_getNextEvent(ALEventQueue *evtq, N_ALEvent *evt) {
    N_ALEventListItem *item;
    ALMicroTime delta;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (N_ALEventListItem *) evtq->allocList.next;
    if (item) {
        audio_removeLink((ALLink *) item);
        bcopy(&item->evt, evt, sizeof(*evt));
        audio_insertLinkAfter((ALLink *) item, &evtq->freeList);
        delta = item->delta;
    } else {
        evt->type = -1;
        delta = 0;
    }
    osSetIntMask(mask);
    return delta;
}

// alEvtqPostEvent. The last free item is only used when arg3 is set
void audio_postEvent(ALEventQueue *evtq, N_ALEvent *evt, ALMicroTime delta, s32 arg3) {
    N_ALEventListItem *item;
    N_ALEventListItem *nextItem;
    ALLink *node;
    s32 postAtEnd = 0;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    item = (N_ALEventListItem *) evtq->freeList.next;
    if (!item) {
        osSetIntMask(mask);
        return;
    }
    if (!item->node.next && !arg3) {
        osSetIntMask(mask);
        return;
    }
    audio_removeLink((ALLink *) item);
    bcopy(evt, &item->evt, sizeof(*evt));
    if (delta == AL_EVTQ_END) {
        postAtEnd = -1;
    }
    for (node = &evtq->allocList; node != 0; node = node->next) {
        if (!node->next) {
            if (postAtEnd) {
                item->delta = 0;
            } else {
                item->delta = delta;
            }
            audio_insertLinkAfter((ALLink *) item, node);
            break;
        } else {
            nextItem = (N_ALEventListItem *) node->next;
            if (delta < nextItem->delta) {
                item->delta = delta;
                nextItem->delta -= delta;
                audio_insertLinkAfter((ALLink *) item, node);
                break;
            }
            delta -= nextItem->delta;
        }
    }
    osSetIntMask(mask);
}

// alEvtqFlushType
void audio_flushEvents(ALEventQueue *evtq, s16 type) {
    ALLink *thisNode;
    ALLink *nextNode;
    N_ALEventListItem *thisItem;
    N_ALEventListItem *nextItem;
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    thisNode = evtq->allocList.next;
    while (thisNode != 0) {
        nextNode = thisNode->next;
        thisItem = (N_ALEventListItem *) thisNode;
        nextItem = (N_ALEventListItem *) nextNode;
        if (thisItem->evt.type == type) {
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

// n_alSynAddPlayer
void audio_addPlayer(ALPlayer *client) {
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    client->samplesLeft = D_800411F4->curSamples;
    client->next = D_800411F4->head;
    D_800411F4->head = client;
    osSetIntMask(mask);
}

// n_alSynAddSndPlayer, the same
void audio_addSoundPlayer(ALPlayer *client) {
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    client->samplesLeft = D_800411F4->curSamples;
    client->next = D_800411F4->head;
    D_800411F4->head = client;
    osSetIntMask(mask);
}

// n_alSynAddSeqPlayer, the same
void audio_addMidiPlayer(ALPlayer *client) {
    OSIntMask mask;

    mask = osSetIntMask(OS_IM_NONE);
    client->samplesLeft = D_800411F4->curSamples;
    client->next = D_800411F4->head;
    D_800411F4->head = client;
    osSetIntMask(mask);
}

// n_alSynAllocVoice
s32 audio_allocateVoice(ALVoice *voice, ALVoiceConfig *vc) {
    PVoice *pvoice = 0;
    ALParam *update;
    s32 stolen;

    voice->priority = vc->priority;
    voice->unityPitch = vc->unityPitch;
    voice->table = 0;
    voice->fxBus = vc->fxBus;
    voice->state = 0;
    voice->pvoice = 0;
    stolen = audio_findVoice(&pvoice, vc->priority);
    if (pvoice) {
        if (stolen) {
            // fade the old sound out before the voice changes hands
            pvoice->offset = 552;
            pvoice->vvoice->pvoice = 0;
            pvoice->vvoice = voice;
            voice->pvoice = pvoice;
            update = audio_getParameter();
            if (update) {
                update->delta = D_800411F4->paramSamples;
                update->type = AL_FILTER_SET_VOLUME;
                update->data.i = 0;
                update->moredata.i = 552 - 184;
                audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
            } else {
            }
            update = audio_getParameter();
            if (update) {
                update->delta = D_800411F4->paramSamples + pvoice->offset;
                update->type = AL_FILTER_STOP_VOICE;
                update->next = 0;
                audio_setVoiceParameter(voice->pvoice, AL_FILTER_ADD_UPDATE, update);
            } else {
            }
        } else {
            pvoice->offset = 0;
            pvoice->vvoice = voice;
            voice->pvoice = pvoice;
        }
    }
    return pvoice != 0;
}

// _allocatePVoice
s32 audio_findVoice(PVoice **pvoice, s16 priority) {
    ALLink *dl;
    PVoice *pv;
    s32 stolen = 0;

    if ((dl = D_800411F4->pLameList.next) != 0) {
        *pvoice = (PVoice *) dl;
        audio_removeLink(dl);
        audio_insertLinkAfter(dl, &D_800411F4->pAllocList);
    } else if ((dl = D_800411F4->pFreeList.next) != 0) {
        *pvoice = (PVoice *) dl;
        audio_removeLink(dl);
        audio_insertLinkAfter(dl, &D_800411F4->pAllocList);
    } else {
        // no free voice: take the one with the lowest priority
        for (dl = D_800411F4->pAllocList.next; dl != 0; dl = dl->next) {
            pv = (PVoice *) dl;
            if (pv->vvoice->priority <= priority && pv->offset == 0) {
                *pvoice = pv;
                priority = pv->vvoice->priority;
                stolen = 1;
            }
        }
    }
    return stolen;
}
