#include "common.h"
#include "core1/heap.h"
#include "memory.h"

s32 light_findFirstByFilter(s32, s32);
s32 light_findNextByFilter(s32, s32, s32);
void light_getPosition(s32, f32 *);
void light_getRange(s32, f32 *);
void light_getFalloff(s32, f32 *);
void light_getColor(s32, s32 *);
s32 light_isRangeChanged(s32);
f32 sqrtf(f32);

typedef struct {
    s16 min[3];
    s16 max[3];
    u16 unkC;
    u16 unkE;
    u16 unk10;
    s32 unk14;
    f32 unk18;
    s32 unk1C;
} Struct_vplight_grid;

typedef struct {
    u8 pad0[3];
    u8 unk3;
    u8 pad4[0xC];
    s32 unk10;
} Struct_vplight_cell;

typedef struct {
    s16 unk0;
    u16 unk2;
} Struct_vplight_entry;

typedef struct {
    u8 pad0[0x14];
    Struct_vplight_entry unk14[1];
} Struct_vplight_list;

typedef struct {
    u8 unk0;
    u8 count;
    u8 lights[14];
} Struct_vplight_block;

Struct_vplight_block *vplight_createBlocks(Struct_vplight_grid *grid, Struct_vplight_list *list);
void vplight_freeBlocks(void *arg0);
void vplight_getCellBounds(Struct_vplight_grid *grid, f32 *position, f32 radius, s32 *min, s32 *max);
void vplight_updateAssignments(Struct_vplight_block *blocks, Struct_vplight_grid *grid);
void vplight_getPositionInts(s32 light, s32 *dst);
void vplight_getFalloffInts(s32 light, s32 *dst);
void vplight_applyBlockLights(Struct_vplight_block *blocks, s32 index, Vtx *vertices, s32 count);
void vplight_applyAllLights(Vtx *vertices, s32 count);

Struct_vplight_block *vplight_createBlocks(Struct_vplight_grid *grid, Struct_vplight_list *list) {
    Struct_vplight_block *blocks;
    s16 *indices;
    s16 *indicesEnd;
    s16 *index;
    Struct_vplight_entry *entries;
    Struct_vplight_entry *entriesEnd;
    Struct_vplight_entry *entry;
    Struct_vplight_cell *cells;
    Struct_vplight_block *block;
    s32 size;

    size = grid->unk10 * sizeof(s16) + grid->unk14 * sizeof(Struct_vplight_block);
    blocks = heap_alloc(size);
    rare_memset(blocks, 0, size);
    indices = (s16 *)((u8 *)blocks + grid->unk14 * sizeof(Struct_vplight_block));
    indicesEnd = indices + grid->unk10;
    for (index = indices; index < indicesEnd; index++) {
        *index = -1;
    }
    entries = list->unk14;
    entriesEnd = entries + grid->unk14;
    cells = (Struct_vplight_cell *)((u8 *)grid + grid->unk1C);
    block = blocks;
    for (entry = entries; entry < entriesEnd; entry++, block++) {
        if (entry->unk2) {
            block->unk0 = 1;
            block->count = 0;
            indices[((Struct_vplight_cell *)((entry - entries) * sizeof(Struct_vplight_cell) + (s32)cells))->unk10] = entry - entries;
        }
    }
    return blocks;
}

void vplight_freeBlocks(void *arg0) {
    heap_free(arg0);
}

void vplight_getCellBounds(Struct_vplight_grid *grid, f32 *position, f32 radius, s32 *min, s32 *max) {
    s32 i;
    s32 low;
    s32 high;
    f32 start;
    f32 end;
    s32 lowLimit;
    s32 highLimit;

    for (i = 0; i < 3; i++) {
        start = position[i] - radius;
        end = position[i] + radius;
        low = grid->unk18 * start;
        high = grid->unk18 * end;
        if (start < 0.0f) {
            low--;
        }
        if (end < 0.0f) {
            high--;
        }
        lowLimit = grid->min[i];
        highLimit = grid->max[i];
        if (low < lowLimit) {
            low = lowLimit;
        }
        if (low > highLimit) {
            low = highLimit;
        }
        if (high < lowLimit) {
            high = lowLimit;
        }
        if (high > highLimit) {
            high = highLimit;
        }
        min[i] = low - lowLimit;
        max[i] = high - lowLimit;
    }
}

void vplight_updateAssignments(Struct_vplight_block *blocks, Struct_vplight_grid *grid) {
    s32 light;
    s16 *indices;
    Struct_vplight_block *end;
    Struct_vplight_cell *cells;
    Struct_vplight_block *block;
    s32 changed;
    f32 position[3];
    f32 range[2];
    s32 min[3];
    s32 max[3];
    s32 i;
    s32 x;
    s32 y;
    s32 z;
    s32 index;
    s32 pad0;
    s32 offset;
    s32 j;

    end = blocks + grid->unk14;
    indices = (s16 *)(blocks + grid->unk14);
    cells = (Struct_vplight_cell *)((u8 *)grid + grid->unk1C);
    for (light = light_findFirstByFilter(2, 2); light != 0; light = light_findNextByFilter(light, 2, 2)) {
        changed = light_isRangeChanged(light);
        if (blocks) {
        }
        for (block = blocks; block < end; block++) {
            if (block->unk0 && block->count) {
                for (i = 0; i < 14; i++) {
                    if (light == block->lights[i]) {
                        if (changed) {
                            block->lights[i] = 0;
                            block->count--;
                        }
                        cells[block - blocks].unk3 = 1;
                        break;
                    }
                }
            }
        }
        if (changed) {
            light_getPosition(light, position);
            light_getRange(light, range);
            vplight_getCellBounds(grid, position, range[1], min, max);
            for (z = min[2]; z <= max[2]; z++) {
                for (y = min[1]; y <= max[1]; y++) {
                    for (x = min[0]; x <= max[0]; x++) {
                        offset = grid->unkE * z + x + y * grid->unkC;
                        index = indices[offset];
                        if (index >= 0) {
                            block = &blocks[index];
                            if (block->unk0) {
                                for (j = 0; j < 14; j++) {
                                    if (blocks) {
                                    }
                                    if (block->lights[j] == 0) {
                                        block->lights[j] = light;
                                        block->count++;
                                        ((Struct_vplight_cell *)(index * sizeof(Struct_vplight_cell) + (s32)cells))->unk3 = 1;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}

void vplight_getPositionInts(s32 light, s32 *dst) {
    f32 position[3];

    light_getPosition(light, position);
    dst[0] = position[0];
    dst[1] = position[1];
    dst[2] = position[2];
}

void vplight_getFalloffInts(s32 light, s32 *dst) {
    f32 range[3];

    light_getFalloff(light, range);
    dst[0] = range[0] * 256.0f;
    dst[1] = range[1] * range[1];
    dst[2] = range[2] * 16384.0f;
}

void vplight_applyBlockLights(Struct_vplight_block *blocks, s32 index, Vtx *vertices, s32 count) {
    Struct_vplight_block *block;
    Vtx *end;
    Vtx *vtx;
    s32 position[3];
    s32 range[3];
    s32 color[3];
    s32 i;
    Vtx *last;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 distance;
    s32 factor;
    s32 scale;
    s32 value;

    block = blocks;
    block += index;
    end = vertices + count;
    if (block->count) {
        last = end;
        if (last) {}
        for (i = 0; i < 14; i++) {
            if (block->lights[i]) {
                break;
            }
        }
        for (; i < 14; i++) {
            if (block->lights[i]) {
                vplight_getPositionInts(block->lights[i], position);
                vplight_getFalloffInts(block->lights[i], range);
                light_getColor(block->lights[i], color);
                for (vtx = vertices; vtx < last; vtx++) {
                    dx = position[0] - vtx->v.ob[0];
                    dy = position[1] - vtx->v.ob[1];
                    dz = position[2] - vtx->v.ob[2];
                    distance = dx * dx + dy * dy + dz * dz;
                    if (distance < range[1]) {
                        if (distance) {
                            distance = sqrtf(distance) * 256.0f;
                        }
                        if (distance > range[0]) {
                            factor = 0x4000 - (((distance - range[0]) * range[2]) >> 8);
                            scale = factor << 2;
                        } else {
                            scale = 0x10000;
                        }
                        value = vtx->v.cn[0] + ((color[0] * scale) >> 16);
                        if (value > 255) {
                            value = 255;
                        }
                        vtx->v.cn[0] = value;
                        value = vtx->v.cn[1] + ((color[1] * scale) >> 16);
                        if (value > 255) {
                            value = 255;
                        }
                        vtx->v.cn[1] = value;
                        value = vtx->v.cn[2] + ((color[2] * scale) >> 16);
                        if (value > 255) {
                            value = 255;
                        }
                        vtx->v.cn[2] = value;
                    }
                }
            }
        }
    }
}

void vplight_applyAllLights(Vtx *vertices, s32 count) {
    Vtx *end;
    s32 light;
    s32 red;
    s32 green;
    s32 blue;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 distance;
    s32 factor;
    s32 position[3];
    s32 range[3];
    s32 color[3];
    s32 pad;

    end = vertices + count;
    for (; vertices < end; vertices++) {
        red = vertices->v.cn[0];
        green = vertices->v.cn[1];
        blue = vertices->v.cn[2];
        for (light = light_findFirstByFilter(0, 4); light != 0; light = light_findNextByFilter(light, 0, 4)) {
            vplight_getPositionInts(light, position);
            vplight_getFalloffInts(light, range);
            light_getColor(light, color);
            dx = position[0] - vertices->v.ob[0];
            dy = position[1] - vertices->v.ob[1];
            dz = position[2] - vertices->v.ob[2];
            distance = dx * dx + dy * dy + dz * dz;
            if (distance < range[1]) {
                if (distance) {
                    distance = sqrtf(distance) * 256.0f;
                }
                if (distance > range[0]) {
                    factor = 0x4000 - (((distance - range[0]) * range[2]) >> 8);
                    dx = factor << 2;
                } else {
                    dx = 0x10000;
                }
                red += (color[0] * dx) >> 16;
                green += (color[1] * dx) >> 16;
                blue += (color[2] * dx) >> 16;
            }
        }
        if (red > 255) {
            red = 255;
        }
        if (green > 255) {
            green = 255;
        }
        if (blue > 255) {
            blue = 255;
        }
        vertices->v.cn[0] = red;
        vertices->v.cn[1] = green;
        vertices->v.cn[2] = blue;
    }
}
