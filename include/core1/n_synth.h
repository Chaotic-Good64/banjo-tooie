#ifndef __CORE1_N_SYNTH_H__
#define __CORE1_N_SYNTH_H__

#include "common.h"

// Structs and command macros of the N64 SDK's n_audio library (n_synth.h, n_abi.h), with Rare's changes:
// the reverb works in stereo (two delay lines) and there can be more than one effect bus.

#define n_aPoleFilter(pkt, f, g, t, s)                                              \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = (_SHIFTL(A_POLEF, 24, 8) | _SHIFTL(f, 16, 8) | _SHIFTL(g, 0, 16)); \
    _a->words.w1 = (_SHIFTL(t, 24, 8) | _SHIFTL((unsigned int)(s), 0, 24));         \
}

#define n_aLoadBuffer(pkt, c, d, s)                                                 \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = (_SHIFTL(A_LOADBUFF, 24, 8) | _SHIFTL(c, 12, 12) | _SHIFTL(d, 0, 12)); \
    _a->words.w1 = (unsigned int)(s);                                               \
}

#define n_aSaveBuffer(pkt, c, d, s)                                                 \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = (_SHIFTL(A_SAVEBUFF, 24, 8) | _SHIFTL(c, 12, 12) | _SHIFTL(d, 0, 12)); \
    _a->words.w1 = (unsigned int)(s);                                               \
}

#define n_aResample(pkt, s, f, p, i, o)                                             \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = (_SHIFTL(A_RESAMPLE, 24, 8) | _SHIFTL(s, 0, 24));                \
    _a->words.w1 = (_SHIFTL(f, 30, 2) | _SHIFTL(p, 14, 16) | _SHIFTL(i, 2, 12) | _SHIFTL(o, 0, 2)); \
}

#define n_aLoadADPCM(pkt, c, d)                                                     \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = _SHIFTL(A_LOADADPCM, 24, 8) | _SHIFTL(c, 0, 24);                 \
    _a->words.w1 = (unsigned int) d;                                                \
}

#define n_aInterleave(pkt)                                                          \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = _SHIFTL(A_INTERLEAVE, 24, 8);                                    \
}

#define n_aADPCMdec(pkt, s, f, c, a, d)                                             \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = (_SHIFTL(A_ADPCM, 24, 8) | _SHIFTL(s, 0, 24));                   \
    _a->words.w1 = (_SHIFTL(f, 28, 4) | _SHIFTL(c, 16, 12) | _SHIFTL(a, 12, 4) | _SHIFTL(d, 0, 12)); \
}

#define n_aEnvMixer(pkt, f, t, s)                                                   \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = (_SHIFTL(A_ENVMIXER, 24, 8) | _SHIFTL(f, 16, 8) | _SHIFTL(t, 0, 16)); \
    _a->words.w1 = (unsigned int)(s);                                               \
}

// Rare's own command (number 0): a low-pass over the buffer at DMEM address d
#define n_aUnk0(pkt, d, r, c)                                                       \
{                                                                                   \
    Acmd *_a = (Acmd *)pkt;                                                         \
                                                                                    \
    _a->words.w0 = _SHIFTL(d, 0, 16);                                               \
    _a->words.w1 = (_SHIFTL(r, 16, 16) | _SHIFTL(c, 0, 16));                        \
}

#define N_REVERB_OUTCOUNT 0xB8
#define N_AL_TEMP_0 0
#define N_AL_TEMP_1 0x170
#define N_AL_TEMP_2 0x2E0
#define N_AL_MAIN_L_OUT 0x4E0
#define N_AL_MAIN_R_OUT 0x650
#define N_AL_AUX_L_OUT 0x7C0
#define N_AL_AUX_R_OUT 0x930

// Messages for audio_setVoiceParameter (n_alEnvmixerParam), and the types of an ALParam
enum {
    AL_FILTER_FREE_VOICE,
    AL_FILTER_SET_SOURCE,
    AL_FILTER_ADD_SOURCE,
    AL_FILTER_ADD_UPDATE,
    AL_FILTER_RESET,
    AL_FILTER_SET_WAVETABLE,
    AL_FILTER_SET_DRAM,
    AL_FILTER_SET_PITCH,
    AL_FILTER_SET_UNITY_PITCH,
    AL_FILTER_START,
    AL_FILTER_SET_STATE,
    AL_FILTER_SET_VOLUME,
    AL_FILTER_SET_PAN,
    AL_FILTER_START_VOICE_ALT,
    AL_FILTER_START_VOICE,
    AL_FILTER_STOP_VOICE,
    AL_FILTER_SET_FXAMT,
    AL_FILTER_SET_UNK17, // Rare's, from here on
    AL_FILTER_SET_LOWPASS_FC,
    AL_FILTER_SET_LOWPASS_GAIN
};

#define FIXED_SAMPLE 184 // samples per audio frame
#define EQPOWER_LENGTH 128
#define MAX_RATIO 1.99996
#define SCALE 16384
#define UNITY_PITCH 0x8000
#define RANGE 2.0f
#define CONVERT 173123.404906676f

typedef struct {
    s16 fc;
    s16 fgain;
    union {
        s16 fccoef[16];
        s64 force_aligned;
    } fcvec;
    s32 first;
    POLEF_STATE *fstate[2];
} ALLowPass;

typedef struct {
    u8 pad0[0x14];
    RESAMPLE_STATE *state[2];
    f32 ratio;
    s32 upitch;
    f32 delta;
    s32 first;
    void *ctrlList;
    void *ctrlTail;
    s32 motion;
} ALResampler;

typedef struct {
    u32 input;
    u32 output;
    s16 ffcoef;
    s16 fbcoef;
    s16 gain;
    f32 rsinc;
    f32 rsval;
    s32 rsdelta;
    f32 rsgain;
    ALLowPass *lp;
    ALResampler *rs;
} ALDelay;

typedef struct {
    u32 length;
    ALDelay *delay;
    u8 section_count;
    u8 pad9[0x17];
    s16 *base[2];
    s16 *input[2];
} ALFx;

typedef struct {
    u8 pad0[0x14];
    s32 sourceCount;
    s32 maxSources;
    struct PVoice_s **sources;
    ALFx *fx;
    ALFx *fx24;
    u8 pad28[0x1C];
    ALLowPass *unk44;
} ALAuxBus;

typedef struct {
    u8 pad0[4];
    Acmd *(*handler)(s32, Acmd *, s32);
    u8 pad8[0xC];
} ALMainBus;

typedef struct {
    ALPlayer *head;
    ALLink pFreeList;
    ALLink pAllocList;
    ALLink pLameList;
    s32 paramSamples;
    s32 curSamples;
    ALDMANew dma;
    ALHeap *heap;
    struct ALParam_s *paramList;
    ALMainBus *mainBus;
    ALAuxBus *auxBus;
    s32 numPVoices;
    s32 maxAuxBusses;
    s32 outputRate;
    s32 maxOutSamples;
    s32 sv_dramout;
    s32 sv_first;
} N_ALSynth;

typedef struct ALParam_s {
    struct ALParam_s *next;
    s32 delta;
    s16 type;
    union {
        f32 f;
        s32 i;
    } data;
    union {
        f32 f;
        s32 i;
    } moredata;
    u8 pad14[0x10]; // as large as an ALStartParamAlt
} ALParam;

typedef struct {
    struct ALParam_s *next;
    s32 delta;
    s16 type;
    s16 unity;
    f32 pitch;
    s16 volume;
    u8 pan;
    u8 fxMix;
    u8 unk14;
    u8 unk15;
    f32 unk18;
    s32 samples;
    ALWaveTable *wave;
} ALStartParamAlt;

typedef struct {
    struct ALParam_s *next;
    s32 delta;
    s16 type;
    s16 unity;
    ALWaveTable *wave;
} ALStartParam;

typedef struct {
    struct ALParam_s *next;
    s32 delta;
    s16 type;
    struct PVoice_s *pvoice;
} ALFreeParam;

typedef struct {
    u32 start;
    u32 end;
    u32 count;
    ADPCM_STATE state;
} N_ALADPCMloop;

// The SDK keeps the loop and the book behind pointers, here they are in the wave table itself
typedef struct {
    u8 *base;
    s32 len;
    N_ALADPCMloop loop;
    s32 order;
    s16 book[64];
    s32 npredictors;
} N_ALWaveTable;

typedef struct PVoice_s {
    ALLink node;
    struct ALVoice_s *vvoice;
    ADPCM_STATE *dc_state;
    ADPCM_STATE *dc_lstate;
    ALRawLoop dc_loop;
    N_ALWaveTable *dc_table;
    s32 dc_bookSize;
    ALDMAproc dc_dma;
    void *dc_dmaState;
    s32 dc_sample;
    s32 dc_lastsam;
    s32 dc_first;
    s32 dc_memin;
    RESAMPLE_STATE *rs_state;
    f32 rs_ratio;
    s32 rs_upitch;
    f32 rs_delta;
    s32 rs_first;
    ENVMIX_STATE *em_state;
    s16 em_pan;
    s16 em_volume;
    s16 em_cvolL;
    s16 em_cvolR;
    s16 em_dryamt;
    s16 em_wetamt;
    u16 em_lratl;
    s16 em_lratm;
    s16 em_ltgt;
    u16 em_rratl;
    s16 em_rratm;
    s16 em_rtgt;
    s32 em_delta;
    s32 em_segEnd;
    s32 em_first;
    ALParam *em_ctrlList;
    ALParam *em_ctrlTail;
    s32 em_motion;
    s32 offset;
    u8 unk8C;
    u8 pad8D[3];
    s16 unk90;
    s16 unk92;
    u8 pad94[4];
    s16 fccoef[16];
    s32 unkB8;
    POLEF_STATE *unkBC;
} PVoice;

typedef struct {
    s32 maxVVoices;
    s32 maxPVoices;
    s32 maxUpdates;
    s32 maxFXbusses;
    void *dmaproc;
    ALHeap *heap;
    s32 outputRate;
    u8 fxType[4];
    s32 *params[1];
} N_ALSynConfig;

// Events of the sequence player. Rare's events carry the track they come from
typedef struct {
    s32 ticks;
    u8 status;
    u8 track;
    u8 byte1;
    u8 byte2;
    s32 duration;
} N_ALMIDIEvent;

typedef struct {
    f32 unk0;
    f32 unk4;
} N_ALUnk24Event;

typedef struct {
    u8 bus;
    u8 param;
    u8 section;
    s32 value;
} N_ALFxParamEvent;

typedef struct {
    s16 type;
    union {
        N_ALMIDIEvent midi;
        ALTempoEvent tempo;
        ALNoteEvent note;
        ALVolumeEvent vol;
        ALOscEvent osc;
        ALSeqpVolEvent spvol;
        ALSeqpPriorityEvent sppriority;
        ALSeqpSeqEvent spseq;
        N_ALUnk24Event unk24;
        N_ALFxParamEvent fxParam;
    } msg;
} N_ALEvent;

typedef struct {
    ALLink node;
    ALMicroTime delta;
    N_ALEvent evt;
} N_ALEventListItem;

// Rare's, these come after AL_VIB_OSC_EVT
#define AL_SEQP_UNK24_EVT 24
#define AL_SEQP_FX_PARAM_EVT 25

// A compact sequence, with up to 32 tracks (the SDK's has 16)
#define N_CSEQ_TRACKS 32

typedef struct {
    u32 division;
    u32 trackCount;
    u32 trackOffset[1];
} N_ALCMidiHdr;

typedef struct {
    N_ALCMidiHdr *base;
    u32 validTracks;
    f32 qnpt;
    u32 lastTicks;
    u32 lastDeltaTicks;
    u32 deltaFlag;
    u8 *curLoc[N_CSEQ_TRACKS];
    u8 *curBUPtr[N_CSEQ_TRACKS];
    u8 curBULen[N_CSEQ_TRACKS];
    u8 lastStatus[N_CSEQ_TRACKS];
    u32 evtDeltaTicks[N_CSEQ_TRACKS];
} N_ALCSeq;

typedef struct {
    u32 validTracks;
    s32 lastTicks;
    u32 lastDeltaTicks;
    u8 *curLoc[N_CSEQ_TRACKS];
    u8 *curBUPtr[N_CSEQ_TRACKS];
    u8 curBULen[N_CSEQ_TRACKS];
    u8 lastStatus[N_CSEQ_TRACKS];
    u32 evtDeltaTicks[N_CSEQ_TRACKS];
} N_ALCSeqMarker;

// A sound with its envelope, key map and wave table inside (the SDK has pointers to them)
typedef struct {
    ALMicroTime attackTime;
    ALMicroTime decayTime;
    ALMicroTime releaseTime;
    u8 attackVolume;
    u8 decayVolume;
    s16 unkE;
    ALKeyMap keyMap;
    N_ALWaveTable wavetable;
    u8 samplePan;
    u8 sampleVolume;
} N_ALSound;

// ALInstrument without the sounds
typedef struct {
    u8 volume;
    u8 pan;
    u8 priority;
    u8 flags;
    u8 tremType;
    u8 tremRate;
    u8 tremDepth;
    u8 tremDelay;
    u8 vibType;
    u8 vibRate;
    u8 vibDepth;
    u8 vibDelay;
    s16 bendRange;
} N_ALInstrument;

typedef struct {
    s16 bendRange;
    u8 unk2;
    u8 pan;
    u8 priority;
    u8 vol;
    u8 fxmix;
    u8 fxBus;
    u8 sustain;
    u8 unk9; // current value of a volume fade
    u8 unkA; // its target
    u8 unkB; // its duration, the top bit doubles the steps upwards
    f32 unkC; // its step
    u8 unk10;
    u8 unk11; // low-pass filter on
    u8 unk12;
    u8 unk13;
    f32 pitchBend;
    ALMicroTime attackTime;
    ALMicroTime decayTime;
    ALMicroTime releaseTime;
    u8 unk24; // use the values from here on instead of those of the sound and the instrument
    u8 attackVolume;
    u8 decayVolume;
    s8 detune;
    u8 tremType;
    u8 tremRate;
    u8 tremDepth;
    u8 tremDelay;
    u8 vibType;
    u8 vibRate;
    u8 vibDepth;
    u8 vibDelay;
    u8 pad30;
    u8 unk31;
    u8 programBank;
    u8 instrument;
    u8 soundIndex;
} N_ALChanState;

typedef struct N_ALVoiceState_s {
    struct N_ALVoiceState_s *next;
    ALVoice voice;
    N_ALSound *sound;
    s16 soundIndex;
    s16 instrument;
    ALMicroTime envEndTime;
    f32 pitch;
    f32 vibrato;
    u8 envGain;
    u8 channel;
    u8 key;
    u8 velocity;
    u8 envPhase;
    u8 phase;
    u8 tremelo;
    u8 flags;
    void *tremOscState;
    void *vibOscState;
} N_ALVoiceState;

// Rare's has one more argument
typedef ALMicroTime (*N_ALOscInit)(void **oscState, f32 *initVal, u8 oscType, u8 oscRate, u8 oscDepth, u8 oscDelay, u8 arg6);

typedef struct {
    ALPlayer node;
    N_ALSynth *drvr;
    N_ALCSeq *target;
    ALMicroTime curTime;
    ALBank *bank;
    s32 uspt;
    s32 nextDelta;
    s32 state;
    u32 chanMask;
    s16 vol;
    u8 maxChannels;
    u8 debugFlags;
    N_ALEvent nextEvent;
    ALEventQueue evtq;
    ALMicroTime frameTime;
    N_ALChanState *chanState;
    N_ALVoiceState *vAllocHead;
    N_ALVoiceState *vAllocTail;
    N_ALVoiceState *vFreeList;
    N_ALOscInit initOsc;
    ALOscUpdate updateOsc;
    ALOscStop stopOsc;
    f32 unk7C;
    f32 unk80;
    OSMesgQueue *unk84;
    u8 maxVoices;
    u8 voiceCount;
} N_ALCSPlayer;

#undef alHeapAlloc
#define alHeapAlloc(hp, elem, size) midiHeap_alloc(0, 0, hp, elem, size)

extern N_ALSynth *D_800411F4;

void audio_insertLinkAfter(ALLink *element, ALLink *after); // alLink
void audio_removeLink(ALLink *element); // alUnlink
void *midiHeap_alloc(u8 *file, s32 line, ALHeap *hp, s32 num, s32 size); // alHeapDBAlloc
ALParam *audio_getParameter(void); // __allocParam
void audio_queueParameter(ALParam *param); // __freeParam
void audio_retireVoice(PVoice *pvoice); // _freePVoice
s32 audio_roundMicrosToSamples(s32 micros); // _timeToSamples
f32 audio_getPitchRatio(s32 cents); // alCents2Ratio
ALFx *midiReverb_new(s16 bus, N_ALSynConfig *c, ALHeap *hp); // n_alSynAllocFX
void audio_initVoice(PVoice *mv, ALDMANew dma, ALHeap *hp); // n_alN_PVoiceNew
Acmd *midiAudio_finishBuffer(s32 sampleOffset, Acmd *p); // n_alSavePull

void midiSeq_init(N_ALCSeq *seq, u8 *ptr);
void midiSeq_getNextEvent(N_ALCSeq *seq, N_ALEvent *evt, s32 arg2);
void audio_postEvent(ALEventQueue *evtq, N_ALEvent *evt, ALMicroTime delta, s32 arg3);
s32 audio_setVoiceParameter(PVoice *filter, s32 paramID, void *param); // n_alEnvmixerParam
Acmd *midiAudio_mixMainBus(s32 sampleOffset, Acmd *p); // n_alMainBusPull
void audio_queueMidiEvent(N_ALCSPlayer *seqp, s32 ticks, u8 status, u8 track, u8 byte1, u8 byte2); // alCSPSendMidi
s32 audio_setAdpcmWave(PVoice *filter, s32 paramID, void *param); // n_alLoadParam
Acmd *audio_decodeAdpcm(PVoice *filter, s16 *outp, s32 outCount, Acmd *p); // n_alAdpcmPull
Acmd *midiVoice_applyFilter(PVoice *filter, s16 *outp, s32 outCount, Acmd *p);
s32 midiVoice_setFilterParameter(PVoice *filter, s32 paramID, void *param);
Acmd *midiVoice_resample(PVoice *filter, s16 *outp, Acmd *p); // n_alResamplePull
Acmd *audio_updateVoice(PVoice *filter, s32 sampleOffset, Acmd *p); // n_alEnvmixerPull
void audio_initEffectsBus(ALFx **fx, N_ALSynConfig *c, s16 bus, ALHeap *hp);

Acmd *midiReverb_mixDelaySections(s32 arg0, Acmd *p, s32 arg2);
s32 midiReverb_setParameter(void *filter, s32 paramID, void *param);
void audio_initLowPassFilter(ALLowPass *lp);
void audio_updateLowPassFilter(ALLowPass *lp, f32 arg1);

#endif // __CORE1_N_SYNTH_H__
