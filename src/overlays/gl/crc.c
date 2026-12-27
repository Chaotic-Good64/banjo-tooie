#include "gl/crc.h"




void glcrc_calcChecksum(void* start, void* end, u32 checksum[2]) 
{
    u8* p;
    u32 shift = 0;
    u64 seed = 0x8F809F473108B3C1;
    u32 crc1 = 0;
    u32 crc2 = 0;
    u32 tmp;

    // CRC1: Iterate forwards over bytes
    for (p = start; (void*)p < end; p++) {
        seed += *p << (shift & 15);
        tmp = rng_nextFrom(&seed);
        shift += 7;
        crc1 ^= tmp;
    }

    // CRC2: Iterate backwards over bytes
    for (p = (u8*)end - 1; (void*)p >= start; p--) {
        seed += *p << (shift & 15);
        tmp = rng_nextFrom(&seed);
        shift += 3;
        crc2 ^= tmp;
    }

    checksum[0] = crc1;
    checksum[1] = crc2;
}

u32 glcrc_getChecksum(u8 *data, s32 size) {
    u32 *checksum = (u32 *)(data + size - 8);

    glcrc_calcChecksum(data, checksum, checksum);
    return checksum[0];
}

s32 glcrc_isChecksumValid(u8 *data, s32 size) {
    u32 actual[2];
    u32 *checksum = (u32 *)(data + size - 8);

    glcrc_calcChecksum(data, checksum, actual);
    return checksum[0] != actual[0] || checksum[1] != actual[1] ? 0x6E382 : 0;
}
