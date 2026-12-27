#include "common.h"

typedef struct {
    f32 position[3];
    f32 normal[3];
    f32 offset;
    f32 distance;
} Struct_ncbawaypoint_entry;

typedef struct {
    s32 count;
    Struct_ncbawaypoint_entry entries[4];
} Struct_ncbawaypoint_list;

typedef struct {
    u8 pad0[0x5C];
    Struct_ncbawaypoint_list *waypoints;
} Struct_ncbawaypoint;

f32 ml_vec3f_distance(f32 *, f32 *);
f32 ml_vec3f_dot_product(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void aligned4_memcpy(void *, void *, s32);

s32 ncbawaypoint_getStructSize() 
{
    return 0x84;
}

void ncbawaypoint_removeAll(u8 *arg0) {
    **(s32 **)(arg0 + 0x5C) = 0;
}

s32 ncbawaypoint_add(Actor *arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    f32 *entry;
    s32 count = *(s32 *)*(u32 *)((u8 *)arg0 + 0x5C);
    if (count >= 4) return 0;
    entry = (f32 *)((u8 *)*(u32 *)((u8 *)arg0 + 0x5C) + count * 32 + 4);
    ml_vec3f_copy(entry, arg1);
    ml_vec3f_copy(entry + 3, arg2);
    entry[6] = arg3;
    *(s32 *)*(u32 *)((u8 *)arg0 + 0x5C) += 1;
    return 1;
}

f32 ncbawaypoint_updatePosition(Struct_ncbawaypoint *arg0, f32 *position, f32 *target) {
    Struct_ncbawaypoint_entry *entry;
    Struct_ncbawaypoint_entry *end;
    Struct_ncbawaypoint_entry *other;
    Struct_ncbawaypoint_entry temp;
    f32 total = 0.0f;
    f32 side;
    f32 targetSide;

    if (arg0->waypoints->count != 0) {
        end = &arg0->waypoints->entries[arg0->waypoints->count];
        for (entry = arg0->waypoints->entries; entry < end; entry++) {
            entry->distance = ml_vec3f_distance(entry->position, position);
        }
        for (entry = &arg0->waypoints->entries[1]; entry < end; entry++) {
            other = entry - 1;
            aligned4_memcpy(&temp, entry, sizeof(Struct_ncbawaypoint_entry));
            for (; other >= arg0->waypoints->entries && temp.distance < other->distance; other--) {
                aligned4_memcpy(other + 1, other, sizeof(Struct_ncbawaypoint_entry));
            }
            aligned4_memcpy(other + 1, &temp, sizeof(Struct_ncbawaypoint_entry));
        }
        for (entry = arg0->waypoints->entries; entry < end; entry++) {
            targetSide = ml_vec3f_dot_product(target, entry->normal) - entry->offset;
            side = ml_vec3f_dot_product(position, entry->normal) - entry->offset;
            if ((side <= 0.0f && targetSide <= 0.0f) || (side >= 0.0f && targetSide >= 0.0f)) {
                continue;
            }
            total += ml_vec3f_distance(position, entry->position);
            ml_vec3f_copy(position, entry->position);
        }
    }
    return total;
}
