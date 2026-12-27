#include "common.h"
#include "transformations.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
} Struct_idbounce_80135480;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    f32 unk4[3];
    u8 pad10[0xC];
    f32 unk1C;
    f32 unk20;
    f32 *unk24;
    f32 *unk28;
    f32 *unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    f32 unk54[3];
} Struct_idbounce_C10;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
} Struct_idbounce_80800E50;

extern Struct_idbounce_80135480 D_80135480;

ActorMarker *actor_getCurrentMeshOwnerMarker(void);
TransformationId activePlayer_getTransformation();
s32 character_isStable(s32);
s32 character_getFloorProperties(s32);
s16 glidmake_getMeshVertexCount(s32 *arg0, s32 arg1);
void *heap_alloc(s32);
Actor *actorList_getFromMarker(ActorMarker *);
void ml_vec3f_copy(f32 *, f32 *);
s32 map_getCurrent(void);
f32 sqrtf(f32);
f32 time_getDelta(void);
void character_getCoords(s32, f32[3]);
u32 character_getActiveIndex(void);
void ml_vec3f_subtract(f32 dst[3], f32 src[3]);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void character_get_velocity_vec3f(s32, f32*);
void character_set_vertical_velocity(s32, f32);
void _glid_applyRangeCallbacks(s32, s32, void *, Struct_idbounce_C10 *);
void _glid_applyPairedVertexRanges(s32, s32, void *, Struct_idbounce_C10 *);
void _idbounce_updateSpringVertices();
void _idbounce_updateClampedVertices();
void _idbounce_updateLinkedVertices();

f32 idbounce_getGravityScale(void);
Struct_idbounce_80800E50 *idbounce_findSettings(s32 arg0);
s32 idbounce_isBounceSurface(void);

Struct_idbounce_80800E50 D_80800E50_idbounce[15] = {
    { 1, 1000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 200.0f, 1.5f },
    { 10, 1000.0f, 200.0f, 300.0f, 100.0f, 3.0f, 200.0f, 2.0f },
    { 11, 2000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 400.0f, 2.3f },
    { 15, 500.0f, 150.0f, 200.0f, 100.0f, 3.0f, 200.0f, 2.0f },
    { 16, 1000.0f, 400.0f, 600.0f, 100.0f, 3.0f, 200.0f, 2.0f },
    { 21, 1000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 200.0f, 1.5f },
    { 30, 1000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 200.0f, 1.5f },
    { 36, 1000.0f, 150.0f, 200.0f, 500.0f, 5.0f, 200.0f, 1.5f },
    { 37, 1000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 200.0f, 1.5f },
    { 38, 1000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 200.0f, 1.5f },
    { 39, 1000.0f, 200.0f, 300.0f, 80.0f, 3.0f, 100.0f, 2.5f },
    { 40, 1000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 200.0f, 1.5f },
    { 50, 500.0f, 150.0f, 300.0f, 100.0f, 3.0f, 200.0f, 1.5f },
    { 51, 1000.0f, 150.0f, 300.0f, 200.0f, 5.0f, 100.0f, 1.5f },
    { -1, 2000.0f, 150.0f, 300.0f, 100.0f, 3.0f, 400.0f, 2.5f },
};

f32 idbounce_getGravityScale(void) {
    switch (activePlayer_getTransformation()) {
        case 0x11:
            return 0.1f;
        case 0xA:
            return 0.7f;
        case 0xB:
            return 0.4f;
        default:
            return 1.0f;
    }
}

void idbounce_updateSpringVertices(Vtx *arg0, Vtx *src, Vtx *dst, s32 count, Struct_idbounce_C10 *arg4) {
    Vtx *end = &dst[count];
    f32 x = arg4->unk4[0];
    f32 z = arg4->unk4[2];
    f32 push = arg4->unk20;
    f32 spring = arg4->unk40;
    f32 damping = arg4->unk44;
    f32 delta = arg4->unk1C;
    f32 distance;
    f32 force;
    f32 dx;
    f32 dz;
    f32 velocity;

    for (; dst < end; dst++, src++) {
        force = 0.0f;
        if (D_80135480.unk1) {
            dx = dst->v.ob[0] - x;
            dz = dst->v.ob[2] - z;
            distance = sqrtf(dx * dx + dz * dz);
            if (distance < arg4->unk34) {
                force -= push;
            } else if (distance < arg4->unk38) {
                force -= push * (1.0f - (distance - arg4->unk34) * arg4->unk3C);
            }
        }
        force += (src->v.ob[1] - dst->v.ob[1]) * spring - *arg4->unk28 * damping;
        *arg4->unk28 += force * delta;
        dst->v.ob[1] += *arg4->unk28 * delta;
        if (D_80135480.unk1 && !D_80135480.unk2 && distance < arg4->unk34) {
            velocity = *arg4->unk28;
            if ((velocity < 0.0f && velocity < 0.0f) || velocity < 0.0f) {
            }
            force = velocity;
            if (!D_80135480.unk2) {
                if (force > 2000.0f) {
                    force = 2000.0f;
                }
                character_set_vertical_velocity(character_getActiveIndex(), force);
                D_80135480.unk2 = 1;
            }
        }
        arg4->unk28++;
    }
}

void idbounce_updateClampedVertices(Vtx *arg0, Vtx *src, Vtx *dst, s32 count, Struct_idbounce_C10 *arg4) {
    Vtx *end = &dst[count];
    f32 x = arg4->unk4[0];
    f32 z = arg4->unk4[2];
    f32 push = arg4->unk20;
    f32 spring = arg4->unk40;
    f32 damping = arg4->unk44;
    f32 delta = arg4->unk1C;
    f32 distance;
    f32 force;
    f32 dx;
    f32 dz;
    f32 velocity;

    for (; dst < end; src++, dst++, arg4->unk28++) {
        force = 0.0f;
        if (D_80135480.unk1) {
            dx = dst->v.ob[0] - x;
            dz = dst->v.ob[2] - z;
            distance = sqrtf(dx * dx + dz * dz);
            if (distance < arg4->unk34) {
                force -= push;
            } else if (distance < arg4->unk38) {
                force -= push * (1.0f - (distance - arg4->unk34) * arg4->unk3C);
            }
        }
        force += (src->v.ob[1] - dst->v.ob[1]) * spring - *arg4->unk28 * damping;
        *arg4->unk28 += force * delta;
        dst->v.ob[1] += *arg4->unk28 * delta;
        if (D_80135480.unk1 && !D_80135480.unk2 && distance < arg4->unk34) {
            velocity = *arg4->unk28;
            if ((velocity < 0.0f && velocity < 0.0f) || velocity < 0.0f) {
            }
            force = velocity / arg4->unk50;
            if (!D_80135480.unk2) {
                if (force > 2000.0f) {
                    force = 2000.0f;
                }
                character_set_vertical_velocity(character_getActiveIndex(), force);
                D_80135480.unk2 = 1;
            }
        }
        if (dst->v.ob[1] < 0) {
            dst->v.ob[1] = 0;
        }
    }
}

void idbounce_updateLinkedVertices(Vtx *src, Vtx *dst, Vtx *prev, s32 count, Struct_idbounce_C10 *arg4) {
    Vtx *end;
    f32 x = arg4->unk4[0];
    f32 z = arg4->unk4[2];
    f32 push = arg4->unk20;
    f32 spring = arg4->unk40;
    f32 damping = arg4->unk44;
    f32 delta = arg4->unk1C;
    f32 distance;
    f32 force;
    f32 dx;
    f32 dz;
    s32 clampToZero = arg4->unk0 == 2;

    end = &dst[count];
    for (; dst < end; src++, dst++, prev++) {
        distance = arg4->unk38;
        force = 0.0f;
        if (D_80135480.unk1) {
            dx = prev->v.ob[0] - x;
            dz = prev->v.ob[2] - z;
            distance = sqrtf(dx * dx + dz * dz);
            if (distance < arg4->unk34) {
                force -= push;
            } else if (distance < arg4->unk38) {
                force -= push * (1.0f - (distance - arg4->unk34) * arg4->unk3C);
            }
        }
        force += (src->v.ob[1] - prev->v.ob[1]) * spring - *arg4->unk28 * damping;
        *arg4->unk28 += force * delta;
        dst->v.ob[1] = *arg4->unk28 * delta + prev->v.ob[1];
        if (D_80135480.unk1 && !D_80135480.unk2 && distance < arg4->unk34) {
            if (*arg4->unk28 < 0.0f) {
                force = *arg4->unk28 / arg4->unk50;
            } else if (*arg4->unk28 < 10.0f * arg4->unk50) {
                force = -1.0f;
            } else if (*arg4->unk28 > arg4->unk48) {
                force = *arg4->unk28 * arg4->unk4C;
            } else {
                force = *arg4->unk28 / arg4->unk50;
            }
            if (!D_80135480.unk2) {
                if (force > 2000.0f) {
                    force = 2000.0f;
                }
                character_set_vertical_velocity(character_getActiveIndex(), force);
                D_80135480.unk2 = 1;
            }
        }
        if (clampToZero && dst->v.ob[1] < 0) {
            dst->v.ob[1] = 0;
        }
        arg4->unk28++;
    }
}

Struct_idbounce_80800E50 *idbounce_findSettings(s32 arg0) {
    Struct_idbounce_80800E50 *ptr;

    for (ptr = D_80800E50_idbounce; ptr->unk0 != -1; ptr++) {
        if (arg0 == ptr->unk0) {
            break;
        }
    }
    return ptr;
}

s32 idbounce_isBounceSurface(void) {
    s32 character = character_getActiveIndex();

    if (!character_isStable(character)) {
        return FALSE;
    }
    if (!(character_getFloorProperties(character) & 0x8000)) {
        return FALSE;
    }
    return TRUE;
}

void idbounce_free(u8 *arg0) {
    heap_free(*(void **)(arg0 + 0x24));
    D_80135480.unk3--;
}

void idbounce_init(Struct_idbounce_C10 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Struct_idbounce_80800E50 *settings;
    s32 count;
    Actor *actor;

    settings = idbounce_findSettings(arg1);
    count = _glidmake_getMeshVertexCount(arg2, arg3);
    arg0->unk24 = heap_alloc(count * sizeof(f32));
    arg0->unk2C = arg0->unk24 + count;
    for (arg0->unk28 = arg0->unk24; arg0->unk28 < arg0->unk2C; arg0->unk28++) {
        *arg0->unk28 = 0.0f;
    }
    arg0->unk20 = 0.0f;
    arg0->unk30 = -settings->unk4 / -2700.0f;
    arg0->unk34 = settings->unk8;
    arg0->unk38 = settings->unkC;
    arg0->unk40 = settings->unk10;
    arg0->unk44 = settings->unk14;
    arg0->unk48 = settings->unk18;
    arg0->unk4C = settings->unk1C;
    if (arg4 == 4) {
        actor = actorList_getFromMarker(actor_getCurrentMeshOwnerMarker());
        arg0->unk50 = 1.0f / actor->scale;
        ml_vec3f_copy(arg0->unk54, actor->position);
        switch (actor->unk6C_9) {
            case 0x34C:
                arg0->unk0 = 2;
                break;
            case 0x47E:
            case 0x4C4:
            case 0x4C5:
            case 0x4C6:
            case 0x4C7:
            case 0x50B:
            case 0x50C:
            case 0x531:
                arg0->unk0 = 3;
                break;
            default:
                arg0->unk0 = 1;
                break;
        }
    } else {
        arg0->unk54[0] = arg0->unk54[1] = arg0->unk54[2] = 0.0f;
        switch (map_getCurrent()) {
            default:
                arg0->unk50 = 0.0f;
                arg0->unk0 = 0;
                break;
            case 0xE2:
            case 0xE4:
            case 0xE5:
            case 0xF8:
            case 0x138:
                arg0->unk50 = 1.0f;
                arg0->unk0 = 3;
                break;
        }
    }
    if (arg0->unk50 != 0) {
        arg0->unk30 *= arg0->unk50;
        arg0->unk34 *= arg0->unk50;
        arg0->unk38 *= arg0->unk50;
        arg0->unk40 *= arg0->unk50;
        arg0->unk44 *= arg0->unk50;
        arg0->unk48 *= arg0->unk50;
        arg0->unk4C /= arg0->unk50;
    }
    arg0->unk3C = 1.0f / (settings->unkC - settings->unk8);
    D_80135480.unk3++;
}

void idbounce_apply(Struct_idbounce_C10 *arg0, s32 arg1, s32 arg2) {
    f32 velocity[3];

    arg0->unk1C = time_getDelta();
    character_getCoords(character_getActiveIndex(), arg0->unk4);
    ml_vec3f_subtract(arg0->unk4, arg0->unk54);
    if (arg0->unk50 != 0.0f) {
        ml_vec3f_apply_scale(arg0->unk4, arg0->unk50);
    }
    arg0->unk20 = idbounce_getGravityScale() * -arg0->unk30 * -2700.0f;
    if (D_80135480.unk0) {
        character_get_velocity_vec3f(character_getActiveIndex(), velocity);
        arg0->unk20 -= arg0->unk30 * idbounce_getGravityScale() * velocity[1] / arg0->unk1C;
    }
    arg0->unk28 = arg0->unk24;
    switch (arg0->unk0) {
        case 0:
            _glid_applyRangeCallbacks(arg1, arg2, _idbounce_updateSpringVertices, arg0);
            break;
        case 1:
            _glid_applyRangeCallbacks(arg1, arg2, _idbounce_updateClampedVertices, arg0);
            break;
        case 2:
        case 3:
            _glid_applyPairedVertexRanges(arg1, arg2, _idbounce_updateLinkedVertices, arg0);
            break;
    }
}

void idbounce_updateContact(void) {
    s32 temp = idbounce_isBounceSurface();

    D_80135480.unk2 = 0;
    D_80135480.unk0 = !D_80135480.unk1 && temp;
    D_80135480.unk1 = temp;
}

void idbounce_setBounceVelocity(void) {
    if (D_80135480.unk1 != 0 && D_80135480.unk2 == 0) {
        character_set_vertical_velocity(character_getActiveIndex(), -1.0f);
    }
}
