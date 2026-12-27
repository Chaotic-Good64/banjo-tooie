#include "core2/1E7B250.h"
#include "core2/1E6F080.h"
#include "core2/1EC8070.h"
#include "core2/1ECB9F0.h"
#include "player.h"

typedef struct {
    u8 unk0; // how the color of the player is chosen
    u8 unk1; // the previous unk0
    f32 unk4[3];
} Struct_1E7B250_108;

typedef struct {
    u8 pad0[0x108];
    Struct_1E7B250_108 *unk108;
} Struct_1E7B250_2060;

s32 bs_hasControlFlags(PlayerState *, s32);
f32 player_getHeightAboveFloor(PlayerState *);
void player_getGroundVertexColors(PlayerState *, void *);
int ml_isColorEqual(s32 *, s32 *);
s32 player_getMovementMode(PlayerState *);
void _subaddiefade_getColor(Actor *, s32 *);

s32 func_800A1960() 
{
    return 0x10;
}

// The color of the player: the vertex colors of the floor triangle, interpolated at the position of the player.
void player_getFloorColor(PlayerState *self, f32 color[3]) {
    f32 position[3];
    f32 fromCorner[3];
    f32 between[3];
    f32 dot;
    f32 length;
    f32 t;
    s32 floor;
    f32 temp;
    f32 normal[3];
    f32 edge[3];
    f32 crossing[3];
    u8 vertexColors[3][4];
    s32 colors[3][3];
    s32 i;
    s32 j;
    s32 base;
    f32 vertices[3][3];
    ActorMarker *marker;
    s32 fade[3];

    color[0] = 255.0f;
    color[1] = 255.0f;
    color[2] = 255.0f;
    if (!bs_hasControlFlags(self, 4)) {
        return;
    }
    player_getCoords(self, position);
    if (position[1] - player_getGroundHeight(self) > 1000.0f) {
        return;
    }
    floor = player_getFloorProperties(self);
    if (floor & 0x200000) {
        return;
    }
    player_getFloorVertices(self, vertices);
    player_getGroundVertexColors(self, vertexColors);
    for (i = 0; i < 3; i++) {
        vertices[i][1] = 0.0f;
        for (j = 0; j < 3; j++) {
            colors[i][j] = vertexColors[i][j];
        }
    }
    if (ml_isColorEqual(colors[0], colors[1]) && ml_isColorEqual(colors[0], colors[2])) {
        ml_vec3i_to_vec3f(color, colors[0]);
    } else {
        position[1] = 0.0f;
        ml_getdiff_vec3f(fromCorner, position, vertices[0]);
        fromCorner[1] = 0.0f;
        ml_getdiff_vec3f(edge, vertices[0], vertices[1]);
        edge[1] = 0.0f;
        ml_getdiff_vec3f(normal, vertices[2], vertices[1]);
        temp = normal[0];
        normal[1] = 0.0f;
        normal[0] = -normal[2];
        normal[2] = temp;
        dot = ml_vec3f_dot_product(fromCorner, normal);
        if (dot == 0.0f) {
            dot = 0.1f;
        }
        t = -ml_vec3f_dot_product(edge, normal) / dot;
        ml_vec3f_assign_value(crossing, vertices[0][0] + fromCorner[0] * t, 0, vertices[0][2] + fromCorner[2] * t);
        ml_getdiff_vec3f(between, crossing, vertices[1]);
        length = ml_vec3f_magnitude(between);
        t = length / (ml_vec3f_magnitude(normal) + 0.01f);
        for (i = 0; i < 3; i++) {
            color[i] = colors[1][i] + (colors[2][i] - colors[1][i]) * t;
        }
        ml_getdiff_vec3f(between, crossing, vertices[0]);
        length = ml_vec3f_magnitude(fromCorner);
        t = 1.0f - length / (ml_vec3f_magnitude(between) + 0.01f);
        for (i = 0; i < 3; i++) {
            color[i] = color[i] + (colors[0][i] - color[i]) * t;
        }
    }
    t = player_getHeightAboveFloor(self) / 1000.0f;
    for (i = 0; i < 3; i++) {
        color[i] = color[i] + (255.0f - color[i]) * t;
    }
    for (i = 0; i < 3; i++) {
        if (color[i] > 255.0f) {
            color[i] = 255.0f;
        }
        if (color[i] < 0.0f) {
            color[i] = 0.0f;
        }
    }
    if (bs_hasControlFlags(self, 4)) {
        marker = player_getFloorMarker(self);
        if (marker != NULL) {
            _subaddiefade_getColor(actorList_getFromMarker(marker), fade);
            for (i = 0; i < 3; i++) {
                color[i] = ((s32) color[i] * fade[i]) >> 8;
            }
        }
    }
    if (((Struct_1E7B250_2060 *) self)->unk108->unk0 == 1) {
        base = 0x32;
    } else if (!player_getMovementMode(self)) {
        base = 0xC8;
    } else {
        base = 0xFA;
    }
    if (floor & 0x4000000) {
        color[0] = (color[0] + color[1] + color[2]) * (255.0f - base) * 0.0013071895f + base;
        color[1] = color[0];
        color[2] = color[0];
    } else {
        color[0] = color[0] * (255.0f - base) * 0.0039215684f + base;
        color[1] = color[1] * (255.0f - base) * 0.0039215684f + base;
        color[2] = color[2] * (255.0f - base) * 0.0039215684f + base;
    }
}

void player_getTint(u8 *arg0, s32 arg1)
{
  void *temp_v0;
  temp_v0 = *((void **) (((s8 *) arg0) + 0x108));
  ml_vec3i_assign_value(arg1, (s32) ((*((f32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x108)))) + 4))) + 0.5f), (s32) ((*((f32 *) (((s8 *) temp_v0) + 8))) + 0.5f), (s32) ((*((f32 *) (((s8 *) (*((void **) (((s8 *) arg0) + 0x108)))) + 0xC))) + 0.5f));
}

extern s16 D_80119260[];

void player_initTint(PlayerState *arg0) {
    s32 map = map_getCurrent();
    s32 i;

    (*(f32 **)((u8 *)arg0 + 0x108))[1] = 255.0f;
    (*(f32 **)((u8 *)arg0 + 0x108))[2] = 255.0f;
    (*(f32 **)((u8 *)arg0 + 0x108))[3] = 255.0f;
    (*(u8 **)((u8 *)arg0 + 0x108))[0] = 1;
    for (i = 0; D_80119260[i] != 0; i++) {
        if (map == D_80119260[i]) {
            (*(u8 **)((u8 *)arg0 + 0x108))[0] = 2;
            break;
        }
    }
    (*(u8 **)((u8 *)arg0 + 0x108))[1] = (*(u8 **)((u8 *)arg0 + 0x108))[0];
}

typedef struct {
    u8 unk0;
    u8 unk1;
} Struct_1E7B250_temp_v0;

void player_setTintMode(PlayerState *arg0, s32 arg1) {
    u8 temp_v1;
    Struct_1E7B250_temp_v0 *temp_v0;
    Struct_1E7B250_temp_v0 *temp_v0_2;

    if (arg1 == -1) {
        temp_v0 = (*(void **)((s8 *)(arg0) + 0x108));
        temp_v0->unk0 = (u8) temp_v0->unk1;
        return;
    }
    temp_v0_2 = (*(void **)((s8 *)(arg0) + 0x108));
    temp_v1 = temp_v0_2->unk0;
    if (arg1 != temp_v1) {
        temp_v0_2->unk1 = temp_v1;
        (*(u8 *)((s8 *)((*(void **)((s8 *)(arg0) + 0x108))) + 0)) = (u8) arg1;
    }
}

void func_800A2058(PlayerState* self)
{
}
s32 func_800965C8(PlayerState *);
void player_getFloorColor(PlayerState *, f32[3]);

void player_updateTint(PlayerState *arg0) {
    s32 i;
    f32 sp38[3];

    switch (((Struct_1E7B250_2060 *)arg0)->unk108->unk0) {
        case 0:
            ml_vec3f_assign_value(sp38, 255.0f, 255.0f, 255.0f);
            break;
        case 3:
            ml_vec3f_copy(sp38, ((Struct_1E7B250_2060 *)arg0)->unk108->unk4);
            break;
        default:
            if (func_800965C8(arg0)) {
                player_getFloorColor(arg0, sp38);
            } else {
                ml_vec3f_copy(sp38, ((Struct_1E7B250_2060 *)arg0)->unk108->unk4);
            }
            break;
    }
    for (i = 0; i < 3; i++) {
        if (sp38[i] > ((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i]) {
            ((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i] += 40.0f;
            if (((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i] > sp38[i]) {
                ((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i] = sp38[i];
            }
        } else if (sp38[i] < ((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i]) {
            ((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i] -= 40.0f;
            if (((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i] < sp38[i]) {
                ((Struct_1E7B250_2060 *)arg0)->unk108->unk4[i] = sp38[i];
            }
        }
    }
}
