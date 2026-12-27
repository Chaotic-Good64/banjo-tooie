#include "common.h"

typedef struct {
    u8 pad0[0x5F];
    u8 unk5F;
} Struct_baddie_audioloop_arg0;

u8 sfxsource_playSoundList(u8, f32 *, s16 *);
void sfxsource_play(u8);
void _subaddieaudioquick_setListenerFilter(u8, s32);
void sfxsource_setPitch(u8, f32);
void sfxsource_setVolume(u8, s32);
s32 sfxsource_freeSfxsourceByIndex(u8);
void camera_getTargetPosition(f32 *);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
s32 timer_countDownRepeating(f32 *, f32);

u8 subaddieaudioloop_freeSource(u8 id);
u8 subaddieaudioloop_setActive(u8 id, f32 *position, s32 active, s16 *sfx, s32 arg4);

s16 D_808003C0_subaddieaudioloop[6] = { 0x0206, 0x0001, 0x00C8, 0x0BB8, 0x0007, 0x0000 };

s16 D_808003CC_subaddieaudioloop[11] = {
    0x0306, 0x0007, 0x0013, 0x0560, 0x0001, 0x03E8, 0x0FA0, 0x0016,
    0x61A8, 0x0011, 0x0000,
};

void subaddieaudioloop_setPitch(Actor *actor, f32 volume) {
    u8 id = actor->unk5F;

    if (id != 0) {
        sfxsource_setPitch(id, volume);
    }
}

void subaddieaudioloop_setVolume(Actor *actor, s32 arg1) {
    u8 id = actor->unk5F;

    if (id != 0) {
        sfxsource_setVolume(id, arg1);
    }
}

void subaddieaudioloop_freeActorSource(Struct_baddie_audioloop_arg0 *arg0) {
    arg0->unk5F = subaddieaudioloop_freeSource(arg0->unk5F);
}

u8 subaddieaudioloop_freeSource(u8 id) {
    if (id != 0) {
        sfxsource_freeSfxsourceByIndex(id);
        id = 0;
    }
    return id;
}

s32 subaddieaudioloop_update(Actor *actor, f32 *arg1, s32 arg2, s16 *arg3) {
    actor->unk5F = subaddieaudioloop_setActive(actor->unk5F, arg1, arg2, arg3, actor->unk70_0);
    return actor->unk5F != 0;
}

void subaddieaudioloop_updateNear(Actor *this, f32 *arg1, s32 arg2, s32 arg3, u32 *arg4) {
    f32 v[3];

    if (arg2) {
        camera_getTargetPosition(v);
        if (arg3 == -1) {
            arg3 = 3000;
        }
        if ((f32)(arg3 * arg3) < ml_vec3f_distance_sq(v, arg1)) {
            arg2 = 0;
        }
    }
    subaddieaudioloop_update(this, arg1, arg2, arg4);
}

void subaddieaudioloop_setActiveInRange(u8 arg0, f32 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    f32 v[3];

    if (arg2) {
        camera_getTargetPosition(v);
        if (arg3 == -1) {
            arg3 = 3000;
        }
        if ((f32)(arg3 * arg3) < ml_vec3f_distance_sq(v, arg1)) {
            arg2 = 0;
        }
    }
    subaddieaudioloop_setActive(arg0, arg1, arg2, arg4, arg5);
}

u8 subaddieaudioloop_setActive(u8 id, f32 *position, s32 active, s16 *sfx, s32 arg4) {
    if (active) {
        if (!id) {
            id = sfxsource_playSoundList(id, position, D_808003C0_subaddieaudioloop);
            sfxsource_playSoundList(id, position, sfx);
        }
        if (id) {
            _subaddieaudioquick_setListenerFilter(id, arg4);
            sfxsource_playSoundList(id, position, NULL);
            sfxsource_play(id);
        }
    } else if (id) {
        sfxsource_freeSfxsourceByIndex(id);
        id = 0;
    }
    return id;
}

f32 subaddieaudioloop_updateRepeating(Actor *actor, s32 arg1, s32 active, f32 timer) {
    if (active) {
        if (actor->unk5F == 0) {
            actor->unk5F = sfxsource_playSoundList(0, actor->position, D_808003CC_subaddieaudioloop);
            timer = 0.7f;
        } else if (timer_countDownRepeating(&timer, 0.7f)) {
            if (actor->unk5F) {
                sfxsource_play(actor->unk5F);
            }
        }
    } else if (actor->unk5F) {
        sfxsource_freeSfxsourceByIndex(actor->unk5F);
        actor->unk5F = 0;
    }
    return timer;
}
