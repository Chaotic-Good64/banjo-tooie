#include "su/baddiefade.h"
#include "common.h"

typedef struct {
    u8 pad0[0x79];
    u8 unk79;
    u8 pad7A[0x21];
    s8 unk9B;
} Struct_baddie_fade_arg0;

typedef struct {
    u8 pad0[0x79];
    u8 unk79_7 : 6;
    u8 unk79_1 : 2;
} Struct_fade5;

f32 time_getDelta(void);
s32 actor_setStorageState(Actor *, s32);
void actor_mark_delete(Actor *);

void subaddiefade_convertToGrayscale(s32 *dst, s32 *src);

u8 subaddiefade_getAlpha(u8 *arg0) {
    return *(u8 *)(arg0 + 0x9B);
}

void subaddiefade_setAlpha(u8 *actor, s32 alpha) {
    actor[0x9B] = alpha;
    actor[0x79] &= ~3;
}

void subaddiefade_startFadeIn(Struct_baddie_fade_arg0 *arg0) {
    arg0->unk9B = 0;
    arg0->unk79 = (u8) ((arg0->unk79 & 0xFFFC) | 1);
}

void subaddiefade_startFadeOut(Struct_baddie_fade_arg0 *arg0) {
    arg0->unk79 = (u8) ((arg0->unk79 & 0xFFFC) | 2);
}

void subaddiefade_setFadeInMode(Struct_baddie_fade_arg0 *arg0) {
    arg0->unk79 = (u8) ((arg0->unk79 & 0xFFFC) | 1);
}

void subaddiefade_startFadeOutAndHold(Struct_fade5 *arg0) {
    arg0->unk79_1 = 3;
}

void subaddiefade_addAlpha(Actor *actor, s32 arg1) {
    s32 alpha = actor->alpha + arg1;

    actor->alpha = (alpha > 0xFF ? 0xFF : alpha) < 0 ? 0 : (alpha > 0xFF ? 0xFF : alpha);
}

void subaddiefade_updateAlpha(Actor *actor) {
    s32 alpha;

    if (actor->unk74_4) {
        actor->actorDataf[1] += time_getDelta();
        if (actor->actorDataf[0] < actor->actorDataf[1]) {
            actor->actorDataf[1] = actor->actorDataf[0];
        }
        switch (actor->unk79_0) {
            case 1:
                if (actor->actorDataf[0] != 0.0f) {
                    actor->alpha = (s32)(actor->actorDataf[1] / actor->actorDataf[0] * 255.0f);
                } else {
                    actor->alpha = 0xFF;
                }
                if (actor->alpha == 0xFF) {
                    actor->unk79_0 = 0;
                }
                break;
            case 2:
                if (actor->actorDataf[0] != 0.0f) {
                    actor->alpha = 0xFF - (s32)(actor->actorDataf[1] / actor->actorDataf[0] * 255.0f);
                } else {
                    actor->alpha = 0;
                }
                if (actor->alpha == 0) {
                    actor->unk79_0 = 0;
                }
                break;
        }
    } else {
        switch (actor->unk79_0) {
            case 1:
                alpha = actor->alpha + 7;
                if (alpha > 0xFF) {
                    actor->alpha = 0xFF;
                } else {
                    actor->alpha = alpha;
                }
                if (actor->alpha == 0xFF) {
                    actor->unk79_0 = 0;
                }
                break;
            case 2:
                alpha = actor->alpha - 7;
                if (alpha < 0) {
                    actor->alpha = 0;
                } else {
                    actor->alpha = alpha;
                }
                if (actor->alpha == 0 && !actor_setStorageState(actor, 3)) {
                    actor_mark_delete(actor);
                }
                break;
            case 3:
                alpha = actor->alpha - 7;
                if (alpha < 0) {
                    actor->alpha = 0;
                } else {
                    actor->alpha = alpha;
                }
                if (actor->alpha == 0) {
                    actor->unk79_0 = 0;
                }
                break;
        }
    }
}

void subaddiefade_setAlphaClamped(Struct_baddie_fade_arg0 *arg0, s32 arg1) {
    arg0->unk9B = ml_clamp_i(arg1, 0, 0xFF);
}

void subaddiefade_getColor(u8 *arg0, s32 *arg1) {
    ml_vec3u8_toVec3i(arg1, arg0 + 0x98);
}

void subaddiefade_getRgbaColor(u8 *arg0, s32 *arg1) {
    ml_vec4u8_toVec4i(arg1, arg0 + 0x98);
}

void subaddiefade_setColor(Actor *actor, s32 *color) {
    s32 rgb[3];

    if (actor->unk70_2) {
        subaddiefade_convertToGrayscale(rgb, color);
        ml_vec3i_toVec3u8(&actor->unk98, rgb);
    } else {
        ml_vec3i_toVec3u8(&actor->unk98, color);
    }
}

void subaddiefade_setGrayscaleColor(s32 arg0, s32 arg1) {
    s32 sp1C[3];

    ml_vec3i_assign_value(sp1C, arg1);
    subaddiefade_setColor(arg0, sp1C);
}

void subaddiefade_setColorWithAlpha(Actor *actor, s32 *color) {
    s32 rgb[3];

    if (actor->unk70_2) {
        subaddiefade_convertToGrayscale(rgb, color);
        ml_vec3i_toVec3u8(&actor->unk98, rgb);
    } else {
        ml_vec4i_toVec4u8(&actor->unk98, color);
    }
}

void subaddiefade_convertToGrayscale(s32 *dst, s32 *src) {
    s32 avg = (f32)(src[0] + src[1] + src[2]) / 3.0f;

    dst[0] = avg;
    dst[1] = avg;
    dst[2] = avg;
}

void subaddiefade_setColorFromIndex(s32 arg0, s32 arg1) {
    s32 sp1C[3];

    light_getDefaultColor(sp1C, arg1);
    subaddiefade_setColor(arg0, sp1C);
}
