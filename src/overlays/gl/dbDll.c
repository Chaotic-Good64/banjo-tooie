#include "common.h"

extern u8 D_80079D70[];

void cic_send_challenge(u8 *, OSMesgQueue *);
void cic_read_response(OSMesgQueue *);
void func_8001E170(u8 *);
s32 asset_getRomSize(s32);
s32 flag_setValue(s32, s32);
OSMesgQueue* controller_getSerialMesgQueue(void);
void controller_setSerialMode(s32 arg0);
void *heap_alloc(s32);
s32 asset_getRomAddress(s32 arg0);
void rom_dma_read(u8 *ram_addr, u32 rom_addr, s32 size);
s32 overlay_inflateData(u8* arg0, u8* arg1);
void heap_free(void *);
s32 _gleeprom_getData();
s32 _glreflight_entrypoint_0();
s32 flag_setValueTrue(s32);

void gldbDll_createChallenge(u8 *arg0, s32 arg1);
void gldbDll_decryptData(u8 *arg0, s32 arg1, s32 arg2);

void gldbDll_createChallenge(u8 *arg0, s32 arg1) {
    OSMesgQueue *queue;
    u8 challenge[16];
    s32 i;
    s32 pad;

    queue = controller_getSerialMesgQueue();
    for (i = 0; i < 14; i += 2) {
        challenge[i] = ((arg1 >> i) | (arg1 << (16 - i))) & 0xFF;
        challenge[i + 1] = ((arg1 >> i) | (arg1 << (16 - i))) & 0xFF00;
    }
    challenge[14] = 0;
    challenge[15] = 2;
    for (i = 0; i < 16; i++) {
        arg0[i] = 0;
    }
    controller_setSerialMode(5);
    cic_send_challenge(challenge, queue);
    osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    cic_read_response(queue);
    osRecvMesg(queue, NULL, OS_MESG_BLOCK);
    func_8001E170(arg0);
    controller_setSerialMode(0);
}

void gldbDll_decryptData(u8 *arg0, s32 arg1, s32 arg2) {
    u8 key[16];
    s32 i;

    gldbDll_createChallenge(key, arg1);
    for (i = 0; i < arg2; i++) {
        arg0[i] = arg0[i] ^ key[i % 14];
    }
}

u8 *gldbDll_loadAsset(s32 arg0, s32 *arg1) {
    s32 size;
    s32 alignedSize;
    u8 *src;

    size = alignedSize = asset_getRomSize(arg0);
    if (size & 1) {
        alignedSize = size + 1;
    }
    src = heap_alloc(alignedSize);
    rom_dma_read(src, asset_getRomAddress(arg0), alignedSize);
    gldbDll_decryptData(src, arg0 - 0x955, size);
    size = *(s32 *)src;
    size = (size >> 16) * 0x10;
    *arg1 = size;
    size = (s32)heap_alloc(size);
    overlay_inflateData(src, (u8 *)size);
    heap_free(src);
    return (u8 *)size;
}

void gldbDll_restoreFlags(void)
{
  s32 var_s0_2;
  var_s0_2 = 0;
  do
  {
    flag_setValueTrue((((s32) (_gleeprom_getData() & (0xFF << var_s0_2))) >> var_s0_2) + 0x9C4);
    var_s0_2 += 8;
  }
  while (var_s0_2 < 0x20);
  var_s0_2 = 0;
  do
  {
    flag_setValueTrue((((s32) (_glreflight_entrypoint_0() & (0xFF << var_s0_2))) >> var_s0_2) + 0x9C4);
    var_s0_2 += 8;
  }
  while (var_s0_2 != 0x20);
}

void gldbDll_entrypoint_2(void) {
    s32 eep = _gleeprom_getData();
    u32 bits = *(s32 *)(D_80079D70 + 0x1EC) | _glreflight_entrypoint_0() | eep;
    s32 i;

    for (i = 0; i < 8; i++) {
        flag_setValue(i + 0x648, ((1 << i) & bits) >> i);
    }
    for (i = 8; i < 16; i++) {
        flag_setValue(i + 0x658, ((1 << i) & bits) >> i);
    }
    for (i = 16; i < 24; i++) {
        flag_setValue(i + 0x670, ((1 << i) & bits) >> i);
    }
    for (i = 24; i < 32; i++) {
        flag_setValue(i + 0x680, ((1 << i) & bits) >> i);
    }
}
