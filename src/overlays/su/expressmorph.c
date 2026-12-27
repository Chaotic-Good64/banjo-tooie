#include "common.h"

typedef struct {
    s16 id;
    f32 unk4[4];
    f32 unk14[4];
} Struct_suexpressmorph_pose;
typedef struct {
    Struct_suexpressmorph_pose *poses;
    s16 id;
    u8 poseCount;
    u8 targetCount;
    u8 flags;
} Struct_suexpressmorph_expression;
typedef struct {
    s16 id;
    s16 index;
    u8 unk4;
    u8 pose;
    u8 unk6;
    f32 unk8[1];
} Struct_suexpressmorph;
typedef struct {
    u8 pad0[0x17];
    u8 pad17_1 : 7;
    u8 unk17_0 : 1;
} Struct_suexpressmorph_vtx;

s32 func_80103AA0(ActorMarker *);
void *actor_getModelVtxList(Actor *, s32);
f32 time_getDelta(void);
s16 ncbaspline_getTextSoundId(void);
u8 ncbaspline_getActiveIndex(void);
u8 ncbaspline_hasTextSoundEvent(void);
void *modelbin_getVtxList(s32);
void *modelbin_getMorphList(s32);
void _dbmorph_applyTargets(void *, void *, void *, s32, void *);
s32 animMtxList_getFromId(s16);
void _dbmorph_transformVertices(void *, void *, void *, s32, s32);

s32 suexpressmorph_findExpression(s32 id);
void suexpressmorph_updateTargets(f32 *targets, Struct_suexpressmorph *morph);
void suexpressmorph_setPoseTargets(f32 *targets, Struct_suexpressmorph *morph);

Struct_suexpressmorph_pose D_808007E0_suexpressmorph[12] = {
    { 0, { -1.0f, -1.0f, -1.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.15f, 0.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 2, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 3, { 1.0f, 0.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 4, { -1.0f, -1.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 5, { -1.0f, -1.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 12, { -1.0f, -1.0f, 1.0f, -1.0f }, { 0.0f, 0.0f, 0.25f, 0.0f } },
    { 13, { -1.0f, -1.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.25f, 0.0f } },
    { 0, { 0.0f, 0.0f, 0.0f, 0.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 14, { 1.0f, 0.0f, 0.0f, 0.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 15, { 0.0f, 1.0f, 0.0f, 0.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
    { 16, { 1.0f, 0.5f, 0.0f, 0.0f }, { 0.35f, 0.35f, 0.0f, 0.0f } },
};

Struct_suexpressmorph_pose D_80800990_suexpressmorph[4] = {
    { 0, { -1.0f, -1.0f, -1.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, -1.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.35f, 0.35f } },
    { 2, { 0.5f, -1.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.35f, 0.35f } },
    { 3, { 1.0f, -1.0f, -1.0f, -1.0f }, { 0.35f, 0.35f, 0.35f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800A20_suexpressmorph[5] = {
    { 0, { 0.0f, 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, 0.0f, 0.0f, -1.0f }, { 0.35f, 0.35f, 0.35f, 0.35f } },
    { 2, { 1.0f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 3, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 4, { 0.0f, 0.0f, 1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800AD4_suexpressmorph[7] = {
    { 0, { 0.0f, 0.0f, -1.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, 0.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.35f, 0.35f } },
    { 2, { 1.0f, 0.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.35f, 0.35f } },
    { 3, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.35f, 0.35f } },
    { 4, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.35f, 0.35f } },
    { 5, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.35f, 0.35f } },
    { 6, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.35f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800BD0_suexpressmorph[5] = {
    { 0, { 0.0f, 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, 0.0f, 1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 2, { 1.0f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 3, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 4, { 1.0f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800C84_suexpressmorph[5] = {
    { 0, { 1.0f, 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 1.0f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 2, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 3, { 0.0f, 0.0f, 1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 4, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800D38_suexpressmorph[5] = {
    { 0, { 0.2f, 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.2f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 2, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 3, { 0.0f, 1.0f, 0.5f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 4, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800DEC_suexpressmorph[6] = {
    { 0, { 0.2f, 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.2f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 2, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 3, { 0.0f, 0.0f, 1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 4, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 5, { 0.0f, 0.0f, 1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800EC4_suexpressmorph[5] = {
    { 0, { 0.8f, 0.0f, -1.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.8f, 0.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 2, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 3, { 0.0f, 0.8f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 4, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_80800F78_suexpressmorph[5] = {
    { 0, { 0.3f, 0.0f, -1.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.8f, 0.0f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 2, { 0.0f, 0.9f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 3, { 0.0f, 0.9f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 4, { 0.0f, 0.8f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_8080102C_suexpressmorph[5] = {
    { 0, { 0.0f, 0.0f, 0.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, 0.0f, 0.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 2, { 0.0f, 0.8f, 0.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 3, { 0.8f, 0.0f, 0.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 4, { 0.0f, 0.0f, 0.9f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_808010E0_suexpressmorph[5] = {
    { 0, { 0.0f, 0.0f, -1.0f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, 0.0f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 2, { 0.1f, 1.0f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 3, { 0.0f, 1.0f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 4, { 1.0f, 0.0f, -1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_80801194_suexpressmorph[6] = {
    { 0, { 0.0f, 0.0f, 0.5f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, 0.0f, 1.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 2, { 0.5f, 0.0f, 0.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 3, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 4, { 0.5f, 0.0f, 0.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
    { 5, { 0.5f, 0.5f, 0.0f, -1.0f }, { 0.1f, 0.1f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_pose D_8080126C_suexpressmorph[5] = {
    { 0, { 0.0f, 0.0f, 0.5f, -1.0f }, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1, { 0.0f, 0.0f, 1.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 2, { 1.0f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 3, { 0.0f, 1.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
    { 4, { 1.0f, 0.0f, 0.0f, -1.0f }, { 0.15f, 0.15f, 0.15f, 0.35f } },
};

Struct_suexpressmorph_expression D_80801320_suexpressmorph[17] = {
    { D_80800990_suexpressmorph, 42, 4, 1, 0 },
    { D_808007E0_suexpressmorph, 54, 8, 3, 0 },
    { D_80800AD4_suexpressmorph, 121, 7, 2, 0 },
    { D_80800D38_suexpressmorph, 122, 5, 3, 0 },
    { D_80800BD0_suexpressmorph, 124, 5, 3, 0 },
    { D_80800C84_suexpressmorph, 125, 5, 3, 1 },
    { D_80800EC4_suexpressmorph, 126, 5, 2, 0 },
    { D_80800A20_suexpressmorph, 127, 5, 3, 0 },
    { D_80800F78_suexpressmorph, 128, 5, 2, 1 },
    { D_80800DEC_suexpressmorph, 123, 6, 3, 0 },
    { D_80800A20_suexpressmorph, 171, 5, 3, 0 },
    { D_80800F78_suexpressmorph, 34, 5, 2, 0 },
    { D_80800F78_suexpressmorph, 77, 5, 2, 1 },
    { D_8080102C_suexpressmorph, 174, 5, 3, 0 },
    { D_808010E0_suexpressmorph, 64, 5, 3, 1 },
    { D_80801194_suexpressmorph, 111, 6, 3, 0 },
    { D_8080126C_suexpressmorph, 175, 5, 3, 0 },
};

s32 suexpressmorph_findExpression(s32 id) {
    s32 i;

    for (i = 0; i < 17; i++) {
        if (id == D_80801320_suexpressmorph[i].id) {
            return i;
        }
    }
    return -1;
}

s32 suexpressmorph_getDataSize(s16 id) {
    s32 index;
    s32 size;

    index = suexpressmorph_findExpression(id);
    if (index == -1) {
        return 0;
    }
    size = D_80801320_suexpressmorph[index].targetCount * 4 + 8;
    size += D_80801320_suexpressmorph[index].targetCount * 4;
    return size;
}

void suexpressmorph_updateTargets(f32 *targets, Struct_suexpressmorph *morph) {
    f32 *value = morph->unk8;
    f32 *timer = D_80801320_suexpressmorph[morph->index].targetCount + morph->unk8;
    s32 i;

    for (i = 0; i < D_80801320_suexpressmorph[morph->index].targetCount; i++) {
        if (*timer <= 0) {
            targets[i] = D_80801320_suexpressmorph[morph->index].poses[morph->pose].unk4[i];
        } else {
            *timer -= time_getDelta();
        }
        if (targets[i] < value[i]) {
            value[i] += (targets[i] - value[i]) * 0.2f;
            if (value[i] < 0.0f) {
                value[i] = 0.0f;
            }
        } else if (targets[i] > value[i]) {
            value[i] += (targets[i] - value[i]) * 0.2f;
            if (value[i] > 1.0f) {
                value[i] = 1.0f;
            }
        }
        timer++;
    }
}

void suexpressmorph_setPoseTargets(f32 *targets, Struct_suexpressmorph *morph) {
    s32 pad;
    f32 *timer = D_80801320_suexpressmorph[morph->index].targetCount + morph->unk8;
    s32 pad2;
    s32 id;
    s32 i;
    s32 pose = -1;

    if (ncbaspline_getTextSoundId() == morph->id) {
        id = ncbaspline_getActiveIndex() + 1;
        for (i = 0; i < D_80801320_suexpressmorph[morph->index].poseCount; i++) {
            if (id == D_80801320_suexpressmorph[morph->index].poses[i].id) {
                pose = i;
            }
        }
        i = 0;
        if (ncbaspline_hasTextSoundEvent()) {
            for (i = 0; i < D_80801320_suexpressmorph[morph->index].targetCount; i++) {
                if (D_80801320_suexpressmorph[morph->index].poses[pose].unk4[i] != -1.0f && *timer < D_80801320_suexpressmorph[morph->index].poses[pose].unk14[i]) {
                    *timer = D_80801320_suexpressmorph[morph->index].poses[pose].unk14[i];
                    targets[i] = D_80801320_suexpressmorph[morph->index].poses[pose].unk4[i];
                }
                timer++;
            }
        } else {
            for (i = 0; i < D_80801320_suexpressmorph[morph->index].targetCount; i++) {
                if (D_80801320_suexpressmorph[morph->index].poses[pose].unk4[i] != -1.0f) {
                    targets[i] = D_80801320_suexpressmorph[morph->index].poses[pose].unk4[i];
                }
            }
        }
    }
}

void suexpressmorph_update(Struct_suexpressmorph *morph) {
    f32 targets[4];
    s32 i;

    for (i = 0; i < D_80801320_suexpressmorph[morph->index].targetCount; i++) {
        targets[i] = D_80801320_suexpressmorph[morph->index].poses[morph->pose].unk4[i];
    }
    suexpressmorph_setPoseTargets(targets, morph);
    suexpressmorph_updateTargets(targets, morph);
}

void suexpressmorph_applyMorph(Struct_suexpressmorph *morph, Actor *actor) {
    s32 pad;
    s32 model;
    void *vertices;
    Struct_suexpressmorph_vtx *dst;
    void *morphData;

    model = func_80103AA0(actor->marker);
    if (model != 0) {
        dst = actor_getModelVtxList(actor, model);
        if (dst != NULL) {
            vertices = modelbin_getVtxList(model);
            morphData = modelbin_getMorphList(model);
            _dbmorph_applyTargets(morphData, dst, vertices, morph->unk6, morph->unk8);
            if (D_80801320_suexpressmorph[morph->index].flags & 1) {
                dst->unk17_0 = TRUE;
                _dbmorph_transformVertices(morphData, dst, vertices, morph->unk6, animMtxList_getFromId(actor->marker->unk10));
            }
        }
    }
}

void suexpressmorph_setId(Struct_suexpressmorph *morph, s16 id) {
    morph->id = id;
    morph->index = suexpressmorph_findExpression(morph->id);
}

void suexpressmorph_entrypoint_4(Struct_suexpressmorph *morph, s32 arg1) {
    morph->unk6 = arg1;
}

void suexpressmorph_init(Struct_suexpressmorph *morph, s16 id) {
    f32 *value;
    f32 *timer;
    s32 i;

    suexpressmorph_setId(morph, id);
    morph->pose = 0;
    morph->unk6 = 1;
    value = morph->unk8;
    timer = D_80801320_suexpressmorph[morph->index].targetCount + morph->unk8;
    for (i = 0; i < D_80801320_suexpressmorph[morph->index].targetCount; i++) {
        *value++ = 0.0f;
        *timer++ = 0.0f;
    }
}
