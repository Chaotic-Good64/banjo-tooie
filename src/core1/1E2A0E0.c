#include "common.h"
#include "core1/1E2A0E0.h"
#include "core1/n_synth.h"
#include "threads.h"

extern s32 rom_pendingReads;
extern void *rom_pendingAddr[]; // RAM address of each pending ROM read (1-based)
extern s32 rom_pendingSize[];   // size of each pending ROM read
extern s32 D_8003CC64;
extern s32 D_8003CA40;

void audioMgr_initQueues(void);
void midiSoundPlayer_initSystem(void);
void musicTrack_init(void);
void audioMgr_setFxMode(s32);
void audioMgr_setFxBusMode(s32, s32);
void audioMgr_startThread(void);
extern s32 osViClock;

// An audio sample buffer streamed from the cartridge (the SDK sample audio manager's DMABuffer).
typedef struct {
    ALLink node;
    s32 startAddr;
    u32 lastFrame;
    char *ptr;
} AudioDmaBuffer;

typedef struct {
    u8 initialized;
    AudioDmaBuffer *firstUsed;
    AudioDmaBuffer *firstFree;
} AudioDmaState;

struct AudioFrame;

// The message sent when a frame is mixed (SDK: AudioDoneMsg).
typedef struct {
    s16 type;
    struct AudioFrame *frame;
} AudioDoneMesg;

// One audio output frame (SDK: AudioInfo).
typedef struct AudioFrame {
    s16 *data;          // the sample buffer
    s16 frameSamples;   // samples in this frame
    AudioDoneMesg msg;
} AudioFrame;

#define AUDIO_HEAP_ALLOC(size) midiHeap_alloc(NULL, 0, D_8006A1A8.heap, 1, (size))
#define NUM_DMA_BUFFERS 90
#define NUM_DMA_MESGS 50
#define NUM_FRAME_MESGS 8
#define NUM_PI_MESGS 16
#define AUDIO_STACK_SIZE 0xE50
#define CMD_LIST_SIZE 2500
#define FRAME_BUFFER_SIZE 1840
#define OUTPUT_RATE 22050

// Command lists (double-buffered) and output frames (SDK: the first part of AMAudioMgr).
typedef struct {
    Acmd *cmdLists[2];
    AudioFrame *frames[3];
} AudioMgr;

extern s32 D_8003CA44; // the reverb settings
void midiSoundPlayer_initSynth(ALGlobals *g, N_ALSynConfig *c);
void audioMgr_threadMain(void *);
ALDMAproc audioMgr_dmaNew(AudioDmaState **state);

AudioMgr D_800459E0;
OSThread D_800459F8;
u64 D_80045BA8[2]; // the audio thread's float registers
OSMesgQueue D_80045BB8;
OSMesg D_80045BD0[NUM_FRAME_MESGS];
OSMesgQueue D_80045BF0;
OSMesg D_80045C08[NUM_FRAME_MESGS];
u64 D_80045C28[AUDIO_STACK_SIZE / sizeof(u64)]; // the audio thread's stack
ALHeap audio_heap;
u8 audio_heapMemory[0x22A00];
OSMesgQueue D_80069488;
OSMesg D_800694A0[NUM_DMA_MESGS];
OSIoMesg D_80069568;
OSIoMesg audioMgr_dmaIoMesgs[NUM_DMA_MESGS]; // one I/O message per DMA this frame
AudioDmaState audioMgr_dmaState;
AudioDmaBuffer audioMgr_dmaBuffers[NUM_DMA_BUFFERS];
u32 audioMgr_frameCount; // audio frame counter
u32 audioMgr_dmaCount;   // DMAs started this frame
s32 D_8006A150;          // which command list is next
ALGlobals D_8006A158;
N_ALSynConfig D_8006A1A8;
s16 D_8006A1CC;
s16 D_8006A1CE;
s16 D_8006A1D0;
u8 D_8006A1D2;
Acmd D_8006A1D8[2][CMD_LIST_SIZE];
s16 D_80073E18[3][FRAME_BUFFER_SIZE];
extern OSIoMesg rom_ioMesg;
extern OSMesg D_80076958;
extern OSMesgQueue rom_dmaQueue;
extern OSMesg D_80076978[NUM_PI_MESGS];
extern OSMesgQueue D_800769B8;

Acmd *audio_buildCommandList(Acmd *cmdList, s32 *cmdLen, s16 *outBuf, s16 samples);
 // mixes one frame (like alAudioFrame)
void gfxBuffers_submitAudioTask();
void audioMgr_clearDma(void);
// Called by the audio library when it needs sample data: finds a cached 0x200-byte buffer holding that cartridge address, or starts a new DMA for it. (SDK: __amDma)
s32 audioMgr_dmaCallback(u32 addr, u32 len, void *state);
 // the DMA callback (SDK: __amDma)
void audio_insertLinkAfter(ALLink *element, ALLink *after);
 // the game's copy of alLink
void audio_removeLink(ALLink *element);
extern s32 rom_pendingReads;

// Starts the audio system: clears the 0x22A00-byte audio heap, sets the audio clock for NTSC/PAL, creates the audio manager and starts the audio thread. (Follows the N64 SDK sample audiomgr.c.)
void audioMgr_init(void) {
    bzero(audio_heapMemory, sizeof(audio_heapMemory));
    audio_heap.base = audio_heapMemory;
    audio_heap.len = sizeof(audio_heapMemory);
    audio_heap.cur = audio_heap.base;
    audio_heap.count = 0;
    switch (osTvType) {
        case OS_TV_PAL:
        case OS_TV_NTSC:
            osViClock = VI_NTSC_CLOCK;
            break;
        case OS_TV_MPAL:
            osViClock = VI_MPAL_CLOCK;
            break;
    }
    audioMgr_initQueues();
    midiSoundPlayer_initSystem();
    musicTrack_init();
    audioMgr_setFxMode(4);
    audioMgr_setFxBusMode(0, 4);
    audioMgr_setFxBusMode(1, 4);
    audioMgr_startThread();
}

// Creates the audio manager: message queues, synthesizer, sample buffers, command lists, output frames and the thread.
// (SDK: amCreateAudioMgr)
void audioMgr_initQueues(void) {
    s32 i;

    osCreateMesgQueue(&D_80069488, D_800694A0, NUM_DMA_MESGS);
    osCreateMesgQueue(&D_80045BF0, D_80045C08, 8);
    osCreateMesgQueue(&D_80045BB8, D_80045BD0, 8);
    D_8006A1D2 = 0;
    D_8006A1A8.maxVVoices = 24;
    D_8006A1A8.maxPVoices = 24;
    D_8006A1A8.maxUpdates = 128;
    D_8006A1A8.maxFXbusses = 1;
    D_8006A1A8.dmaproc = (void *) audioMgr_dmaNew;
    D_8006A1A8.fxType[0] = AL_FX_CUSTOM;
    D_8006A1A8.params[0] = &D_8003CA44;
    D_8006A1A8.heap = &audio_heap;
    D_8006A1A8.outputRate = osAiSetFrequency(OUTPUT_RATE);
    midiSoundPlayer_initSynth(&D_8006A158, &D_8006A1A8);

    audioMgr_dmaBuffers[0].node.prev = NULL;
    audioMgr_dmaBuffers[0].node.next = NULL;
    for (i = 0; i < NUM_DMA_BUFFERS - 1; i++) {
        audio_insertLinkAfter(&audioMgr_dmaBuffers[i + 1].node, &audioMgr_dmaBuffers[i].node);
        audioMgr_dmaBuffers[i].ptr = AUDIO_HEAP_ALLOC(0x200);
    }
    audioMgr_dmaBuffers[i].ptr = AUDIO_HEAP_ALLOC(0x200);

    for (i = 0; i < 2; i++) {
        D_800459E0.cmdLists[i] = D_8006A1D8[i];
    }
    for (i = 0; i < 3; i++) {
        D_800459E0.frames[i] = AUDIO_HEAP_ALLOC(sizeof(AudioFrame));
        D_800459E0.frames[i]->msg.type = 0;
        D_800459E0.frames[i]->msg.frame = D_800459E0.frames[i];
        D_800459E0.frames[i]->data = D_80073E18[i];
    }
    thread_create(&D_800459F8, (__OSThreadOddFpStorage *) D_80045BA8, THREAD_ID_AUDIO, audioMgr_threadMain, NULL, &D_80045C28[AUDIO_STACK_SIZE / sizeof(u64)], 50);
}


extern AudioDoneMesg *D_8003CC5C;
extern AudioFrame *D_8003CC60;
s32 audioMgr_handleFrame(AudioFrame *, AudioFrame *);
void audioMgr_updateAiState(s32);
void func_800E96B0(s32);

void audioMgr_threadMain(void *arg0) {
    s32 var_s0;

    var_s0 = 1;
    while (TRUE) {
        osRecvMesg(&D_80045BB8, NULL, OS_MESG_BLOCK);
        if (audioMgr_handleFrame(D_800459E0.frames[(s32)audioMgr_frameCount % 3], D_8003CC60)) {
            if (var_s0 == 0) {
                osRecvMesg(&D_80045BF0, (OSMesg *)&D_8003CC5C, OS_MESG_BLOCK);
                audioMgr_updateAiState((s32)D_8003CC5C->frame);
                D_8003CC60 = D_8003CC5C->frame;
            } else {
                var_s0--;
            }
        }
        func_800E96B0(1);
    }
}

// Plays the last frame and mixes the next one; how many samples it gets depends on how many are left to play.
// Returns TRUE if there is something to wait for. (SDK: __amHandleFrameMsg)
s32 audioMgr_handleFrame(AudioFrame *frame, AudioFrame *lastFrame) {
    static s32 D_80076938; // frames left before the frame size can change again
    s16 *audioOut;
    Acmd *cmdEnd;
    s32 cmdLength;
    s32 samplesLeft;
    s32 result = 0;

    audioOut = (s16 *) osVirtualToPhysical(frame->data);
    audioMgr_clearDma();
    samplesLeft = osAiGetLength() >> 2;
    if (lastFrame != NULL) {
        result = osAiSetNextBuffer(lastFrame->data, lastFrame->frameSamples << 2);
    }
    if (result == -1) {
        return FALSE;
    }
    if (samplesLeft < 92 && D_80076938 == 0) {
        frame->frameSamples = 920;
        D_80076938 = 2;
    } else if (samplesLeft >= 277 && D_80076938 == 0) {
        frame->frameSamples = 552;
        D_80076938 = 2;
    } else {
        frame->frameSamples = 736;
        if (D_80076938 != 0) {
            D_80076938--;
        }
    }
    cmdEnd = audio_buildCommandList(D_800459E0.cmdLists[D_8006A150], &cmdLength, audioOut, frame->frameSamples);
    if (cmdLength == 0) {
        return FALSE;
    }
    gfxBuffers_submitAudioTask(D_800459E0.cmdLists[D_8006A150], cmdEnd, &D_80045BF0, &frame->msg);
    D_8006A150 ^= 1;
    return TRUE;
}

void audioMgr_updateAiState(s32 arg0) {
    int new_var;
    new_var = 0;
    if (((osAiGetLength() >> 2) == new_var) && (D_8003CC64 == new_var)) {
        D_8003CC64 = new_var;
    }
}

s32 audioMgr_dmaCallback(u32 addr, u32 len, void *state) {
    char *buffer;
    s32 delta;
    s32 addr_end;
    s32 buff_end;
    AudioDmaBuffer *dma;
    AudioDmaBuffer *last = NULL;

    dma = audioMgr_dmaState.firstUsed;
    addr_end = addr + len;
    while (dma != NULL) {
        buff_end = dma->startAddr + 0x200;
        if (dma->startAddr > addr) {
            break;
        } else if (addr_end <= buff_end) {
            dma->lastFrame = audioMgr_frameCount;
            buffer = dma->ptr + addr - dma->startAddr;
            return osVirtualToPhysical(buffer);
        }
        last = dma;
        dma = (AudioDmaBuffer *)dma->node.next;
    }

    dma = audioMgr_dmaState.firstFree;
    if (dma == NULL) {
        return osVirtualToPhysical(audioMgr_dmaState.firstUsed);
    }
    audioMgr_dmaState.firstFree = (AudioDmaBuffer *)dma->node.next;
    audio_removeLink((ALLink *)dma);
    if (last != NULL) {
        audio_insertLinkAfter((ALLink *)dma, (ALLink *)last);
    } else if (audioMgr_dmaState.firstUsed != NULL) {
        last = audioMgr_dmaState.firstUsed;
        audioMgr_dmaState.firstUsed = dma;
        dma->node.next = (ALLink *)last;
        dma->node.prev = NULL;
        last->node.prev = (ALLink *)dma;
    } else {
        audioMgr_dmaState.firstUsed = dma;
        dma->node.next = NULL;
        dma->node.prev = NULL;
    }

    buffer = dma->ptr;
    delta = addr & 1;
    addr -= delta;
    dma->startAddr = addr;
    dma->lastFrame = audioMgr_frameCount;
    osPiStartDma(&audioMgr_dmaIoMesgs[audioMgr_dmaCount++], OS_MESG_PRI_HIGH, OS_READ, addr, buffer, 0x200, &D_80069488);
    return osVirtualToPhysical(buffer) + delta;
}

// Sets up the sample-buffer cache and returns the DMA callback. (SDK: __amDmaNew)
ALDMAproc audioMgr_dmaNew(AudioDmaState **state) {
    if (!audioMgr_dmaState.initialized) {
        audioMgr_dmaState.firstUsed = NULL;
        audioMgr_dmaState.firstFree = &audioMgr_dmaBuffers[0];
        audioMgr_dmaState.initialized = TRUE;
    }
    *state = &audioMgr_dmaState;
    return (ALDMAproc)audioMgr_dmaCallback;
}

// Once per audio frame: collects finished DMAs and frees buffers not used for a frame. (SDK: __clearAudioDMA)
void audioMgr_clearDma(void) {
    u32 i;
    OSIoMesg *iomsg = NULL;
    AudioDmaBuffer *dma;
    AudioDmaBuffer *next;

    for (i = 0; i < audioMgr_dmaCount; i++) {
        osRecvMesg(&D_80069488, (OSMesg *)&iomsg, OS_MESG_NOBLOCK);
    }
    dma = audioMgr_dmaState.firstUsed;
    while (dma != NULL) {
        next = (AudioDmaBuffer *)dma->node.next;
        if (dma->lastFrame + 1 < audioMgr_frameCount) {
            if (audioMgr_dmaState.firstUsed == dma) {
                audioMgr_dmaState.firstUsed = (AudioDmaBuffer *)dma->node.next;
            }
            audio_removeLink((ALLink *)dma);
            if (audioMgr_dmaState.firstFree != NULL) {
                audio_insertLinkAfter((ALLink *)dma, (ALLink *)audioMgr_dmaState.firstFree);
            } else {
                audioMgr_dmaState.firstFree = dma;
                dma->node.next = NULL;
                dma->node.prev = NULL;
            }
        }
        dma = next;
    }
    audioMgr_dmaCount = 0;
    audioMgr_frameCount++;
}

void audioMgr_startThread(void) {
    if (D_8003CA40 == 0) {
        D_8003CA40 = 1;
        osStartThread(&D_800459F8);
    }
}

s32* audioMgr_getHeap(void) {
    return (s32 *)&audio_heap;
}

OSMesgQueue* func_80012EE8(void) {
    return &D_80069488;
}

OSIoMesg* func_80012EF4(void) {
    return &D_80069568;
}

s32* audioMgr_getFrameQueue(void) {
    return (s32 *) &D_80045BB8;
}

void audioMgr_setFxMode(s32 arg0) {
    D_8006A1CC = arg0;
    audio_setFxMode(arg0 & 0xFF);
}

void audioMgr_setFxBusMode(s32 arg0, s32 arg1) {
    *(&D_8006A1CE + arg0) = arg1;
    audio_setAuxBusMode();
}

OSMesgQueue* func_80012F60(void) {
    return &rom_dmaQueue;
}

OSIoMesg* func_80012F6C(void) {
    return &rom_ioMesg;
}


// Copies `size` bytes from the cartridge into RAM in 128 KB chunks, waiting for each one.
void rom_dma_read(u8 *ram_addr, u32 rom_addr, s32 size) {
    s32 count;
    s32 i;
    s32 chunk;

    osWritebackDCache(ram_addr, size);
    chunk = 0x20000;
    count = size / 0x20000;
    i = 0;
    while (i < count) {
        rom_pendingReads++;
        osPiStartDma(&rom_ioMesg, OS_MESG_PRI_NORMAL, OS_READ, rom_addr, ram_addr, chunk, &rom_dmaQueue);
        osRecvMesg(&rom_dmaQueue, NULL, OS_MESG_BLOCK);
        rom_addr += 0x20000;
        ram_addr += 0x20000;
        i++;
        rom_pendingReads--;
    }
    rom_pendingReads++;
    osPiStartDma(&rom_ioMesg, OS_MESG_PRI_NORMAL, OS_READ, rom_addr, ram_addr, size % 0x20000, &rom_dmaQueue);
    osRecvMesg(&rom_dmaQueue, NULL, OS_MESG_BLOCK);
    rom_pendingReads--;
    osInvalDCache(ram_addr, size);
}

// Reads one 0x1800-byte block from the cartridge and waits.
void rom_readBlock(void* arg0, u32 arg1) {
    osWritebackDCache(arg0, 0x1800);
    rom_pendingReads += 1;
    osPiStartDma(&rom_ioMesg, 0, 0, arg1, arg0, 0x1800U, &rom_dmaQueue);
    osRecvMesg(&rom_dmaQueue, NULL, 1);
    rom_pendingReads -= 1;
    osInvalDCache(arg0, 0x1800);
}

// Sets up the cartridge (PI) DMA manager and its message queues.
void rom_initDma(void) {
    osCreateMesgQueue(&rom_dmaQueue, &D_80076958, 1);
    osCreateMesgQueue(&D_800769B8, D_80076978, 0x10);
    osCreatePiManager(0x96, &D_800769B8, D_80076978, 0x10);
}

// Old-style definition: rom_read calls this without arguments, passing its own straight through.
// Starts copying `size` bytes from the game cartridge (ROM) into RAM. Finish with rom_waitRead.
void rom_readAsync(rom_addr, ram_addr, size)
    u32 rom_addr;
    void *ram_addr;
    s32 size;
{
    rom_pendingReads++;
    rom_pendingAddr[rom_pendingReads] = ram_addr;
    rom_pendingSize[rom_pendingReads] = size;
    osWritebackDCache(ram_addr, size);
    osPiStartDma(&rom_ioMesg, OS_MESG_PRI_NORMAL, OS_READ, rom_addr, ram_addr, size, &rom_dmaQueue);
}

// Waits for the most recent rom_readAsync to finish.
void rom_waitRead(void) {
    osRecvMesg(&rom_dmaQueue, NULL, OS_MESG_BLOCK);
    osInvalDCache(rom_pendingAddr[rom_pendingReads], rom_pendingSize[rom_pendingReads]);
    rom_pendingReads--;
}

// Copies from the cartridge into RAM and waits for it.
void rom_read()
{
    rom_readAsync();
    rom_waitRead();
}

// Waits for every pending cartridge read.
void rom_waitAllReads(void) {
    while (rom_pendingReads > 0) {
        rom_waitRead();
    }
}
