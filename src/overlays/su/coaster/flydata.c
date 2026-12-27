#include "common.h"

u16 D_80800290_sucoasterflydata[5][20] = {
    { 765, 185, 1023, 0x2EE0, 204, 64, 0x536, 0x6D60, 204, 0, 0x537, 0x6D60, 179, 0, 0x537, 0x6D60, 204, 128, 2, 10 },
    { 420, 184, 1023, 0x2EE0, 320, 140, 0, 0x6D60, 256, 0, 0x4C2, 0x6D60, 332, 0, 0x4C2, 0x6D60, 358, 204, 2, 10 },
    { 421, 184, 1023, 0x2EE0, 320, 140, 0, 0x6D60, 256, 0, 0x4C2, 0x6D60, 332, 0, 0x4C2, 0x6D60, 358, 204, 3, 12 },
    { 682, 153, 0, 0, 256, 256, 0x536, 0x6D60, 204, 0, 0x610, 0x55F0, 256, 0, 0x4B3, 0x55F0, 256, 204, 2, 10 },
    { 685, 186, 0, 0x2EE0, 204, 64, 0x549, 0x61A8, 384, 0, 0x54A, 0x61A8, 371, 0, 0x54A, 0x61A8, 409, 115, 2, 10 },
};

s32 D_80800358_sucoasterflydata[21] = {
    0x00000012, 0x400CCCCD, 0x022A0000, 0x0000002C, 0x3FCCCCCD, 0x022E0000, 0x00000001, 0x3FCCCCCD,
    0x02120000, 0x00000016, 0x3FCCCCCD, 0x021C0000, 0x00000008, 0x3FCCCCCD, 0x020E0000, 0x00000018,
    0x3FB33333, 0x02010000, 0x0000000A, 0x3FB33333, 0x02010000,
};

s32 D_808003AC_sucoasterflydata[18] = {
    0x0000002B, 0x40200000, 0x022C0000, 0x00000001, 0x3FCCCCCD, 0x02120000, 0x00000016, 0x3FCCCCCD,
    0x021C0000, 0x00000008, 0x3FCCCCCD, 0x020E0000, 0x00000018, 0x3FB33333, 0x02010000, 0x0000000A,
    0x3FB33333, 0x02010000,
};

s32 D_808003F4_sucoasterflydata[18] = {
    0x00000012, 0x3F99999A, 0x022A0000, 0x0000001E, 0x3F800000, 0x001C0000, 0x00000010, 0x3F800000,
    0x000E0000, 0x00000014, 0x3F800000, 0x00180000, 0x00000006, 0x3F800000, 0x000A0000, 0x00000033,
    0x3F99999A, 0x02360000,
};

s32 D_8080043C_sucoasterflydata[19] = {
    0x0000002A, 0x3FC00000, 0x002B0000, 0x00000003, 0x3F800000, 0x00120000, 0x0000001E, 0x3F333333,
    0x001C0000, 0x00000010, 0x3F333333, 0x000E0000, 0x00000014, 0x3F333333, 0x00180000, 0x00000006,
    0x3F333333, 0x000A0000, 0x00000000,
};

s32 sucoasterflydata_findActorType(Actor *actor) {
    s32 id = actor->marker->unk24_22;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (id == D_80800290_sucoasterflydata[i][0]) {
            return i;
        }
    }
    return 0;
}

void *sucoasterflydata_getConfig(s32 arg0) {
    return D_80800290_sucoasterflydata[arg0];
}

s32 *sucoasterflydata_getSoundEvents(s32 arg0, s32 *count) {
    switch (arg0) {
    case 0:
        *count = 7;
        return D_80800358_sucoasterflydata;
    case 1:
    case 2:
        *count = 6;
        return D_808003AC_sucoasterflydata;
    case 3:
        *count = 6;
        return D_808003F4_sucoasterflydata;
    case 4:
        *count = 6;
        return D_8080043C_sucoasterflydata;
    default:
        *count = 0;
        return NULL;
    }
}

s32 sucoasterflydata_getMinSpeed(s32 arg0) {
    switch (arg0) {
    case 0:
        return 0x12C;
    case 1:
        return 0xFA;
    case 2:
        return 0xFA;
    case 3:
        return 0x12C;
    case 4:
        return 0x12C;
    }
    return 0;
}

s32 sucoasterflydata_getMaxSpeed(s32 arg0) {
    switch (arg0) {
    case 0:
        return 0x190;
    case 1:
        return 0x12C;
    case 2:
        return 0x12C;
    case 3:
        return 0x190;
    case 4:
        return 0x190;
    }
    return 0;
}

s32 sucoasterflydata_getCruiseSpeed(s32 arg0) {
    switch (arg0) {
    case 0:
        return 0x320;
    case 1:
        return 0x258;
    case 2:
        return 0x258;
    case 3:
        return 0x4B0;
    case 4:
        return 0x3E8;
    }
    return 0;
}
