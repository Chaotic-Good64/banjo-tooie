#include "core1/n_synth.h"

// The compact sequence reader of the audio library (cseq.c in the N64 SDK)

u32 midiSeq_readEvent(N_ALCSeq *seq, u32 track, N_ALEvent *event, s32 arg3);
u8 midiSeq_readByte(N_ALCSeq *seq, u32 track);
u32 midiSeq_readVariableLength(N_ALCSeq *seq, u32 track);

// alCSeqNew
void midiSeq_init(N_ALCSeq *seq, u8 *ptr) {
    u32 i;
    u32 tmpOff;
    u32 flagTmp;

    seq->base = (N_ALCMidiHdr *) ptr;
    seq->validTracks = 0;
    seq->lastDeltaTicks = 0;
    seq->lastTicks = 0;
    seq->deltaFlag = 1;
    for (i = 0; i < seq->base->trackCount; i++) {
        seq->lastStatus[i] = 0;
        seq->curBUPtr[i] = 0;
        seq->curBULen[i] = 0;
        tmpOff = seq->base->trackOffset[i];
        if (tmpOff) {
            flagTmp = 1 << i;
            seq->validTracks |= flagTmp;
            seq->curLoc[i] = (u8 *) ((u32) ptr + tmpOff);
            seq->evtDeltaTicks[i] = midiSeq_readVariableLength(seq, i);
        } else {
            seq->curLoc[i] = 0;
        }
    }
    seq->qnpt = 1.0f / (f32) seq->base->division;
}

// alCSeqNextEvent
void midiSeq_getNextEvent(N_ALCSeq *seq, N_ALEvent *evt, s32 arg2) {
    u32 i;
    u32 firstTime = 0xFFFFFFFF;
    u32 firstTrack;
    u32 lastTicks = seq->lastDeltaTicks;

    for (i = 0; i < seq->base->trackCount; i++) {
        if ((seq->validTracks >> i) & 1) {
            if (seq->deltaFlag) {
                seq->evtDeltaTicks[i] -= lastTicks;
            }
            if (seq->evtDeltaTicks[i] < firstTime) {
                firstTime = seq->evtDeltaTicks[i];
                firstTrack = i;
            }
        }
    }
    midiSeq_readEvent(seq, firstTrack, evt, arg2);
    evt->msg.midi.ticks = firstTime;
    seq->lastTicks += firstTime;
    seq->lastDeltaTicks = firstTime;
    if (evt->type != AL_TRACK_END) {
        seq->evtDeltaTicks[firstTrack] += midiSeq_readVariableLength(seq, firstTrack);
    }
    seq->deltaFlag = 1;
}

// __alCSeqGetTrackEvent. With arg3 0, loops are not repeated
u32 midiSeq_readEvent(N_ALCSeq *seq, u32 track, N_ALEvent *event, s32 arg3) {
    u32 offset;
    u8 status;
    u8 loopCt;
    u8 curLpCt;
    u8 *tmpPtr;

    status = midiSeq_readByte(seq, track);
    if (status == AL_MIDI_Meta) {
        u8 type = midiSeq_readByte(seq, track);

        if (type == AL_MIDI_META_TEMPO) {
            event->type = AL_TEMPO_EVT;
            event->msg.tempo.status = status;
            event->msg.tempo.type = type;
            event->msg.tempo.byte1 = midiSeq_readByte(seq, track);
            event->msg.tempo.byte2 = midiSeq_readByte(seq, track);
            event->msg.tempo.byte3 = midiSeq_readByte(seq, track);
            seq->lastStatus[track] = 0;
        } else if (type == AL_MIDI_META_EOT) {
            u32 flagMask;

            flagMask = 1 << track;
            seq->validTracks = seq->validTracks ^ flagMask;
            if (seq->validTracks) {
                event->type = AL_TRACK_END;
            } else {
                event->type = AL_SEQ_END_EVT;
            }
        } else if (type == AL_CMIDI_LOOPSTART_CODE) {
            // the SDK ignores these two bytes, here they are the number of the loop
            status = midiSeq_readByte(seq, track);
            event->msg.midi.duration = status << 8;
            status = midiSeq_readByte(seq, track);
            event->msg.midi.duration += status;
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPSTART;
        } else if (type == AL_CMIDI_LOOPEND_CODE) {
            tmpPtr = seq->curLoc[track];
            loopCt = *tmpPtr++;
            curLpCt = *tmpPtr;
            if (curLpCt == 0 || arg3 == 0) {
                *tmpPtr = loopCt;
                seq->curLoc[track] = tmpPtr + 5;
            } else {
                if (curLpCt != 0xFF) {
                    *tmpPtr = curLpCt - 1;
                }
                tmpPtr++;
                offset = (*tmpPtr++) << 24;
                offset += (*tmpPtr++) << 16;
                offset += (*tmpPtr++) << 8;
                offset += *tmpPtr++;
                seq->curLoc[track] = tmpPtr - offset;
            }
            seq->lastStatus[track] = 0;
            event->type = AL_CSP_LOOPEND;
        }
    } else {
        event->type = AL_SEQ_MIDI_EVT;
        if (status & 0x80) {
            event->msg.midi.status = status & AL_MIDI_StatusMask;
            event->msg.midi.track = track;
            event->msg.midi.byte1 = midiSeq_readByte(seq, track);
            seq->lastStatus[track] = event->msg.midi.status;
        } else {
            event->msg.midi.status = seq->lastStatus[track];
            event->msg.midi.byte1 = status;
            event->msg.midi.track = track;
        }
        if ((event->msg.midi.status & 0xF0) != AL_MIDI_ProgramChange && (event->msg.midi.status & 0xF0) != AL_MIDI_ChannelPressure) {
            event->msg.midi.byte2 = midiSeq_readByte(seq, track);
            if ((event->msg.midi.status & 0xF0) == AL_MIDI_NoteOn) {
                event->msg.midi.duration = midiSeq_readVariableLength(seq, track);
            }
        } else {
            event->msg.midi.byte2 = 0;
        }
    }
    return TRUE;
}

// alCSeqGetTicks
s32 midiSeq_getTicks(N_ALCSeq *seq) {
    return seq->lastTicks;
}

// alCSeqSetLoc
void midiSeq_restoreMarker(N_ALCSeq *seq, N_ALCSeqMarker *m) {
    s32 i;

    seq->validTracks = m->validTracks;
    seq->lastTicks = m->lastTicks;
    seq->lastDeltaTicks = m->lastDeltaTicks;
    for (i = 0; i < seq->base->trackCount; i++) {
        seq->curLoc[i] = m->curLoc[i];
        seq->curBUPtr[i] = m->curBUPtr[i];
        seq->curBULen[i] = m->curBULen[i];
        seq->lastStatus[i] = m->lastStatus[i];
        seq->evtDeltaTicks[i] = m->evtDeltaTicks[i];
    }
}

// alCSeqGetLoc
void midiSeq_saveMarker(N_ALCSeq *seq, N_ALCSeqMarker *m) {
    s32 i;

    m->validTracks = seq->validTracks;
    m->lastTicks = seq->lastTicks;
    m->lastDeltaTicks = seq->lastDeltaTicks;
    for (i = 0; i < seq->base->trackCount; i++) {
        m->curLoc[i] = seq->curLoc[i];
        m->curBUPtr[i] = seq->curBUPtr[i];
        m->curBULen[i] = seq->curBULen[i];
        m->lastStatus[i] = seq->lastStatus[i];
        m->evtDeltaTicks[i] = seq->evtDeltaTicks[i];
    }
}

// alCSeqNewMarker
void midiSeq_findMarkerAtTicks(N_ALCSeq *seq, N_ALCSeqMarker *m, u32 ticks) {
    N_ALEvent evt;
    N_ALCSeq tempSeq;
    s32 i;

    midiSeq_init(&tempSeq, (u8 *) seq->base);
    do {
        m->validTracks = tempSeq.validTracks;
        m->lastTicks = tempSeq.lastTicks;
        m->lastDeltaTicks = tempSeq.lastDeltaTicks;
        for (i = 0; i < seq->base->trackCount; i++) {
            m->curLoc[i] = tempSeq.curLoc[i];
            m->curBUPtr[i] = tempSeq.curBUPtr[i];
            m->curBULen[i] = tempSeq.curBULen[i];
            m->lastStatus[i] = tempSeq.lastStatus[i];
            m->evtDeltaTicks[i] = tempSeq.evtDeltaTicks[i];
        }
        midiSeq_getNextEvent(&tempSeq, &evt, 0);
        if (evt.type == AL_SEQ_END_EVT) {
            break;
        }
    } while (tempSeq.lastTicks < ticks);
}

// Reads the whole sequence once and makes a marker at the start of each of the loops firstLoop to firstLoop + count - 1
void midiSeq_findLoopMarkers(N_ALCSeq *seq, N_ALCSeqMarker *markers, u32 count, u32 firstLoop) {
    N_ALEvent evt;
    N_ALCSeq tempSeq;
    s32 i;
    s32 left;
    N_ALCSeqMarker m;

    midiSeq_init(&tempSeq, (u8 *) seq->base);
    for (left = 0; left < count; left++) {
        markers[left].lastTicks = 0;
    }
    do {
        m.validTracks = tempSeq.validTracks;
        m.lastTicks = tempSeq.lastTicks;
        m.lastDeltaTicks = tempSeq.lastDeltaTicks;
        for (i = 0; i < seq->base->trackCount; i++) {
            m.curLoc[i] = tempSeq.curLoc[i];
            m.curBUPtr[i] = tempSeq.curBUPtr[i];
            m.curBULen[i] = tempSeq.curBULen[i];
            m.lastStatus[i] = tempSeq.lastStatus[i];
            m.evtDeltaTicks[i] = tempSeq.evtDeltaTicks[i];
        }
        midiSeq_getNextEvent(&tempSeq, &evt, 0);
        if (evt.type == AL_CSP_LOOPSTART) {
            if ((evt.msg.midi.duration >> 8) >= firstLoop && (evt.msg.midi.duration >> 8) < firstLoop + count) {
                if (markers[(evt.msg.midi.duration >> 8) - firstLoop].lastTicks == 0) {
                    markers[(evt.msg.midi.duration >> 8) - firstLoop] = m;
                    if (--left <= 0) {
                        return;
                    }
                }
            }
        }
    } while (evt.type != AL_SEQ_END_EVT);
}

// __getTrackByte
u8 midiSeq_readByte(N_ALCSeq *seq, u32 track) {
    u8 theByte;

    if (seq->curBULen[track]) {
        theByte = *seq->curBUPtr[track];
        seq->curBUPtr[track]++;
        seq->curBULen[track]--;
    } else {
        theByte = *seq->curLoc[track];
        seq->curLoc[track]++;
        if (theByte == AL_CMIDI_BLOCK_CODE) {
            u8 loBackUp;
            u8 hiBackUp;
            u8 theLen;
            u8 nextByte;
            u32 backup;

            nextByte = *seq->curLoc[track];
            seq->curLoc[track]++;
            if (nextByte != AL_CMIDI_BLOCK_CODE) {
                // a piece of the track that repeats: how far back it is, and how long
                hiBackUp = nextByte;
                loBackUp = *seq->curLoc[track];
                seq->curLoc[track]++;
                theLen = *seq->curLoc[track];
                seq->curLoc[track]++;
                backup = (u32) hiBackUp;
                backup = backup << 8;
                backup += loBackUp;
                seq->curBUPtr[track] = seq->curLoc[track] - (backup + 4);
                seq->curBULen[track] = (u32) theLen;
                theByte = *seq->curBUPtr[track];
                seq->curBUPtr[track]++;
                seq->curBULen[track]--;
            }
        }
    }
    return theByte;
}

// __readVarLen
u32 midiSeq_readVariableLength(N_ALCSeq *seq, u32 track) {
    u32 value;
    u32 c;

    value = (u32) midiSeq_readByte(seq, track);
    if (value & 0x80) {
        value &= 0x7F;
        do {
            c = (u32) midiSeq_readByte(seq, track);
            value = (value << 7) + (c & 0x7F);
        } while (c & 0x80);
    }
    return value;
}
