#include "common.h"

typedef struct {
    u8 active;
    s16 color[4];
    f32 near;
    f32 far;
} FogZone;

typedef struct {
    u8 count;
    u8 colorSet;
    FogZone zones[2];
    s16 color[4];
} Struct_8012B320;

typedef struct {
    s16 mapId;
    u8 flags;
    f32 near;
    f32 far;
    u8 color[4];
} MapFog;

typedef struct {
    s32 unk0[2];
} Struct_800D2CD0_Cube;

typedef struct {
    s16 *counts;
    s32 size;
} Struct_8012B360;

extern MapFog D_8011B530[];
extern Struct_8012B320 D_8012B320;
extern Struct_8012B360 D_8012B360;

s32 gcbound_findCharacterForViewport(s32);
void coords_getClipPlanes(f32 *, f32 *);
void cube_getWorldBounds(s32[3], s32[3]);
void cube_getRange(s32 *, s32 *);
void mapFog_resetColor(void);

void mapFog_addZone(s32 index, MapFog *fog) {
    FogZone *zone = &D_8012B320.zones[index];

    zone->active = TRUE;
    zone->color[0] = fog->color[0];
    zone->color[1] = fog->color[1];
    zone->color[2] = fog->color[2];
    zone->color[3] = fog->color[3];
    zone->near = fog->near;
    zone->far = fog->far;
    D_8012B320.count++;
}

void mapFog_reset(void) {
    D_8012B320.zones[1].active = FALSE;
    D_8012B320.zones[0].active = FALSE;
    D_8012B320.colorSet = FALSE;
    D_8012B320.count = 0;
}

void mapFog_loadMapZones(void) {
    MapFog *fog = D_8011B530;
    s32 map = map_getCurrent();

    D_8012B320.colorSet = D_8012B320.count = 0;
    D_8012B320.zones[0].active = D_8012B320.zones[1].active = FALSE;
    for (; fog->mapId != -1; fog++) {
        if (map == fog->mapId) {
            if (fog->flags & 1) {
                mapFog_addZone(0, fog);
            }
            if (fog->flags & 2) {
                mapFog_addZone(1, fog);
            }
        }
    }
}

void mapFog_update(GraphicsBuffers *arg0) {
    f32 near;
    f32 far;
    f32 start;
    f32 end;
    s32 index;
    s32 character;
    f32 scale;
    f32 pad;
    s32 fm;
    s32 fo;
    f32 zoneNear;
    f32 zoneFar;

    if (D_8012B320.count != 0) {
        character = gcbound_findCharacterForViewport(map_getActiveViewport());
        if (character_existsAtIndex(character)) {
            index = camera_getFogIndex(gcbound_getCamera(character));
        } else {
            index = 1;
        }
        if (D_8012B320.zones[1].active && index) {
            index = 1;
        } else if (D_8012B320.zones[0].active && !index) {
            index = 0;
        } else {
            return;
        }
        coords_getClipPlanes(&near, &far);
        scale = far - near;
        if (far != near) {
            D_8012B320.color[0] = D_8012B320.zones[index].color[0];
            D_8012B320.color[1] = D_8012B320.zones[index].color[1];
            D_8012B320.color[2] = D_8012B320.zones[index].color[2];
            D_8012B320.color[3] = D_8012B320.zones[index].color[3];
            zoneNear = D_8012B320.zones[index].near;
            zoneFar = D_8012B320.zones[index].far;
            fo = 0;
            if (far < zoneNear) {
                fm = 0;
            } else {
                scale = (far + far) / scale;
                start = (1.0f - near / zoneNear) * scale - 1.0f;
                end = (1.0f - near / zoneFar) * scale - 1.0f;
                scale = 1.0f / (end - start);
                fm = 256.0f * scale;
                fo = -256.0f * start * scale;
            }
            gSPFogFactor(arg0->gfx++, ml_clamp_i(fm, -0x7FFF, 0x7FFF), ml_clamp_i(fo, -0x7FFF, 0x7FFF));
            mapFog_resetColor();
        }
    }
}

void mapFog_setColor(Gfx **gfx) {
    if (!D_8012B320.colorSet) {
        gDPSetFogColor((*gfx)++, D_8012B320.color[0], D_8012B320.color[1], D_8012B320.color[2], D_8012B320.color[3]);
        D_8012B320.colorSet = TRUE;
    }
}

void mapFog_resetColor(void) {
    D_8012B320.colorSet = FALSE;
}

void mapCubeCount_init(void) {
    s32 pos[3];
    s32 size[3];
    s32 stride[3];
    Struct_800D2CD0_Cube *cubes;
    s32 end;
    s16 *cube;
    s32 i;

    cube_getWorldBounds(size, stride);
    D_8012B360.size = size[1];
    D_8012B360.counts = heap_alloc(D_8012B360.size * sizeof(s16));
    for (i = 0; i < D_8012B360.size; i++) {
        *(s16 *)((s32)D_8012B360.counts + (i << 1)) = 0;
    }
    cube_getRange((s32 *)&cubes, &end);
    for (pos[1] = 0; pos[1] < size[1]; pos[1]++) {
        for (pos[0] = 0; pos[0] < size[0]; pos[0]++) {
            for (pos[2] = 0; pos[2] < size[2]; pos[2]++) {
                cube = (s16 *)(pos[1] * stride[0] + (pos[0] + (pos[2] * stride[1] + cubes)));
                if (cube_getNodeProps(cube)) {
                    *(s16 *)((pos[1] << 1) + (s32)D_8012B360.counts) += cube_getNodePropCount(cube);
                }
            }
        }
    }
}

void mapCubeCount_free(void) {
    if (D_8012B360.counts != NULL) {
        heap_free(D_8012B360.counts);
        D_8012B360.counts = NULL;
    }
    D_8012B360.size = 0;
}

s32 mapCubeCount_hasProps(s32 arg0) {
    if (arg0 < 0 || arg0 >= D_8012B360.size) {
        return 0;
    }
    return D_8012B360.counts[arg0] ? 1 : 0;
}

void mapCubeCount_defrag(void) {
    if (D_8012B360.counts != NULL) {
        D_8012B360.counts = defrag(D_8012B360.counts);
    }
}
