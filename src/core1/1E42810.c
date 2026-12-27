#include "core1/n_synth.h"

// Envelope mixer of the audio library (n_env.c in the N64 SDK)

extern s16 D_80041290[]; // eqpower
extern u8 D_8007EA30;
extern u8 D_8007EA31;
extern u8 D_8007EA32;

Acmd *audio_mixVoice(PVoice *filter, s16 *inp, s16 *outp, s32 outCount, Acmd *p);
s16 audio_getVolumeRate(f32 vol, f32 tgt, s32 count, u16 *ratel);
s16 audio_updateVolume(s16 ivol, s32 samples, s16 ratem, u16 ratel);

// alCSPSendMidi
void audio_queueMidiEvent(N_ALCSPlayer *seqp, s32 ticks, u8 status, u8 track, u8 byte1, u8 byte2) {
    N_ALEvent evt;
    ALMicroTime delta;

    evt.type = AL_SEQP_MIDI_EVT;
    evt.msg.midi.ticks = 0;
    evt.msg.midi.status = status;
    evt.msg.midi.track = track;
    evt.msg.midi.byte1 = byte1;
    evt.msg.midi.byte2 = byte2;
    evt.msg.midi.duration = 0;
    delta = ticks;
    audio_postEvent(&seqp->evtq, &evt, delta, 0);
}

// n_alEnvmixerPull
Acmd *audio_updateVoice(PVoice *filter, s32 sampleOffset, Acmd *p) {
    Acmd *ptr = p;
    PVoice *e = filter;
    s16 inp;
    s32 lastOffset;
    s32 thisOffset = sampleOffset;
    s32 samples;
    s16 loutp = 0;
    s32 fVol;
    ALParam *thisParam;
    s32 outCount = FIXED_SAMPLE;

    inp = N_AL_TEMP_0;
    while (e->em_ctrlList != 0) {
        lastOffset = thisOffset;
        thisOffset = e->em_ctrlList->delta;
        samples = (thisOffset - lastOffset + FIXED_SAMPLE - 1) / FIXED_SAMPLE * FIXED_SAMPLE;
        if (samples == 0) {
            thisOffset = lastOffset;
        }
        if (samples > outCount) {
            break;
        }
        switch (e->em_ctrlList->type) {
            case AL_FILTER_START_VOICE_ALT: {
                ALStartParamAlt *param = (ALStartParamAlt *) e->em_ctrlList;
                s32 tmp;

                if (param->unity) {
                    e->rs_upitch = 1;
                }
                audio_setAdpcmWave(e, AL_FILTER_SET_WAVETABLE, param->wave);
                e->em_motion = AL_PLAYING;
                e->em_first = 1;
                e->em_delta = 0;
                e->em_segEnd = (param->samples + FIXED_SAMPLE - 1) / FIXED_SAMPLE * FIXED_SAMPLE;
                tmp = (param->volume + param->volume) / 2;
                e->em_volume = (s16) tmp;
                e->em_pan = param->pan;
                e->em_dryamt = (D_80041290[param->fxMix & 0x7F] & 0xFFFE) | (param->fxMix >> 7);
                if (!D_8007EA30) {
                    e->em_dryamt &= 0xFFFE;
                }
                e->em_wetamt = D_80041290[EQPOWER_LENGTH - (param->fxMix & 0x7F) - 1] & 0xFFFE;
                if (D_8007EA32) {
                    e->em_pan = (e->em_pan >> 1) + 32;
                } else if (D_8007EA31) {
                    e->em_pan = 64;
                }
                if (param->samples) {
                    e->em_cvolL = 1;
                    e->em_cvolR = 1;
                } else {
                    e->em_cvolL = (e->em_volume * D_80041290[e->em_pan]) >> 15;
                    e->em_cvolR = (e->em_volume * D_80041290[EQPOWER_LENGTH - e->em_pan - 1]) >> 15;
                }
                e->rs_ratio = param->pitch;
                e->unk92 = param->unk15;
                e->unk90 = param->unk18;
                e->unkB8 = 1;
                e->unk8C = param->unk14;
                break;
            }
            case AL_FILTER_SET_FXAMT:
            case AL_FILTER_SET_PAN:
            case AL_FILTER_SET_VOLUME:
                ptr = audio_mixVoice(e, &inp, &loutp, samples, ptr);
                if (e->em_delta >= e->em_segEnd) {
                    e->em_ltgt = (e->em_volume * D_80041290[e->em_pan]) >> 15;
                    e->em_rtgt = (e->em_volume * D_80041290[EQPOWER_LENGTH - e->em_pan - 1]) >> 15;
                    e->em_delta = e->em_segEnd;
                    e->em_cvolL = e->em_ltgt;
                    e->em_cvolR = e->em_rtgt;
                } else {
                    e->em_cvolL = audio_updateVolume(e->em_cvolL, e->em_delta, e->em_lratm, e->em_lratl);
                    e->em_cvolR = audio_updateVolume(e->em_cvolR, e->em_delta, e->em_rratm, e->em_rratl);
                }
                // the envelope never gets anywhere from a volume of 0
                if (e->em_cvolL == 0) {
                    e->em_cvolL = 1;
                }
                if (e->em_cvolR == 0) {
                    e->em_cvolR = 1;
                }
                if (e->em_ctrlList->type == AL_FILTER_SET_PAN) {
                    if (D_8007EA32) {
                        e->em_pan = ((s16) e->em_ctrlList->data.i >> 1) + 32;
                    } else if (D_8007EA31) {
                        e->em_pan = 64;
                    } else {
                        e->em_pan = (s16) e->em_ctrlList->data.i;
                    }
                }
                if (e->em_ctrlList->type == AL_FILTER_SET_VOLUME) {
                    e->em_delta = 0;
                    fVol = e->em_ctrlList->data.i;
                    fVol = (fVol + fVol) / 2;
                    e->em_volume = (s16) fVol;
                    e->em_segEnd = (e->em_ctrlList->moredata.i + FIXED_SAMPLE - 1) / FIXED_SAMPLE * FIXED_SAMPLE;
                }
                if (e->em_ctrlList->type == AL_FILTER_SET_FXAMT) {
                    if ((((e->em_dryamt ^ e->em_wetamt) & 1) ^ ((e->em_ctrlList->data.i + 1) >> 7)) && D_8007EA30) {
                        if (e->em_pan > 64) {
                            e->em_dryamt ^= 1;
                        } else {
                            e->em_wetamt ^= 1;
                        }
                    }
                    e->em_dryamt = (D_80041290[e->em_ctrlList->data.i & 0x7F] & 0xFFFE) | (e->em_dryamt & 1);
                    e->em_wetamt = (D_80041290[EQPOWER_LENGTH - (e->em_ctrlList->data.i & 0x7F) - 1] & 0xFFFE) | (e->em_wetamt & 1);
                }
                e->em_first = 1;
                break;
            case AL_FILTER_START_VOICE: {
                ALStartParam *param = (ALStartParam *) e->em_ctrlList;

                if (param->unity) {
                    e->rs_upitch = 1;
                }
                audio_setAdpcmWave(e, AL_FILTER_SET_WAVETABLE, param->wave);
                e->em_motion = AL_PLAYING;
                break;
            }
            case AL_FILTER_STOP_VOICE:
                ptr = audio_mixVoice(e, &inp, &loutp, samples, ptr);
                audio_setVoiceParameter(e, AL_FILTER_RESET, 0);
                break;
            case AL_FILTER_FREE_VOICE: {
                ALFreeParam *param = (ALFreeParam *) e->em_ctrlList;

                param->pvoice->offset = 0;
                audio_retireVoice(param->pvoice);
                break;
            }
            case AL_FILTER_SET_PITCH:
                ptr = audio_mixVoice(e, &inp, &loutp, samples, ptr);
                e->rs_ratio = e->em_ctrlList->data.f;
                break;
            case AL_FILTER_SET_UNITY_PITCH:
                ptr = audio_mixVoice(e, &inp, &loutp, samples, ptr);
                e->rs_upitch = 1;
                break;
            case AL_FILTER_SET_WAVETABLE:
                ptr = audio_mixVoice(e, &inp, &loutp, samples, ptr);
                audio_setAdpcmWave(e, AL_FILTER_SET_WAVETABLE, (void *) e->em_ctrlList->data.i);
                break;
            default:
                ptr = audio_mixVoice(e, &inp, &loutp, samples, ptr);
                audio_setVoiceParameter(e, e->em_ctrlList->type, (void *) e->em_ctrlList->data.i);
                break;
        }
        loutp += samples << 1;
        outCount -= samples;
        thisParam = e->em_ctrlList;
        e->em_ctrlList = e->em_ctrlList->next;
        if (e->em_ctrlList == 0) {
            e->em_ctrlTail = 0;
        }
        audio_queueParameter(thisParam);
    }
    ptr = audio_mixVoice(e, &inp, &loutp, outCount, ptr);
    if (e->em_delta > e->em_segEnd) {
        e->em_delta = e->em_segEnd;
    }
    return ptr;
}

// n_alEnvmixerParam
s32 audio_setVoiceParameter(PVoice *filter, s32 paramID, void *param) {
    PVoice *e = filter;

    switch (paramID) {
        case AL_FILTER_ADD_UPDATE:
            if (e->em_ctrlTail) {
                e->em_ctrlTail->next = (ALParam *) param;
            } else {
                e->em_ctrlList = (ALParam *) param;
            }
            e->em_ctrlTail = (ALParam *) param;
            break;
        case AL_FILTER_RESET:
            e->em_first = 1;
            e->em_motion = AL_STOPPED;
            e->em_volume = 1;
            e->em_segEnd = 0;
            e->rs_delta = 0.0f;
            e->rs_first = 1;
            e->rs_upitch = 0;
            midiVoice_setFilterParameter(e, AL_FILTER_RESET, param);
            break;
        case AL_FILTER_START:
            e->em_motion = AL_PLAYING;
            break;
        default:
            midiVoice_setFilterParameter(e, paramID, param);
            break;
    }
    return 0;
}

// _pullSubFrame
Acmd *audio_mixVoice(PVoice *filter, s16 *inp, s16 *outp, s32 outCount, Acmd *p) {
    Acmd *ptr = p;
    PVoice *e = filter;

    if (e->em_motion != AL_PLAYING || !outCount) {
        return ptr;
    }
    ptr = midiVoice_applyFilter(e, inp, outCount, p);
    if (e->em_first) {
        e->em_first = 0;
        e->em_ltgt = (e->em_volume * D_80041290[e->em_pan]) >> 15;
        e->em_lratm = audio_getVolumeRate((f32) e->em_cvolL, (f32) e->em_ltgt, e->em_segEnd, &e->em_lratl);
        e->em_rtgt = (e->em_volume * D_80041290[EQPOWER_LENGTH - e->em_pan - 1]) >> 15;
        e->em_rratm = audio_getVolumeRate((f32) e->em_cvolR, (f32) e->em_rtgt, e->em_segEnd, &e->em_rratl);
        aSetVolume(ptr++, A_LEFT | A_VOL, e->em_cvolL, e->em_dryamt, e->em_wetamt);
        aSetVolume(ptr++, A_RIGHT | A_VOL, e->em_rtgt, e->em_rratm, e->em_rratl);
        aSetVolume(ptr++, A_RIGHT | A_RATE, e->em_ltgt, e->em_lratm, e->em_lratl);
        n_aEnvMixer(ptr++, A_INIT, e->em_cvolR, osVirtualToPhysical(e->em_state));
    } else {
        n_aEnvMixer(ptr++, A_CONTINUE, 0, osVirtualToPhysical(e->em_state));
    }
    *inp += FIXED_SAMPLE << 1;
    e->em_delta += FIXED_SAMPLE;
    return ptr;
}

// _getRate. The volume changes in a straight line, the SDK's does it exponentially
s16 audio_getVolumeRate(f32 vol, f32 tgt, s32 count, u16 *ratel) {
    s16 s;
    s16 carry;
    f32 invn;
    f32 a;
    f32 frac;

    if (count == 0) {
        if (tgt >= vol) {
            *ratel = 0xFFFF;
            return 0x7FFF;
        } else {
            *ratel = 0;
            return -0x8000;
        }
    }
    invn = 1.0f / count;
    if (tgt < 1.0f) {
        tgt = 1.0f;
    }
    if (vol <= 0.0f) {
        vol = 1.0f;
    }
    a = (tgt - vol) * invn * 8.0f;
    s = (s16) a;
    frac = a - s;
    s--;
    frac += 1.0f;
    carry = (s16) frac;
    s += carry;
    frac -= carry;
    *ratel = (u16) (65535.0f * frac);
    return s;
}

// _getVol
s16 audio_updateVolume(s16 ivol, s32 samples, s16 ratem, u16 ratel) {
    s32 tmp;

    samples >>= 3;
    if (samples == 0) {
        return ivol;
    }
    tmp = ratel * samples;
    tmp >>= 16;
    tmp += ratem * samples;
    ivol += tmp;
    return ivol;
}
