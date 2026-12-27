#include "core1/n_synth.h"

// ADPCM loader of the audio library (n_load.c in the N64 SDK)

#define ADPCMFBYTES 9
#define LFSAMPLES 4

Acmd *audio_decodeAdpcmBlock(Acmd *ptr, PVoice *f, s32 tsam, s32 nbytes, s16 outp, s16 inp, u32 flags);

// Whether the loop is not empty
s32 audio_hasLoop(N_ALADPCMloop *loop) {
    if (loop->start == loop->end) {
        return 0;
    } else {
        return 1;
    }
}

// n_alAdpcmPull
Acmd *audio_decodeAdpcm(PVoice *filter, s16 *outp, s32 outCount, Acmd *p) {
    Acmd *ptr = p;
    s16 inp;
    s32 tsam;
    s32 nframes;
    s32 nbytes;
    s32 overFlow;
    s32 startZero;
    s32 nOver;
    s32 nSam;
    s32 op;
    s32 nLeft;
    s32 bEnd;
    s32 decoded = 0;
    s32 looped = 0;
    PVoice *f = filter;

    if (outCount == 0) {
        return ptr;
    }
    inp = N_AL_TEMP_0;
    n_aLoadADPCM(ptr++, f->dc_bookSize, K0_TO_PHYS(f->dc_table->book));
    looped = (outCount + f->dc_sample > f->dc_loop.end) && (f->dc_loop.count != 0);
    if (looped) {
        nSam = f->dc_loop.end - f->dc_sample;
    } else {
        nSam = outCount;
    }
    if (f->dc_lastsam) {
        nLeft = ADPCMFSIZE - f->dc_lastsam;
    } else {
        nLeft = 0;
    }
    tsam = nSam - nLeft;
    if (tsam < 0) {
        tsam = 0;
    }
    nframes = (tsam + ADPCMFSIZE - 1) >> LFSAMPLES;
    nbytes = nframes * ADPCMFBYTES;
    if (looped) {
        ptr = audio_decodeAdpcmBlock(ptr, f, tsam, nbytes, *outp, inp, f->dc_first);
        if (f->dc_lastsam) {
            *outp += f->dc_lastsam << 1;
        } else {
            *outp += ADPCMFSIZE << 1;
        }
        // go on from the start of the loop
        f->dc_lastsam = f->dc_loop.start & 0xF;
        f->dc_memin = (s32) f->dc_table->base + ADPCMFBYTES * ((s32) (f->dc_loop.start >> LFSAMPLES) + 1);
        f->dc_sample = f->dc_loop.start;
        bEnd = *outp;
        while (outCount > nSam) {
            outCount -= nSam;
            // the next part is decoded to the first frame boundary after the last one, then moved to where it belongs
            op = (bEnd + ((nframes + 1) << (LFSAMPLES + 1)) + 16) & ~0x1F;
            bEnd += nSam << 1;
            if (f->dc_loop.count != -1 && f->dc_loop.count != 0) {
                f->dc_loop.count--;
            }
            nSam = MIN(outCount, f->dc_loop.end - f->dc_loop.start);
            tsam = nSam - ADPCMFSIZE + f->dc_lastsam;
            if (tsam < 0) {
                tsam = 0;
            }
            nframes = (tsam + ADPCMFSIZE - 1) >> LFSAMPLES;
            nbytes = nframes * ADPCMFBYTES;
            ptr = audio_decodeAdpcmBlock(ptr, f, tsam, nbytes, op, inp, f->dc_first | A_LOOP);
            aDMEMMove(ptr++, op + (f->dc_lastsam << 1), bEnd, nSam << 1);
        }
        f->dc_lastsam = (outCount + f->dc_lastsam) & 0xF;
        f->dc_sample += outCount;
        f->dc_memin += ADPCMFBYTES * nframes;
        return ptr;
    }
    nSam = nframes << LFSAMPLES;
    // overFlow is the number of bytes past the end of the sound
    overFlow = f->dc_memin + nbytes - ((s32) f->dc_table->base + f->dc_table->len);
    if (overFlow < 0) {
        overFlow = 0;
    }
    nOver = (overFlow / ADPCMFBYTES) << LFSAMPLES;
    if (nOver > nSam + nLeft) {
        nOver = nSam + nLeft;
    }
    nbytes -= overFlow;
    if ((nOver - (nOver & 0xF)) < outCount) {
        decoded = 1;
        ptr = audio_decodeAdpcmBlock(ptr, f, nSam - nOver, nbytes, *outp, inp, f->dc_first);
        if (f->dc_lastsam) {
            *outp += f->dc_lastsam << 1;
        } else {
            *outp += ADPCMFSIZE << 1;
        }
        f->dc_lastsam = (outCount + f->dc_lastsam) & 0xF;
        f->dc_sample += outCount;
        f->dc_memin += ADPCMFBYTES * nframes;
    } else {
        f->dc_lastsam = 0;
        f->dc_memin += ADPCMFBYTES * nframes;
    }
    if (nOver) {
        f->dc_lastsam = 0;
        if (decoded) {
            startZero = (nLeft + nSam - nOver) << 1;
        } else {
            startZero = 0;
        }
        aClearBuffer(ptr++, startZero + *outp, nOver << 1);
    }
    return ptr;
}

// n_alLoadParam
s32 audio_setAdpcmWave(PVoice *filter, s32 paramID, void *param) {
    PVoice *a = filter;

    switch (paramID) {
        case AL_FILTER_SET_WAVETABLE:
            a->dc_table = (N_ALWaveTable *) param;
            a->dc_memin = (s32) a->dc_table->base;
            a->dc_sample = 0;
            a->dc_table->len = ADPCMFBYTES * ((s32) (a->dc_table->len / ADPCMFBYTES));
            a->dc_bookSize = 2 * a->dc_table->order * a->dc_table->npredictors * ADPCMVSIZE;
            if (audio_hasLoop(&a->dc_table->loop)) {
                a->dc_loop.start = a->dc_table->loop.start;
                a->dc_loop.end = a->dc_table->loop.end;
                a->dc_loop.count = a->dc_table->loop.count;
                bcopy(a->dc_table->loop.state, a->dc_lstate, sizeof(ADPCM_STATE));
            } else {
                a->dc_loop.start = a->dc_loop.end = a->dc_loop.count = 0;
            }
            break;
        case AL_FILTER_RESET:
            a->dc_lastsam = 0;
            a->dc_first = 1;
            a->dc_sample = 0;
            if (a->dc_table) {
                a->dc_memin = (s32) a->dc_table->base;
                if (audio_hasLoop(&a->dc_table->loop)) {
                    a->dc_loop.count = a->dc_table->loop.count;
                }
            }
            break;
        default:
            break;
    }
    return 0;
}

// _decodeChunk
Acmd *audio_decodeAdpcmBlock(Acmd *ptr, PVoice *f, s32 tsam, s32 nbytes, s16 outp, s16 inp, u32 flags) {
    s32 dramAlign;
    s32 dramLoc;

    if (nbytes > 0) {
        dramLoc = (f->dc_dma)(f->dc_memin, nbytes, f->dc_dmaState);
        dramAlign = dramLoc & 7;
        nbytes += dramAlign;
        n_aLoadBuffer(ptr++, nbytes + 8 - (nbytes & 7), inp, dramLoc - dramAlign);
    } else {
        dramAlign = 0;
    }
    if (flags & A_LOOP) {
        aSetLoop(ptr++, K0_TO_PHYS(f->dc_lstate));
    }
    n_aADPCMdec(ptr++, K0_TO_PHYS(f->dc_state), flags, tsam << 1, dramAlign, outp);
    f->dc_first = 0;
    return ptr;
}
