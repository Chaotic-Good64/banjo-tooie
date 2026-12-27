#include "ch/blink.h"

typedef struct {
    f32 current[2];
    f32 target[2];
    f32 speed[2];
    f32 lifetime_value;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
} Actor_chblink;

void chblink_setState(Actor_chblink *actor, s32 state) {
    actor->unk28 = state;
    actor->lifetime_value = rand_fBounded(0.0f, 5.0f);
    actor->unk1C = rand_iBounded(0, 20);
}

s16 chblink_spawn(s32 arg0) {
    s16 handle = heap_allocHandle(0, sizeof(Actor_chblink));
    Actor_chblink *actor = heap_getHandlePointer(handle);
    s32 i;

    actor->unk24 = arg0;
    for (i = 0; i < 2; i++) {
        actor->current[i] = actor->target[i] = actor->speed[i] = 0.0f;
    }
    chblink_setState(actor, 2);
    return handle;
}

void chblink_setTarget(Actor_chblink *actor, s32 index, f32 target, f32 duration) {
    actor->target[index] = target;
    if (duration != 0.0f) {
        actor->speed[index] = (actor->target[index] - actor->current[index]) / duration;
    } else {
        actor->current[index] = actor->target[index];
    }
}

typedef struct {
    f32 unk0;
    u8 unk4;
    f32 unk8;
    f32 unkC;
} Struct_chblink;
f32 time_getDelta(void);
f32 mlAbsF(f32);
void chblink_setState(Actor_chblink *, s32);

void chblink_updateValues(Actor_chblink *actor, Struct_chblink *arg1, s32 arg2) {
    f32 tmp_f20;
    Struct_chblink *s0;

    tmp_f20 = time_getDelta();
    while (0.0f < tmp_f20) {
        actor->lifetime_value -= tmp_f20;
        if (0.0f < actor->lifetime_value) {
            break;
        }
        tmp_f20 = mlAbsF(actor->lifetime_value);
        s0 = &arg1[actor->unk1C];
        chblink_setTarget(actor, s0->unk4, s0->unk8, s0->unkC);
        s0++;
        if (s0->unk4 == 2) {
            s0 = arg1;
            if (!arg2) {
                chblink_setState(actor, 1);
                return;
            } else {
                actor->unk1C = 0;
            }
        } else {
            actor->unk1C++;
        }
        actor->lifetime_value = s0->unk0;
    }
}

typedef struct {
    f32 cur[2];
    f32 target[2];
    f32 speed[2];
} Struct_chblink_2;

extern Struct_chblink D_80800430_chblink[];

void chblink_update(s16 arg0) {
    Struct_chblink_2 *s = heap_getHandlePointer(arg0);
    f32 dt = time_getDelta();
    s32 i;

    chblink_updateValues((Actor_chblink *)s, D_80800430_chblink, 1);
    for (i = 0; i < 2; i++) {
        if (s->target[i] != s->cur[i]) {
            s->cur[i] += s->speed[i] * dt;
            if ((s->speed[i] > 0.0f && s->target[i] < s->cur[i]) || (s->speed[i] < 0.0f && s->cur[i] < s->target[i])) {
                s->cur[i] = s->target[i];
            }
        }
    }
}


void chblink_free(s16 arg0) {
    heap_freeHandle(arg0);
}

void *heap_getHandlePointer(s16);
f32 ml_mapNormal_f(f32, f32, f32);
void modelRender_setAppendageVisibility(s32, s32);

typedef struct {
    s32 app[2];
    s32 max;
} Struct_chblink_4;
extern Struct_chblink_4 D_80800580_chblink[];

typedef struct {
    f32 unk0;
    u8 pad4[0x20];
    s32 unk24;
} Struct_chblink_4_s;

void chblink_updateVisibility(s16 arg0) {
    Struct_chblink_4_s *s = heap_getHandlePointer(arg0);
    s32 i;
    s32 app;

    for (i = 0; i < 2; i++) {
        app = D_80800580_chblink[s->unk24].app[i];
        if (app != -1) {
            modelRender_setAppendageVisibility(app, ml_mapNormal_f(s->unk0, 1.0f, D_80800580_chblink[s->unk24].max));
        }
    }
}
