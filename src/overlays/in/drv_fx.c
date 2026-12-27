#include "common.h"

Actor *actorList_getFromMarker(ActorMarker *);
void refPoints_getPosition(s32, s32, f32 *);
void ml_vec3s_to_vec3f(f32 dst[3], s16 src[3]);
s32 particleEmitter_spawnFromCommands(f32 *, f32 *, f32, s32, s32 *);

void indrv_fx_spawn(ActorMarker *marker, s32 arg1, f32 scale, s32 count, s32 *effect);

s32 D_808005B0_indrv_fx[22] = {
    0x001D09B8, 0x00190004, 0x0009001B, 0xFFFBFFFB, 0x002D0013, 0x0021000E, 0x0000000A, 0x00160410,
    0x0026FDC8, 0xFE5EFE5F, 0x01AB0195, 0x015B0022, 0x00000000, 0x03540354, 0x00150028, 0x002E002B,
    0x00D100DE, 0x002F0017, 0x00190019, 0x00000000, 0x000000EE, 0x00000000,
};

s32 D_80800608_indrv_fx[16] = {
    0x001D09CA, 0x00190005, 0x0008001B, 0xFD44001B, 0x002D0035, 0x007C000E, 0x00090013, 0x0020595C,
    0x466A0024, 0x00CA00FD, 0x002A0000, 0x01020117, 0x01D90016, 0x02000015, 0x000000B3, 0x00000000,
};

s32 D_80800648_indrv_fx[15] = {
    0x001D09CA, 0x00190005, 0x0008001B, 0xFFEC0014, 0x002D0049, 0x00AE000E, 0x00000008, 0x0020595C,
    0x466A0024, 0x00CA00FD, 0x002A0000, 0x003500B3, 0x00E60015, 0x000000B3, 0x00000000,
};

s32 D_80800684_indrv_fx[24] = {
    0x001D09C9, 0x00190003, 0x000D001B, 0x00200078, 0x002C0000, 0x00590000, 0x00000053, 0x0000000E,
    0x0013007E, 0x002009FF, 0x013D0026, 0xFFDFFFD3, 0xFFE90000, 0x00000033, 0x00240135, 0x01FD0015,
    0x000000AE, 0x002A0000, 0x00540163, 0x01B0002F, 0x000A0014, 0x0000002E, 0x00400000, 0x00EE0000,
};

s32 D_808006E4_indrv_fx[15] = {
    0x001D09CA, 0x00190005, 0x0008001B, 0xFED4006B, 0x002D0035, 0x007C000E, 0x00090013, 0x0020595C,
    0x466A0024, 0x017D01FD, 0x002A0000, 0x01020217, 0x02590015, 0x000000B3, 0x00000000,
};

s32 D_80800720_indrv_fx[24] = {
    0x001D09C9, 0x00190003, 0x000D001B, 0x003200B4, 0x002C0000, 0x00590000, 0x00000053, 0x0000000E,
    0x0013007E, 0x002009FF, 0x013D0026, 0xFFDFFFD3, 0xFFE90000, 0x00000033, 0x002402B3, 0x03B30015,
    0x000000AE, 0x002A0000, 0x00540363, 0x03B0002F, 0x000A0014, 0x0000002E, 0x00400000, 0x00EE0000,
};

s32 D_80800780_indrv_fx[24] = {
    0x001D09C9, 0x00190003, 0x000D001B, 0x0005001E, 0x002C0000, 0x000A0000, 0x00000014, 0x0000000E,
    0x0013007E, 0x00208275, 0x67500026, 0xFFDFFFD3, 0xFFE90000, 0x00000033, 0x002402B3, 0x03B30015,
    0x000000AE, 0x002A0000, 0x00540363, 0x03B0002F, 0x000A0014, 0x0000002E, 0x00400000, 0x00EE0000,
};

s32 D_808007E0_indrv_fx[14] = {
    0x001D09BC, 0x00190006, 0x0009000E, 0x009E00CC, 0x0024045C, 0x047D0015, 0x0033003A, 0x002A0000,
    0x00190180, 0x0233002F, 0x004F0045, 0x0045008C, 0x0061006E, 0x00B00000,
};

s32 D_80800818_indrv_fx[22] = {
    0x001D09BC, 0x00190001, 0x0005001B, 0x00690116, 0x002D0063, 0x008F000E, 0x0000000A, 0x00160410,
    0x0026FDC8, 0xFE5EFE5F, 0x01AB0195, 0x015B0022, 0x00000000, 0x13541354, 0x00150028, 0x002E002B,
    0x00D100DE, 0x002F0017, 0x00190019, 0x00000000, 0x000000EE, 0x00000000,
};

s32 D_80800870_indrv_fx[20] = {
    0x001D09BB, 0x00180001, 0x000A1B07, 0x1C57001B, 0xFF37FF9D, 0x002D00F7, 0x0171000E, 0x0007000A,
    0x001FFFFF, 0xFF000016, 0x84000026, 0xFEC4FEEF, 0xFEE700E6, 0x00DC00B4, 0x00240011, 0x00140015,
    0x000000C2, 0x002A0000, 0x00CA059C, 0x06300000,
};

s32 D_808008C0_indrv_fx[24] = {
    0x001D09C9, 0x00190003, 0x000D001B, 0x001E0096, 0x002C0000, 0x00590000, 0x00000053, 0x0000000E,
    0x0013007E, 0x0020FF09, 0xFF650026, 0xFFDFFFD3, 0xFFE90000, 0x00000033, 0x002402B3, 0x03B30015,
    0x003300AE, 0x002A0000, 0x00540363, 0x03B0002F, 0x000A0014, 0x0000002E, 0x00400000, 0x00EE0000,
};

s32 D_80800920_indrv_fx[17] = {
    0x001D09DC, 0x00190003, 0x000B002C, 0x00000074, 0x00000000, 0x00870000, 0x0020FFFF, 0xFF320027,
    0xFF95FFB0, 0x00000038, 0x0022006E, 0x0087017A, 0x018F0015, 0x003A00C2, 0x002B0238, 0x02C20016,
    0x02000000,
};

s32 D_80800964_indrv_fx[17] = {
    0x001D09DC, 0x00190003, 0x000B002C, 0x0000006A, 0x00000000, 0x007D0000, 0x0020F0F0, 0xF0320027,
    0xFF95FFB0, 0x00000038, 0x0022026E, 0x02D4047A, 0x048F0015, 0x003A00C2, 0x002B0338, 0x04C20016,
    0x02000000,
};

s32 D_808009A8_indrv_fx[19] = {
    0x001D09DC, 0x00190003, 0x000B000E, 0x0013007E, 0x002C0000, 0x006A0000, 0x0000007D, 0x00000020,
    0x32323250, 0x0027FF95, 0xFFB00000, 0x00380022, 0x00A100A1, 0x012E0142, 0x0015003A, 0x00C2002B,
    0x009E00C2, 0x00160200, 0x00000000,
};

s32 D_808009F4_indrv_fx[22] = {
    0x001D09B9, 0x00190001, 0x0005001B, 0x01310242, 0x002D0009, 0x000F000E, 0x00000002, 0x00160400,
    0x0026FEF4, 0xFF26FF27, 0x00E300CD, 0x00F70022, 0x00000000, 0x03540354, 0x00150028, 0x002E002B,
    0x00B800C5, 0x002F0017, 0x00190019, 0x00000000, 0x000000EE, 0x00000000,
};

s32 D_80800A4C_indrv_fx[22] = {
    0x001D09B9, 0x00190001, 0x0005001B, 0x01310242, 0x002D0009, 0x000F000E, 0x00000002, 0x00160400,
    0x0026FEF4, 0xFF26FF27, 0x00E300CD, 0x00F70022, 0x01540154, 0x00000000, 0x00150019, 0x0061002B,
    0x009E00AB, 0x002F0017, 0x00190019, 0x00000000, 0x000000EE, 0x00000000,
};

s32 D_80800AA4_indrv_fx[22] = {
    0x001D09B9, 0x00190001, 0x0005001B, 0x00690116, 0x002D0063, 0x008F000E, 0x0000000A, 0x00160410,
    0x0026FDC8, 0xFE5EFE5F, 0x01AB0195, 0x015B0022, 0x00000000, 0x13541354, 0x00150028, 0x002E002B,
    0x00D100DE, 0x002F0017, 0x00190019, 0x00000000, 0x000000EE, 0x00000000,
};

s32 D_80800AFC_indrv_fx[12] = {
    0x001D08CB, 0x0026FFE3, 0x00000000, 0x015F0177, 0x01A10022, 0x000A0011, 0x41E141E3, 0x00150000,
    0x0073002B, 0x00820087, 0x00160010, 0x00000000,
};

s32 D_80800B2C_indrv_fx[12] = {
    0x001D0938, 0x0026FFE3, 0x00000000, 0x015F0177, 0x01A10022, 0x000A0011, 0x41E141E3, 0x00150000,
    0x0073002B, 0x00820087, 0x00160010, 0x00000000,
};

s32 D_80800B5C_indrv_fx[17] = {
    0x001D09DC, 0x00190003, 0x000B002C, 0x00000091, 0x00000000, 0x00B90000, 0x0020FFFF, 0xFF1B0027,
    0xFF95FFB0, 0x00000038, 0x002200EE, 0x013A037A, 0x038F0015, 0x003A00C2, 0x002B0238, 0x02990016,
    0x02000000,
};

s32 D_80800BA0_indrv_fx[18] = {
    0x001D09E3, 0x0001FFFB, 0xFAE30000, 0x0006FC30, 0x0000002C, 0xFE84FF00, 0xFED4017E, 0x01EF012C,
    0x001FFFE6, 0x6D000016, 0x80000024, 0x0017001C, 0x00150000, 0x008C002B, 0x00F0011E, 0x000400F5,
    0x00160200, 0x00000000,
};

s32 D_80800BE8_indrv_fx[21] = {
    0x001D09DE, 0x002CFF7D, 0xFF67FF7C, 0x00880099, 0x00860001, 0x0000012C, 0x00000000, 0x01900000,
    0x0027FE80, 0xFED40107, 0x027C0022, 0x028002C7, 0x0433045C, 0x00150021, 0x00D9002B, 0x00DE011E,
    0x002F005E, 0x006B007A, 0x006B0070, 0x00820068, 0x00000000,
};

s32 D_80800C3C_indrv_fx[26] = {
    0x001D09C9, 0x00190000, 0x0008001B, 0x00050005, 0x002C0000, 0x00220000, 0x00000029, 0x00000020,
    0x64656551, 0x00160400, 0x00210000, 0x00000000, 0x00270000, 0xFFF40000, 0x000C0022, 0x00420051,
    0x00630073, 0x00150033, 0x00B3002B, 0x018001E3, 0x002F0000, 0x002E002B, 0x00000033, 0x004000FA,
    0x00160200, 0x00000000,
};

s32 D_80800CA4_indrv_fx[19] = {
    0x001D09E5, 0x00190002, 0x0006002C, 0xFFCEFFCE, 0x00000032, 0x00320000, 0x00270000, 0xFFBA0000,
    0x00460022, 0x004C00A8, 0x012601A6, 0x00150054, 0x0061002B, 0x00730091, 0x002F0040, 0x003D0033,
    0x00000000, 0x00000061, 0x00000000,
};

s32 D_80800CF0_indrv_fx[16] = {
    0x001D09B2, 0x00190000, 0x0009001B, 0xFE08FD82, 0x002D0113, 0x0235000E, 0x0007000A, 0x00160010,
    0x00270000, 0xFC770000, 0x03460024, 0x001E0045, 0x0015000A, 0x00E8002B, 0x018001B5, 0x00000000,
};

s32 D_80800D30_indrv_fx[15] = {
    0x001D09B0, 0x002C0030, 0x005A0000, 0x002A0064, 0x00009602, 0x00220035, 0x003D004C, 0x00660015,
    0x008200BD, 0x002B0421, 0x0421002F, 0x00230021, 0x00260023, 0x00000014, 0x007A0000,
};

s32 D_80800D6C_indrv_fx[20] = {
    0x001D09E4, 0x001BFCE6, 0xFC9F002D, 0x028502AF, 0x000E0005, 0x00060016, 0x80000026, 0xFF7AFE6C,
    0xFF0B00CB, 0x014F00EF, 0x00240028, 0x00280015, 0x000200F3, 0x002B01D7, 0x01D9002F, 0x006E0047,
    0x00730000, 0x00000000, 0x00000016, 0x02000000,
};

s32 D_80800DBC_indrv_fx[20] = {
    0x001D09E8, 0x001BFCE6, 0xFC9F002D, 0x028502AF, 0x000E0005, 0x00060016, 0x80000026, 0xFF7AFE6C,
    0xFF0B00CB, 0x014F00EF, 0x00240028, 0x00280015, 0x000200F3, 0x002B01D7, 0x01D9002F, 0x006E0047,
    0x00730000, 0x00000000, 0x00000016, 0x02000000,
};

s32 D_80800E0C_indrv_fx[20] = {
    0x001D09E9, 0x001BFCE6, 0xFC9F002D, 0x028502AF, 0x000E0005, 0x00060016, 0x80000026, 0xFF7AFE6C,
    0xFF0B00CB, 0x014F00EF, 0x00240028, 0x00280015, 0x000200F3, 0x002B01D7, 0x01D9002F, 0x006E0047,
    0x00730000, 0x00000000, 0x00000016, 0x02000000,
};

s32 D_80800E5C_indrv_fx[20] = {
    0x001D09EB, 0x001BFCE6, 0xFC9F002D, 0x028502AF, 0x000E0005, 0x00060016, 0x80000026, 0xFF7AFE6C,
    0xFF0B00CB, 0x014F00EF, 0x00240028, 0x00280015, 0x000200F3, 0x002B01D7, 0x01D9002F, 0x006E0047,
    0x00730000, 0x00000000, 0x00000016, 0x02000000,
};

s32 D_80800EAC_indrv_fx[21] = {
    0x001D09E0, 0x001BFCE6, 0xFC9F002D, 0x028502AF, 0x000E0005, 0x00060016, 0x80000026, 0xFF7AFE6C,
    0xFF0B00CB, 0x014F00EF, 0x00240028, 0x00280015, 0x000200F3, 0x002B01D7, 0x01D9002F, 0x006E0047,
    0x00730000, 0x00000000, 0x00000016, 0x02000000, 0x00000000,
};

void indrv_fx_spawn(ActorMarker *marker, s32 arg1, f32 scale, s32 count, s32 *effect) {
    f32 position[3];

    Actor *actor = actorList_getFromMarker(marker);

    if (!actor->unk7C_12) {
        if (arg1 != -1) {
            return;
        }
    }
    {
        if (arg1 == -1) {
        }
        if (arg1 != -1) {
            refPoints_getPosition(marker->unk4, arg1, position);
        } else {
            ml_vec3s_to_vec3f(position, &marker->unk0->unk4);
        }
        particleEmitter_spawnFromCommands(position, position, scale, count, effect);
    }
}

void indrv_fx_play(ActorMarker *marker, s32 effect, s32 position) {
    switch (effect) {
        case 0:
            indrv_fx_spawn(marker, position, 1.0f, 2, D_808005B0_indrv_fx);
            break;
        case 1:
            indrv_fx_spawn(marker, position, 1.0f, 5, D_80800608_indrv_fx);
            break;
        case 2:
            indrv_fx_spawn(marker, position, 1.0f, 5, D_80800648_indrv_fx);
            break;
        case 3:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800684_indrv_fx);
            break;
        case 4:
            indrv_fx_spawn(marker, position, 1.0f, 4, D_808006E4_indrv_fx);
            break;
        case 5:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800720_indrv_fx);
            break;
        case 10:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800780_indrv_fx);
            break;
        case 6:
            indrv_fx_spawn(marker, position, 1.0f, 3, D_808007E0_indrv_fx);
            break;
        case 7:
            indrv_fx_spawn(marker, position, 1.0f, 6, D_80800818_indrv_fx);
            break;
        case 8:
            indrv_fx_spawn(marker, position, 1.0f, 32, D_80800870_indrv_fx);
            break;
        case 9:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_808008C0_indrv_fx);
            break;
        case 11:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800920_indrv_fx);
            break;
        case 12:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800964_indrv_fx);
            break;
        case 13:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_808009A8_indrv_fx);
            break;
        case 14:
            indrv_fx_spawn(marker, position, 1.0f, 2, D_808009F4_indrv_fx);
            break;
        case 15:
            indrv_fx_spawn(marker, position, 1.0f, 2, D_80800A4C_indrv_fx);
            break;
        case 16:
            indrv_fx_spawn(marker, position, 1.0f, 3, D_80800AA4_indrv_fx);
            break;
        case 17:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800AFC_indrv_fx);
            break;
        case 18:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800B2C_indrv_fx);
            break;
        case 19:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800B5C_indrv_fx);
            break;
        case 20:
            indrv_fx_spawn(marker, position, 1.0f, 30, D_80800BA0_indrv_fx);
            break;
        case 21:
            indrv_fx_spawn(marker, position, 1.0f, 6, D_80800BE8_indrv_fx);
            break;
        case 22:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800C3C_indrv_fx);
            break;
        case 23:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800CA4_indrv_fx);
            break;
        case 24:
            indrv_fx_spawn(marker, position, 1.0f, 32, D_80800CF0_indrv_fx);
            break;
        case 25:
            indrv_fx_spawn(marker, position, 1.0f, 1, D_80800D30_indrv_fx);
            break;
        case 26:
            indrv_fx_spawn(marker, position, 1.0f, 32, D_80800D6C_indrv_fx);
            break;
        case 27:
            indrv_fx_spawn(marker, position, 1.0f, 32, D_80800DBC_indrv_fx);
            break;
        case 28:
            indrv_fx_spawn(marker, position, 1.0f, 32, D_80800E0C_indrv_fx);
            break;
        case 29:
            indrv_fx_spawn(marker, position, 1.0f, 32, D_80800E5C_indrv_fx);
            break;
        case 30:
            indrv_fx_spawn(marker, position, 1.0f, 32, D_80800EAC_indrv_fx);
            break;
    }
}
