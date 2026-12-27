#define MERGE_OWN_ml_vec3i_copy
#include "core2/1E8CC00.h"
void ml_vec3i_copy();

typedef struct {
    f32 unk0[3];
    s32 unkC[3];
    f32 unk18;
} Struct_1E8CC00_Entry;

// Header followed by the entries.
typedef struct {
    s32 unk0[3];
    s32 capacity;
    Struct_1E8CC00_Entry *end;
    Struct_1E8CC00_Entry *limit;
} Struct_1E8CC00;

void ml_getAmbientLightColor();
s32 ml_getLightCount(Struct_1E8CC00 *hdr);
s32 light_findFirstByFilter(s32, s32);
s32 light_findNextByFilter(s32, s32, s32);
void light_getPosition(s32, f32 *);
void light_getFalloff(s32, f32 *);

Struct_1E8CC00 *ml_newLightList(s32 capacity) {
    Struct_1E8CC00 *hdr = heap_alloc(capacity * sizeof(Struct_1E8CC00_Entry) + sizeof(Struct_1E8CC00));

    ml_getAmbientLightColor(hdr);
    hdr->end = (Struct_1E8CC00_Entry *)(hdr + 1);
    hdr->limit = hdr->end + capacity;
    hdr->capacity = capacity;
    return hdr;
}

void ml_freeLightList(void* arg0) 
{
    heap_free(arg0);
}
Struct_1E8CC00_Entry *ml_insertLight(Struct_1E8CC00 *hdr, f32 arg1) {
    Struct_1E8CC00_Entry *entry;
    s32 *src;
    s32 *dst;
    s32 size;

    for (entry = (Struct_1E8CC00_Entry *)(hdr + 1); entry < hdr->end; entry++) {
        if (arg1 < entry->unk18) {
            break;
        }
    }
    if (entry == hdr->end) {
        if (hdr->end < hdr->limit) {
            hdr->end++;
            return entry;
        }
        return NULL;
    }
    if (hdr->end == hdr->limit) {
        hdr->end--;
    }
    dst = (s32 *)(hdr->end + 1);
    size = (hdr->end - entry) * sizeof(Struct_1E8CC00_Entry);
    src = (s32 *)hdr->end;
    dst--;
    src--;
    while (size > 0) {
        *dst-- = *src--;
        size -= 4;
    }
    hdr->end++;
    return entry;
}

s32 ml_collectLights(Struct_1E8CC00 *hdr, f32 *arg1, f32 arg2) {
    Struct_1E8CC00_Entry *entry;
    s32 light;
    s32 i;
    f32 scale;
    f32 diff[3];
    f32 pos[3];
    f32 range[3];
    s32 color[3];
    f32 dist;

    hdr->end = (Struct_1E8CC00_Entry *)(hdr + 1);
    for (light = light_findFirstByFilter(0, 1); light != 0; light = light_findNextByFilter(light, 0, 1)) {
        light_getPosition(light, pos);
        light_getFalloff(light, range);
        ml_getdiff_vec3f(diff, pos, arg1);
        dist = ml_vec3f_magnitude(diff);
        if (range[1] + arg2 <= dist) {
            continue;
        }
        entry = ml_insertLight(hdr, dist);
        if (entry == NULL) {
            continue;
        }
        entry->unk18 = dist;
        scale = 1.0f / dist;
        for (i = 0; i < 3; i++) {
            entry->unk0[i] = diff[i] * scale;
        }
        dist -= arg2;
        light_getColor(light, color);
        if (dist <= range[0]) {
            ml_vec3i_copy(entry->unkC, color);
        } else {
            scale = 1.0f - (dist - range[0]) * range[2];
            for (i = 0; i < 3; i++) {
                entry->unkC[i] = color[i] * scale;
            }
        }
    }
    return ml_getLightCount(hdr);
}

s32 ml_addLightEntry(Struct_1E8CC00 *hdr, f32 *arg1, s32 *arg2, f32 arg3) {
    if (hdr->end < hdr->limit) {
        ml_vec3f_copy(hdr->end->unk0, arg1);
        ml_vec3i_copy(hdr->end->unkC, arg2);
        hdr->end->unk18 = arg3;
        hdr->end++;
        return 1;
    }
    return 0;
}

s32 light_getDirectionalLight(s32 *, f32 *);

void ml_addDirectionalLight(Struct_1E8CC00 *hdr) {
    f32 pos[3];
    s32 color[3];

    light_getDirectionalLight(color, pos);
    ml_addLightEntry(hdr, pos, color, 500.0f);
}

s32 ml_getLightCount(Struct_1E8CC00 *hdr) {
    return hdr->end - (Struct_1E8CC00_Entry *)(hdr + 1);
}

void ml_getLightEntries(Struct_1E8CC00 *hdr, Struct_1E8CC00_Entry **start, Struct_1E8CC00_Entry **end) {
    *start = (Struct_1E8CC00_Entry *)(hdr + 1);
    *end = hdr->end;
}


void ml_copyLightColor(s32 arg0, s32 arg1) {
    ml_vec3i_copy(arg1, arg0, arg1);
}

void ml_copyLightList(Struct_1E8CC00 *dst, Struct_1E8CC00 *src) {
    Struct_1E8CC00_Entry *entry;

    dst->end = (Struct_1E8CC00_Entry *)(dst + 1);
    for (entry = (Struct_1E8CC00_Entry *)(src + 1); entry < src->end && dst->end < dst->limit; entry++) {
        aligned4_memcpy(dst->end, entry, sizeof(Struct_1E8CC00_Entry));
        dst->end++;
    }
    ml_vec3i_copy(dst->unk0, src->unk0);
}

void ml_setLightCapacity(Struct_1E8CC00 *hdr, s32 i) {
    hdr->limit = (Struct_1E8CC00_Entry *)(hdr + 1) + i;
}

void ml_vec3i_copy_dupe_2(s32 dst[3], s32 src[3])
{
    ml_vec3i_copy(dst,src);
}

void ml_getAmbientLightColor()
{
    light_getAmbientColor();
}

Struct_1E8CC00 *ml_defragLightList(Struct_1E8CC00 *hdr) {
    s32 count = hdr->end - (Struct_1E8CC00_Entry *)(hdr + 1);
    s32 capacity = hdr->limit - (Struct_1E8CC00_Entry *)(hdr + 1);
    Struct_1E8CC00 *new_hdr = defrag(hdr);

    if (new_hdr != hdr) {
        hdr = new_hdr;
        hdr->end = count + (Struct_1E8CC00_Entry *)(hdr + 1);
        hdr->limit = capacity + (Struct_1E8CC00_Entry *)(hdr + 1);
    }
    return hdr;
}
