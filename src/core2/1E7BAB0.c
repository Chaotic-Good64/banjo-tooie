#include "core2/1E7BAB0.h"

typedef struct {
    f32 unk0[3];
    s32 unkC[3];
    f32 unk18;
} Struct_1E8CC00_Entry;

typedef struct {
    s8 lightCount;
    u8 unk1;
    u8 enabled;
    u8 updated;
    void *lights;
    s32 color[3];
} Struct_1E7BAB0;

#define BAB0_B4(self) (*(Struct_1E7BAB0 **)((u8 *)(self) + 0xB4))

void *ml_newLightList(s32);
void ml_freeLightList(void *);
s32 ml_collectLights(void *, f32 *, f32);
s32 ml_addLightEntry(void *, f32 *, s32 *, f32);
void ml_getLightEntries(void *, Struct_1E8CC00_Entry **, Struct_1E8CC00_Entry **);
void *ml_defragLightList(void *);
void light_getDirectionalLight(s32 *, f32 *);
void player_getTint(PlayerState *, s32 *);
f32 player_getBoundingSphere(PlayerState *, f32 *);
void player_getCoords(PlayerState *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3i_copy(s32 *, s32 *);
void modelRender_setEnvColorAndAlpha(s32, s32, s32, s32);
void modelRender_setLighting(s32, s32, void *, s32);

s32 player_getSize() 
{
    return 0x14;
}

typedef struct {
    s16 map;
    u8 unk2;
    u8 unk3;
} Struct_80119270;

extern Struct_80119270 D_80119270[];
s32 light_getActiveCount(void);

void player_initMapLights(PlayerState *self) {
    s32 map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; D_80119270[i].map != -1; i++) {
        if (map == D_80119270[i].map) {
            break;
        }
    }
    BAB0_B4(self)->lightCount = D_80119270[i].unk2;
    BAB0_B4(self)->unk1 = D_80119270[i].unk3;
    if (D_80119270[i].map == -1 && light_getActiveCount() > 0) {
        BAB0_B4(self)->lightCount = 2;
        BAB0_B4(self)->unk1 = 0;
    }
    if (BAB0_B4(self)->lightCount >= 3) {
        BAB0_B4(self)->lightCount = 2;
    }
    player_setLightsEnabled(self, BAB0_B4(self)->lightCount);
}

void player_disableLights(PlayerState* arg0)
{
    player_setLightsEnabled(arg0,0);
}

void player_scaleColor(s32 *arg0, s32 *arg1) {
    s32 i;

    for (i = 0; i < 3; i++) {
        arg0[i] = arg0[i] * arg1[i] / 256;
    }
}


void player_setAmbientColor(PlayerState *self, s32 *arg1) {
    s32 color[3];

    light_getAmbientColor(color);
    player_scaleColor(color, arg1);
    ml_vec3i_copy_dupe_2(BAB0_B4(self)->lights, color);
}

void player_updateLights(PlayerState *self) {
    f32 coords[3];
    f32 center[3];
    f32 radius;
    s32 count;
    s32 tint[3];
    Struct_1E8CC00_Entry *start;
    Struct_1E8CC00_Entry *end;
    f32 position[3];
    s32 color[3];
    s32 i;
    s32 target[3];

    player_getTint(self, tint);
    player_setAmbientColor(self, tint);
    radius = player_getBoundingSphere(self, center);
    player_getCoords(self, coords);
    ml_vec3f_add(center, coords);
    count = ml_collectLights(BAB0_B4(self)->lights, center, radius);
    ml_getLightEntries(BAB0_B4(self)->lights, &start, &end);
    if (count < BAB0_B4(self)->lightCount && BAB0_B4(self)->unk1) {
        light_getDirectionalLight(color, position);
        player_scaleColor(color, tint);
        count += ml_addLightEntry(BAB0_B4(self)->lights, position, color, count ? start->unk18 : 500.0f);
    }
    if (count) {
        ml_vec3i_copy(target, start->unkC);
        ml_vec3i_copy(start->unkC, BAB0_B4(self)->color);
        for (i = 0; i < 3; i++) {
            if (start->unkC[i] < target[i]) {
                start->unkC[i] += 40;
                if (target[i] < start->unkC[i]) {
                    start->unkC[i] = target[i];
                }
            } else if (target[i] < start->unkC[i]) {
                start->unkC[i] -= 40;
                if (start->unkC[i] < target[i]) {
                    start->unkC[i] = target[i];
                }
            }
        }
        ml_vec3i_copy(BAB0_B4(self)->color, start->unkC);
    }
}

void player_resetLightUpdate(PlayerState *self) {
    BAB0_B4(self)->updated = 0;
}

void player_applyLighting(PlayerState *self, s32 alpha) {
    s32 color[3];

    if (!player_isLightingEnabled(self)) {
        player_getTint(self, color);
        modelRender_setEnvColorAndAlpha(color[0], color[1], color[2], alpha);
    } else {
        if (!BAB0_B4(self)->updated) {
            player_updateLights(self);
            BAB0_B4(self)->updated = TRUE;
        }
        modelRender_setLighting(1, 0, BAB0_B4(self)->lights, alpha);
    }
}

s32 player_isLightingEnabled(PlayerState *self) {
    return BAB0_B4(self)->enabled;
}

void player_setLightsEnabled(PlayerState *self, s32 enabled) {
    if (enabled) {
        BAB0_B4(self)->enabled = TRUE;
    } else {
        BAB0_B4(self)->enabled = FALSE;
    }
    if (BAB0_B4(self)->enabled) {
        if (BAB0_B4(self)->lights == NULL) {
            BAB0_B4(self)->lights = ml_newLightList(BAB0_B4(self)->lightCount);
        }
    } else if (BAB0_B4(self)->lights != NULL) {
        ml_freeLightList(BAB0_B4(self)->lights);
        BAB0_B4(self)->lights = NULL;
    }
}

void player_defragLights(PlayerState *self) {
    if (BAB0_B4(self)->lights != NULL) {
        BAB0_B4(self)->lights = ml_defragLightList(BAB0_B4(self)->lights);
    }
}
