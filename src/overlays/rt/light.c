#include "common.h"
#include "memory.h"

typedef struct {
    u16 unk0;
    u16 vertexCount;
} Struct_rtlight_entry;

typedef struct {
    s16 min[3];
    s16 max[3];
    u16 unkC;
    u16 unkE;
    u16 cellCount;
    s16 cellSize;
    s32 vertexCount;
    Struct_rtlight_entry entries[1];
} Struct_rtlight_grid;

typedef struct {
    u8 lights[15];
    s8 unkF;
    s16 min[3];
    s16 max[3];
    s16 firstVertex;
    s16 vertexCount;
} Struct_rtlight_cell;

typedef struct {
    s16 color[3];
    s16 index;
    u8 baseColor[3];
} Struct_rtlight_vertex;

typedef struct {
    Struct_rtlight_grid *grid;
    s16 cellSize;
    s16 cellCount;
    f32 unk8;
    Struct_rtlight_cell cells[1];
} Struct_rtlight;

typedef struct {
    Struct_rtlight_cell *unk0[0x96];
    Struct_rtlight_cell **unk258;
} Struct_rtlight_80135550;

extern Struct_rtlight_80135550 D_80135550;

void heap_free(void *);
void *heap_alloc(s32);
Vtx *vtxList_getVertices(s32);
s32 light_findFirstByFilter(s32, s32);
s32 light_findNextByFilter(s32, s32, s32);
void light_getPosition(s32, f32 *);
void light_getRange(s32, f32 *);
void light_getFalloff(s32, f32 *);
void light_getColor(s32, s32 *);
s32 coords_isShortBoxVisibleWithMirror(s16 *, s16 *);
f32 sqrtf(f32);

void rtlight_getCellPosition(Struct_rtlight_grid *arg0, s32 index, s32 *out);
void rtlight_findCellsInRange(Struct_rtlight *arg0, f32 *arg1, f32 arg2, Struct_rtlight_cell ***arg3, Struct_rtlight_cell ***arg4);
void rtlight_getLightPosition(s32 light, s32 *dst);
void rtlight_encodeFalloff(s32 light, s32 *dst);

void rtlight_getCellPosition(Struct_rtlight_grid *arg0, s32 index, s32 *out) {
    out[2] = index / arg0->unkE;
    out[1] = (index % arg0->unkE) / arg0->unkC;
    out[0] = (index % arg0->unkE) % arg0->unkC;
    out[0] += arg0->min[0];
    out[1] += arg0->min[1];
    out[2] += arg0->min[2];
}

void rtlight_free(void *arg0) {
    heap_free(arg0);
}

Struct_rtlight *rtlight_create(Struct_rtlight_grid *grid, s32 store, s32 arg2) {
    s32 cellCount;
    Struct_rtlight *lights;
    Struct_rtlight_vertex *verticesEnd;
    Struct_rtlight_vertex *vertex;
    Struct_rtlight_cell *cells;
    Struct_rtlight_cell *cell;
    Struct_rtlight_cell *cellsEnd;
    Struct_rtlight_entry *entry;
    Vtx *vertices;
    Vtx *vtx;
    s16 *index;
    s32 i;
    s32 position[3];

    cellCount = grid->cellCount;
    lights = heap_alloc(cellCount * (s32)sizeof(Struct_rtlight_cell) + grid->vertexCount * sizeof(Struct_rtlight_vertex) + 0xC);
    lights->grid = grid;
    lights->cellSize = grid->cellSize;
    lights->cellCount = cellCount;
    entry = grid->entries;
    lights->unk8 = 1.0f / grid->cellSize;
    cells = lights->cells;
    cellsEnd = cellCount + lights->cells;
    for (cell = cells; cell < cellsEnd; cell++, entry++) {
        if (entry->vertexCount == 0) {
            cell->unkF = -1;
        } else {
            for (i = 0; i < 15; i++) {
                cell->lights[i] = 0;
            }
            rtlight_getCellPosition(lights->grid, cell - cells, position);
            for (i = 0; i < 3; i++) {
                cell->min[i] = position[i] * grid->cellSize - 20;
                cell->max[i] = (position[i] + 1) * grid->cellSize + 20;
            }
            cell->firstVertex = entry->unk0;
            cell->vertexCount = entry->vertexCount;
            cell->unkF = 0;
        }
    }
    vertex = (Struct_rtlight_vertex *)cell;
    index = (s16 *)entry;
    verticesEnd = vertex + grid->vertexCount;
    vertices = vtxList_getVertices(store);
    for (; vertex < verticesEnd; vertex++, index++) {
        vertex->index = *index;
        vtx = &vertices[*index];
        for (i = 0; i < 3; i++) {
            vertex->baseColor[i] = vtx->v.cn[i];
        }
    }
    return lights;
}

void rtlight_findCellsInRange(Struct_rtlight *arg0, f32 *arg1, f32 arg2, Struct_rtlight_cell ***arg3, Struct_rtlight_cell ***arg4) {
    s32 sp54[3];
    s32 sp48[3];
    Struct_rtlight_grid *temp_v0;
    Struct_rtlight_cell *cell;
    s32 i;
    s32 j;
    s32 k;
    s32 x;
    s32 pad;
    s32 lo;
    s32 hi;
    s32 min;
    s32 max;
    f32 temp_f0;
    f32 temp_f14;

    temp_v0 = arg0->grid;
    for (i = 0; i < 3; i++) {
        temp_f0 = arg1[i] - arg2;
        temp_f14 = arg1[i] + arg2;
        lo = arg0->unk8 * temp_f0;
        hi = arg0->unk8 * temp_f14;
        if (temp_f0 < 0) {
            lo--;
        }
        if (temp_f14 < 0) {
            hi--;
        }
        min = temp_v0->min[i];
        max = temp_v0->max[i];
        if (lo < min) {
            lo = min;
        }
        if (max < lo) {
            lo = max;
        }
        if (hi < min) {
            hi = min;
        }
        if (max < hi) {
            hi = max;
        }
        sp54[i] = lo - min;
        sp48[i] = hi - min;
    }
    D_80135550.unk258 = D_80135550.unk0;
    for (k = sp54[2]; k <= sp48[2]; k++) {
        for (j = sp54[1]; j <= sp48[1]; j++) {
            for (x = sp54[0]; x <= sp48[0]; x++) {
                cell = temp_v0->unkE * k + arg0->cells + x + j * temp_v0->unkC;
                if (cell->unkF >= 0 && D_80135550.unk258 < &D_80135550.unk0[0x96]) {
                    *D_80135550.unk258 = cell;
                    D_80135550.unk258++;
                }
            }
        }
    }
    *arg3 = D_80135550.unk0;
    *arg4 = D_80135550.unk258;
}

void rtlight_getLightPosition(s32 light, s32 *dst) {
    f32 position[3];

    light_getPosition(light, position);
    dst[0] = position[0];
    dst[1] = position[1];
    dst[2] = position[2];
}

void rtlight_encodeFalloff(s32 light, s32 *dst) {
    f32 range[3];

    light_getFalloff(light, range);
    dst[0] = range[0] * 256.0f;
    dst[1] = range[1] * range[1];
    dst[2] = range[2] * 16384.0f;
}

void rtlight_update(Struct_rtlight *lights, s32 store, s32 arg2, s32 arg3) {
    s32 light;
    s32 i;
    Struct_rtlight_cell *cell;
    Struct_rtlight_cell *cellsEnd;
    f32 pad[2];
    f32 position[3];
    f32 radius[2];
    Struct_rtlight_cell **first;
    Struct_rtlight_cell **last;
    Vtx *vertices;
    Struct_rtlight_vertex *vertex;
    Struct_rtlight_vertex *verticesEnd;
    Struct_rtlight_vertex *current;
    s32 scale;
    s32 factor;
    s32 value;
    s32 lightPosition[3];
    s32 range[3];
    s32 color[3];

    cellsEnd = lights->cellCount + lights->cells;
    for (light = light_findFirstByFilter(2, 2); light != 0; light = light_findNextByFilter(light, 2, 2)) {
        Struct_rtlight_cell *other;
        s32 j;
        s32 k;

        for (other = lights->cells; other < cellsEnd; other++) {
            if (other->unkF >= 0) {
                for (j = 0; j < 15; j++) {
                    if (light == other->lights[j]) {
                        other->lights[j] = 0;
                        other->unkF = arg3;
                        break;
                    }
                }
            }
        }
        light_getPosition(light, position);
        light_getRange(light, radius);
        rtlight_findCellsInRange(lights, position, radius[1], &first, &last);
        for (; first < last; first++) {
            for (k = 0; k < 15; k++) {
                if ((*first)->lights[k] == 0) {
                    (*first)->lights[k] = light;
                    (*first)->unkF = arg3;
                    break;
                }
            }
        }
    }
    cell = lights->cells;
    vertices = vtxList_getVertices(store);
    for (; cell < cellsEnd; cell++) {
        do {
            if (cell->unkF > 0) {
                if (!coords_isShortBoxVisibleWithMirror(cell->min, cell->max)) {
                    continue;
                }
                for (i = 0; i < 15; i++) {
                    if (cell->lights[i]) {
                        break;
                    }
                }
                vertex = cell->firstVertex + (Struct_rtlight_vertex *)cellsEnd;
                verticesEnd = vertex + cell->vertexCount;
                if (i == 15) {
                    for (; vertex < verticesEnd; vertex++) {
                        Vtx *vtx = &vertices[vertex->index];

                        vtx->v.cn[0] = vertex->baseColor[0];
                        vtx->v.cn[1] = vertex->baseColor[1];
                        vtx->v.cn[2] = vertex->baseColor[2];
                    }
                } else {
                    for (current = vertex; current < verticesEnd; current++) {
                        current->color[0] = current->baseColor[0];
                        current->color[1] = current->baseColor[1];
                        current->color[2] = current->baseColor[2];
                    }
                    for (; i < 15; i++) {
                        if (cell->lights[i]) {
                            rtlight_getLightPosition(cell->lights[i], lightPosition);
                            rtlight_encodeFalloff(cell->lights[i], range);
                            light_getColor(cell->lights[i], color);
                            for (current = vertex; current < verticesEnd; current++) {
                                Vtx *vtx = &vertices[current->index];
                                s32 dx;
                                s32 dy;
                                s32 dz;
                                s32 distance;

                                dx = lightPosition[0] - vtx->v.ob[0];
                                dy = lightPosition[1] - vtx->v.ob[1];
                                dz = lightPosition[2] - vtx->v.ob[2];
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
                                    current->color[0] += (color[0] * scale) >> 16;
                                    current->color[1] += (color[1] * scale) >> 16;
                                    current->color[2] += (color[2] * scale) >> 16;
                                    if (scale) {}
                                }
                            }
                        }
                    }
                    for (; vertex < verticesEnd; vertex++) {
                        Vtx *vtx = &vertices[vertex->index];

                        value = vertex->color[0];
                        if (value > 255) {
                            value = 255;
                        }
                        vtx->v.cn[0] = value;
                        value = vertex->color[1];
                        if (value > 255) {
                            value = 255;
                        }
                        vtx->v.cn[1] = value;
                        value = vertex->color[2];
                        if (value > 255) {
                            value = 255;
                        }
                        vtx->v.cn[2] = value;
                    }
                }
                cell->unkF--;
            }
        } while (0);
    }
}
