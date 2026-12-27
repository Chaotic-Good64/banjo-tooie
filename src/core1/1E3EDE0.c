#include "core1/n_synth.h"

// Reverb and chorus effect of the audio library (n_reverb.c in the N64 SDK)

#define SWAP(in, out)   \
{                       \
    s16 t = out;        \
    out = in;           \
    in = t;             \
}

extern u8 D_8007EA33[];
extern u8 D_8007EA34[];

f32 func_80013C48(f32, f32);
Acmd *midiAudio_mixAuxBus(s32, Acmd *, s32, s32 *);

Acmd *midiReverb_loadDelay(ALFx *r, ALDelay *d, s32 bus, s32 buff, Acmd *p);
Acmd *midiReverb_loadBuffer(ALFx *r, s32 bus, s16 *curr_ptr, s32 buff, s32 count, Acmd *p);
Acmd *midiReverb_saveBuffer(ALFx *r, s32 bus, s16 *curr_ptr, s32 buff, Acmd *p);
Acmd *midiReverb_applyLowPass(ALLowPass *lp, s32 bus, s32 buff, Acmd *p);
f32 midiReverb_getRateScale(ALDelay *d, s32 count);

// n_alFxPull
Acmd *midiReverb_mixDelaySections(s32 arg0, Acmd *p, s32 arg2) {
    Acmd *ptr = p;
    ALFx *r = D_800411F4->auxBus[arg2].fx;
    s16 i, buff1, buff2, input, output;
    s16 *in_ptr;
    s16 *out_ptr;
    s16 *prev_out_ptr = 0;
    ALDelay *d;
    s32 sp58 = 1;
    u32 j;

    ptr = midiAudio_mixAuxBus(arg0, p, arg2, &sp58);
    input = N_AL_AUX_L_OUT;
    output = N_AL_AUX_R_OUT;
    buff1 = N_AL_TEMP_0;
    buff2 = N_AL_TEMP_1;
    if (D_8007EA33[arg2] == 0) {
        aMix(ptr++, 0, 0xC000, N_AL_AUX_L_OUT, input);
        aMix(ptr++, 0, 0x4000, N_AL_AUX_R_OUT, input);
    }
    ptr = midiReverb_saveBuffer(r, 0, r->input[0], input, ptr);
    if (D_8007EA33[arg2] != 0) {
        ptr = midiReverb_saveBuffer(r, 1, r->input[1], N_AL_AUX_R_OUT, ptr);
    }
    for (j = 0; j <= D_8007EA33[arg2]; j++) {
        aClearBuffer(ptr++, output, N_REVERB_OUTCOUNT << 1);
        for (i = 0; i < r->section_count; i++) {
            d = &r->delay[i];
            in_ptr = &r->input[j][-d->input];
            out_ptr = &r->input[j][-d->output];
            if (D_8007EA34[arg2] && D_8007EA33[arg2]) {
                d->ffcoef = -d->ffcoef;
                d->fbcoef = -d->fbcoef;
            }
            if (in_ptr == prev_out_ptr) {
                SWAP(buff1, buff2);
            } else {
                ptr = midiReverb_loadBuffer(r, j, in_ptr, buff1, N_REVERB_OUTCOUNT, ptr);
            }
            ptr = midiReverb_loadDelay(r, d, j, buff2, ptr);
            if (d->ffcoef) {
                aMix(ptr++, 0, (u16)d->ffcoef, buff1, buff2);
                if (!d->rs && !d->lp) {
                    ptr = midiReverb_saveBuffer(r, j, out_ptr, buff2, ptr);
                }
            }
            if (d->fbcoef) {
                aMix(ptr++, 0, (u16)d->fbcoef, buff2, buff1);
                ptr = midiReverb_saveBuffer(r, j, in_ptr, buff1, ptr);
            }
            if (d->lp) {
                ptr = midiReverb_applyLowPass(d->lp, j, buff2, ptr);
            }
            if (!d->rs) {
                ptr = midiReverb_saveBuffer(r, j, out_ptr, buff2, ptr);
            }
            if (d->gain) {
                if (D_8007EA33[arg2]) {
                    aMix(ptr++, 0, (u16)d->gain, buff2, output);
                } else {
                    u32 gain = d->gain * 1.4142f;

                    if (gain > 0x7FFF) {
                        gain = 0x7FFF;
                    }
                    aMix(ptr++, 0, (u16)gain, buff2, output);
                }
            }
            prev_out_ptr = &r->input[j][d->output];
        }
        if (D_8007EA33[arg2] && j == 0) {
            ptr = midiReverb_loadBuffer(r, 1, r->input[1], input, N_REVERB_OUTCOUNT, ptr);
            if (D_8007EA34[arg2]) {
                aMix(ptr++, 0, 0x5A82, output, 0x650);
            } else {
                aMix(ptr++, 0, 0x5A82, output, 0x4E0);
            }
        } else {
        }
        aDMEMMove(ptr++, output, N_AL_AUX_L_OUT, N_REVERB_OUTCOUNT << 1);
        r->input[j] += N_REVERB_OUTCOUNT;
        if (r->input[j] > &r->base[j][r->length]) {
            r->input[j] -= r->length;
        }
    }
    return ptr;
}

// n_alFxParamHdl
s32 midiReverb_setParameter(void *filter, s32 paramID, void *param) {
    ALFx *f = (ALFx *) filter;
    s32 p = paramID & 7;
    s32 s = paramID >> 3;
    s32 val = *(s32 *) param;
    f32 depth;

    if (s >= f->section_count) {
        return 0;
    }
    switch (p) {
        case 0:
            f->delay[s].input = ((s32) val * D_800411F4->outputRate / 1000) & ~7;
            break;
        case 1:
            f->delay[s].output = ((s32) val * D_800411F4->outputRate / 1000) & ~7;
            break;
        case 2:
            f->delay[s].fbcoef = val;
            break;
        case 3:
            f->delay[s].ffcoef = val;
            break;
        case 4:
            f->delay[s].gain = val;
            break;
        case 5:
            f->delay[s].rsinc = ((((f32) val) / 1000) * RANGE) / D_800411F4->outputRate;
            break;
        case 6:
            depth = val;
            break;
        case 7:
            if (f->delay[s].lp) {
                f->delay[s].lp->fc = val;
                audio_initLowPassFilter(f->delay[s].lp);
            }
            break;
    }
    if (f->delay[s].input >= f->length - 0x10) {
        f->delay[s].input = f->length - 0x10;
    }
    if (f->delay[s].input >= f->length - 8) {
        f->delay[s].input = f->length - 8;
    }
    if (f->delay[s].input >= f->delay[s].output) {
        f->delay[s].output = f->delay[s].input + 8;
    }
    if (f->delay[s].rs) {
        if (p != 6) {
            if (f->delay[s].output - f->delay[s].input) {
                depth = f->delay[s].rsgain / (f->delay[s].output - f->delay[s].input) * CONVERT;
            } else {
                depth = 0.0f;
            }
        }
        f->delay[s].rsgain = (f->delay[s].output - f->delay[s].input) * (depth / CONVERT);
    }
    return 0;
}

// _n_loadOutputBuffer
Acmd *midiReverb_loadDelay(ALFx *r, ALDelay *d, s32 bus, s32 buff, Acmd *p) {
    Acmd *ptr = p;
    s32 ratio;
    s32 count;
    s32 rbuff = N_AL_TEMP_2;
    s16 *out_ptr;
    f32 fincount;
    f32 fratio;
    f32 delta;
    s32 ramalign = 0;
    s32 length;
    s32 inCount = N_REVERB_OUTCOUNT;
    s16 tmp;

    if (d->rs) {
        length = d->output - d->input;
        delta = midiReverb_getRateScale(d, inCount);
        delta /= length;
        delta = (s32) (delta * UNITY_PITCH);
        delta = delta / UNITY_PITCH;
        fratio = 1.0f - delta;
        fincount = d->rs->delta + (fratio * (f32) inCount);
        count = (s32) fincount;
        d->rs->delta = fincount - (f32) count;
        out_ptr = &r->input[bus][-(d->output - d->rsdelta)];
        ramalign = ((s32) out_ptr & 7) >> 1;
        ptr = midiReverb_loadBuffer(r, bus, out_ptr - ramalign, rbuff, count + ramalign, ptr);
        ratio = (s32) (fratio * UNITY_PITCH);
        tmp = buff >> 8;
        n_aResample(ptr++, osVirtualToPhysical(d->rs->state[bus]), d->rs->first, ratio, rbuff + (ramalign << 1), tmp);
        d->rs->first = 0;
        d->rsdelta += count - inCount;
    } else {
        out_ptr = &r->input[bus][-d->output];
        ptr = midiReverb_loadBuffer(r, bus, out_ptr, buff, N_REVERB_OUTCOUNT, ptr);
    }
    return ptr;
}

// _n_loadBuffer
Acmd *midiReverb_loadBuffer(ALFx *r, s32 bus, s16 *curr_ptr, s32 buff, s32 count, Acmd *p) {
    Acmd *ptr = p;
    s32 after_end;
    s32 before_end;
    s16 *updated_ptr;
    s16 *delay_end;

    delay_end = &r->base[bus][r->length];
    if (curr_ptr < r->base[bus]) {
        curr_ptr += r->length;
    }
    updated_ptr = curr_ptr + count;
    if (updated_ptr > delay_end) {
        after_end = updated_ptr - delay_end;
        before_end = delay_end - curr_ptr;
        n_aLoadBuffer(ptr++, before_end << 1, buff, osVirtualToPhysical(curr_ptr));
        n_aLoadBuffer(ptr++, after_end << 1, buff + (before_end << 1), osVirtualToPhysical(r->base[bus]));
    } else {
        n_aLoadBuffer(ptr++, count << 1, buff, osVirtualToPhysical(curr_ptr));
    }
    return ptr;
}

// __n_saveBuffer
Acmd *midiReverb_saveBuffer(ALFx *r, s32 bus, s16 *curr_ptr, s32 buff, Acmd *p) {
    Acmd *ptr = p;
    s32 after_end;
    s32 before_end;
    s16 *updated_ptr;
    s16 *delay_end;

    delay_end = &r->base[bus][r->length];
    if (curr_ptr < r->base[bus]) {
        curr_ptr += r->length;
    }
    updated_ptr = curr_ptr + N_REVERB_OUTCOUNT;
    if (updated_ptr > delay_end) {
        after_end = updated_ptr - delay_end;
        before_end = delay_end - curr_ptr;
        n_aSaveBuffer(ptr++, before_end << 1, buff, osVirtualToPhysical(curr_ptr));
        n_aSaveBuffer(ptr++, after_end << 1, buff + (before_end << 1), osVirtualToPhysical(r->base[bus]));
    } else {
        n_aSaveBuffer(ptr++, N_REVERB_OUTCOUNT << 1, buff, osVirtualToPhysical(curr_ptr));
    }
    return ptr;
}

// __n_filterBuffer
Acmd *midiReverb_applyLowPass(ALLowPass *lp, s32 bus, s32 buff, Acmd *p) {
    Acmd *ptr = p;
    s16 t = buff >> 8;

    n_aLoadADPCM(ptr++, 32, osVirtualToPhysical(lp->fcvec.fccoef));
    n_aPoleFilter(ptr++, lp->first, lp->fgain, t, osVirtualToPhysical(lp->fstate[bus]));
    lp->first = 0;
    return ptr;
}

// _doModFunc
f32 midiReverb_getRateScale(ALDelay *d, s32 count) {
    f32 val;

    d->rsval += d->rsinc * count;
    d->rsval = (d->rsval > RANGE) ? d->rsval - (RANGE * 2) : d->rsval;
    val = d->rsval;
    val = (val < 0) ? -val : val;
    val -= RANGE / 2;
    return d->rsgain * val;
}
