#include "core1/n_synth.h"

// Filter setup, effect setup and voice setup of the audio library (n_drvrNew.c in the N64 SDK)

extern s32 D_80041268[];

f32 func_80013C48(f32, f32);

void audio_setLowPassCoefficients(f32 arg0, f32 arg1, f32 arg2, f32 *arg3, f32 *arg4) {
    f32 sp24;
    f32 sp20;
    f32 sp1C;

    if (arg1 >= arg0 - 200.0f) {
        arg1 = arg0 - 200.0f;
    }
    sp24 = func_80013C48(arg1 * 3.14159265f, arg0);
    sp20 = sp24 * sp24;
    sp1C = sp24 * 1.41421366f / arg2;
    arg3[0] = sp20 / (1.0f + sp20 + sp1C);
    arg3[1] = arg3[0] * 2.0f;
    arg3[2] = arg3[0];
    arg4[1] = (sp20 - 1.0f) * 2.0f / (1.0f + sp20 + sp1C);
    arg4[2] = (1.0f + sp20 - sp1C) / (1.0f + sp20 + sp1C);
}

// _init_lpfilter
void audio_initLowPassFilter(ALLowPass *lp) {
    s32 i;
    s32 temp;
    s16 fc;
    f32 ffc;
    f32 fcoef;
    f32 scale;

    temp = lp->fc * (f32) SCALE;
    fc = temp >> 15;
    lp->fgain = (f32) SCALE - fc;
    lp->first = 0;
    for (i = 0; i < 8; i++) {
        lp->fcvec.fccoef[i] = 0;
    }
    lp->fcvec.fccoef[i++] = fc;
    scale = SCALE;
    fcoef = ffc = fc / scale;
    for (; i < 16; i++) {
        fcoef *= ffc;
        lp->fcvec.fccoef[i] = fcoef * scale;
    }
}

// Pitch ratio for a number of semitones, like the SDK's alCents2Ratio
f32 audio_getSemitoneRatio(s32 semitones) {
    f32 x;
    f32 ratio = 1.0f;

    if (semitones >= 0) {
        x = 1.0594631f;
    } else {
        x = 0.9438743f;
        semitones = -semitones;
    }
    while (semitones) {
        if (semitones & 1) {
            ratio *= x;
        }
        x *= x;
        semitones >>= 1;
    }
    return ratio;
}

void audio_updateLowPassFilter(ALLowPass *lp, f32 arg1) {
    s32 i;
    f32 sp30[3];
    f32 sp24[3];

    if (lp->fgain == 0) {
        return;
    }
    if (lp->fgain < 10) {
        lp->fgain = 10;
    }
    audio_setLowPassCoefficients(arg1, lp->fc + 10.0f, lp->fgain / 10.0f, sp30, sp24);
    for (i = 3; i < 8; i++) {
        lp->fcvec.fccoef[i] = 0;
    }
    lp->fcvec.fccoef[0] = sp30[0] * (26768.0f - lp->fgain * 128.0f);
    lp->fcvec.fccoef[1] = sp30[1] * (26768.0f - lp->fgain * 128.0f);
    lp->fcvec.fccoef[2] = 0;
    lp->fcvec.fccoef[8] = sp24[1] * -16384.0f;
    lp->fcvec.fccoef[9] = sp24[2] * -16384.0f;
    for (i = 10; i < 16; i++) {
        lp->fcvec.fccoef[i] = 0;
    }
}

// n_alFxNew
void audio_initEffectsBus(ALFx **fx, N_ALSynConfig *c, s16 bus, ALHeap *hp) {
    u16 i;
    u16 j;
    u16 k;
    s32 *param = 0;
    ALDelay *d;
    ALFx *r;

    r = alHeapAlloc(hp, 1, sizeof(ALFx));
    *fx = r;
    switch (c->fxType[bus]) {
        case AL_FX_CUSTOM:
            param = c->params[bus];
            break;
        default:
            param = D_80041268;
            break;
    }
    j = 0;
    r->section_count = param[j++];
    r->length = param[j++];
    r->delay = alHeapAlloc(hp, r->section_count, sizeof(ALDelay));
    r->base[0] = alHeapAlloc(hp, r->length, sizeof(s16));
    r->input[0] = r->base[0];
    r->base[1] = alHeapAlloc(hp, r->length, sizeof(s16));
    r->input[1] = r->base[1];
    for (k = 0; k < r->length; k++) {
        r->base[0][k] = r->base[1][k] = 0;
    }
    for (i = 0; i < r->section_count; i++) {
        d = &r->delay[i];
        d->input = param[j++];
        d->output = param[j++];
        d->fbcoef = param[j++];
        d->ffcoef = param[j++];
        d->gain = param[j++];
        if (param[j]) {
            d->rsinc = ((((f32) param[j++]) / 1000) * RANGE) / c->outputRate;
            d->rsgain = (((f32) param[j++]) / CONVERT) * (d->output - d->input);
            d->rsval = 1.0f;
            d->rsdelta = 0;
            d->rs = alHeapAlloc(hp, 1, sizeof(ALResampler));
            d->rs->state[0] = alHeapAlloc(hp, 1, sizeof(RESAMPLE_STATE));
            d->rs->state[1] = alHeapAlloc(hp, 1, sizeof(RESAMPLE_STATE));
            d->rs->delta = 0.0f;
            d->rs->first = 1;
        } else {
            d->rs = 0;
            j++;
            j++;
        }
        if (param[j]) {
            d->lp = alHeapAlloc(hp, 1, sizeof(ALLowPass));
            d->lp->fstate[0] = alHeapAlloc(hp, 1, sizeof(POLEF_STATE));
            d->lp->fstate[1] = alHeapAlloc(hp, 1, sizeof(POLEF_STATE));
            d->lp->fc = param[j++];
            audio_initLowPassFilter(d->lp);
        } else {
            d->lp = 0;
            j++;
        }
    }
}

// alN_PVoiceNew
void audio_initVoice(PVoice *mv, ALDMANew dmaNew, ALHeap *hp) {
    mv->dc_state = alHeapAlloc(hp, 1, sizeof(ADPCM_STATE));
    mv->dc_lstate = alHeapAlloc(hp, 1, sizeof(ADPCM_STATE));
    mv->dc_dma = dmaNew(&mv->dc_dmaState);
    mv->dc_lastsam = 0;
    mv->dc_first = 1;
    mv->dc_memin = 0;
    mv->rs_state = alHeapAlloc(hp, 1, sizeof(RESAMPLE_STATE));
    mv->rs_delta = 0.0f;
    mv->rs_first = 1;
    mv->rs_ratio = 1.0f;
    mv->rs_upitch = 0;
    mv->em_state = alHeapAlloc(hp, 1, sizeof(ENVMIX_STATE));
    mv->em_first = 1;
    mv->em_motion = AL_STOPPED;
    mv->em_volume = 1;
    mv->em_ltgt = 1;
    mv->em_rtgt = 1;
    mv->em_cvolL = 1;
    mv->em_cvolR = 1;
    mv->em_dryamt = 0;
    mv->em_wetamt = 0;
    mv->em_lratm = 1;
    mv->em_lratl = 0;
    mv->em_lratm = 1;
    mv->em_lratl = 0;
    mv->em_delta = 0;
    mv->em_segEnd = 0;
    mv->em_pan = 0;
    mv->em_ctrlList = 0;
    mv->em_ctrlTail = 0;
    mv->unk8C = 0;
    mv->unk92 = 0;
    mv->unk90 = 0;
    mv->unkBC = alHeapAlloc(hp, 1, sizeof(POLEF_STATE));
    mv->unkB8 = 0;
}
