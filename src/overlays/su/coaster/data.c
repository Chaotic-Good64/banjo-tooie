#include "common.h"

u16 D_808003C0_sucoasterdata[9][46] = {
    { 346, 190, 0x4BB, 0x6D60, 230, 51, 1023, 0x6D60, 256, 128, 0x4BD, 0x6D60, 179, 25, 0x4BD, 0x6D60, 204, 25, 0x443, 0x6D60, 435, 0, 0, 0x6D60, 256, 0, 0, 0x6D60, 256, 0, 1, 0, 0, 0x2000, 0, 0, 0xFFFF, 140, 0x3DF5, 0xC28F, 8, 200, 80, 50, 0, 0 },
    { 418, 191, 0x4BE, 0x6D60, 256, 25, 1023, 0x3E80, 256, 115, 0x4BE, 0x6D60, 230, 76, 0x4C2, 0x6D60, 256, 25, 0x443, 0x6D60, 435, 0, 0x416, 0x3E80, 256, 153, 0, 0x6D60, 256, 0, 1, 0, 0, 0, 0, 2, 0xFFFF, 80, 0x3DF5, 0xC28F, 8, 150, 60, 50, 1, 0 },
    { 417, 192, 0, 0x6D60, 256, 25, 1023, 0x3E80, 256, 102, 0x4D0, 0x6D60, 230, 0, 0x4D0, 0x6D60, 256, 25, 0x443, 0x6D60, 435, 0, 0, 0x6D60, 256, 0, 0, 0x6D60, 256, 0, 1, 0, 0, 0, 0, 0, 0xFFFF, 100, 0x3DF5, 0xC28F, 8, 200, 80, 65, 1, 0 },
    { 400, 193, 0x4F9, 0x61A8, 435, 51, 0, 0x6D60, 256, 0, 0x4F8, 0x61A8, 396, 25, 0x4F8, 0x61A8, 435, 25, 0x443, 0x6D60, 435, 0, 0x416, 0x3E80, 256, 130, 0, 0x6D60, 256, 0, 1, 0, 0, 0x8000, 0, 2, 0xFFFF, 200, 0x3DF5, 0xC28F, 8, 200, 100, 70, 2, 0 },
    { 766, 88, 0x5CF, 0x6D60, 153, 51, 0x5BC, 0x6D60, 128, 102, 0x510, 0x6D60, 153, 25, 0x4F3, 0x6D60, 128, 0, 0x443, 0x6D60, 435, 0, 0, 0x6D60, 256, 0, 0, 0x6D60, 256, 0, 3, 0, 4, 0, 0, 0, 0xFFFF, 150, 0x3DF5, 0xC28F, 8, 200, 100, 70, 0, 0 },
    { 811, 194, 0x5E5, 0x61A8, 409, 51, 1023, 0x3E80, 256, 128, 0x54A, 0x61A8, 320, 25, 0x54A, 0x61A8, 358, 25, 0x443, 0x6D60, 435, 0, 0, 0x6D60, 256, 0, 0, 0x6D60, 256, 0, 1, 0, 0, 0, 0, 0, 0xFFFF, 140, 0x3DF5, 0xC28F, 8, 200, 70, 70, 2, 0 },
    { 806, 195, 0x5E9, 0x61A8, 307, 51, 1023, 0x3E80, 256, 102, 0x5EA, 0x61A8, 230, 25, 0x5EB, 0x61A8, 230, 25, 0x443, 0x6D60, 435, 0, 0x5C1, 0x55F0, 204, 148, 0, 0x6D60, 256, 0, 1, 0, 0, 0, 0, 2, 0xFFFF, 150, 0x3DF5, 0xC28F, 8, 200, 100, 100, 2, 0 },
    { 170, 196, 0x617, 0x7530, 217, 51, 1023, 0x3E80, 256, 128, 0x618, 0x7530, 230, 25, 0x619, 0x7530, 230, 25, 0x443, 0x6D60, 435, 0, 0, 0x6D60, 256, 0, 0x5EC, 0x6D60, 204, 102, 1, 0, 0, 0, 0, 0, 0xFFFF, 120, 0x3DF5, 0xC28F, 8, 150, 100, 70, 5, 0 },
    { 759, 197, 0, 0x61A8, 256, 51, 1023, 0x3E80, 256, 128, 0x5ED, 0x6D60, 256, 76, 0x5EE, 0x6D60, 256, 51, 0x443, 0x6D60, 435, 0, 0, 0x6D60, 256, 0, 0, 0x6D60, 256, 0, 1, 0, 0, 0, 0, 0, 0xFFFF, 160, 0x3DF5, 0xC28F, 8, 200, 70, 70, 2, 0 },
};

s32 D_808006FC_sucoasterdata[21] = {
    0x0000002A, 0x3FE66666, 0x022B0000, 0x0000001E, 0x3FC00000, 0x021C0000, 0x00000010, 0x3FC00000,
    0x020E0000, 0x00000014, 0x3FECCCCD, 0x02180000, 0x00000006, 0x3FECCCCD, 0x020A0000, 0x00000003,
    0x400CCCCD, 0x01120000, 0x00000044, 0x3FCCCCCD, 0x02470000,
};

s32 D_80800750_sucoasterdata[21] = {
    0x00000012, 0x400CCCCD, 0x022B0000, 0x0000001E, 0x3FC00000, 0x021C0000, 0x00000010, 0x3FC00000,
    0x020E0000, 0x00000014, 0x3FECCCCD, 0x02180000, 0x00000006, 0x3FECCCCD, 0x020A0000, 0x00000003,
    0x400CCCCD, 0x01120000, 0x00000044, 0x3FCCCCCD, 0x02470000,
};

s32 D_808007A4_sucoasterdata[21] = {
    0x00000012, 0x400CCCCD, 0x022C0000, 0x0000001E, 0x3FC00000, 0x021C0000, 0x00000010, 0x3FC00000,
    0x020E0000, 0x00000014, 0x3FECCCCD, 0x02180000, 0x00000006, 0x3FECCCCD, 0x020A0000, 0x00000003,
    0x400CCCCD, 0x01120000, 0x00000044, 0x3FCCCCCD, 0x02470000,
};

s32 D_808007F8_sucoasterdata[21] = {
    0x00000012, 0x40200000, 0x00FC0000, 0x0000001E, 0x3FC00000, 0x021C0000, 0x00000010, 0x3FC00000,
    0x020E0000, 0x00000014, 0x3FECCCCD, 0x02180000, 0x00000006, 0x3FECCCCD, 0x020A0000, 0x00000003,
    0x400CCCCD, 0x01120000, 0x00000044, 0x3FCCCCCD, 0x02470000,
};

s32 D_8080084C_sucoasterdata[21] = {
    0x0000002C, 0x3F4CCCCD, 0x022A0000, 0x0000001E, 0x3F4CCCCD, 0x021C0000, 0x00000010, 0x3F4CCCCD,
    0x020E0000, 0x00000014, 0x3F333333, 0x01FF0000, 0x00000006, 0x3F333333, 0x01FF0000, 0x00000001,
    0x3F99999A, 0x00120000, 0x00000044, 0x3F733333, 0x00FD0000,
};

s32 D_808008A0_sucoasterdata[21] = {
    0x0000002A, 0x3F800000, 0x00120000, 0x0000001E, 0x3F800000, 0x021C0000, 0x00000010, 0x3F800000,
    0x020E0000, 0x00000014, 0x3F800000, 0x02180000, 0x00000006, 0x3F800000, 0x020A0000, 0x00000003,
    0x3F4CCCCD, 0x01120000, 0x0000002C, 0x3F8CCCCD, 0x012B0000,
};

s32 D_808008F4_sucoasterdata[21] = {
    0x0000002A, 0x3FB33333, 0x002B0000, 0x0000001E, 0x3FB33333, 0x021C0000, 0x00000010, 0x3FB33333,
    0x020E0000, 0x00000014, 0x3FB33333, 0x02180000, 0x00000006, 0x3FB33333, 0x020A0000, 0x00000003,
    0x40066666, 0x01120000, 0x0000002E, 0x4019999A, 0x022D0000,
};

s32 D_80800948_sucoasterdata[18] = {
    0x00000012, 0x3FCCCCCD, 0x00FC0000, 0x0000001E, 0x3FA66666, 0x011C0000, 0x00000010, 0x3FA66666,
    0x010E0000, 0x00000014, 0x3F800000, 0x02180000, 0x00000006, 0x3F800000, 0x020A0000, 0x00000001,
    0x3FC00000, 0x01120000,
};

s32 D_80800990_sucoasterdata[22] = {
    0x00000003, 0x3FE66666, 0x002A0000, 0x0000001E, 0x3F800000, 0x001C0000, 0x00000010, 0x3F800000,
    0x000E0000, 0x0000001C, 0x3F800000, 0x001E0000, 0x0000000E, 0x3F800000, 0x00100000, 0x00000014,
    0x3F333333, 0x00180000, 0x00000006, 0x3F333333, 0x000A0000, 0x00000000,
};

s32 sucoasterdata_getActorIndex(Actor *actor) {
    s32 id = actor->marker->unk24_22;
    s32 i;

    for (i = 0; i < 9; i++) {
        if (id == D_808003C0_sucoasterdata[i][0]) {
            return i;
        }
    }
    return 0;
}

void *sucoasterdata_getActorData(s32 arg0) {
    return D_808003C0_sucoasterdata[arg0];
}

s32 sucoasterdata_getMinimumSpeed(u32 arg0)
{
  switch (arg0)
  {
    case 0:
      return 0x3C;

    case 1:
      return 0x3C;

    case 2:
      return 0x5A;

    case 3:
      return 0x78;

    case 4:
      return 0x32;

    case 5:
      return 0x78;

    case 6:
      return 0x50;

    case 7:
      return 0x28;

    case 8:
      return 0x78;

    default:
      return 0;

  }

}

s32 sucoasterdata_getAnimationDuration(u32 arg0) {
    switch (arg0) {
    case 0:
        return 0xF0;
    case 1:
        return 0xD2;
    case 2:
        return 0xB4;
    case 3:
        return 0x12C;
    case 4:
        return 0x78;
    case 5:
        return 0x12C;
    case 6:
        return 0xC8;
    case 7:
        return 0xAA;
    case 8:
        return 0xC8;
    default:
        return 0;
    }
}

s32 sucoasterdata_getMaximumSpeed(u32 arg0) {
    switch (arg0) {
    case 0:
        return 0x140;
    case 1:
        return 0x12C;
    case 2:
        return 0x154;
    case 3:
        return 0x168;
    case 4:
        return 0x190;
    case 5:
        return 0x17C;
    case 6:
        return 0x1A4;
    case 7:
        return 0x1B8;
    case 8:
        return 0x1CC;
    default:
        return 0;
    }
}

s32 *sucoasterdata_entrypoint_5(u32 arg0, s32 arg1, s32 *arg2) {
    switch (arg0) {
    case 0:
        *arg2 = 7;
        return D_8080084C_sucoasterdata;
    case 1:
        *arg2 = 7;
        return D_80800990_sucoasterdata;
    case 3:
        switch (arg1) {
        case 0x327:
            *arg2 = 7;
            return D_808006FC_sucoasterdata;
        case 0x328:
            *arg2 = 7;
            return D_80800750_sucoasterdata;
        case 0x329:
            *arg2 = 7;
            return D_808007A4_sucoasterdata;
        case 0x32A:
            *arg2 = 7;
            return D_808007F8_sucoasterdata;
        }
        break;
    case 5:
        *arg2 = 7;
        return D_808008A0_sucoasterdata;
    case 6:
        *arg2 = 7;
        return D_808008F4_sucoasterdata;
    case 7:
        *arg2 = 6;
        return D_80800948_sucoasterdata;
    }
    *arg2 = 0;
    return NULL;
}
