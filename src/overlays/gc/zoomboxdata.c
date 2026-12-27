#include "common.h"

typedef struct {
    s16 x;
    s16 y;
    f32 scale;
} Struct_gczoomboxdata_point;

typedef struct {
    u16 id;
    s8 unk2;
    s8 unk3;
    Struct_gczoomboxdata_point *points;
    u8 count;
} Struct_80800AA8;

typedef struct {
    u8 b[12];
} Struct_80800AB0;

extern Struct_80800AA8 D_80800AA8_gczoomboxdata[];
extern Struct_80800AB0 D_80800AB0_gczoomboxdata[];

s32 comusic_isTrackQueued(s32);
s32 rand2_iBounded(s32, s32);
f32 rand2_fBounded(f32, f32);
s32 sfxsource_new();
void sfxsource_setSfxId(u8, s32);
void sfxsource_setVolume(u8, s32);
void sfxsource_setPitch(u8, f32);
void sfxSource_setunk43_7ByIndex(u8, s32);
void sfxsource_setDistanceMode(u8, s32);
void sfxsource_setDuckable(u8, s32);
s32 sfxsource_isSoundChannelFree(s32);
void sfxsource_setEnvelope(u8, f32, f32, f32);
void sfxsource_play(u8);
void func_800FC6B0(s32);
s32 asset_getType(s32);

void gczoomboxdata_playSound(s32 arg0) {
    s32 i;
    Struct_80800AA8 *entry = &D_80800AA8_gczoomboxdata[arg0];
    f32 scale;
    s32 y;
    s32 id;
    f32 highOffset;
    s32 pitchOffset;
    f32 volume;
    f32 maxVolume;
    u8 source;

    if (entry->points != NULL && entry->count != 0) {
        if (entry->points->scale == -1.0f) {
            if (!comusic_isTrackQueued(entry->points->x)) {
                func_800FC6B0(entry->points->x);
            }
            return;
        }
        do {
            i = rand2_iBounded(0, entry->count);
            y = entry->points[i].y;
        } while (y == 0);
        scale = entry->points[i].scale;
        highOffset = 0.0f;
        if (scale - 0.2f < 0.1f) {
            volume = 0.1f;
        } else {
            volume = scale - 0.2f;
        }
        if (volume >= 2.0f) {
            volume = 1.99f;
        }
        if (scale - highOffset < 2.0f) {
            maxVolume = scale - highOffset;
        } else {
            maxVolume = 2.0f;
        }
        if (!(maxVolume > 0.1f)) {
            maxVolume = 0.1f;
        }
        source = id = sfxsource_new();
        if (id) {
            sfxsource_setSfxId(source, entry->points[i].x);
            pitchOffset = 0;
            sfxsource_setVolume(source, rand2_iBounded(y - 6000 < 0 ? 0 : y - 6000, y - pitchOffset < 0 ? 0 : y - pitchOffset));
            sfxsource_setPitch(source, rand2_fBounded(volume, maxVolume));
            sfxSource_setunk43_7ByIndex(source, 1);
            sfxsource_setDistanceMode(source, 0);
            sfxsource_setDuckable(source, 0);
            if (sfxsource_isSoundChannelFree(entry->points[i].x)) {
                sfxsource_setEnvelope(source, 0.1f, 0.5f, 0.1f);
            }
            sfxsource_play(source);
        }
    }
}

u16 gczoomboxdata_getId(s32 arg0) {
    return D_80800AA8_gczoomboxdata[arg0].id;
}

void gczoomboxdata_getDialogTypes(s32 arg0, s8 *arg1, s8 *arg2) {
    s8 *p = (s8 *)&D_80800AA8_gczoomboxdata[arg0];
    *arg1 = p[2];
    *arg2 = p[3];
}

u8 gczoomboxdata_getPointCount(s32 arg0) {
    return D_80800AB0_gczoomboxdata[arg0].b[0];
}

void gczoomboxdata_getPoint(s32 index, s32 i, s16 *x, s16 *y, f32 *scale) {
    Struct_80800AA8 *entry = &D_80800AA8_gczoomboxdata[index];

    *x = entry->points[i].x;
    *y = entry->points[i].y;
    *scale = entry->points[i].scale;
}

u16 gczoomboxdata_getTextId(s32 arg0) {
    u16 id;

    if (arg0 == 0x44) {
        return 0;
    }
    do {
        id = D_80800AA8_gczoomboxdata[arg0].id;
    } while (0);
    if ((id == 0) || (asset_getType(id) == 4)) {
        return 0;
    }
    return id;
}

s32 gczoomboxdata_hasText(s32 arg0) {
    s32 temp_v0;

    temp_v0 = gczoomboxdata_getTextId(arg0);
    if ((temp_v0 == 0) || (temp_v0 == 0xBAE)) {
        return 0;
    }
    return 1;
}
