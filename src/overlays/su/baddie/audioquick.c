#include "common.h"

void sfxsource_setDistanceMode(u8, s32);
void sfxsource_setFxMix(u8, s32);
s32 actor_isAnimAt(Actor *, f32);

s32 D_808001D0_subaddieaudioquick[4] = { 0x01060001, 0x00C80BB8, 0x00070000, 0x00000000 };

void subaddieaudioquick_setListenerFilter(u8 id, s32 arg1) {
    if (arg1) {
        sfxsource_setDistanceMode(id, 1);
        sfxsource_setFxMix(id, 0x40);
    } else {
        sfxsource_setDistanceMode(id, 2);
    }
}

s32 subaddieaudioquick_newSoundSource(u8 *arg0, s32 arg1) {
    u8 sp1F = sfxsource_playSoundList(0, arg1, D_808001D0_subaddieaudioquick);

    subaddieaudioquick_setListenerFilter(sp1F, *(s32 *)(arg0 + 0x70) & 1);
    return sp1F;
}

void subaddieaudioquick_playSound(u8 *arg0, s32 arg1, s32 arg2) {
    u8 id = subaddieaudioquick_newSoundSource(arg0, arg1);

    sfxsource_playSoundList(id, arg1, arg2);
    sfxsource_play(id);
}

s32 subaddieaudioquick_playAtAnimTime(Actor *actor, s32 arg1, s32 arg2, f32 time) {
    if (actor_isAnimAt(actor, time)) {
        subaddieaudioquick_playSound((u8 *)actor, arg1, arg2);
        return 1;
    }
    return 0;
}

s32 subaddieaudioquick_playAtAnimTimes(Actor *actor, s32 arg1, s32 arg2, f32 *times) {
    while (*times != -1.0f) {
        if (actor_isAnimAt(actor, *times)) {
            subaddieaudioquick_playSound((u8 *)actor, arg1, arg2);
            return 1;
        }
        times++;
    }
    return 0;
}
